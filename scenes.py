from reference import NES,parse,VIDEO,BATCH,AUDIO
from pathlib import Path
import sys
path,core=map(Path,sys.argv[1:3])
def snap(n):
 n.save('tmp.state')
 return parse(Path('tmp.state').read_bytes())
import ctypes as C
import numpy as np
from PIL import Image
n=NES(path,core)
def v(buf,w,h,pitch):
 if buf:n.raw=C.string_at(buf,pitch*h)
def a(buf,length):
 samples.extend(C.string_at(buf,length*4));return length
def aa(l,r):
 samples.extend(int(l).to_bytes(2,'little',signed=True)*2)
samples=bytearray()
video=VIDEO(v);batch=BATCH(a);audio=AUDIO(aa)
n.core.retro_set_video_refresh(video);n.core.retro_set_audio_sample_batch(batch);n.core.retro_set_audio_sample(audio)
def start(j):
 if j:
  n.load('before.state');n.setram(136,(j-1)*2)

import struct,zlib
n.save('boot.state')
out=open('films.bin','wb')
out.write(bytes(128))
for idx,(j,lo,hi) in enumerate([(0,300,5420),(1,1101,1780),(3,1,536),(7,1,330),(11,1,546),(15,1,1140),(17,1,546),(18,0,10250)]):
 if j in [0,1]:n.load('boot.state')
 else:start(j)
 begin=out.tell();out.write(bytes(1024))
 prev=bytes(256*240*4);colors={};audioBuf=bytearray();last=0;lastloud=0
 for i in range(hi):
  samples.clear();n.run(1,{3} if j==1 and i==1100 else set())
  if i<lo:continue
  mono=np.frombuffer(samples,'<i2')[::2].copy()
  if max(abs(int(mono.min())),abs(int(mono.max())))>120:lastloud=i
  audioBuf+=mono.tobytes()
  if j==18 and i>6350 and i-lastloud>240:break
  packet=bytearray()
  if i==lo or n.raw!=prev:
   a=np.frombuffer(n.raw,'<u4');b=np.frombuffer(prev,'<u4')
   where=np.arange(61440) if i==lo else np.flatnonzero(a!=b)
   if len(where):
    split=np.where(np.diff(where)>12)[0]
    starts=np.r_[where[0],where[split+1]];ends=np.r_[where[split]+1,where[-1]+1]
    for x,y in zip(starts.tolist(),ends.tolist()):
     packet+=struct.pack('<HH',x,y-x)
     packet+=bytes(colors.setdefault(v,len(colors)) for v in a[x:y].tolist())
   prev=n.raw
  out.write(struct.pack('<I',len(packet)));out.write(packet)
  last=i

 ap=out.tell();out.write(audioBuf);end=out.tell()
 out.seek(begin);out.write(np.array(list(colors),dtype='<u4').tobytes())
 out.seek(idx*16);out.write(struct.pack('<IIII',begin,ap,last-lo+1,len(audioBuf)//2));out.seek(end)
 print(idx,j,last-lo+1,len(colors),end-begin,len(audioBuf),lastloud,flush=True)
out.close()


n.close()
