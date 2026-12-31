struct Actor {int id,x,y,w,h,flags,t[32],f[32];};
extern Actor shown[16];
extern bool entered[17];

int outsideCount=0,preCount=0;
void actorsWide(int cam,int offset){
 const unsigned char *tiles=tileData(),*bank=bankData(),*palette=palData();
 outsideCount=preCount=0;
 for(int slot=15;slot>=0;--slot){
 bool waiting=false;
 int id=slot-16;
 if(waiting&&(stage!=0||entered[id]))continue;
 Actor &a=shown[slot];
 if(!a.w)continue;
 int sx=a.x-(waiting?cam:0);
 if(waiting&&sx<256)continue;
 if(sx+offset>=432||sx+offset+a.w*8<=0)continue;
 int drawn=0;
 for(int j=0;j<a.w*a.h;j++){
 int tile=a.t[j],flags=a.f[j];if(!tile)continue;
 int tx=sx+8*(j/a.h),ty=a.y+8*(j%a.h);
 int page=bank[2+(tile>>6)];
 if(waiting&&tile>=128)page=tile<192?((id==10||id==11)?57:56):75;
 if(page>=128)continue;
 for(int y=0;y<8;y++){
 int v=ty+y;if(v<0||v>=240)continue;
 int pos=(page*64+(tile&63))*16+((flags&128)?7-y:y);
 for(int x=0;x<8;x++){
 int u=tx+x,px=offset+u;if(px<0||px>=432||(u>=8&&u<256))continue;
 int bit=(flags&64)?x:7-x;
 int c=((tiles[pos]>>bit)&1)+2*((tiles[pos+8]>>bit)&1);
 if(c){if(stage==0)wideRef[432*(1+v)+px]=(page*64+(tile&63)+1)*65536+flags*256+y*8+x;widePix[432*(1+v)+px]=colors[palette[16+4*(flags&3)+c]&63];drawn++;}
 }}}
 if(drawn){if(waiting)preCount++;else outsideCount++;}
 }}
