extern int pix[],scroll,scrollY,control,colors[];
extern int hud[],under[];
unsigned char *palData(),*bankData(),*tileData();
extern unsigned char* ram();
extern int stage;extern int Read(int);
extern unsigned char _binary_initial_bin_start[] asm("_binary_initial_bin_start");
int mapCode(int x,int y,const unsigned char*m){
 int map=m[232];if(map>28)return 0;
 int px=x>>8,py=y/240;
 if(px>7||py>7||px<0||py<0)return 0;
 int page=Read((m[176]+256*m[177])+py*8+px);
 int tx=x/8%32,ty=y%240/8;
 int base=(m[178]&15)*8192-40960;
 const unsigned char*prg=_binary_initial_bin_start+4392;
 int p=base+Read(50210+map)+256*Read(50211+map)+120*page+ty/2*8+tx/4;
 int q=40960+Read(49672+map)+256*Read(49673+map)+page*64+ty/4*8+tx/4;
 if(unsigned(p)>=131072||unsigned(q)>=131072)return 0;
 int a=base+Read(50180+map)+256*Read(50181+map)+prg[p]*8+ty%2*4+tx%4;
 if(unsigned(a)>=131072)return 0;
 int attr=(prg[q]>>((ty&2)*2+(tx&2)))&3;
 return prg[a]+256*attr;
}
int widePix[432*243];
#include "active.inc"
#include "cityHall.inc"
extern bool gameOverScreen;
int extend(){
 if(gameOverScreen){
  memset(widePix,0,sizeof widePix);
  for(int y=0;y<240;y++)memcpy(widePix+(y+1)*432+88,pix+y*256,256*sizeof(int));
  return 88;
 }
 const unsigned char *m=ram(),*palette=palData(),*bank=bankData(),*tiles=tileData();
 int cam=scroll+256*(control&1),aim=m[218]*256+m[219];
 cam+=((aim-cam+256)>>9)*512;
 if(cam<0)cam=0;if(cam>1792)cam=1792;
 int left=cam-88;if(left<0)left=0;if(left>1616)left=1616;
 int offset=cam-left;
 int worldY=m[216]*240+m[217];worldY+=((scrollY-(worldY%240)+360)%240)-120;
 if(worldY<0)worldY=0;
 bool arena=(m[137]&128)!=0;
 if(arena)offset=88;
 for(int y=0;y<240;y++){
 int v=(y+scrollY)%240;
 int*row=widePix+(y+1)*432;
 memcpy(row+offset,pix+256*y,1024);
 for(int x=0;x<432;){
 if(x==offset){x+=256;continue;}
 int u=left+x;
 if(arena)u=cam+((x-offset+256)&255);
 int d=mapCode(u,worldY+y,m),t=d&255;
 int a=(((bank[t>>7]&126)*64+(t&127))<<4)+(v&7);
 int c0=tiles[a],c1=tiles[a+8];
 for(int j=7-(u&7);j>=0&&x<432&&x!=offset;j--,x++){
 int c=((c0>>j)&1)+2*((c1>>j)&1);
 row[x]=colors[palette[c?((d>>8)*4+c):0]&63];}
 }}
  if(arena){
  extern int arenaBG[],arenaColumn(int);
  for(int y=0;y<240;y++)for(int x=0;x<432;x++)
   widePix[432*(1+y)+x]=arenaBG[256*y+(stage==2?cityHallColumn(x,y):arenaColumn(x-88))];
 }else for(int i=0;i<48*256;i++)if(hud[i])widePix[432*(1+i/256)+offset+i%256]=under[i];
 for(int i=0;i<48*256;i++)if(hud[i])widePix[432*(1+i/256)+i%256]=hud[i];
 actorsWide(cam,offset);
 if(arena){
  extern int arenaSprite[];
  for(int i=0;i<432*240;i++)if(arenaSprite[i])widePix[432+i]=arenaSprite[i]&0xffffff;
 }
 return offset;
}





