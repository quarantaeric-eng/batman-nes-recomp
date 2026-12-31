#define WINVER 0x0601
#define _WIN32_WINNT 0x0601
#include <windows.h>
#include <mmsystem.h>
#include <cstdio>
#include <cstring>
#include <vector>
extern int pix[];
void Link();void Reset();void Frame(int);bool done();void Picture(bool);
struct Pad{DWORD num;WORD buttons;BYTE lt,rt;SHORT lx,ly,rx,ry;};
typedef DWORD(WINAPI *GetPad)(DWORD,Pad*);
GetPad pad;
#include "wide024.inc"
HWND win;bool wide=true;bool wasZoomed=false;
constexpr bool stable=true;bool active,full,stop,quit;int crt=1;
RECT old;
LARGE_INTEGER freq;
double nextFrame;
double now(){LARGE_INTEGER t;QueryPerformanceCounter(&t);return (double)t.QuadPart/freq.QuadPart;}
const double dt=1.0/60.099826520671044;
#include "meter.inc"
#include "sound.inc"
void loadStage(int,bool);void exactStage(int);
int requested=0;void title();
const char*namesJP[]={"1-1","1-2","1-3","2-1","2-2","2-3","2-4","3-1","3-2","3-3","3-4","4-1","4-2","4-3","4-4","5-1","5-2","5-3"};
#include "range.inc"
void installEnemies();
#include "films.inc"
extern bool unlimited,invincible,infiniteAmmo;
int clipId=0;
#include "city028.inc"
#include "theme.inc"
#include "launcher.inc"
#include "timeline.inc"
#include "launch031.inc"
#include "returnslot.inc"
static DWORD noticeTime;static const wchar_t*notice;
#include "launchtext.inc"
void play(int i,int dest){
 menu=false;swallow=true;previousWeapon=false;clipId=i;film.open(i,dest);
}
void finishFilm(){
 int d=film.dest;film.close();
 if(d==-3){play(1,0);return;}
 if(d==18){splash=skyReady;enterStage(0,false);fresh=true;choice=0;}
 if(d<0||d==18)menu=true;
 else{enterStage(d,!fresh&&done());fresh=false;menu=false;}
 swallow=true;meter.clear();nextFrame=now();
}
int input(int b,int edge){
 int v=0;
 const int bits[]={1,2,4,8,64,128,16,16,32};
 previousWeapon=false;
 for(int i=0;i<9;i++){
  bool pressed=(GetAsyncKeyState(binds[0][i])&0x8000)||((i==6||i==7?edge:b)&binds[1][i]);
  if(pressed){v|=bits[i];if(i==6)previousWeapon=true;}
 }
 if(GetAsyncKeyState(VK_RETURN)&0x8000)v|=16;
 if(!memcmp(binds[0],preset[0],9*sizeof(int))){
  if(binds[0][9]!='W'&&binds[0][10]!='W'&&GetAsyncKeyState('W')&0x8000)v|=64;
  if(binds[0][9]!=VK_SPACE&&binds[0][10]!=VK_SPACE&&GetAsyncKeyState(VK_SPACE)&0x8000)v|=128;
 }
 if(swallow){v=0;if(!(GetAsyncKeyState(VK_RETURN)&0x8000)&&!(b&0x3010))swallow=false;}if((v&3)==3)v&=252;if((v&12)==12)v&=243;return v;}
void title(){
 wchar_t text[180];wsprintfW(text,L"BATMAN   %S     |    ESC   F1 %s    |    F2  %s    F3  CRT    F6  FPS    F11  %s",namesJP[stage],L"MENU",wide?L"16/9":L"NES",labels[lang][4]);if(timeline.speed!=1){wchar_t badge[40];wsprintfW(badge,L"   %s x%d",timeline.speed<0?L"<<":L">>",abs(timeline.speed));lstrcatW(text,badge);}SetWindowTextW(win,text);}
HDC back;HBITMAP bmp,original;int bw,bh;
void release(){if(back){SelectObject(back,original);DeleteObject(bmp);DeleteDC(back);back=NULL;}}


