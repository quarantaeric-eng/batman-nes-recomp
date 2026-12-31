int checkMusic(){
 testMusic=true;menu=true;home=false;page=0;choice=2;
 menuKey(VK_DOWN);if(choice!=16)return 71;
 menuKey(VK_RIGHT);if(!europeanMusic)return 72;
 menuKey(VK_DOWN);if(choice!=3)return 73;
 menuKey(VK_UP);menuKey(VK_LEFT);if(europeanMusic)return 74;
 FILE*f=fopen("music-check.txt","w");if(!f)return 75;
 unsigned hashes[2][18]={};unsigned state[2][18]={};
 for(int region=0;region<2;region++)for(int j=0;j<18;j++){
  europeanMusic=region;audio.reset();loadStage(j,false);
  unsigned hash=1,game=1;
  for(int n=0;n<240;n++){
   Frame(0);short pcm[800];audio.render(pcm);
   for(auto sample:pcm)hash=hash*31+(unsigned short)sample;
   for(int a=128;a<256;a++)game=game*31+ram()[a];
   if(n==3)fprintf(f,"%d %d track=%d ptr=%d ",region,j,stageTrack(j),ram()[1820]);
  }
  hashes[region][j]=hash;state[region][j]=game;
  fprintf(f,"pcm=%08x state=%08x\n",hash,game);fflush(f);
 }
 for(int j=0;j<18;j++){
  bool swap=j==0||j==1||(j>=3&&j<=5);
  if((hashes[0][j]!=hashes[1][j])!=swap)return 76;
  if(state[0][j]!=state[1][j])return 77;
 }
 europeanMusic=false;loadStage(0,false);choice=16;
 for(int n=0;n<60;n++)Frame(0);
 menuKey(VK_RETURN);Frame(0);if(ram()[1820]<175)return 78;
 menuKey(VK_RETURN);Frame(0);if(ram()[1820]>=175)return 79;
 fclose(f);return 0;
}
