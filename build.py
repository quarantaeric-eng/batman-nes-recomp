"""Build from a local cartridge with portable, isolated tools."""
from pathlib import Path
import hashlib,json,os,subprocess,sys,zipfile,shutil

root=Path(__file__).resolve().parent
cache=root/'build'
cache.mkdir(exist_ok=True)
rom=Path(sys.argv[1]).resolve()
os.chdir(cache)
def sha(p):
    return hashlib.sha256(p.read_bytes()).hexdigest()
def download(url,p):
    print("  ",p.name,flush=True)
    env=dict(os.environ,DOWNLOAD_URL=url,DESTINATION=str(p))
    subprocess.run(['powershell.exe','-NoProfile','-Command',
        "$ErrorActionPreference='Stop';[Net.ServicePointManager]::SecurityProtocol=[Net.SecurityProtocolType]::Tls12;(New-Object Net.WebClient).DownloadFile($env:DOWNLOAD_URL,$env:DESTINATION)"],env=env,check=True)
def run(*args):
    subprocess.run(args,check=True)

if sha(rom)!='39b3982742429e9226de6d1f3eb86adb94fa54e77f416a635fa58a8e7c832093':
    raise SystemExit('ROM incompatible')
print('[2/5] Outils portables',flush=True)
for name,(url,digest) in json.loads((root/'tools.json').read_text()).items():
    archive=cache/(name+'.zip')
    if not archive.exists() or sha(archive)!=digest:
        download(url,archive)
    if sha(archive)!=digest:
        raise SystemExit('Archive incorrecte : '+name)
    dest=cache/('compiler' if name=='zig' else 'python')
    if name=='zig' and (dest/'ready').exists() and (dest/'ready').read_text()==digest:
        continue
    with zipfile.ZipFile(archive) as z:
        z.extractall(dest)
    if name=='zig':
        (dest/'ready').write_text(digest)
dll=cache/'fceumm_libretro.dll'
def core_ok():
    return dll.exists() and sha(dll) in {
        '31af11d47603616347d786d5d7a04df3de854aa3873f66067a87bab249edc00a',
        'a7a40b04384dd81cbe4d07126854ea3fea43967ac11eccbcdec13fcd9b439470'}
if not core_ok():
    download('https://buildbot.libretro.com/nightly/windows/x86_64/latest/fceumm_libretro.dll.zip',cache/'core.zip')
    with zipfile.ZipFile('core.zip') as z:
        dll.write_bytes(z.read('fceumm_libretro.dll'))
if not core_ok():
    raise SystemExit('Version FCEUmm non validee. Verifiez les mises a jour du patch.')
print('[3/5] Niveaux et cinematiques',flush=True)
for script in ('stages.py','scenes.py'):
    run(sys.executable,root/script,rom,dll)
if sha(Path('initial.bin')) not in {'9e86b7661150bec79a6c426b074c1ff87c8906f8a2893b8592988fbea7854de8','1c69e72ff2e0bcb5d15bff4a2d67603432de1c56818f3b0a772b229236abc3ef'}:
    raise SystemExit('Extraction des niveaux incorrecte')
if sha(Path('films.bin')) not in {'d8207da913d68e63027e4454de1d6f22ff51122ec85e9e5f7b598fc7b58befb0','22a9c31d2ba054bc5218b4b9f5b1c7436af4352fdbcf560748ef566bcf82e171'}:
    raise SystemExit('Extraction des scenes incorrecte')
print('[4/5] Recompilation Windows x64, patientez quelques minutes...',flush=True)
run(sys.executable,root/'translate.py')
zig=cache/'compiler/ziglang/zig.exe'
game='Batman-NES-v0.2.0.exe'
run(zig,'c++','-target','x86_64-windows-gnu','-O2','-std=gnu++14','-Wno-xor-used-as-pow','-Wno-macro-redefined','-iquote','.','-iquote','..','widecore.cpp','enemies.cpp','../fixed.cpp','../cartridge.S','-lgdi32','-lwinmm','-ld3d9','-Wl,--subsystem,windows','-s','-o',game)
print('[5/5] Verification du jeu',flush=True)
for test in ('--films','--links','--rooms','--verify'):
    run(cache/game,test)
os.replace(cache/game,root/game)
print('OK')
