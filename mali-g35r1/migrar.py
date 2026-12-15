import hashlib,os,re,shutil,subprocess,sys,tempfile,zipfile
from pathlib import Path
import ziputil as z,logshare,struct,zlib
if not __debug__:raise RuntimeError("Não use -O")
z.VERSION='0.2.5.36-beta'
z.CODE=40
cert='3a187767df9abb030858c6eff63c2dec22bbeb33fb5c9d46081a45e5c03a7b60'
def verify(p):
    out=subprocess.check_output(['apksigner','verify','--print-certs',str(p)],text=True)
    if re.findall(r'Signer #\d+ certificate SHA-256 digest: ([0-9a-fA-F]+)',out)!=[cert]:raise ValueError('Certificado inválido')
def upgrade(dex):
    patch=zlib.decompress(Path(__file__).with_name('main.delta').read_bytes())
    assert hashlib.sha256(dex).digest()==patch[:32]
    data=bytearray()
    i=64
    while i<len(patch):
        pos,size=struct.unpack_from('<II',patch,i)
        i+=8
        if pos==0xffffffff:
            data+=patch[i:i+size]
            i+=size
        else:data+=dex[pos:pos+size]
    assert hashlib.sha256(data).digest()==patch[32:64]
    assert hashlib.sha256(data).hexdigest()=='94136969f2b1adad01a5e2fa160a84bc459faae04799ff87f8019f0dcc5b368b'
    assert b'veronezz/Swap2-Native-Mali' in data
    return bytes(data)
def migrate(src):
    verify(src)
    dest=Path('/sdcard/Download/Swap2-Mali-G35R1.apk')
    if dest.exists():raise FileExistsError('Guarde a saída anterior antes de continuar')
    key=Path.home()/'.swap2-mali-signing/mali-v1.p12'
    password=key.with_name('password.txt')
    with tempfile.TemporaryDirectory(dir='.') as tmp,zipfile.ZipFile(src) as apk:
        tmp=Path(tmp)
        dex=apk.read('classes.dex')
        assert hashlib.sha256(dex).hexdigest()=='5a5a0036127290cd2ae79516e6bfe367f1e4a3c85c7a80cb7f749a2489f7acae'
        manifest=apk.read('AndroidManifest.xml')
        assert z.fields(manifest)[2:]==('0.2.5-beta-Mali-G35',39)
        lib=apk.read(z.LIB)
        assert b'MALI-G35 defaults=' in lib
        z.NEW_SHA=hashlib.sha256(lib).hexdigest()
        z.check_zip(src)
        assert len(apk.namelist())==len(set(apk.namelist()))
        changed=upgrade(dex)
        updates={'AndroidManifest.xml':z.stamp(manifest),'classes.dex':changed}
        unsigned=tmp/'unsigned.apk'
        signed=tmp/'signed.apk'
        with zipfile.ZipFile(unsigned,'w',allowZip64=False,compresslevel=6) as dst:
            for entry in apk.infolist():
                n=entry.filename
                if z.signature_entry(n):continue
                info=z.aligned_info(entry,dst.fp,entry.compress_type==0 or n=='resources.arsc' or n.endswith('.so'))
                if n in updates:dst.writestr(info,updates[n])
                else:
                    with apk.open(entry) as inp,dst.open(info,'w') as out:shutil.copyfileobj(inp,out,1048576)
        z.check_zip(unsigned)
        subprocess.run(['apksigner','sign','--ks',str(key),'--ks-key-alias','mali-v1','--ks-pass','file:'+str(password),'--v1-signing-enabled','false','--v2-signing-enabled','true','--out',str(signed),str(unsigned)],check=True)
        verify(signed)
        z.check_zip(signed)
        with zipfile.ZipFile(signed) as result:
            logshare.verify(result)
            assert result.read('classes.dex')==changed
            assert z.fields(result.read('AndroidManifest.xml'))[2:]==(z.VERSION,z.CODE)
        part=dest.with_suffix('.apk.part')
        shutil.copyfile(signed,part)
        assert hashlib.sha256(part.read_bytes()).digest()==hashlib.sha256(signed.read_bytes()).digest()
        os.replace(part,dest)
        print('G35R1:',dest)
if __name__=='__main__':migrate(Path(sys.argv[1]))
