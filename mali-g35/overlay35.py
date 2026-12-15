"""Rebuild or verify the G35 ROMFS overlay using local files only."""
import argparse,hashlib,json,shutil,tempfile,zipfile
from pathlib import Path
from contextlib import nullcontext
def validate(dst, manifest):
    root=dst/'romfs'
    if dst.is_symlink() or root.is_symlink() or not root.is_dir():raise ValueError('Pasta romfs ausente ou inválida')
    names=set()
    for f in root.rglob('*'):
        if f.is_symlink():raise ValueError('Link inesperado: '+str(f))
        if f.is_file():names.add(f.relative_to(root).as_posix())
    if names!=set(manifest):
        raise ValueError('Arquivos divergentes: '+str(sorted(names.symmetric_difference(manifest))[:5]))
    for rel,(_,digest) in manifest.items():
        if hashlib.sha256((root/rel).read_bytes()).hexdigest()!=digest:raise ValueError('Hash diferente: '+rel)
    marker=dst/'ok35'
    if marker.is_symlink() or marker.read_bytes()!=b'G35 286\n':raise ValueError('Marcador ok35 inválido')
def merge(download,archive=None,verify=False):
    manifest=json.loads(Path(__file__).with_name('overlay35.json').read_text())
    if len(manifest)!=286:raise ValueError('Manifesto incompleto')
    for rel,(name,digest) in manifest.items():
        if any(Path(p).is_absolute() or '..' in Path(p).parts or '\\' in p for p in [rel,name]):raise ValueError(name)
    dst=download/'Mali35'
    if dst.exists() or verify:
        validate(dst,manifest)
    else:
        with tempfile.TemporaryDirectory(dir=download) as tmp, (zipfile.ZipFile(archive) if archive else nullcontext()) as z:
            stage=Path(tmp)/'Mali35'
            for rel,(name,digest) in manifest.items():
                out=stage/'romfs'/rel
                out.parent.mkdir(parents=True,exist_ok=True)
                if z:
                    if z.namelist().count(name)!=1:raise ValueError('Entrada ausente ou duplicada: '+name)
                    with z.open(name) as src,out.open('xb') as f:shutil.copyfileobj(src,f)
                else:shutil.copyfile(download/name,out)
            (stage/'ok35').write_bytes(b'G35 286\n')
            validate(stage,manifest)
            if dst.exists():raise FileExistsError(dst)
            stage.rename(dst)
    print('Mali35 OK. 286 arquivos verificados. Originais preservados.')
if __name__=='__main__':
    cli=argparse.ArgumentParser(description=__doc__)
    cli.add_argument('download',nargs='?',type=Path,default=Path('/sdcard/Download'))
    group=cli.add_mutually_exclusive_group()
    group.add_argument('--zip',type=Path)
    group.add_argument('--verificar',action='store_true')
    a=cli.parse_args()
    try:merge(a.download,a.zip,a.verificar)
    except (OSError,ValueError,zipfile.BadZipFile) as e:cli.error(str(e))
