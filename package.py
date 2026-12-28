"""Package the source patch only. Never include a game, dump, DLL or generated data."""
from pathlib import Path
import subprocess,zipfile,os
root=Path(__file__).resolve().parent
os.chdir(root); (root/'release').mkdir(exist_ok=True)
files="""active.inc addresses.txt build.py capture.inc cartridge.S films.inc fixed.cpp langs.inc launch.inc launchtext.inc localgpu.inc meter.inc palette.inc phosphor.inc picture.inc range.inc reference.py route.txt runtime.inc scenes.py sound.inc stages.py tools.json translate.py VERSION widescreen.inc""".split()
(root/'build').mkdir(exist_ok=True)
with zipfile.ZipFile("build/patch.zip","w",zipfile.ZIP_DEFLATED) as z:
    for name in files:
        z.write(name)
subprocess.run([str(Path(os.environ["SystemRoot"])/"Microsoft.NET/Framework64/v4.0.30319/csc.exe"),"/nologo","/target:winexe","/platform:x64","/optimize+","/codepage:65001","/resource:build/patch.zip,patch.zip","/reference:System.IO.Compression.dll","/reference:System.IO.Compression.FileSystem.dll","/out:release/Batman-NES-v0.2.0.exe","Launcher.cs"],check=True)
