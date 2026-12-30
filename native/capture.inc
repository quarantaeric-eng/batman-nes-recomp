struct Actor {int id,x,y,w,h,flags,t[32],f[32];};
Actor staged[16],shown[16];
void recordActor(){
 int i=r[1],w=r[8],h=r[9];
 if(i>=16||!w||!h||w*h>32||r[13])return;
 Actor &a=staged[i];a.id=r[1488+i];a.w=w;a.h=h;a.x=(signed char)r[14]*256+r[2];a.y=r[11]+1;a.flags=r[7];
 for(int x=0;x<w;x++)for(int y=0;y<h;y++){
 int k=x*h+y,off=(r[7]&64)?y-x*h:k;
 a.t[k]=Read(Word(5)+off);a.f[k]=Read(Word(38)+off)|r[7];}
}
