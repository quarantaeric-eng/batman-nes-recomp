int colors[]={
#include "palette.inc"
};
int pix[61440];bool solid[61440];
static int Sample(u8* tiles,int tile,int u,int v){
 int off=(tile<<4)+v;return ((tiles[off]>>(7-u))&1)+2*((tiles[off+8]>>(7-u))&1);}
 int Col(int i){return colors[pal[i]&63];}
int hud[256*48],under[256*48];
void Picture(bool extraSprites){
 memset(hud,0,sizeof hud);
 for(int y=0;y<240;y++){
 int v=(y+scrollY)%240;
 for(int x=0;x<256;x++){
 int u=(x+scroll+256*(control&1))&511;
 int page=(u&256)*4,tx=(u&255)>>3,ty=v>>3;
 int tile=nt[page+ty*32+tx];
 int bank=banks[(tile>>7)]&126;
 int color=Sample(chr,bank*64+(tile&127),u&7,v&7);
 int attr=nt[page+960+(ty/4)*8+tx/4]>>((ty&2)*2+(tx&2))&3;
 int p=y*256+x;solid[p]=color!=0;
 pix[p]=color==0?Col(0):Col(attr*4+color);
 }}
 int count[240]={},cut[240]={};
 for(int i=0;i<256;i+=4)for(int y=oam[i]+1;y<240&&y<=oam[i]+8;y++)if(++count[y]<=8)cut[y]=i;
 for(int i=252;i>=0;i-=4){
 int y=oam[i]+1,x=oam[i+3],tile=oam[i+1],flags=oam[i+2];
 if(y>=240)continue;
 int bank=y<46&&tile>=64&&tile<128?53:banks[2+(tile>>6)];
 int index=bank*64+(tile&63);
 for(int j=0;j<8&&y+j<240;j++)for(int k=0;k<8&&x+k<256;k++){
 if(x+k<8||(!extraSprites&&i>cut[y+j]))continue;int c=Sample(chr,index,(flags&64)==0?k:7-k,(flags&128)==0?j:7-j);
 if(c==0)continue;
 int p=(y+j)*256+x+k;
 if((flags&32)!=0&&solid[p])continue;
 if(y<40 && tile>=64 && tile<128 && x<128){
 if(!hud[p])under[p]=pix[p];
 hud[p]=Col(16+(flags&3)*4+c);
 }
 pix[p]=Col(16+(flags&3)*4+c);
 }}
}
bool done(){return r[136]!=stage*2;}
u8* ram(){return r;}

unsigned char* palData(){return pal;}unsigned char* bankData(){return banks;}unsigned char* tileData(){return chr;}
void resetActors(){memset(entered,0,sizeof entered);memset(staged,0,sizeof staged);memset(shown,0,sizeof shown);}

void loadStage(int j,bool carry){
 int keep[]={183,184,187,188,190,166},saved[6];
 for(int i=0;i<6;i++)saved[i]=r[keep[i]];
 Reset();stage=j;
 const u8* b=_binary_initial_bin_start+sizeof(Data)+j*4414;
 memcpy(&mem,b,4392);b+=4392;
 A=b[0];X=b[1];Y=b[2];S=b[3];Restore(b[4]);ctl=b[5];control=r[255];scroll=r[253];scrollY=r[252];previousWeapon=false;
 for(int i=0;i<16;i++)soundWrite(i,b[i+6]);
 if(carry){for(int i=0;i<6;i++)r[keep[i]]=saved[i];if((j==3||j==7||j==11||j==15||j==17)&&saved[0])r[183]=saved[0]>4?8:saved[0]+4; if(saved[0]==0)r[183]=8;}
 else if(j){r[183]=8;r[184]=0;r[187]=r[188]=0;}
}
void exactStage(int j){loadStage(j,false);memcpy(&mem,_binary_initial_bin_start+sizeof(Data)+j*4414,4392);}
