#include "controlText.inc"
int page=0;
bool captureKey=false;
const int preset[2][11]={{VK_RIGHT,VK_LEFT,VK_DOWN,VK_UP,'Z','X','Q',VK_SHIFT,'P',VK_F7,VK_F9},
 {8,4,2,1,16384,4096,256,512,32,65536,131072}};
int binds[2][11];
bool allowedControl(int device,int v){
 if(device)return v==65536||v==131072||v>0&&v<=32768&&!(v&(v-1))&&(v&0xf3ef);
 return v==VK_F7||v==VK_F9||v>=8&&v<=254&&v!=VK_ESCAPE&&v!=VK_RETURN&&v!='R'&&v!=VK_MENU&&v!=VK_LWIN&&v!=VK_RWIN&&!(v>=VK_F1&&v<=VK_F24);
}
static const char* controlsPath="controls.dat";
void controlsFile(bool save){
 if(!save)memcpy(binds,preset,sizeof binds);
 FILE*f=fopen(controlsPath,save?"wb":"rb");if(!f)return;
 if(save)fwrite(binds,sizeof binds,1,f);
 else{
 int tmp[2][11];
 int raw[22];size_t count=fread(raw,sizeof(int),22,f);
 if(count==18||count==22){
 memcpy(tmp,preset,sizeof tmp);
 for(int d=0;d<2;d++)memcpy(tmp[d],raw+d*count/2,count/2*sizeof(int));
 bool ok=true;
 for(int d=0;d<2;d++)for(int i=0;i<11;i++){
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
 for(int i=0;i<11;i++)if(b[i]==code)b[i]=b[choice];
 b[choice]=code;captureKey=false;controlsFile(true);
}
void bindingName(int d,int i,wchar_t *out){
 int v=binds[d][i];
 if(d){
 if(v==65536||v==131072){lstrcpyW(out,v==65536?L"LT / L2":L"RT / R2");return;}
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
 int n=page==3?2:13;
 if(k==VK_UP||k==VK_DOWN){choice=(choice+(k==VK_UP?n-1:1))%n;return;}
 if(k==VK_ESCAPE||k==VK_F1||(k==VK_RETURN&&choice==(page==3?0:12))){
 choice=11+page;page=0;return;}
 if(k!=VK_RETURN)return;
 if(page==3){enterStage(0,false);splash=skyReady;menu=fresh=swallow=true;previousWeapon=false;choice=page=requested=0;return;}
 if(choice==11){memcpy(binds[page-1],preset[page-1],sizeof preset[0]);controlsFile(true);}
 else captureKey=true;
}

int stateInputs(int buttons,bool saveKey,bool loadKey){
 return (saveKey||(buttons&binds[1][9])?1:0)|(loadKey||(buttons&binds[1][10])?2:0);
}
