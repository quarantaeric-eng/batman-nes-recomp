"""Build the Windows patch locally. No network access is required."""
import hashlib, os, subprocess, sys
from pathlib import Path

def check(path, expected):
    if hashlib.sha256(path.read_bytes()).hexdigest() != expected:
        raise SystemExit(f"SHA-256 mismatch: {path.name}. See README.md")

def run(*args):
    print(">", args[0], args[1], flush=True)
    subprocess.run(args, check=True)

if len(sys.argv)!=3:
    raise SystemExit('Usage: python build.py "game.nes" "fceumm_libretro.dll"')
rom,core = (Path(arg).resolve() for arg in sys.argv[1:])
check(rom,"39b3982742429e9226de6d1f3eb86adb94fa54e77f416a635fa58a8e7c832093")
check(core,"31af11d47603616347d786d5d7a04df3de854aa3873f66067a87bab249edc00a")
root=Path(__file__).resolve().parent
(root/"build").mkdir(exist_ok=True)
os.chdir(root/"build")
for script in ["stages.py","scenes.py"]:
    run(sys.executable,root/script,rom,core)
check(Path("initial.bin"),"9e86b7661150bec79a6c426b074c1ff87c8906f8a2893b8592988fbea7854de8")
check(Path("films.bin"),"d8207da913d68e63027e4454de1d6f22ff51122ec85e9e5f7b598fc7b58befb0")
run(sys.executable,root/"translate.py")
for name in ["initial","films"]:
    run("objcopy","-I","binary","-O","pe-i386","-B","i386",name+".bin",name+".o")
run("objcopy","--redefine-sym","_binary_initial_bin_start=__binary_initial_bin_start","initial.o","linked.o")
flags=["-O2","-std=gnu++14","-finput-charset=UTF-8","-I.","-I.."]
run("g++",*flags,"-c","widecore.cpp","enemies.cpp")
libs=["widecore.o","enemies.o","linked.o","films.o","-lgdi32","-lwinmm","-ld3d9"]
run("g++",*flags,"-static","../launchtest.cpp",*libs,"-o","check.exe")
run("g++",*flags,"-static","-s","-mwindows","../fixed.cpp",*libs,"-o","Batman-NES-v0.1.0.exe")
subprocess.run(["./check.exe"],check=True)
for test in ["--films","--links","--rooms","--verify"]:
    run("./Batman-NES-v0.1.0.exe",test)
print("OK",Path("Batman-NES-v0.1.0.exe").resolve())
