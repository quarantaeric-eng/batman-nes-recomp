// Render-only overflow data. Never modify actor slots, AI or CPU registers.
static Actor nextExtra[13],visibleExtra[13];
int recoveredActors,overflows,restoredPixels;
void clearExtra(){memset(nextExtra,0,sizeof nextExtra);memset(visibleExtra,0,sizeof visibleExtra);}
void swapExtra(){memcpy(visibleExtra,nextExtra,sizeof nextExtra);memset(nextExtra,0,sizeof nextExtra);}
static void collectExtra(int slot,int pose,int x,int y,int flags){
 if(slot<0||slot>=13||pose>194||y>=240||y<0||x<=-256||x>=432)return;
 int wh=Read(53146+pose),w=wh>>4,h=wh&15;
 if(!w||!h||w*h>32)return;
 int pt=Word(52360)+2*pose,pf=Word(52362)+2*pose;
 if(pt<32768||pf<32768||pt>=65535||pf>=65535)return;
 int t=Word(pt),f=Word(pf);
 if(t<32768||f<32768)return;
 int spec=(pose>=38&&pose!=162&&pose!=163)?Read(55485+pose):0;
 Actor &a=nextExtra[slot];a.w=w;a.h=h;a.x=x;a.y=y;a.flags=spec;
 for(int u=0;u<w;u++)for(int v=0;v<h;v++){
  int k=u*h+v,i=((flags&64)?Read(53341+pose)-u*h:u*h)+v;
  if(i<0||t+i>=65536||f+i>=65536){a.w=0;return;}
  a.t[k]=Read(t+i);a.f[k]=flags|Read(f+i);
 }
}
void captureConflict(int pose){
 if(arenaRoom()||r[13]||r[1]>=13)return;
 collectExtra(r[1],pose,(signed char)r[14]*256+r[2],r[11]+1,r[7]);
 if(nextExtra[r[1]].w)++recoveredActors;
}
void captureRest(){
 if(arenaRoom()||r[1]>=13)return;
 ++overflows;
 int mask=r[32]+256*r[33];
 for(int i=r[1];i>=0;i--,mask=(mask<<1)&65535){
  if(i!=r[1]&&!(mask&32768))continue;
  int x=short((r[1280+i]-r[218])*256+r[1296+i]-r[219]);
  int y=(r[1312+i]-r[216])*240+r[1328+i]-r[217]+1;
  collectExtra(i,r[1392+i],x,y,r[1360+i]);
 }
}
extern int colors[];
void drawExtra(int*dst,int*meta,int width,int offset,bool*background){
 for(int s=12;s>=0;s--){
  const Actor &a=visibleExtra[s];
  for(int j=0;j<a.w*a.h;j++){
   int tile=a.t[j],flags=a.f[j];if(!tile)continue;
   int group=tile>>6,page=banks[2+group];
   if(a.flags&&group==2+(a.flags&1))page=a.flags>>1;
   if(page>=128)continue;
   int id=page*64+(tile&63);
   int tx=a.x+8*(j/a.h),ty=a.y+8*(j%a.h);
   for(int y=0;y<8&&ty+y<240;y++){
    int addr=id*16+((flags&128)?7-y:y);
    for(int x=0;x<8;x++){
     int u=tx+x,px=offset+u;
     if(px<0||px>=width||(width==432?(u>=8&&u<256):u<8))continue;
     int p=(ty+y)*width+px;
     if((flags&32)&&background&&background[p])continue;
     int bit=(flags&64)?x:7-x,c=((chr[addr]>>bit)&1)+2*((chr[addr+8]>>bit)&1);
     if(!c)continue;
     dst[p]=colors[pal[16+4*(flags&3)+c]&63];
     meta[p]=(id+1)*65536+flags*256+y*8+x;
     ++restoredPixels;
    }
   }
  }
 }
}
