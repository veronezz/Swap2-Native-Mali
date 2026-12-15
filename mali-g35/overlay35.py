"""Merge only known files, preserving first-match priority and all source folders."""
import hashlib,json,sys,shutil,tempfile
from pathlib import Path
def merge(download):
    manifest=json.loads(Path(__file__).with_name('overlay35.json').read_text())
    dst=download/'Mali35'
    if len(manifest)!=286: raise ValueError('Manifesto incompleto')
    with tempfile.TemporaryDirectory(dir=download) as tmp:
        stage=Path(tmp)/'Mali35'
        for rel,(name,digest) in manifest.items():
            if any(Path(p).is_absolute() or '..' in Path(p).parts for p in [rel,name]):raise ValueError(name)
            src=download/name
            target=stage/'romfs'/rel
            target.parent.mkdir(parents=True,exist_ok=True)
            shutil.copyfile(src,target)
            if hashlib.sha256(target.read_bytes()).hexdigest()!=digest:
                raise ValueError('Arquivo diferente da base. Preservado original: '+str(src))
        (stage/'ok35').write_text('G35 286\n')
        if dst.exists():
            def snapshot(d):
                return {p.relative_to(d):hashlib.sha256(p.read_bytes()).digest() for p in d.rglob('*') if p.is_file()}
            if snapshot(dst)!=snapshot(stage):raise ValueError('Mali35 existente diverge. Renomeie para preservar.')
        else:stage.rename(dst)
    print('Mali35 verificado. 286 arquivos. Originais preservados.')
if __name__=='__main__': merge(Path(sys.argv[1] if len(sys.argv)>1 else '/sdcard/Download'))