#include "localgpu.inc"
void prepare(HDC dc,int w,int h){
 if(w<1||h<1)return;
 if(!back||w!=bw||h!=bh){
 release();back=CreateCompatibleDC(dc);bmp=CreateCompatibleBitmap(dc,w,h);
 original=(HBITMAP)SelectObject(back,bmp);bw=w;bh=h;
 SetStretchBltMode(back,COLORONCOLOR);}
 bool wide=::wide&&!film.playing,showStats=::showStats&&!film.playing;int sw=wide?432:256,sh=wide?243:240;
 int z=w/sw<h/sh?w/sw:h/sh;if(z<1)z=1;
 int dw=sw*z,dh=sh*z;
 if(wide){int unit=(w/16<h/9?w/16:h/9);dw=unit*16;dh=unit*9;}
 if(film.playing){int s=w/4<h/3?w/4:h/3;dw=s*4;dh=s*3;}int x=(w-dw)/2,y=(h-dh)/2;
 if(wide)extend();
 if(x>0||y>0)PatBlt(back,0,0,w,h,BLACKNESS);
 BITMAPINFO bi={};bi.bmiHeader.biSize=sizeof(BITMAPINFOHEADER);
 bi.bmiHeader.biWidth=sw;bi.bmiHeader.biHeight=-sh;bi.bmiHeader.biPlanes=1;bi.bmiHeader.biBitCount=32;
 int*source=wide?widePix:film.playing?translated():pix;
 static std::vector<int> lines;
 bi.bmiHeader.biWidth=sw;bi.bmiHeader.biHeight=-sh;int srcHeight=sh;
 if(crt&&z>1){
  srcHeight=dh;lines.resize(sw*dh);
  for(int j=0;j<dh;j++){
   int row=(j*sh)/dh;
   int *dst=&lines[j*sw];
   if(((j+1)*sh)/dh!=row)memset(dst,0,sw*4);
   else memcpy(dst,source+row*sw,sw*4);
  }
  source=&lines[0];bi.bmiHeader.biHeight=-dh;
 }
 StretchDIBits(back,x,y,dw,dh,0,0,sw,srcHeight,source,&bi,DIB_RGB_COLORS,SRCCOPY);
 if(menu&&splash){drawSplash(back,w,h);return;}if(menu){if(fresh&&skyReady)drawSplash(back,w,h);paintMenu(back,w,h);return;}
 if(notice&&GetTickCount()-noticeTime<950&&!film.playing){
 int state=SaveDC(back);SetTextColor(back,RGB(255,202,60));SetBkColor(back,RGB(8,12,25));TextOutW(back,16,h-36,notice,lstrlenW(notice));RestoreDC(back,state);}
 if(stop&&!film.playing){std::wstring msg=std::wstring(L"  ")+(done()?labels[lang][11]:L"!")+L"   |   R : "+labels[lang][5]+L"  ";
 int save=SaveDC(back);HFONT f=CreateFontW(-22,0,0,0,700,0,0,0,DEFAULT_CHARSET,0,0,ANTIALIASED_QUALITY,0,lang==2?L"Yu Gothic":L"Segoe UI");
 SelectObject(back,f);SetTextColor(back,RGB(255,255,255));SetBkColor(back,0);SetTextAlign(back,TA_CENTER);TextOutW(back,w/2,h/2,msg.c_str(),msg.size());RestoreDC(back,save);DeleteObject(f);}
}
void draw(HDC dc,int w,int h){
 if(!back||w!=bw||h!=bh)prepare(dc,w,h);
 if(w>0&&h>0)BitBlt(dc,0,0,w,h,back,0,0,SRCCOPY);
}
void buildImage(){if(!film.playing)Picture(stable);RECT rc;GetClientRect(win,&rc);HDC dc=GetDC(win);prepare(dc,rc.right,rc.bottom);if(!menu&&!film.playing)meter.paint(back,rc.right,rc.bottom);ReleaseDC(win,dc);GdiFlush();}
void repaint(){buildImage();InvalidateRect(win,NULL,FALSE);UpdateWindow(win);}
LRESULT CALLBACK proc(HWND h,UINT m,WPARAM k,LPARAM p){
 switch(m){
 case WM_ERASEBKGND:return 1;
 case WM_PAINT:{PAINTSTRUCT ps;RECT rc;GetClientRect(h,&rc);HDC dc=BeginPaint(h,&ps);draw(dc,rc.right,rc.bottom);EndPaint(h,&ps);return 0;}
 case WM_GETMINMAXINFO:((MINMAXINFO*)p)->ptMinTrackSize.x=460;((MINMAXINFO*)p)->ptMinTrackSize.y=300;return 0;
 case WM_ACTIVATE:timeline.locked=true;meter.clear();active=LOWORD(k)!=WA_INACTIVE;film.focus(active);nextFrame=now();return 0;
 case WM_DESTROY:quit=true;PostQuitMessage(0);return 0;
 case WM_KEYDOWN:
 if(p&(1L<<30))return 0;
 if(splash&&k!=VK_F11&&k!=VK_F10){
 if(k==VK_RETURN&&studio){studio=false;swallow=true;repaint();return 0;}if(k==VK_RETURN){splash=false;home=true;swallow=true;choice=0;repaint();}
 return 0;}
 if(menu&&page){
  if(captureKey&&k!=VK_ESCAPE&&k!=VK_F1){if(page==1)bindControl(0,k);}
  else menuKey(k);
  repaint();return 0;
 }
 if(film.playing&&k!=VK_F3&&k!=VK_F11&&k!=VK_F10){
 if(k==VK_RETURN||k==VK_ESCAPE||k==VK_F1)film.skip=true;return 0;}
 if(k==VK_F1||k==VK_ESCAPE){if(menu&&fresh){menuKey(k);repaint();return 0;}toggleMenu();repaint();return 0;}
 if(menu&&(k==VK_UP||k==VK_DOWN||k==VK_LEFT||k==VK_RIGHT||k==VK_RETURN||k==VK_ESCAPE)){menuKey(k);if(!quit)repaint();return 0;}
 
 if(k=='R'){restartGame();menu=false;}
 else if(k==VK_F2){
 wide=!wide;title();
 if(!full&&!IsZoomed(h)){
 RECT work;SystemParametersInfo(SPI_GETWORKAREA,0,&work,0);
 int sw=wide?432:256,sh=wide?243:240;
 int z=4;RECT rc;while(z>0){rc.left=rc.top=0;rc.right=sw*z;rc.bottom=sh*z;AdjustWindowRect(&rc,WS_OVERLAPPEDWINDOW,FALSE);
 if(rc.right-rc.left<=work.right-work.left&&rc.bottom-rc.top<=work.bottom-work.top)break;z--;}
 int w=rc.right-rc.left,hgt=rc.bottom-rc.top;
 SetWindowPos(h,NULL,(work.left+work.right-w)/2,(work.top+work.bottom-hgt)/2,w,hgt,SWP_NOZORDER);}}

 else if(k==VK_F6){showStats=!showStats;}
 else if(k==VK_F3)crt=(crt+1)%3;
 else if(k==VK_F11||k==VK_F10){
 RECT rc;
 if(!full){wasZoomed=IsZoomed(h);if(wasZoomed)ShowWindow(h,SW_RESTORE);GetWindowRect(h,&old);MONITORINFO mi={sizeof(mi)};GetMonitorInfo(MonitorFromWindow(h,MONITOR_DEFAULTTONEAREST),&mi);rc=mi.rcMonitor;}
 else rc=old;
 full=!full;SetWindowLong(h,GWL_STYLE,(full?WS_POPUP:WS_OVERLAPPEDWINDOW)|WS_VISIBLE);
 SetWindowPos(h,HWND_TOP,rc.left,rc.top,rc.right-rc.left,rc.bottom-rc.top,SWP_FRAMECHANGED|SWP_SHOWWINDOW);if(!full&&wasZoomed)ShowWindow(h,SW_MAXIMIZE);}
 else return 0;
 repaint();return 0;}
 return DefWindowProc(h,m,k,p);}
