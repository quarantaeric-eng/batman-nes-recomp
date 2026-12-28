#include <cstring>
extern "C" unsigned char _binary_initial_bin_start[];
typedef unsigned char u8;
struct Data {u8 r[2048],nt[2048],pal[32],oam[256],banks[8],prog[131072],chr[131072];};
static Data mem;
#define r mem.r
#define nt mem.nt
#define pal mem.pal
#define oam mem.oam
#define banks mem.banks
#define prog mem.prog
#define chr mem.chr
int (*blocks[131072])();
void Link();void Restore(int);typedef unsigned char byte;
int A,X,Y,S,ctl,key,joy,vaddr,control,scroll,scrollY;
bool C,N,Z,V,I,latch;
int stage=0;void resetActors();void Reset(){resetActors();memcpy(&mem,_binary_initial_bin_start,sizeof mem);joy=key=0;
 A=192;X=0;Y=24;S=253;ctl=10;Restore(224);control=136;scroll=scrollY=vaddr=0;latch=false;
 }
 int Id(int a){return a>=49152?a+65536:((banks[a>>13|2]&15)<<13)+(a&8191);}
 int Read(int a){
 a&=65535;
 if(a>=32768)return prog[Id(a)];
 if(a<8192)return r[a&2047];
 if(a==8194){latch=false;return 128;}
 if(a==16406){int t=joy>>7;joy=joy*2&255;return t;}
 return 0;}
 int Word(int a){return Read(a)+256*Read(a+1);}
 bool entered[17]={};
#include "capture.inc"
bool previousWeapon=false; void soundWrite(int,int);
void Write(int a,int v){
 v&=255;
 if(a<8192){r[a&2047]=(byte)v;return;}
 if(a>=0x4000&&a<=0x4013||a==0x4015)soundWrite(a-0x4000,v);
 switch(a){
 case 32768:ctl=v&15;break;
 case 40960:
 if(ctl==0||ctl==2)banks[ctl/2]=v;
 if(ctl>=4&&ctl<=7)banks[ctl-2]=v;
 if(ctl==9||ctl==10)banks[ctl-3]=v;
 break;
 case 16406:joy=key;break;
 case 16404:memcpy(shown,staged,sizeof shown);for(int i=0;i<10;i++)if(shown[i].w&&shown[i].id<17)entered[shown[i].id]=true;memset(staged,0,sizeof staged);memcpy(oam,r+v*256,256);break;
 case 8192:control=v;break;
 case 8197:if(!latch)scroll=v;else scrollY=v;latch=!latch;break;
 case 8198:vaddr=latch?(vaddr&65280)+v:(v&63)*256;latch=!latch;break;
 case 8199:
 int q=vaddr&16383;
 if(q>=16128)pal[q&31]=(byte)v;else if(q>=8192)nt[q&2047]=(byte)v;
 vaddr+=(control&4)!=0?32:1;break;
 }}
 void Push(int a){r[256+S]=(byte)a;S=(S-1)&255;}
 int Pop(){S=(S+1)&255;return r[256+S];}
 int NZ(int v){v&=255;N=v>=128;Z=v==0;return v;}
 void Compare(int a,int b){C=a>=b;NZ(a-b);}
 void Bit(int v){N=v>=128;V=(v&64)!=0;Z=(A&v)==0;}
 void Add(int b){int t=A+b+(C?1:0);C=t>255;V=((A^t)&(b^t)&128)!=0;A=NZ(t);}
 int ASL(int a){C=a>=128;return NZ(a*2);}
 int LSR(int a){C=(a&1)!=0;return NZ(a>>1);}
 int ROL(int a){int t=a*2+(C?1:0);C=a>=128;return NZ(t);}
 int ROR(int a){int t=(a>>1)+(C?128:0);C=(a&1)!=0;return NZ(t);}
 int Flags(){return 32+(N?128:0)+(V?64:0)+(I?4:0)+(Z?2:0)+(C?1:0);}
 void Restore(int v){N=v>=128;V=(v&64)!=0;I=(v&4)!=0;Z=(v&2)!=0;C=(v&1)!=0;}
 void Frame(int buttons){
 key=buttons;Push(196);Push(130);Push(Flags());I=true;
 int p=0xecb8;
 for(int k=0;k<40000;k++){
 if(p==0xdc49&&r[190]==255){r[136]=255;return;}
 if(p==0xc482&&(r[240]&128)!=0){A=NZ(r[240]);if(r[182]!=0){r[200]=0;banks[2]=r[201];banks[3]=r[202];}return;}

 if(p<32768||p>65535||!blocks[Id(p)])throw p;
 p=blocks[Id(p)]();if(r[136]!=stage*2)return;
 }throw p;}
int PopWord(){int lo=Pop();return lo+256*Pop();}
