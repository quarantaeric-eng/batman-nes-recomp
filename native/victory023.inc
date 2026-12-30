extern int arenaX(int);
extern bool invincible;
extern "C" int checkBosses(){
 wide=invincible=true;
 for(int j=6;j<=14;j+=8){
  audio.reset();loadStage(j,false);auto m=ram();
  if(j==6){m[166]=192;m[184]=99;}
  int t=0;
  try{
   for(;t<12000;t++){
    int k;
    if(j==6){
     int q=t-348,z=t-768;
     k=t<348?4+(t%16<6?64:0):z<0?1+(q%70<34?128:0):(z<5?1:z<32?2:1)+((z<24||z>=28)?128:0);
     if(t>=900)k=(t==901?2:0)+((t-920)%80<38&&t>=920?128:0)+((t-920)%80==10?64:0);
     if(t>=1650)k=t<1674?2:(t<1690?1:0)+(t%55<24?128:0)+(t%14<5?64:0);
     if(t>3180)k=t<3450?2:1;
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
