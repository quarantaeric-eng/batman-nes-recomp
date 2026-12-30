#include <d3d9.h>
struct Renderer {
 IDirect3DPixelShader9 *tube;
 IDirect3D9 *api;IDirect3DDevice9 *device;IDirect3DTexture9 *tex,*hudtex;
 int width,height;bool failed;
 struct V{float x,y,z,q,u,v;};
 HDC overlay;HBITMAP image,orig;int *buf;
 void release(){
  if(tube){tube->Release();tube=NULL;}if(tex)tex->Release();if(hudtex)hudtex->Release();if(device)device->Release();if(api)api->Release();
  tex=hudtex=NULL;device=NULL;api=NULL;
  if(overlay){SelectObject(overlay,orig);DeleteObject(image);DeleteDC(overlay);overlay=NULL;}
 }
 bool init(int w,int h){
  release();width=w;height=h;
  api=Direct3DCreate9(D3D_SDK_VERSION);if(!api)return false;
  D3DPRESENT_PARAMETERS pp={};pp.Windowed=TRUE;pp.BackBufferWidth=w;pp.BackBufferHeight=h;pp.hDeviceWindow=win;
  pp.SwapEffect=D3DSWAPEFFECT_DISCARD;pp.PresentationInterval=D3DPRESENT_INTERVAL_IMMEDIATE;
  if(FAILED(api->CreateDevice(0,D3DDEVTYPE_HAL,win,D3DCREATE_SOFTWARE_VERTEXPROCESSING,&pp,&device)))return false;
  if(FAILED(device->CreateTexture(512,256,1,D3DUSAGE_DYNAMIC,D3DFMT_X8R8G8B8,D3DPOOL_DEFAULT,&tex,0)))return false;
  if(FAILED(device->CreateTexture(512,64,1,D3DUSAGE_DYNAMIC,D3DFMT_X8R8G8B8,D3DPOOL_DEFAULT,&hudtex,0)))return false;
  BITMAPINFO bi={};bi.bmiHeader.biSize=40;bi.bmiHeader.biWidth=512;bi.bmiHeader.biHeight=-64;bi.bmiHeader.biPlanes=1;bi.bmiHeader.biBitCount=32;
  overlay=CreateCompatibleDC(NULL);image=CreateDIBSection(overlay,&bi,DIB_RGB_COLORS,(void**)&buf,NULL,0);if(!image)return false;
  orig=(HBITMAP)SelectObject(overlay,image);
  static const DWORD filter[]={
#include "phosphor.inc"
 };
 device->CreatePixelShader(filter,&tube);
 device->SetRenderState(D3DRS_LIGHTING,FALSE);device->SetRenderState(D3DRS_CULLMODE,D3DCULL_NONE);
  device->SetSamplerState(0,D3DSAMP_MAGFILTER,D3DTEXF_POINT);
  device->SetSamplerState(0,D3DSAMP_MINFILTER,D3DTEXF_POINT);
  device->SetTextureStageState(0,D3DTSS_COLOROP,D3DTOP_SELECTARG1);
  device->SetTextureStageState(0,D3DTSS_COLORARG1,D3DTA_TEXTURE);
  return true;
 }
 bool upload(IDirect3DTexture9*t,int*src,int w,int h){
  D3DLOCKED_RECT lock;
  if(FAILED(t->LockRect(0,&lock,0,D3DLOCK_DISCARD)))return false;
  for(int j=0;j<h;j++)memcpy((char*)lock.pBits+j*lock.Pitch,src+j*w,w*4);
  t->UnlockRect(0);return true;}
 void quad(IDirect3DTexture9*t,float x,float y,float w,float h,float u,float v,float u0=0){
  x-=.5f;y-=.5f;V p[]={{x,y,0,1,u0,0},{x+w,y,0,1,u,0},{x,y+h,0,1,u0,v},{x+w,y+h,0,1,u,v}};
  device->SetTexture(0,t);device->SetFVF(D3DFVF_XYZRHW|D3DFVF_TEX1);
  device->DrawPrimitiveUP(D3DPT_TRIANGLESTRIP,2,p,sizeof(V));}
 bool present(){
  if(failed)return false;
  RECT rc;GetClientRect(win,&rc);int w=rc.right,h=rc.bottom;if(w<=0||h<=0)return false;
  if(!device||width!=w||height!=h){
   if(!init(w,h)){failed=true;release();return false;}nextFrame=now();}
  bool wide=::wide&&!film.playing,showStats=::showStats&&!film.playing;int sw=wide?432:256,sh=wide?243:240;
  int z=w/sw<h/sh?w/sw:h/sh;if(z<1)z=1;
  int dw=sw*z,dh=sh*z;if(wide){int s=w/16<h/9?w/16:h/9;dw=s*16;dh=s*9;}
  if(film.playing){int s=w/4<h/3?w/4:h/3;dw=s*4;dh=s*3;}int x=(w-dw)/2,y=(h-dh)/2;
  if(!film.playing)Picture(stable);if(wide)extend();
  if(!upload(tex,wide?widePix:film.playing?translated():pix,sw,sh))return false;
  if(showStats){
   memset(buf,0,512*64*4);SetViewportOrgEx(overlay,512-w,0,NULL);meter.paint(overlay,w,h);GdiFlush();
   if(!upload(hudtex,buf,512,64))return false;}
  device->Clear(0,NULL,D3DCLEAR_TARGET,0,1,0);
  if(FAILED(device->BeginScene()))return false;
  if(crt==1&&tube){
  float settings[]={float(sw),float(sh),z>=3?1.f:.55f,z>=3?.095f:.03f};
  device->SetPixelShaderConstantF(0,settings,1);device->SetPixelShader(tube);}
  quad(tex,x,y,dw,dh,sw/512.f,sh/256.f);
  device->SetPixelShader(NULL);
  if((crt==2||(crt==1&&!tube))&&z>1){
   struct Line{float x,y,z,q;DWORD rgb;} lines[480];
   for(int j=0;j<240;j++){float top=float(y+(j+1+(wide?1:0))*dh/sh-1);
    Line a={float(x),top,0,1,0xff000000},b={float(x+dw),top,0,1,0xff000000};lines[j*2]=a;lines[j*2+1]=b;}
   device->SetTexture(0,NULL);device->SetTextureStageState(0,D3DTSS_COLORARG1,D3DTA_DIFFUSE);
   device->SetFVF(D3DFVF_XYZRHW|D3DFVF_DIFFUSE);device->DrawPrimitiveUP(D3DPT_LINELIST,240,lines,sizeof(Line));
   device->SetTextureStageState(0,D3DTSS_COLORARG1,D3DTA_TEXTURE);}
  if(showStats){int cw=w>=1250?300:213;quad(hudtex,w-cw,0,cw,64,1,1,(512-cw)/512.f);}
  device->EndScene();return SUCCEEDED(device->Present(NULL,NULL,NULL,NULL));
 }
} gpu;
