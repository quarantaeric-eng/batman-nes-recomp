#define STRSAFE_NO_DEPRECATE
#include <dshow.h>
struct LayerAudio{
 IGraphBuilder*g=nullptr; IMediaControl*c=nullptr; IBasicAudio*a=nullptr; IMediaSeeking*s=nullptr;
 void close(){
 if(c){c->Stop();c->Release();c=nullptr;}
 if(s){s->Release();s=nullptr;}
 if(a){a->Release();a=nullptr;}
 if(g){g->Release();g=nullptr;}
 }
 void open(const wchar_t*file,long gain){
 wchar_t path[32768];DWORD n=GetFullPathNameW(file,32768,path,NULL);
 if(!n||n>=32768||GetFileAttributesW(path)==INVALID_FILE_ATTRIBUTES)return;
 if(FAILED(CoCreateInstance(CLSID_FilterGraph,NULL,CLSCTX_INPROC_SERVER,IID_IGraphBuilder,(void**)&g))||
 FAILED(g->RenderFile(path,NULL))||FAILED(g->QueryInterface(IID_IMediaControl,(void**)&c))||
 FAILED(g->QueryInterface(IID_IBasicAudio,(void**)&a))||FAILED(g->QueryInterface(IID_IMediaSeeking,(void**)&s))||
 FAILED(a->put_Volume(gain))||FAILED(c->Run()))close();
 }
 void update(long gain,bool loop){
 if(!a)return;
 a->put_Volume(gain);
 LONGLONG p=0,d=0,z=0;
 if(loop&&SUCCEEDED(s->GetDuration(&d))&&d>0&&SUCCEEDED(s->GetCurrentPosition(&p))&&p>=d-100000){
 s->SetPositions(&z,AM_SEEKING_AbsolutePositioning,NULL,AM_SEEKING_NoPositioning);c->Run();}
 }
};
struct Weather{
 LayerAudio rain,mp3;bool playing=false,fading=false;DWORD start=0;
 void close(){rain.close();mp3.close();playing=fading=false;}
 void tick(bool title,bool enabled){
 if(!enabled){if(playing)close();return;}
 if(title&&!playing){playing=true;rain.open(L"storm.wav",-300);mp3.open(L"..\\Music\\intro.mp3",-650);}
 if(!playing)return;
 if(title)fading=false;
 else if(!fading){fading=true;start=GetTickCount();}
 DWORD t=fading?GetTickCount()-start:0;
 if(t>=1500){close();return;}
 long loss=long(5000.*t*t/2250000.);
 rain.update(-300-loss,title);mp3.update(-650-loss,title);
 }
};

