#include <cmath>
extern bool previousWeapon;
bool soundOn=true;
struct Sound {
 unsigned char reg[22];double phase[4],smooth,dc;int age[4],noise;
 HWAVEOUT device;WAVEHDR hdr[6];short samples[6][800];int index;
 void reset(){
  const unsigned char init[22]={
#include "initialsound.inc"
  };
  memcpy(reg,init,sizeof reg);reg[21]=15;noise=1;dc=smooth=0;
  memset(phase,0,sizeof phase);memset(age,0,sizeof age);
 }
 void write(int a,int v){reg[a]=v;if(a<16&&(a&3)==3){age[a/4]=0;if(a<8)phase[a/4]=0;}}
 void open(){
  WAVEFORMATEX fmt={WAVE_FORMAT_PCM,1,48000,96000,2,16,0};
  if(waveOutOpen(&device,WAVE_MAPPER,&fmt,0,0,CALLBACK_NULL)!=0){device=NULL;return;}
  for(int j=0;j<6;j++){hdr[j].lpData=(LPSTR)samples[j];hdr[j].dwBufferLength=1600;waveOutPrepareHeader(device,&hdr[j],sizeof(WAVEHDR));}
 }
 void close(){if(device){waveOutReset(device);for(int j=0;j<6;j++)waveOutUnprepareHeader(device,&hdr[j],sizeof(WAVEHDR));waveOutClose(device);device=NULL;}}
 void render(short*buf){
  static const int periods[]={4,8,16,32,64,96,128,160,202,254,380,508,762,1016,2034,4068};
  static const double duty[]={.125,.25,.5,.75};
  double step[4],amp[4];
  for(int j=0;j<4;j++){
   int c=reg[4*j],t=reg[4*j+2]+256*(reg[4*j+3]&7),v=c&15;
   step[j]=1789773./48000/(j==3?periods[t&15]:(t+1)*(j==2?32:16));
   if(!(c&16)){int dec=age[j]/(v+1);v=15-((c&32)?dec%16:dec);}
   if(j==2)v=(c&127)&&t>=2?13:0;
   if(!(reg[21]&(1<<j))||v<0||(j<2&&t<8))v=0;
   amp[j]=v*(j==3?200.:300.);age[j]+=4;
  }
  for(int i=0;i<800;i++){
   for(int j=0;j<3;j++){phase[j]+=step[j];if(phase[j]>=1)phase[j]-=int(phase[j]);}
   phase[3]+=step[3];while(phase[3]>=1){phase[3]-=1;noise=(noise>>1)|(((noise^(noise>>((reg[14]&128)?6:1)))&1)<<14);}
   double val=amp[0]*(phase[0]<duty[reg[0]>>6]?1:-1)+amp[1]*(phase[1]<duty[reg[4]>>6]?1:-1)+amp[2]*(4*fabs(phase[2]-.5)-1)+amp[3]*((noise&1)?1:-1);
   dc+=(val-dc)*.006;smooth+=(val-dc-smooth)*.52;buf[i]=(short)smooth;
  }
 }
 void queue(){
  if(!device||!soundOn)return;
  WAVEHDR &h=hdr[index];if(h.dwFlags&WHDR_INQUEUE)return;
  render(samples[index]);waveOutWrite(device,&h,sizeof h);index=(index+1)%6;
 }
} audio;
void soundWrite(int a,int v){audio.write(a,v);}
