"""Run from the integration checkout: python check_profile.py SCHEMA RELEASE_FOLDER"""
from pathlib import Path
import json, sys, tarfile, zipfile
import jsonschema
schema, folder = map(Path,sys.argv[1:])
profile=Path(__file__).with_name('recomplauncher.json')
meta=json.loads(profile.read_text(encoding='utf8'))
jsonschema.validate(meta,json.loads(schema.read_text(encoding='utf8')))
assert meta['repo']=='quarantaeric-eng/batman-nes-recomp'
assert meta['start']['program']==meta['prepare']['program']
assert meta['prepare']['args']==['--prepare','--game={input:game}']
assert meta['start']['args']==['--rl']
def check(paths, read, program):
    assert program in paths and program in meta['start']['program']
    assert read(profile.name)==profile.read_bytes()
    assert not any(n.lower().endswith(('.nes','.sav','.mp3','.state','initial.bin','films.bin'))
                   or n.startswith('recompdata/') for n in paths)
    for name in ['app/rl_setup.py','app/prepare.py']:
        compile(read(name),name,'exec')
    flags=[a for s in meta['settings'] for c in s['choices'] for a in c['args']]
    if program.endswith('.exe'):
        exe=read(program)
        for flag in flags+['--prepare','--rl','--game=']:
            assert flag.encode('utf-16le') in exe,flag
    else:
        game=read('app/game.py')
        compile(game,'game.py','exec')
        assert all(flag.encode() in game for flag in flags)
with zipfile.ZipFile(next(folder.glob('*Windows-x64.zip'))) as z:
    assert z.testzip() is None
    check(z.namelist(),z.read,'Batman-NES.exe')
with tarfile.open(next(folder.glob('*Linux-x64.tar.gz'))) as t:
    assert all(not m.linkname.startswith('/') for m in t)
    check(t.getnames(),lambda n:t.extractfile(n).read(),'Batman-NES')
print('OK: schema, flags, launch targets, archive contents')
