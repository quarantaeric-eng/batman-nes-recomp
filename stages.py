from reference import NES,parse,VIDEO,BATCH,AUDIO
from pathlib import Path
import sys
path,core=map(Path,sys.argv[1:3])
def snap(n):
 n.save('tmp.state')
 return parse(Path('tmp.state').read_bytes())
n=NES(path,core)
for frame in range(1361):
 n.run(1,{3} if frame in (400,600,800,1000,1200) else set())
n.save('1360.state')
keys=bytes.fromhex(Path('../route.txt').read_text())
Path('route.bin').write_bytes(keys)
for k in keys[:1829]:n.run(1,{j for b,j in enumerate([8,0,2,3,4,5,6,7]) if k&(128>>b)})
n.save('before.state')
for j in range(18):
 if j==0:n.load('1360.state')
 else:
  n.load('before.state');n.setram(136,(j-1)*2)
  n.run(1,{k for b,k in enumerate([8,0,2,3,4,5,6,7]) if keys[1829]&(128>>b)})
  for i in range(520):
   n.run(1,{3} if i%50==48 else set())
   if i>=75 and i%3==0:
    s=snap(n)
    if s['S']==b'\xfd' and s['PC'] in (b'\x82\xc4',b'\x84\xc4') and n.ram()[182]:break
 n.save(f's{j}.state');s=snap(n);m=n.ram()
 print(j,i if j else 0,m[136],m[232],s['PC'].hex(),s['S'].hex(),s['PREG'].hex(),s['CREG'].hex(),m[211:220].hex(),s['MIRR'].hex(),flush=True)

def init(j):
 s=parse(Path(f's{j}.state').read_bytes())
 regs=bytes(s['CREG'][i] for i in [0,2,4,5,6,7])+s['PREG'][:2]
 return s['RAM']+s['NTAR']+s['PRAM']+s['SPRA']+regs+s['A']+s['X']+s['Y']+s['S']+s['P']+s['CMDR']+s['PSG']

base=init(0)
assert len(base)==4414
Path('initial.bin').write_bytes(base[:4392]+path.read_bytes()[16:]+b''.join(init(j) for j in range(18)))
Path('initialsound.inc').write_text(','.join(map(str,base[-16:])))
n.close()
