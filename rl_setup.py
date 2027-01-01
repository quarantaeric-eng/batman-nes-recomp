"""Offline cartridge import for portable and RecompLauncher builds."""
import argparse
import hashlib
import os
from pathlib import Path
import shutil
import subprocess
import sys

root = Path(__file__).resolve().parent
os.chdir(root)
sys.path.insert(0, str(root/'deps'))
expected = {
    'initial.bin': '1c69e72ff2e0bcb5d15bff4a2d67603432de1c56818f3b0a772b229236abc3ef',
    'films.bin': '22a9c31d2ba054bc5218b4b9f5b1c7436af4352fdbcf560748ef566bcf82e171',
}

def valid(p):
    return p.is_file() and p.stat().st_size == 262160 and hashlib.sha256(p.read_bytes()).hexdigest() == '39b3982742429e9226de6d1f3eb86adb94fa54e77f416a635fa58a8e7c832093'

def ready(folder):
    return all((folder/name).is_file() and hashlib.sha256((folder/name).read_bytes()).hexdigest() == sha
               for name, sha in expected.items())

def build(folder, rom, log):
    core = root/('fceumm_libretro.dll' if os.name=='nt' else 'fceumm_libretro.so')
    os.environ['PYTHONPATH'] = str(root/'deps')
    with log.open('w') as stream:
        for i, script in enumerate(('stages.py','scenes.py')):
            print(['progress 0.1 Preparing stages','progress 0.5 Preparing cinematics'][i], flush=True)

            subprocess.run([sys.executable,'-B','-u',root/script,rom,core], cwd=folder,
                           stdout=stream, stderr=stream, check=True)
    if not ready(folder):
        sys.exit('Import verification failed. Check import.log.')

def prepare():
    parser = argparse.ArgumentParser()
    parser.add_argument('--prepare',action='store_true')
    parser.add_argument('--game',default=os.getenv('BATMAN_INPUT'))
    args = parser.parse_args()
    data = Path(os.environ.get('RECOMPLAUNCHER_DATA') or root.parent/'recompdata')
    if not data.is_absolute():
        sys.exit('Expected an absolute RECOMPLAUNCHER_DATA directory.')
    runtime = data/'runtime'
    build_dir = runtime/'build'
    logs = data/'logs'
    cache = data/'cache'
    for folder in (logs, cache, build_dir, data/'Music'):
        folder.mkdir(parents=True,exist_ok=True)
    # A terminated process can leave scratch files. Only clear our own staging tree.
    staging = cache/'import.pending'
    if staging.exists():
        shutil.rmtree(staging)
    kept = build_dir/'game.nes'
    source = Path(args.game) if args.game else kept
    if not valid(source):
        if not source.is_file():
            reason = 'ROM missing or inaccessible.'
        elif source.stat().st_size != 262160:
            reason = f'Wrong ROM size: {source.stat().st_size} bytes.'
        else:
            reason = 'Incorrect ROM contents.'
        print('wrong-input game '+reason+' Choose Batman (Japan) in iNES format (.nes, 262160 bytes).',flush=True)
        sys.exit(1)
    if source != kept:
        tmp = build_dir/'game.tmp'
        shutil.copyfile(source,tmp)
        if not valid(tmp):
            sys.exit('wrong-input game The ROM changed during import.')
        tmp.replace(kept)
    # Native loaders read relative to the runtime directory. Refresh only shipped UI resources.
    for name in ('city.bgr','studio.bgr','title0.bgr','title1.bgr','storm.wav','strings.json'):
        if (root/name).is_file():
            tmp = runtime/(name+'.tmp')
            shutil.copyfile(root/name,tmp)
            tmp.replace(runtime/name)
    stamp = build_dir/'ready.txt'
    stamp.unlink(missing_ok=True)
    if ready(build_dir):
        stamp.write_text(expected['initial.bin']+expected['films.bin'])
        print('progress 1 Already built',flush=True)
        return
    staging.mkdir()
    shutil.copyfile(root/'route.txt',cache/'route.txt')
    log = logs/'import.log'
    if log.exists():
        log.replace(logs/'previous.log')
    build(staging,kept,log)
    for name in expected:
        (staging/name).replace(build_dir/name)
    shutil.rmtree(staging)
    stamp.write_text(expected['initial.bin']+expected['films.bin'])
    print('progress 1 Ready',flush=True)

if '--prepare' in sys.argv:
    try:
        prepare()
    except (OSError,subprocess.CalledProcessError) as err:
        sys.exit(f'Import failed ({err}). Check logs/import.log and free disk space.')
elif '--rl' in sys.argv:
    if 'RECOMPLAUNCHER_DATA' not in os.environ or not ready(Path(os.environ['RECOMPLAUNCHER_DATA'])/'runtime/build'):
        sys.exit(20)
    import game

