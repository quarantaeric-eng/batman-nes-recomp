"""Local libretro frontend for the user's NES ROM, reference capture only."""
import ctypes as C
from pathlib import Path
import numpy as np
from PIL import Image

ENV=C.CFUNCTYPE(C.c_bool,C.c_uint,C.c_void_p)
VIDEO=C.CFUNCTYPE(None,C.c_void_p,C.c_uint,C.c_uint,C.c_size_t)
AUDIO=C.CFUNCTYPE(None,C.c_int16,C.c_int16)
BATCH=C.CFUNCTYPE(C.c_size_t,C.c_void_p,C.c_size_t)
POLL=C.CFUNCTYPE(None)
INPUT=C.CFUNCTYPE(C.c_int16,C.c_uint,C.c_uint,C.c_uint,C.c_uint)
class Info(C.Structure):
 _fields_=[('path',C.c_char_p),('data',C.c_void_p),('size',C.c_size_t),('meta',C.c_char_p)]
class NES:
 def __init__(self,rom_path,core_path):
  self.core=C.CDLL(str(core_path))
  self.buttons=set();self.frame=None;self.pixel_format=0;self.frame_count=0
  self.directory=C.create_string_buffer(str(Path(__file__).parent.resolve()).encode())
  def env(cmd,data):
   cmd &= 0xFFFF
   if cmd==10:
    self.pixel_format=C.cast(data,C.POINTER(C.c_int))[0];return True
   if cmd in (9,30,31):
    C.cast(data,C.POINTER(C.c_void_p))[0]=C.addressof(self.directory);return True
   if cmd==3:
    C.cast(data,C.POINTER(C.c_bool))[0]=False;return True
   if cmd==17:
    C.cast(data,C.POINTER(C.c_bool))[0]=False;return True
   if cmd in (11,16,18,27,35,37,44,45,53,54,55,69):return True
   return False
  def video(data,w,h,pitch):
   if not data:return
   bpp=4 if self.pixel_format==1 else 2
   a=np.frombuffer(C.string_at(data,pitch*h),dtype=np.uint8).reshape(h,pitch)[:,:w*bpp].copy()
   if bpp==4:
    self.frame=a.reshape(h,w,4)[:,:,:3][:,:,::-1].copy()
   else:
    pixels=a.view(np.uint16).reshape(h,w)
    if self.pixel_format==2:r=(pixels>>11)&31;g=(pixels>>5)&63;b=pixels&31;g=g*255//63
    else:r=(pixels>>10)&31;g=(pixels>>5)&31;b=pixels&31;g=g*255//31
    self.frame=np.stack((r*255//31,g,b*255//31),axis=-1).astype(np.uint8)
  self.callbacks=[ENV(env),VIDEO(video),AUDIO(lambda l,r:None),BATCH(lambda d,n:n),POLL(lambda:None),INPUT(lambda p,d,i,k: int(k in self.buttons) if p==0 else 0)]
  for n,cb in zip(['environment','video_refresh','audio_sample','audio_sample_batch','input_poll','input_state'],self.callbacks):
   getattr(self.core,'retro_set_'+n)(cb)
  self.core.retro_init()
  path=Path(rom_path).resolve()
  self.rom=C.create_string_buffer(path.read_bytes())
  info=Info(str(path).encode(),C.addressof(self.rom),len(path.read_bytes()),None)
  self.core.retro_load_game.argtypes=[C.POINTER(Info)];self.core.retro_load_game.restype=C.c_bool
  assert self.core.retro_load_game(C.byref(info))
  self.core.retro_get_memory_data.restype=C.c_void_p
  self.core.retro_get_memory_size.restype=C.c_size_t
  self.core.retro_serialize_size.restype=C.c_size_t
  self.core.retro_serialize.argtypes=[C.c_void_p,C.c_size_t];self.core.retro_serialize.restype=C.c_bool
  self.core.retro_unserialize.argtypes=[C.c_void_p,C.c_size_t];self.core.retro_unserialize.restype=C.c_bool
 def run(self,n=1,buttons=()):
  self.buttons=set(buttons)
  for _ in range(n):self.core.retro_run();self.frame_count+=1
 def ram(self):
  n=self.core.retro_get_memory_size(2);p=self.core.retro_get_memory_data(2)
  return bytes(C.string_at(p,n))
 def setram(self,address,value):
  p=self.core.retro_get_memory_data(2)
  C.cast(p,C.POINTER(C.c_uint8))[address]=value
 def save(self,path):
  n=self.core.retro_serialize_size();buf=C.create_string_buffer(n)
  assert self.core.retro_serialize(buf,n);Path(path).write_bytes(buf.raw)
 def load(self,path):
  data=Path(path).read_bytes();buf=C.create_string_buffer(data)
  assert self.core.retro_unserialize(buf,len(data))
 def screenshot(self,path):Image.fromarray(self.frame).save(path)
 def close(self):self.core.retro_unload_game();self.core.retro_deinit()

from pathlib import Path
import struct,json
def parse(data):
 result={};p=16
 while p+5<=len(data):
  section=data[p];size=struct.unpack_from('<I',data,p+1)[0];p+=5;end=p+size
  if end>len(data):break
  while p+8<=end:
   tag=data[p:p+4].decode('ascii',errors='replace').rstrip('\0');n=struct.unpack_from('<I',data,p+4)[0];p+=8
   result[tag]=data[p:p+n];p+=n
  p=end
 return result
