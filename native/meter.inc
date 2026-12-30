bool showStats=false;
struct Meter {
 double previous,stamp[512],gap[512],fps,last,peak,update;
 int cursor,count;
 void clear(){previous=fps=last=peak=update=0;count=cursor=0;}
 void sample(double t){
  if(!previous){previous=t;return;}
  double ms=(t-previous)*1000.;previous=t;
  stamp[cursor]=t;gap[cursor]=ms;cursor=(cursor+1)%512;if(count<512)count++;
  if(t<update&&ms<25)return;
  update=t+.2;last=ms;peak=0;int n=0;double sum=0;
  for(int j=1;j<=count;j++){
   int i=(cursor+512-j)%512;double age=t-stamp[i];if(age>3)break;
   if(gap[i]>peak)peak=gap[i];
   if(age<1){sum+=gap[i];n++;}
  }
  fps=sum>0?1000.*n/sum:0;
 }
 void paint(HDC dc,int w,int h){
  if(!showStats||w<300||h<80)return;
  static HFONT compactFont=CreateFontA(-15,0,0,0,FW_BOLD,0,0,0,ANSI_CHARSET,0,0,ANTIALIASED_QUALITY,FIXED_PITCH,"Consolas");
  static HFONT big=CreateFontA(-22,0,0,0,FW_BOLD,0,0,0,ANSI_CHARSET,0,0,ANTIALIASED_QUALITY,FIXED_PITCH,"Consolas");
  int old=SaveDC(dc);SelectObject(dc,w>=1250?big:compactFont);SetTextAlign(dc,TA_RIGHT|TA_TOP);SetBkColor(dc,RGB(9,12,20));
  char line[100];SetTextColor(dc,RGB(170,255,207));
  if(fps)sprintf(line," %.1f FPS  |  %.1f ms ",fps,last);else strcpy(line," -- FPS  |  -- ms ");
  TextOutA(dc,w-10,9,line,strlen(line));
  SetTextColor(dc,peak>=25?RGB(255,123,88):RGB(218,229,245));
  sprintf(line," Peak 3 s : %.1f ms ",peak);TextOutA(dc,w-10,w>=1250?35:27,line,strlen(line));
  RestoreDC(dc,old);
 }
} meter;

