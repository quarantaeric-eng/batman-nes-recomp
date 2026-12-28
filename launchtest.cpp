#include "fixed.cpp"
extern int Id(int),Word(int),S;
void run12(int p,int stop){for(int i=0;i<10000;i++){if(p==stop)return;if(!blocks[Id(p)])throw p;p=blocks[Id(p)]();}throw p;}
int visits;int (*original12)();
int observe12(){visits++;return original12();}
int main(){
 QueryPerformanceFrequency(&freq);Link();installWide();installEnemies();Reset();
 for(int edge:{16,4096}){
 int buttons=edge;choice=0;fresh=menu=true;requested=0;
 if(menu&&fresh&&(edge&16)){choice=0;menuKey(VK_RETURN);}
  else if((edge&16)||(stop&&!menu&&(edge&4096))){toggleMenu();}
  else if(menu&&edge){int key=edge&1?VK_UP:edge&2?VK_DOWN:edge&4?VK_LEFT:edge&8?VK_RIGHT:edge&4096?VK_RETURN:edge&8192?VK_ESCAPE:0;
  if(key){menuKey(key);}}

 if(menu||clipId!=0||!film.playing)return 65;
 finishFilm();if(clipId!=1||menu)return 66;finishFilm();
 if(fresh||menu||film.playing||stage)return 67;
 }
 for(int j=1;j<18;j++){
 fresh=menu=true;choice=0;requested=j;menuKey(VK_RETURN);if(film.playing)finishFilm();
 if(stage!=j||menu||film.playing)return 68;}
 puts("Start A + direct levels OK");
 Reset();auto m=ram();int fails=0;
 for(int version=0;version<2;version++)for(int i=4;i<=6;i++)for(int w=0;w<2;w++){
 Link();installWide();if(version)installEnemies();else{blocks[0x1863a]=blocks[0x189da]=NULL;}
 exactStage(1);wide=w;invincible=true;
 unsigned char a=bankData()[6];bankData()[6]=7;
 int p=Word(Word(36141)+2*i),x=Read(p),y=Read(p+1);
 memset(m+1488,255,10);m[164]=m[165]=0;m[175]=0;
 m[160]=m[28]=y;m[162]=m[30]=y+1;
 m[161]=m[29]=x-1;m[163]=x-1;m[31]=x;
 int addr=i==4?0x89da:0x863a;
 visits=0;int t=0;
 try{
 wide=true;run12(0x8c21,0x8c17);wide=w;bankData()[6]=a;
 if(m[1488]!=i)throw -1;
 int px=m[1408]*256+m[1424]-128;
 m[218]=px>>8;m[219]=px;m[216]=m[1440];m[217]=0;m[211]=px>>8;m[212]=(px&255)+32;m[208]=m[1440];m[209]=m[1456];
 m[1280]=m[1408];m[1296]=m[1424];m[1312]=m[1440];m[1328]=m[1456];m[234]=(m[218]<<4)|m[216];m[235]=(m[219]>>1)&112;if(version){original12=blocks[addr+65536];blocks[addr+65536]=observe12;}
 for(;t<240&&!done();t++){Frame(t%41==0?64:0);if(t%8==0){Picture(true);if(wide)extend();}}
 printf("%d %d %d frames=%d visits=%d\n",version,i,w,t,visits);if(!version||!visits||t!=240)fails++;
 }catch(int e){printf("%d %d %d frame=%d error=%x\n",version,i,w,t,e);if(version||e!=addr)fails++;}
 }
 return fails;}
