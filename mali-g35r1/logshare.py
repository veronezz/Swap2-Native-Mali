"""Keep the launcher's log URI in sync with the package declared by the APK."""
import hashlib, re, struct, zlib
import ziputil
OLD=b'com.swap2native'
NEW=b'com.swap2maliv1'
DEX=re.compile(r'classes[0-9]*\.dex')
def items(data):
    if data[:4]!=b'dex\n' or data[7]!=0 or struct.unpack_from('<I',data,32)[0]!=len(data):
        raise ValueError('Formato DEX inesperado')
    if data[12:32]!=hashlib.sha1(data[32:]).digest() or struct.unpack_from('<I',data,8)[0]!=zlib.adler32(data[12:]):
        raise ValueError('Checksum DEX invalido')
    count,offset=struct.unpack_from('<II',data,56)
    if offset+4*count>len(data):raise ValueError('Tabela DEX invalida')
    for i in range(count):
        pos=struct.unpack_from('<I',data,offset+4*i)[0]
        for j in range(5):
            pos+=1
            if data[pos-1]<128:break
        yield pos,bytes(data[pos:data.index(0,pos)])
def patch(raw,old=OLD,new=NEW):
    assert len(old)==len(new)
    b=bytearray(raw)
    n=0
    previous=None
    changed=False
    for pos,s in items(raw):
        # Android Gradle inlines application ID, provider authority and URI.
        # Keep the package prefix ordered with the other package literals.
        t=s
        if s in (old,old+b'.logs') or (s==old+b'.' and previous!=new+b'.logs') or s.startswith(b'content://'+old+b'.logs/'):
            t=s.replace(old,new,1)
            b[pos:pos+len(s)]=t
            n+=1
        if previous is not None and (changed or t!=s) and previous>=t:
            raise ValueError('Ordem DEX incompativel com esta interface')
        previous=t
        changed=t!=s
    if n:
        b[12:32]=hashlib.sha1(b[32:]).digest()
        struct.pack_into('<I',b,8,zlib.adler32(b[12:]))
    return bytes(b),n
def verify(z):
    _,attrs=ziputil.manifest_info(z.read('AndroidManifest.xml'))
    assert ('provider','authorities',NEW.decode()+'.logs') in attrs, 'LogProvider incorreto'
    found=0
    for name in z.namelist():
        if not DEX.fullmatch(name):continue
        for _,s in items(z.read(name)):
            if OLD+b'.logs' in s:raise ValueError('URI antiga de log em '+name)
            if s==NEW+b'.logs' or s.startswith(b'content://'+NEW+b'.logs/'):found+=1
    if not found:raise ValueError('URI do LogProvider ausente')
    print('LogProvider OK: content://com.swap2maliv1.logs/ (manifesto e DEX)',flush=True)
