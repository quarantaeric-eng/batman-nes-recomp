#include <cstdio>
#include <cstring>
bool splash=false;
static unsigned sky[2][864*486],rain[864*486];
static bool skyReady=false;
static bool loadSky(){
 for(int i=0;i<2;i++){
  FILE*f=fopen(i?"title1.bgr":"title0.bgr","rb");if(!f)return false;
  size_t n=fread(sky[i],1,sizeof sky[i],f);fclose(f);if(n!=sizeof sky[i])return false;
 }
 return skyReady=true;
}
extern "C" unsigned* titleFrame(unsigned t){
 if(!skyReady&&!loadSky())return nullptr;
 memcpy(rain,sky[t%1800<1270],sizeof rain);
 unsigned seed=1989;
 auto next=[&](){seed=1664525u*seed+1013904223u;return seed>>8;};
 for(int i=0;i<660;i++){
  int z=next()%4,fall=(int)((t%3600000)*(0.22+z*.135));
  int x=(next()%864+864*1000-fall/4)%864;
  int y=(next()%516+fall)%516-20;
  int len=4+z*3+next()%5;
  for(int j=0;j<len;j++){
   int u=x-j/4,v=y+j;
   if(u<0||v<0||v>=486)continue;
   if(u>193&&u<670&&v>34&&v<275)continue;
   if(v>362&&v<395&&u>245&&u<620)continue;
   unsigned &p=rain[v*864+u];
   unsigned a=(12+z*12)*(j+1)/len;
   unsigned q=0x9bdcff;
   p=((((p&0xff00ff)*(256-a)+(q&0xff00ff)*a)>>8)&0xff00ff)|((((p&0xff00)*(256-a)+(q&0xff00)*a)>>8)&0xff00);
  }
 }
 return rain;
}
#ifdef _WIN32
void drawSplash(HDC dc,int w,int h){
 int unit=w/16<h/9?w/16:h/9;
 BITMAPINFO b={};b.bmiHeader.biSize=sizeof(BITMAPINFOHEADER);
 b.bmiHeader.biWidth=864;b.bmiHeader.biHeight=-486;b.bmiHeader.biPlanes=1;b.bmiHeader.biBitCount=32;
 PatBlt(dc,0,0,w,h,BLACKNESS);
 StretchDIBits(dc,(w-unit*16)/2,(h-unit*9)/2,unit*16,unit*9,0,0,864,486,titleFrame(GetTickCount()),&b,DIB_RGB_COLORS,SRCCOPY);
}
#endif