int verify(){wide=false;crt=0;int live=0,early=0;
 FILE*f=fopen("route.bin","rb");if(!f)return 1;
 int count=0,diff=0,tmp[61440];HDC dc=GetDC(NULL);
 try{while(!done()){
 int k=fgetc(f);if(k<0)return 2;Frame(k);count++;
 Picture(false);memcpy(tmp,pix,sizeof tmp);Picture(true);
 diff+=memcmp(tmp,pix,sizeof tmp)!=0;
 int off=extend();live+=outsideCount>0;early+=preCount>0;
 for(int y=48;y<240;y++)if(memcmp(pix+y*256+8,widePix+(y+1)*432+off+8,992))return 7;
 if(count%100==0){wide=!wide;HDC tmpdc=CreateCompatibleDC(dc);HBITMAP test=CreateCompatibleBitmap(dc,1366,768);HGDIOBJ prev=SelectObject(tmpdc,test);prepare(tmpdc,1366,768);draw(tmpdc,1366,768);SelectObject(tmpdc,prev);DeleteObject(test);DeleteDC(tmpdc);wide=false;}
 if(count==2||count==90||count==745||count==32||count==610||count==1250||count==1750){char name[50];sprintf(name,"wide%d.raw",count);FILE*out=fopen(name,"wb");fwrite(widePix,1,sizeof widePix,out);fclose(out);}
 if(count==455||count==610||count==1250){
 int sizes[][2]={{768,720},{1366,768},{1920,1080},{3840,2160}};
 for(int j=0;j<4;j++){
 int w=sizes[j][0],h=sizes[j][1],z=h/240,x=(w-256*z)/2,y=(h-240*z)/2;
 HDC target=CreateCompatibleDC(dc);BITMAPINFO bi={};bi.bmiHeader.biSize=40;bi.bmiHeader.biWidth=w;bi.bmiHeader.biHeight=-h;bi.bmiHeader.biPlanes=1;bi.bmiHeader.biBitCount=32;
 void*ptr;HBITMAP surface=CreateDIBSection(dc,&bi,DIB_RGB_COLORS,&ptr,NULL,0);HGDIOBJ prev=SelectObject(target,surface);
 prepare(target,w,h);draw(target,w,h);GdiFlush();
 for(int i=0;i<w*h;i++){int u=i%w-x,v=i/w-y;
 int want=(u<0||v<0||u>=256*z||v>=240*z)?0:pix[u/z+v/z*256];
 if((((int*)ptr)[i]^want)&0xffffff)return 3;}
 SelectObject(target,prev);DeleteObject(surface);DeleteDC(target);
 }}}}catch(...){return 4;}
 release();ReleaseDC(NULL,dc);fclose(f);
 FILE*report=fopen("tested.txt","w");fprintf(report,"frames=%d outside=%d ahead=%d encounters=",count,live,early);for(int i=0;i<17;i++)fprintf(report,"%d",entered[i]);fclose(report);
 return count==1830&&diff>0?0:5;}
