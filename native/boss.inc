bool arenaRoom(){return stage==2||stage==6||stage==10||stage==14||stage==16||stage==17;}
int arenaBase(){return stage>=16?256:0;}
int arenaDelta(int slot){
 if(!wide||!arenaRoom()||slot<0||slot>=10)return 0;
 // Linked parts of the tank and the final two bosses move together.
 if((stage==10||stage==17)&&slot==1)slot=0;
 if(stage==14&&(slot==2||slot==3))slot-=2;
 int x=r[1424+slot];
 if(stage==6&&slot==0)return 0; if(stage==6&&(slot==4||slot==5))return 96; int span=stage==10?61:stage==16?78:stage==17?75:stage==6?68:90;
 int d=(x-128)*88/span;
 return d< -88?-88:d>88?88:d;
}
int arenaX(int slot){return (r[1408+slot]*256+r[1424+slot]+arenaDelta(slot))&65535;}
int pendingDX[64],shownDX[64];
void clearDX(){memset(pendingDX,0,sizeof pendingDX);memset(shownDX,0,sizeof shownDX);}

int arenaColumn(int x){
 if(stage==6)return x<16?16+(x&15):x>=256?x-96:x>=144?128+(x&15):x;
 if(x<48)return 48+(x&15);
 if(x>=208)return 192+(x&15);
 return x;
}
bool bossProbe=false;int arenaTerrain(){
 return wide&&!bossProbe&&arenaRoom()?arenaColumn(short(r[17]*256+r[16]-arenaBase())):r[16];
}




