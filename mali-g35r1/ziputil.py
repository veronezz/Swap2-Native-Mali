#!/usr/bin/env python3
"""Experimental local APK clone; no root or original app changes."""
import argparse, hashlib, os, re, shutil, struct, subprocess, sys, zipfile, secrets
from pathlib import Path
OLD='com.swap2native'
NEW='com.swap2maliv1'
LIB='lib/arm64-v8a/libnxhost.so'
BASE_SHA='c2925a67829ff6d7b891dd413536dadb6fb50ce5ca337612b6afa95081735d7e'
NEW_SHA='f18580a764826d6557451c9792ed7cc0c73bb6e8f34c47cc8844455868e4c907'

def u16(b,p): return struct.unpack_from('<H',b,p)[0]
def u32(b,p): return struct.unpack_from('<I',b,p)[0]
def chunks(b,start,end):
    p=start
    while p<end:
        t,h,n=struct.unpack_from('<HHI',b,p)
        if h<8 or n<h or p+n>end: raise ValueError(f'chunk invalido: {p:#x}')
        yield p,t,h,n
        p+=n
    if p!=end: raise ValueError('chunks incompletos')
def len8(b,p):
    a=b[p]; return (((a&127)<<8)|b[p+1],p+2) if a&128 else (a,p+1)
def len16(b,p):
    a=u16(b,p); return (((a&32767)<<16)|u16(b,p+2),p+4) if a&32768 else (a,p+2)
def pool(b,p,h,n):
    count,styles,flags,st,sty=struct.unpack_from('<IIIII',b,p+8)
    if h<28 or p+h+4*(count+styles)>p+n: raise ValueError('pool invalido')
    out=[]
    for i in range(count):
        a=p+st+u32(b,p+h+4*i)
        if flags&256:
            _,a=len8(b,a); size,a=len8(b,a); enc='utf-8'
        else:
            size,a=len16(b,a); size*=2; enc='utf-16le'
        if a+size>p+n: raise ValueError('string invalida')
        out.append((bytes(b[a:a+size]).decode(enc,errors='surrogatepass'),a,size,enc))
    return out

def replace_pool(b,p,h,n,fn):
    changed={}; entries=pool(b,p,h,n)
    for i,(s,a,size,enc) in enumerate(entries):
        ns=fn(s)
        if ns!=s:
            raw=ns.encode(enc)
            if len(raw)!=size: raise ValueError('alteracao de comprimento nao permitida')
            b[a:a+size]=raw; changed[s]=ns
    if changed: struct.pack_into('<I',b,p+16,u32(b,p+16)&~1) # no longer necessarily sorted
    return changed

def manifest_info(b):
    if u16(b,0)!=3 or u32(b,4)!=len(b): raise ValueError('AndroidManifest nao e AXML valido')
    ss=[]; attrs=[]; pools=[]
    for p,t,h,n in chunks(b,u16(b,2),len(b)):
        if t==1:
            pools.append((p,h,n)); ss=[v[0] for v in pool(b,p,h,n)]
        elif t==0x102:
            tag=ss[u32(b,p+20)]; start=u16(b,p+24); sz=u16(b,p+26); count=u16(b,p+28)
            for j in range(count):
                a=p+16+start+j*sz
                if sz<20 or a+20>p+n: raise ValueError('atributo invalido')
                name=ss[u32(b,a+4)]; raw=u32(b,a+8); typ=b[a+15]; val=u32(b,a+16)
                s=ss[raw] if raw!=0xffffffff else ss[val] if typ==3 else None
                attrs.append((tag,name,s))
    return pools,attrs

def patch_manifest(data,old=OLD,new=NEW):
    b=bytearray(data); pools,attrs=manifest_info(b)
    if len(pools)!=1 or ('manifest','package',old) not in attrs: raise ValueError('ID original inesperado')
    if any(tag=='manifest' and name in ('split','sharedUserId') and s for tag,name,s in attrs): raise ValueError('manifesto split/sharedUserId nao suportado')
    for tag,name,s in attrs:
        if tag in ('application','activity','activity-alias','service','receiver','provider','instrumentation') and name in ('name','targetActivity','backupAgent','appComponentFactory','manageSpaceActivity') and s and not (tag=='activity-alias' and name=='name'):
            if s.startswith('.') or '.' not in s or s.startswith(old+'.'): raise ValueError(f'classe relativa ou ligada ao ID: {s}')
    def repl(s):
        if s==old or s.startswith(old+'.') or s.startswith(old+':'): return new+s[len(old):]
        if ';' in s:
            return ';'.join(new+x[len(old):] if x==old or x.startswith(old+'.') else x for x in s.split(';'))
        return s
    changes=replace_pool(b,*pools[0],repl)
    _,a2=manifest_info(b)
    if ('manifest','package',new) not in a2: raise ValueError('ID nao alterado')
    return bytes(b),changes