#include "victory023.inc"

#include "checkMusic.inc"
#include "testControls.inc"
#include "timeTest.inc"
#include "start032.inc"
 typedef BOOL(WINAPI *Dpi)();Dpi dpi=(Dpi)GetProcAddress(GetModuleHandleA("user32.dll"),"SetProcessDPIAware");if(dpi)dpi();QueryPerformanceFrequency(&freq);Link();installWide();installEnemies();Reset();Picture(true);if(!strcmp(args,"--time-test"))return timeTest();if(!strcmp(args,"--input-test"))return checkInputs();if(!strcmp(args,"--music-test"))return checkMusic();
 if(!strcmp(args,"--films")){
 int frames=0;for(int i=0;i<8;i++){play(i,-2);for(int n=0;n<film.count;n++){if(!film.decode())return 41;frames++;}
 if(film.p!=film.end)return 42;finishFilm();if(!menu)return 43;}
 choice=7;menuKey(VK_RETURN);if(!film.playing)return 44;finishFilm();
 choice=0;menuKey(VK_ESCAPE);if(!menu)return 47;
 menuKey(VK_RETURN);if(!film.playing||clipId!=0||film.dest!=-3)return 48;
 finishFilm();if(!film.playing||clipId!=1||film.dest!=0||menu)return 45;finishFilm();
 if(fresh||stage!=0||film.playing)return 49;
 return frames==15243&&!menu?0:46;}
 if(!strcmp(args,"--links")){
 Link();installWide();installEnemies();FILE*f=fopen("sequence.txt","w");menu=false;
 for(int j=0;j<18;j++){
 exactStage(j);ram()[510]=0x86;ram()[511]=0xde;ram()[207]=64;
 try{Frame(0);int target=ram()[136]/2;fprintf(f,"%d -> %d ",j,target);
 if(target!=j+1)return 52;
 if(target<18){audio.reset();loadStage(target,true);for(int i=0;i<120;i++){Frame(0);Picture(true);extend();}}
 fprintf(f,"ok\n");}catch(int addr){fprintf(f,"error %d\n",addr);return 53;}}
 fclose(f);return 0;}
 if(!strcmp(args,"--ammo")){choice=10;menuKey(VK_RETURN);if(!infiniteAmmo)return 90;menuKey(VK_RETURN);return checkAmmo();} if(!strcmp(args,"--bosses"))return checkBosses(); if(!strcmp(args,"--rooms")){
 menu=false;Link();installWide();installEnemies();FILE*f=fopen("rooms.txt","w");
 for(int j=0;j<18;j++){audio.reset();exactStage(j);
 for(int i=0;i<480;i++){
 Frame((i%240<168?1:2)+(i%14<3?64:0)+(i%58<23?128:0));Picture(true);extend();
 if(j==10){
  extern int arenaSprite[],arenaBG[];
  for(int y=0;y<240;y++)for(int x=0;x<64;x++)for(int side=0;side<2;side++){
   int u=x+368*side, idx=432*y+u;
   if(y<48&&!side&&hud[256*y+x])continue;
   int expected=arenaSprite[idx]?(arenaSprite[idx]&0xffffff):arenaBG[256*y+x+192*side];
   if(widePix[432+idx]!=expected)return 94;
  }
 }
 if(j==16||j==17){
  extern int arenaSprite[],arenaBG[],arenaDelta(int),towerFacing(int);
  if(arenaDelta(0)!=arenaDelta(1))return 95;
  for(int y=48;y<240;y++)for(int x=0;x<16;x++)for(int side=0;side<2;side++){
   int idx=432*y+x+416*side;
   if(!arenaSprite[idx]&&widePix[432+idx]!=arenaBG[256*y+x+240*side])return 96;
  }
  if(i==90){
   auto state=ram();int hi=state[211],lo=state[212];
   state[211]=0;state[212]=190;if(!(towerFacing(0)&64))return 97;
   state[211]=2;state[212]=60;if(towerFacing(64)&64)return 98;
   state[211]=hi;state[212]=lo;
  }
 }
 if(i==90){char name[50];sprintf(name,"room%d.raw",j);FILE*out=fopen(name,"wb");fwrite(widePix,1,sizeof widePix,out);fclose(out);}
 }fprintf(f,"%d ok\n",j);fflush(f);}
 fclose(f);return 0;}
 if(!strcmp(args,"--verify")){menu=false;
 for(int i=0;i<122;i++)meter.sample(1+i/60.);
 if(meter.fps<59.99||meter.fps>60.01)return 91;
 meter.sample(meter.previous+.035);if(meter.peak<34.99)return 92;
 for(int i=0;i<205;i++)meter.sample(meter.previous+1./60.);
 if(meter.peak>17)return 93;
 return verify();}
 HMODULE dll=LoadLibraryExA("xinput1_4.dll",NULL,0x800);
 if(dll)pad=(GetPad)GetProcAddress(dll,"XInputGetState");
 WNDCLASSA wc={};wc.hInstance=inst;wc.lpfnWndProc=proc;wc.lpszClassName="JP11";wc.hCursor=LoadCursor(NULL,IDC_ARROW);RegisterClassA(&wc);
 RECT work;SystemParametersInfo(SPI_GETWORKAREA,0,&work,0);
 int z=(work.bottom-work.top-60)/240;if(z>4)z=4;if(z<1)z=1;
 while(z>1&&(432*z>work.right-work.left-20||243*z>work.bottom-work.top-60))z--;RECT rc={0,0,432*z,243*z};AdjustWindowRect(&rc,WS_OVERLAPPEDWINDOW,FALSE);
 int w=rc.right-rc.left,h=rc.bottom-rc.top;
 win=CreateWindowA("JP11","BATMAN",WS_OVERLAPPEDWINDOW,(work.left+work.right-w)/2,(work.top+work.bottom-h)/2,w,h,NULL,NULL,inst,NULL);
 if(!win)return 6;

 typedef HRESULT(WINAPI *Flush)();
 HMODULE mod=LoadLibraryExA("dwmapi.dll",NULL,0x800);
 Flush flush=mod?(Flush)GetProcAddress(mod,"DwmFlush"):NULL;
 bool sync=flush!=NULL;int fast=0;
 bool display=!strcmp(args,"--display");bool smoke=rlFlag(L"--smoke");menu=!display&&!smoke;controlsFile(false);if(menu){loadProgress();timeline.prefs(false);languageSetting(false);soundtrackPref(false);splash=loadSky();}crt=0;
 if(managed){
  wide=!rlFlag(L"--nes");
  showStats=rlFlag(L"--fps");
  if(rlFlag(L"--no-crt"))crt=0;
  if(rlFlag(L"--crt"))crt=1;
  if(rlFlag(L"--mute"))soundOn=false;
 }
 audio.reset();HRESULT hrCOM=CoInitializeEx(NULL,COINIT_APARTMENTTHREADED);Weather weather;if(!smoke)audio.open();int ticks=0;double start=now();title();if(splash)bootLogo();if(!smoke)ShowWindow(win,SW_SHOW);else active=true;UpdateWindow(win);SetThreadPriority(GetCurrentThread(),THREAD_PRIORITY_ABOVE_NORMAL);timeBeginPeriod(1);
 FILE*test=display?fopen("display.txt","w"):NULL;
 if(display&&!test)return 8;
 if(display){SendMessage(win,WM_KEYDOWN,VK_F11,0);RECT screen;GetClientRect(win,&screen);
 fprintf(test,"screen %ld %ld wide %d\n",screen.right,screen.bottom,wide);fflush(test);}
 nextFrame=now();start=nextFrame;if(menu)repaint();
 while(!quit){
 MSG msg;while(PeekMessage(&msg,NULL,0,0,PM_REMOVE)){TranslateMessage(&msg);DispatchMessage(&msg);}
 if(quit)break;
 if(display&&now()-start>24){DestroyWindow(win);break;}if(studio&&GetTickCount()-studioStart>=2800)studio=false;weather.tick(!studio&&menu&&splash,soundOn&&active&&!IsIconic(win));if(!display&&(!active||IsIconic(win))){WaitMessage();continue;}
 static int prevTriggers=0;static int queued=0;int buttons=display?0:readPad(),edge=buttons&~oldButtons;oldButtons=buttons;queued|=edge&(binds[1][6]|binds[1][7]);
 int states=stateInputs(buttons,(GetAsyncKeyState(binds[0][9])&0x8000)!=0,(GetAsyncKeyState(binds[0][10])&0x8000)!=0);
 int press=states&~prevTriggers;prevTriggers=states;
 if(!menu&&!film.playing&&!stop&&!smoke&&!display&&press&&states!=3){
 int res=quickState(press==2);
 if(res>=0&&press==2){timeline.clear();syncTrack();if(audio.device)waveOutReset(audio.device);queued=0;requested=stage;title();meter.clear();nextFrame=now();}
 notice=res==-1?L"--":res<0?L"ERROR":press==1?(lang?L"SAVED":L"SAUVEGARDE OK"):(lang?L"LOADED":L"CHARGEMENT OK");
 noticeTime=GetTickCount();}
 if(splash&&menu){
  queued=0;
  if((edge&16)&&studio){studio=false;swallow=true;}else if(edge&16){splash=false;home=true;choice=0;swallow=true;}
  repaint();MsgWaitForMultipleObjects(0,NULL,FALSE,24,QS_ALLINPUT);continue;
 }
 if(film.playing){
 queued=0;int frame=int((now()-film.start)/dt);
 if(film.skip||(edge&0x3010)||frame>=film.count){finishFilm();repaint();continue;}
 if(frame<=film.last){MsgWaitForMultipleObjects(0,NULL,FALSE,2,QS_ALLINPUT);continue;}
 while(film.last<frame)if(!film.decode()){film.skip=true;break;}
 if(!gpu.present())repaint();continue;}
 if(menu||stop||(edge&16)){queued=0;
  if(menu&&page&&edge){
   if(captureKey&&page==2){if(edge&16)captureKey=false;else bindControl(1,edge&-edge);}
   else menuKey(edge&1?VK_UP:edge&2?VK_DOWN:edge&4096?VK_RETURN:edge&(8192|16)?VK_ESCAPE:0);
   repaint();
  }else if(menu&&fresh&&(edge&16)){menuKey(VK_RETURN);repaint();}
  else if((edge&16)||(stop&&!menu&&(edge&4096))){toggleMenu();repaint();}
  else if(menu&&edge){int key=edge&1?VK_UP:edge&2?VK_DOWN:edge&4?VK_LEFT:edge&8?VK_RIGHT:edge&4096?VK_RETURN:edge&8192?VK_ESCAPE:0;
  if(key){menuKey(key);if(!quit)repaint();}}
  if(menu&&!quit){static DWORD last=0;if(GetTickCount()-last>=32){last=GetTickCount();repaint();}}if(!quit)MsgWaitForMultipleObjects(0,NULL,FALSE,12,QS_ALLINPUT);continue;}
 double t=now();if(sync&&!smoke&&!gpu.failed){
 double before=t;HRESULT hr=flush();t=now();
 if(t-before<.001)fast++;else fast=0;
 if(FAILED(hr)||fast>=3||t-before>.045){sync=false;nextFrame=t;}
 if(t<nextFrame-.004)continue;
 }
 if(t<nextFrame-.010){double left=nextFrame-.010-t;
 if(left>.002)MsgWaitForMultipleObjects(0,NULL,FALSE,(DWORD)(left*1000)-1,QS_ALLINPUT);
 else if(left>.001)Sleep(0);
 else {while(now()<nextFrame-.010)__asm__ volatile("pause");}continue;}
 if(t-nextFrame>dt)nextFrame=t;
 int rate=(display||smoke)?1:timeline.rate(timeline.rx);
 if(rate!=timeline.speed){
  if(timeline.speed==1&&audio.device)waveOutReset(audio.device);
  if(timeline.speed<0)syncTrack();
  timeline.speed=rate;title();
 }
 if(!display&&!smoke&&rate>0)saveProgress();
 try{
 if(rate<0){
  int prior=stage;queued=0;timeline.rewind(-rate);
  if(prior!=stage){requested=stage;title();}
 }else{
 for(int step=0;step<rate;step++){
  if(!smoke&&!display)timeline.push();
  Frame(display?1:input(buttons,queued));queued=0;
  if(rate==1)audio.queue();
  else{short discard[800];audio.render(discard);}
  if(done())break;
 }
 }
 if(done()){int target=ram()[136]/2;if(sceneFor(target)>0){play(sceneFor(target),target);continue;}if(target<18){requested=target;enterStage(target,true);}else if(ram()[136]==255){enterStage(stage,false);toggleMenu();repaint();}else stop=true;}
 }catch(int addr){stop=true;if(addr!=36){FILE*log=fopen(managed?"../logs/routine.log":"routine.log","a");if(log){fprintf(log,"%d %04x\n",stage,addr);fclose(log);}}}
 bool sent=false;
 if(!smoke&&!stop&&!gpu.failed&&(!notice||GetTickCount()-noticeTime>=950)){sent=gpu.present();if(!sent){gpu.release();gpu.failed=true;}}
 if(!sent)buildImage();
 double left=nextFrame-now();
 if(left>.002)Sleep((DWORD)(left*1000)-1);
 while(now()<nextFrame)__asm__ volatile("pause");
 if(!smoke&&!sent){HDC dc=GetDC(win);if(back)BitBlt(dc,0,0,bw,bh,back,0,0,SRCCOPY);ReleaseDC(win,dc);meter.sample(now());}
 if(sent)meter.sample(now());
 if(display){fprintf(test,"%.6f %d\n",now()-start,sent?(gpu.tube?3:2):sync);if(++ticks==301){SendMessage(win,WM_KEYDOWN,VK_F11,0);DestroyWindow(win);}}
 nextFrame+=dt;if(smoke){if(++ticks==40||ticks==80)SendMessage(win,WM_KEYDOWN,VK_F5,0);if(ticks==151){FILE*log=fopen("timing.txt","w");if(log){fprintf(log,"%d intervalles PAL en %.4f secondes, stable=%d, stop=%d",ticks-1,now()-start,stable,stop);fclose(log);}DestroyWindow(win);}}}
 if(test){fprintf(test,"FPS %.3f peak %.3f ms audio=%d\n",meter.fps,meter.peak,audio.device?1:0);fclose(test);}weather.close();if(SUCCEEDED(hrCOM))CoUninitialize();film.close();gpu.release();audio.close();release();timeEndPeriod(1);return 0;}













