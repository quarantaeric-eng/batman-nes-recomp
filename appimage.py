"""On Linux: python3 appimage.py RELEASE_FOLDER VERIFIED_TYPE2_RUNTIME"""
import hashlib, json, shutil, subprocess, sys, tarfile, tempfile
from pathlib import Path
out, runtime = (Path(s).resolve() for s in sys.argv[1:])
profile=Path(__file__).with_name('recomplauncher.json')
name=next(s for s in json.loads(profile.read_text())['start']['program'] if s.endswith('.AppImage'))
assert hashlib.sha256(runtime.read_bytes()).hexdigest()=='617aa77314d57c8b8e4fae9c3f0b35af7b30d5529cb69e98f64f92510ed98a46'
with tempfile.TemporaryDirectory() as work:
    app=Path(work)/'AppDir'
    app.mkdir()
    with tarfile.open(out/'Batman-NES-v0.2.16-Linux-x64.tar.gz') as t:
        t.extractall(app,filter='data')
    assert (app/profile.name).read_bytes()==profile.read_bytes()
    (app/'AppRun').write_text("""#!/bin/sh
set -eu
dir=$(CDPATH= cd -- "$(dirname "$0")" && pwd)
case "${1-}" in
  --prepare|--rl) exec "$dir/Batman-NES" "$@" ;;
esac
if [ "${RECOMPLAUNCHER:-}" = 1 ]; then
  : "${RECOMPLAUNCHER_DATA:=$dir/recompdata}"
  source=$dir
else
  RECOMPLAUNCHER_DATA="${XDG_DATA_HOME:-$HOME/.local/share}/batman-nes"
  source=$(dirname "${APPIMAGE:-$dir/AppRun}")
fi
export RECOMPLAUNCHER_DATA
if [ ! -f "$RECOMPLAUNCHER_DATA/runtime/build/game.nes" ]; then
  found=no
  for rom in "$source"/*.[nN][eE][sS]; do
    [ -f "$rom" ] || continue
    found=yes
    if "$dir/Batman-NES" --prepare --game="$rom"; then
      exec "$dir/Batman-NES" --rl "$@"
    fi
  done
  if [ "$found" = no ]; then echo 'Batman NES v0.2.16: No .nes file found next to the AppImage.' >&2; fi
  exit 1
fi
"$dir/Batman-NES" --prepare
exec "$dir/Batman-NES" --rl "$@"
""")
    (app/'AppRun').chmod(0o755)
    (app/'batman-nes.desktop').write_text('[Desktop Entry]\\nType=Application\\nName=Batman NES\\nExec=AppRun\\nIcon=batman-nes\\nCategories=Game;ActionGame;\\n'.replace('\\n','\n'))
    (app/'batman-nes.svg').write_text('<svg xmlns="http://www.w3.org/2000/svg" viewBox="0 0 64 64"><rect width="64" height="64" rx="12" fill="#101627"/><path fill="#ffc940" fill-rule="evenodd" d="M14 9h29l7 7v12l-4 4 5 5v11l-7 7H14zm11 10v9h14v-9zm0 18v9h15v-9z"/></svg>')
    (app/'.DirIcon').symlink_to('batman-nes.svg')
    fs=Path(work)/'image.squashfs'
    subprocess.run(['mksquashfs',app,fs,'-noappend','-all-root','-no-progress','-quiet','-processors','2'],check=True)
    with (out/name).open('wb') as f:
        f.write(runtime.read_bytes())
        with fs.open('rb') as stream:
            shutil.copyfileobj(stream,f)
    (out/name).chmod(0o755)