def patch_resources(data,old=OLD,new=NEW):
    b=bytearray(data)
    if u16(b,0)!=2 or u32(b,4)!=len(b): raise ValueError('resources.arsc invalido')
    changed=[]
    for p,t,h,n in chunks(b,u16(b,2),len(b)):
        if t==0x200:
            if h<268: raise ValueError('package header invalido')
            s=bytes(b[p+12:p+268]).decode('utf-16le').split('\0')[0]
            if s==old:
                raw=new.encode('utf-16le'); b[p+12:p+268]=raw+b'\0'*(256-len(raw)); changed.append(s+' -> '+new)
        elif t==1:
            c=replace_pool(b,p,h,n,lambda s: 'Swap2-MaliV1' if s=='Swap2-Native' else s)
            changed.extend(k+' -> '+v for k,v in c.items())
    return bytes(b),changed

def signature_entry(name):
    return bool(re.match(r'^META-INF/(?:MANIFEST\.MF|[^/]+\.(?:SF|RSA|DSA|EC)|SIG-[^/]+)$',name,re.I))

def aligned_info(src,fp,stored):
    i=zipfile.ZipInfo(src.filename,src.date_time); i.compress_type=zipfile.ZIP_STORED if stored else src.compress_type
    i.external_attr=src.external_attr; i.internal_attr=src.internal_attr; i.create_system=src.create_system
    if stored and not src.is_dir():
        align=16384 if src.filename.startswith('lib/') and src.filename.endswith('.so') else 4
        name=src.filename.encode('utf-8')
        pad=(-(fp.tell()+30+len(name)))%align
        if pad:
            if pad<4: pad+=align
            i.extra=struct.pack('<HH',0xa11e,pad-4)+b'\0'*(pad-4)
    return i

def check_zip(path,expected_id=NEW):
    with zipfile.ZipFile(path) as z, open(path,'rb') as f:
        if z.testzip() is not None: raise ValueError('CRC invalido')
        _,attrs=manifest_info(z.read('AndroidManifest.xml'))
        if ('manifest','package',expected_id) not in attrs: raise ValueError('ID final inesperado')
        if hashlib.sha256(z.read(LIB)).hexdigest()!=NEW_SHA: raise ValueError('biblioteca final incorreta')
        for i in z.infolist():
            if i.compress_type!=0 or i.is_dir(): continue
            f.seek(i.header_offset); hd=f.read(30); a=i.header_offset+30+u16(hd,26)+u16(hd,28)
            align=16384 if i.filename.startswith('lib/') and i.filename.endswith('.so') else 4
            if a%align: raise ValueError(f'entrada desalinhada: {i.filename} {a}')
        print('CRC, ID, SHA256 e alinhamento ZIP OK:',path,flush=True)


VERSION='0.2.5-beta-Mali-G25'
CODE=39
def fields(data):
    pools,_=manifest_info(data)
    assert len(pools)==1
    ss=pool(data,*pools[0])
    attr={}
    for p,t,h,n in chunks(data,u16(data,2),len(data)):
        if t!=0x102 or ss[u32(data,p+20)][0]!='manifest': continue
        for j in range(u16(data,p+28)):
            a=p+16+u16(data,p+24)+j*u16(data,p+26)
            attr[ss[u32(data,a+4)][0]]=a
    c=attr['versionCode'];v=attr['versionName']
    assert data[c+15] in (16,17) and data[v+15]==3
    return c,v,ss[u32(data,v+16)][0],u32(data,c+16)
def stamp(data):
    c,v,name,code=fields(data)
    assert name in ('0.2.4.1-beta','0.2.5-beta','0.2.5-beta-Mali-G19','0.2.5-beta-Mali-G20','0.2.5-beta-Mali-G21','0.2.5-beta-Mali-G22','0.2.5-beta-Mali-G23','0.2.5-beta-Mali-G24','0.2.5-beta-Mali-G35',VERSION) and code<=CODE,(name,code)
    b=bytearray(data)
    struct.pack_into('<I',b,c+16,CODE)
    if u32(b,c+8)!=0xffffffff:struct.pack_into('<I',b,c+8,0xffffffff)
    (p,h,n),=manifest_info(b)[0]
    count,styles,flags,start,sty=struct.unpack_from('<IIIII',b,p+8)
    assert not styles and not sty and len(VERSION)<128
    struct.pack_into('<I',b,v+16,count)
    if u32(b,v+8)!=0xffffffff:struct.pack_into('<I',b,v+8,count)
    encoded=(bytes([len(VERSION)]*2)+VERSION.encode()+b'\0' if flags&256 else struct.pack('<H',len(VERSION))+VERSION.encode('utf-16le')+b'\0\0')
    encoded+=b'\0'*(-len(encoded)%4)
    b[p+n:p+n]=encoded
    idx=p+h+4*count
    b[idx:idx]=struct.pack('<I',n-start)
    struct.pack_into('<I',b,p+4,n+4+len(encoded))
    struct.pack_into('<I',b,p+8,count+1)
    struct.pack_into('<I',b,p+16,flags&~1)
    struct.pack_into('<I',b,p+20,start+4)
    struct.pack_into('<I',b,4,len(b))
    assert fields(b)[2:]==(VERSION,CODE)
    return bytes(b)
