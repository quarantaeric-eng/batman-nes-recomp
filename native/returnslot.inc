#include <cstdio>
extern unsigned pendingSpawn;extern int prevLeft;
void coreTransfer(unsigned char*&,bool);
extern "C" int quickState(int load){
 unsigned char buf[20000]={},*p=buf;
 auto transfer=[&](bool restore){
 coreTransfer(p,restore);
 #define SOUND(v) {if(restore)memcpy(&audio.v,p,sizeof(audio.v));else memcpy(p,&audio.v,sizeof(audio.v));p+=sizeof(audio.v);}
 SOUND(reg) SOUND(phase) SOUND(smooth) SOUND(dc) SOUND(age) SOUND(noise)
 };
 transfer(false);int n=int(p-buf);
 const char*path="../quick.sav";
 if(load){
 FILE*f=fopen(path,"rb");if(!f)return -1;
 int got=fread(buf,1,n+12,f);
 bool ok=(got==n+4||got==n+8||got==n+12)&&fgetc(f)==EOF;
 if(ok)n=got-4;fclose(f);
 int level;memcpy(&level,buf,4);if(!ok||level<0||level>=18)return -2;
 }
 int baseSize=int(p-buf);
 if(!load){memcpy(buf+n,&pendingSpawn,4);memcpy(buf+n+4,&prevLeft,4);n+=8;}
 unsigned hash=0x424d3101;for(int i=0;i<n;i++)hash=(hash^buf[i])*16777619u;
 if(load){
 if(memcmp(buf+n,&hash,4))return -2;
 prevLeft=-1;if(n==baseSize+8)memcpy(&prevLeft,buf+baseSize+4,4);pendingSpawn=0;if(n>=baseSize+4)memcpy(&pendingSpawn,buf+baseSize,4);
 p=buf;transfer(true);
 return stage|(wide?32:0)|(unlimited?64:0)|(invincible?128:0)|(infiniteAmmo?256:0);
 }
 memcpy(buf+n,&hash,4);
 FILE*f=fopen("../quick.tmp","wb");if(!f)return -2;
 bool ok=fwrite(buf,1,n+4,f)==size_t(n+4);if(fclose(f)||!ok)return -2;
 #ifdef _WIN32
 if(!MoveFileExW(L"../quick.tmp",L"../quick.sav",MOVEFILE_REPLACE_EXISTING))return -2;
 #else
 if(rename("../quick.tmp",path))return -2;
 #endif
 return stage;
}
