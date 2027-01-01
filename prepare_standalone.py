"""Standalone cartridge import. Managed launches retain their existing protocol."""
import sys
if '--prepare' in sys.argv or '--rl' in sys.argv:
    import rl_setup
    sys.exit(0)

import hashlib, os, subprocess, traceback
from pathlib import Path
root = Path(__file__).resolve().parent
os.chdir(root)
sys.path.insert(0,str(root/'deps'))
title = 'Batman NES v0.2.16'
rom_hash = '39b3982742429e9226de6d1f3eb86adb94fa54e77f416a635fa58a8e7c832093'
build = root/'build'
log = root/'import.log'

def fail(fr,en,detail=''):
    saved = False
    try:
        with log.open('a', encoding='utf8') as f:
            print(title,en,detail,sep='\n',file=f)
        saved = True
    except OSError:
        pass
    if detail and saved:
        fr += '\n\nDétails dans ' + str(log)
        en += '\n\nDetails in ' + str(log)
    if os.name == 'nt':
        import ctypes
        ui = ctypes.windll
        msg = fr if ui.kernel32.GetUserDefaultUILanguage() & 1023 == 12 else en
        ui.user32.MessageBoxW(None,msg,title,16)
    else:
        print(title,en,sep='\n',file=sys.stderr)
    raise SystemExit(42)

def digest(path):
    return hashlib.sha256(path.read_bytes()).hexdigest() if path.is_file() else ''

def find_rom():
    sizes, unreadable, wrong = [], [], []
    for path in root.parent.iterdir():
        if path.suffix.lower() != '.nes' or path.is_dir():
            continue
        try:
            size = path.stat().st_size
            if size != 262160:
                sizes.append(f'{path.name} ({size})')
            elif digest(path) == rom_hash:
                return path
            else:
                wrong.append(path.name)
        except OSError as err:
            unreadable.append(str(err))
    if unreadable:
        fail('Lecture de la ROM impossible. Vérifiez les droits et la disponibilité du fichier.',
             'Cannot read the ROM. Check file permissions and availability.', '\n'.join(unreadable))
    if wrong:
        fail('ROM incompatible. La taille est correcte mais le contenu diffère. Utilisez la version japonaise originale au format iNES.',
             'Incompatible ROM. The size matches but the contents differ. Use the original Japanese iNES dump.', '\n'.join(wrong))
    if sizes:
        fail('Taille de ROM incorrecte. Batman (Japan).nes doit faire 262 160 octets, en-tête iNES compris.',
             'Incorrect ROM size. Batman (Japan).nes must be 262,160 bytes including the iNES header.', '\n'.join(sizes))
    fail('Aucun fichier .nes trouvé. Décompressez votre ROM japonaise et placez-la à côté du jeu dans\n'+str(root.parent),
         'No .nes file found. Extract your Japanese ROM and place it next to the game in\n'+str(root.parent))

def ready():
    return (digest(build/'initial.bin') == '1c69e72ff2e0bcb5d15bff4a2d67603432de1c56818f3b0a772b229236abc3ef'
            and digest(build/'films.bin') == '22a9c31d2ba054bc5218b4b9f5b1c7436af4352fdbcf560748ef566bcf82e171')

def prepare():
    rom = find_rom()
    if ready():
        return
    build.mkdir(exist_ok=True)
    core = root/('fceumm_libretro.dll' if os.name=='nt' else 'fceumm_libretro.so')
    for f in (core,root/'stages.py',root/'scenes.py'):
        if not f.is_file():
            fail('Installation incomplète. Fichier manquant ou inaccessible : '+f.name+'\nExtrayez toute l’archive.',
                 'Incomplete installation. Missing or inaccessible file: '+f.name+'\nExtract the entire archive.')
    os.environ['PYTHONPATH'] = str(root/'deps')
    with log.open('w') as stream:
        for script,fr,en in [('stages.py','des niveaux','Level'),('scenes.py','des cinématiques','Cutscene')]:
            print(en+' import...',flush=True)
            print(title,script,file=stream,flush=True)
            result = subprocess.run([sys.executable,'-B','-u',root/script,rom,core],cwd=build,stdout=stream,stderr=stream)
            if result.returncode:
                fail('Échec de l’importation '+fr+'. Code '+str(result.returncode),
                     en+' import failed. Exit code '+str(result.returncode),script)
    if not ready():
        fail('Les données générées sont incomplètes ou corrompues. Vérifiez l’espace disque puis relancez le jeu.',
             'Generated data is incomplete or corrupt. Check free disk space and restart the game.', 'Verification failed')

try:
    prepare()
except OSError as e:
    fail('Accès aux fichiers impossible. Vérifiez les permissions et l’espace disque.\n'+str(e),
         'File access failed. Check permissions and free disk space.\n'+str(e),traceback.format_exc())
except Exception:
    fail('Erreur inattendue pendant l’importation.', 'Unexpected import error.',traceback.format_exc())
if os.name!='nt':
    import game
