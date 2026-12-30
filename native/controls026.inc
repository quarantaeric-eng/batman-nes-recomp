#include "controlText.inc"
int page=0;
bool captureKey=false;
const int preset[2][9]={{VK_RIGHT,VK_LEFT,VK_DOWN,VK_UP,'Z','X','Q',VK_SHIFT,'P'},
 {8,4,2,1,16384,4096,256,512,32}};
int binds[2][9];
bool allowedControl(int device,int v){
 if(device)return v>0&&v<=32768&&!(v&(v-1))&&(v&0xf3ef);
 return v>=8&&v<=254&&v!=VK_ESCAPE&&v!=VK_RETURN&&v!='R'&&v!=VK_MENU&&v!=VK_LWIN&&v!=VK_RWIN&&!(v>=VK_F1&&v<=VK_F24);
}
void controlsFile(bool save){
 if(!save)memcpy(binds,preset,sizeof binds);
 FILE*f=fopen("controls.dat",save?"wb":"rb");if(!f)return;
 if(save)fwrite(binds,sizeof binds,1,f);
 else{
 int tmp[2][9];
 if(fread(tmp,sizeof tmp,1,f)==1){
 bool ok=true;
 for(int d=0;d<2;d++)for(int i=0;i<9;i++){
  if(!allowedControl(d,tmp[d][i]))ok=false;
  for(int j=0;j<i;j++)if(tmp[d][i]==tmp[d][j])ok=false;
 }
 if(ok)memcpy(binds,tmp,sizeof tmp);
 }}
 fclose(f);
}
void bindControl(int device,int code){
 if(!allowedControl(device,code))return;
 int*b=binds[device];
 for(int i=0;i<9;i++)if(b[i]==code)b[i]=b[choice];
 b[choice]=code;captureKey=false;controlsFile(true);
}
void bindingName(int d,int i,wchar_t *out){
 int v=binds[d][i];
 if(d){
 const wchar_t* names[]={L"D-pad ↑",L"D-pad ↓",L"D-pad ←",L"D-pad →",L"Start",L"Back",L"LS",L"RS",L"LB",L"RB",L"",L"",L"A",L"B",L"X",L"Y"};
 for(int j=0;j<16;j++)if((1<<j)==v)lstrcpyW(out,names[j]);
 }else{
 unsigned sc=MapVirtualKeyW(v,MAPVK_VK_TO_VSC);
 if(v>=VK_PRIOR&&v<=VK_DOWN)sc|=256;
 if(!GetKeyNameTextW(sc<<16,out,64))wsprintfW(out,L"VK %u",v);
 }
}
void controlMenu(int k){
 if(captureKey){if(k==VK_ESCAPE||k==VK_F1)captureKey=false;return;}
 int n=page==3?2:11;
 if(k==VK_UP||k==VK_DOWN){choice=(choice+(k==VK_UP?n-1:1))%n;return;}
 if(k==VK_ESCAPE||k==VK_F1||(k==VK_RETURN&&choice==(page==3?0:10))){
 choice=11+page;page=0;return;}
 if(k!=VK_RETURN)return;
 if(page==3){enterStage(0,false);splash=skyReady;menu=fresh=swallow=true;previousWeapon=false;choice=page=requested=0;return;}
 if(choice==9){memcpy(binds[page-1],preset[page-1],sizeof preset[0]);controlsFile(true);}
 else captureKey=true;
}
