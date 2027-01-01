"""Build local RecompLauncher editions of the two published 0.2.12 packages.
Usage: python package_native.py PATH_TO_Recomp OUTPUT_DIRECTORY
The input archives are the verified public releases, never a player's directory.
"""
import hashlib, io, json, sys, tarfile, zipfile
from pathlib import Path
src, out = (Path(arg).resolve() for arg in sys.argv[1:])
here = Path(__file__).resolve().parent
profile = here/'recomplauncher.json'
out.mkdir(parents=True,exist_ok=True)
assert out != src.parent
stem = 'Batman-NES-v0.2.12'
def original(suffix, sha):
    p = src.parent/(stem+suffix)
    if hashlib.sha256(p.read_bytes()).hexdigest()!=sha:
        raise ValueError(f'Unexpected input archive: {p}')
    return p
def verify(names,program):
    meta=json.loads(profile.read_text(encoding='utf8'))
    assert all(program in meta[key]['program'] for key in ('start','prepare'))
    assert program in names and profile.name in names
    assert not any(n.lower().endswith(('.nes','.sav','.mp3','.state','initial.bin','films.bin')) or
                   n.startswith('recompdata/') for n in names)
def importer(portable):
    # Keep the existing standalone code exactly as shipped.
    return (b"import sys\nif '--prepare' in sys.argv or '--rl' in sys.argv:\n"
            b"    import rl_setup\n    sys.exit(0)\n"+portable)
win = original('-Windows-x64.zip','ded9412d0779299341fc9575f0c5f568706901d5ac5a804727c4326c09eb616a')
with zipfile.ZipFile(win) as z, zipfile.ZipFile(out/win.name.replace('0.2.12','0.2.15'),'w',8) as w:
    w.write(profile,profile.name)
    w.write(here/'rl_setup.py','app/rl_setup.py')
    for n in z.namelist():
        if n=='LISEZMOI.txt':
            w.writestr(n,z.read(n).replace(b'0.2.12',b'0.2.15'))
        elif n==stem+'.exe':
            w.write(src/'win/Batman-NES.exe','Batman-NES.exe')
        elif n=='app/prepare.py':
            w.writestr(n,importer(z.read(n)))
        else:
            w.writestr(n,z.read(n))
with zipfile.ZipFile(out/win.name.replace('0.2.12','0.2.15')) as z:
    verify(z.namelist(),'Batman-NES.exe')
    assert z.testzip() is None
linux = original('-Linux-x64.tar.gz','d541c1e8b9c1b9c5949acf2f1095a3ae663b43b3a1a1bb1e3ec9d96b44303507')
with tarfile.open(linux) as z, tarfile.open(out/linux.name.replace('0.2.12','0.2.15'),'w:gz') as w:
    w.add(profile,profile.name)
    w.add(here/'rl_setup.py','app/rl_setup.py')
    for m in z:
        if m.name in ('app/lib/python3.12/sitecustomize.py',
                      'app/lib/python3.12/config-3.12-x86_64-linux-gnu/libpython3.12.so'):
            continue
        data=z.extractfile(m).read() if m.isfile() else None
        if m.name==stem:
            m.name='Batman-NES'
            m.mode=0o755
        if m.name=='app/batman.so' and (src/'lin/app/release.so').is_file():
            data=(src/'lin/app/release.so').read_bytes()
        if m.name=='app/game.py':
            data=(here/'native/game032.py').read_bytes()
        if m.name=='app/prepare.py':
            data=importer(data)
        if data is not None:
            m.size=len(data)
        w.addfile(m,io.BytesIO(data) if data is not None else None)
with tarfile.open(out/linux.name.replace('0.2.12','0.2.15')) as z:
    verify(z.getnames(),'Batman-NES')
    assert z.getmember('Batman-NES').mode & 0o111
    assert z.extractfile(profile.name).read()==profile.read_bytes()
print(out)
