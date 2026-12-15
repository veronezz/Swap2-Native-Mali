import zlib,struct,hashlib
from pathlib import Path
a,b=map(lambda f:Path(f).read_bytes(),['main.dex','new.dex'])
idx={a[i:i+12]:i for i in range(len(a)-11)}
out=bytearray(hashlib.sha256(a).digest()+hashlib.sha256(b).digest())
i=k=0
while i<len(b):
 j=idx.get(b[i:i+12])
 if j is None:i+=1;continue
 if k!=i:out+=struct.pack('<II',0xffffffff,i-k)+b[k:i]
 n=12
 while i+n<len(b) and j+n<len(a) and a[j+n]==b[i+n]:n+=1
 out+=struct.pack('<II',j,n);i+=n;k=i
if k<i:out+=struct.pack('<II',0xffffffff,i-k)+b[k:i]
Path(__file__).with_name('main.delta').write_bytes(zlib.compress(out,9))
