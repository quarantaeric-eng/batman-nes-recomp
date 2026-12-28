extern unsigned char filmBase[] asm("_binary_films_bin_start");
struct Film {
 bool playing,skip; int pixels[61440],last,count,dest; double start,pause;
 unsigned char *p,*end,*palette; WAVEHDR track;
 unsigned read(int n=4){unsigned v=0;memcpy(&v,p,n);p+=n;return v;}
 bool decode(){
 if(end-p<4)return false;
 unsigned len=read();if(len>unsigned(end-p))return false;
 unsigned char*limit=p+len;
 while(p<limit){
 if(limit-p<4)return false;
 unsigned x=read(2),n=read(2);
 if(x+n>61440||limit-p<int(n))return false;
 while(n--)memcpy(pixels+x++,palette+4*(*p++),4);
 }
 ++last;return true;
 }
 void close(){
 if(track.dwFlags&WHDR_PREPARED){waveOutReset(audio.device);waveOutUnprepareHeader(audio.device,&track,sizeof track);}
 playing=false;
 }
 void open(int i,int target){
 unsigned d[4];memcpy(d,filmBase+i*16,16);
 palette=filmBase+d[0];p=palette+1024;end=filmBase+d[1];
 count=d[2];dest=target;last=-1;skip=false;pause=0;playing=true;
 memset(&track,0,sizeof track);
 if(audio.device&&soundOn){
 waveOutReset(audio.device);track.lpData=(LPSTR)end;track.dwBufferLength=d[3]*2;
 if(!waveOutPrepareHeader(audio.device,&track,sizeof track))waveOutWrite(audio.device,&track,sizeof track);}
 start=now();
 }
 void focus(bool on){
 if(!playing)return;
 if(!on&&!pause){pause=now();if(audio.device)waveOutPause(audio.device);}
 if(on&&pause){start+=now()-pause;pause=0;if(audio.device)waveOutRestart(audio.device);}
 }
} film;
int sceneFor(int s){return s==0?1:s==3?2:s==7?3:s==11?4:s==15?5:s==17?6:s==18?7:-1;}
int selection=0;
bool fresh=true;
void play(int i,int dest);
