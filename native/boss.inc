bool arenaRoom(){return stage==2||stage==6||stage==10||stage==14||stage==16||stage==17;}
int arenaBase(){return stage>=16?256:0;}
// Interpolate between matching landmarks. Shared by sprite offsets and hits.
static int machineOffset(int x){
 if(x<=16)return -88;
 if(x<48)return x-104;
 if(x<=96)return -56;
 if(x<128)return -56+2*(x-96);
 if(x<=144)return 8;
 if(x<192)return 8+x-144;
 if(x<=208)return 56;
 return x<240?56+x-208:88;
}
int arenaDelta(int slot){
 if(!wide||!arenaRoom()||slot<0||slot>=10)return 0;
 // Linked parts of the tank and the final two bosses move together.
 if((stage==10||stage==16||stage==17)&&slot==1)slot=0;
 if(stage==14&&(slot==2||slot==3))slot-=2;
 int x=r[1424+slot];
 // Shot starts 40 pixels from Joker. Keep this gap and carry the
 // remaining expansion along the flight to the far wall.
 if(stage==17&&slot==7){
  bool left=(r[1367]&64)!=0;
  int ref=left?x+40:x-40;
  int shift=(ref-128)*88/75;
  if(shift>88)shift=88;
  if(shift< -88)shift=-88;
  return shift;
 }
 if(stage==14)return machineOffset(x);
 if(stage==6&&slot==0)return 0;
 // The left gun fires across the player start. Keep its original timing in
 // the approach lane and interpolate from the widened muzzle, not the centre.
 if(stage==6&&slot>=7){
   if(x<24)return (x-24)*88/24;
   if(x<=56)return 0;
   if(x<168)return (x-56)*96/112;
   return 96;
 }
  if(stage==6&&(slot==4||slot==5))return 96; int span=stage==10?61:stage==16?78:stage==17?75:stage==6?68:90;
 int d=(x-128)*88/span;
 return d< -88?-88:d>88?88:d;
}
int arenaX(int slot){return (r[1408+slot]*256+r[1424+slot]+arenaDelta(slot))&65535;}
int pendingDX[64],shownDX[64];
void clearDX(){memset(pendingDX,0,sizeof pendingDX);memset(shownDX,0,sizeof shownDX);}

int arenaColumn(int x){
 if(stage==14){
  int u=x+88;
  return u<32?u:u<64?28:u<144?u-32:u<208?96+(u&7):u<256?u-96:u<304?160+(u&15):u<368?u-144:u<400?226:u-176;
 }
 if(stage==6)return x<16?16+(x&15):x>=256?x-96:x>=144?128+(x&15):x;
 if(x<48)return 48+(x&15);
 if(x>=208)return 192+(x&15);
 return x;
}
bool bossProbe=false;int arenaTerrain(){
 return wide&&!bossProbe&&arenaRoom()?arenaColumn(short(r[17]*256+r[16]-arenaBase())):r[16];
}





int towerFacing(int flags){
 if(!wide||stage<16)return flags;
 int px=int(r[211])*256+r[212],bx=arenaX(0);
 return px==bx?flags:(flags&~64)|(px<bx?64:0);
}
