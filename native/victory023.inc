extern int arenaX(int);
extern bool invincible;
void exactStage(int);
// From the right ledge, jump left across the upper belt and hit the gun.
// Record the 4:3 trajectory and require both wide runs to match every frame.
static int checkBelt24(){
 int ref[260][4];
 invincible=unlimited=infiniteAmmo=false;
 for(int start=160;start<=175;start+=15)for(int mode=0;mode<2;mode++){
  wide=mode;audio.reset();exactStage(6);auto m=ram();
  m[211]=0;m[212]=start;m[209]=111;m[215]=start-16;m[214]=95;
  int period=start==160?26:24;
  for(int t=0;t<260;t++){
   Frame(2+(t%period<period-3?128:0)+(t%16<6?64:0));
   int row[]={m[211]*256+m[212],m[209],m[183],m[1504]};
   if(mode&&memcmp(ref[t],row,sizeof row))return 101;
   if(!mode)memcpy(ref[t],row,sizeof row);
   if(m[1504]<16)break;
  }
  if(m[1504]>=16||!m[183]||m[212]>90)return 102;
 }
 return 0;
}
extern "C" int checkBosses(){
 if(int code=checkBelt24())return code;
 wide=invincible=true;
 for(int j=6;j<=14;j+=8){
  audio.reset();loadStage(j,false);auto m=ram();
  if(j==6){m[166]=192;m[184]=99;}
  int t=0;
  try{
   for(;t<12000;t++){
    int k;
    if(j==6){
     int q=t-348,z=t-630;
     k=t<348?4+(t%16<6?64:0):z<0?1+(q%70<34?128:0):(z<5?1:z<32?2:1)+((z<24||z>=28)?128:0);
     if(t>=900)k=(t==901?2:0)+((t-920)%80<38&&t>=920?128:0)+((t-920)%80==10?64:0);
     if(t>=1850)k=(t<1871?1:0)+(t%55<24?128:0)+(t%14<5?64:0);
     if(t>3600)k=t<3800?2:1;
    }else{
     int d=short(arenaX(m[1504]>m[1505]?0:1)-m[211]*256-m[212]);
     k=(d>0?1:2)+(t%12<5?64:0)+(t%68<31?128:0);
    }
    Frame(k);
    if(m[136]!=j*2)break;
    if(t%12==0){Picture(true);extend();}
   }
   if(m[136]!=2*j+2)return j;
   loadStage(j+1,true);
   for(int f=0;f<180;f++){Frame(0);if(m[136]!=2*j+2)return j+20;}
  }catch(int addr){return addr;}
 }
 return 0;
}
extern "C" int checkAmmo(){
 int guns[]={80,96,192};
 for(int g:guns){
  loadStage(0,false);auto m=ram();m[166]=g;m[184]=0;infiniteAmmo=true;
  int fired=0;
  for(int t=0;t<240;t++){Frame(t%20<6?64:0);if(m[166]&7)fired++;if(m[184]!=0)return 21;}
  if(!fired||(m[166]&240)!=g)return 22;
  infiniteAmmo=false;loadStage(0,false);m[166]=g;m[184]=20;
  for(int t=0;t<80;t++)Frame(t%20<6?64:0);
  if(m[184]>=20)return 23;
 }
 return 0;
}
