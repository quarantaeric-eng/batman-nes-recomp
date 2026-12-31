#include <string>
const wchar_t* labels[][12]={
#include "langs.inc"
};
extern bool europeanMusic;
void syncTrack();
int stageTrack(int);
static bool testMusic=false;
static void soundtrackPref(bool save){
 if(testMusic)return;
 FILE*f=fopen("../soundtrack.cfg",save?"wb":"rb");
 if(f){if(save)fputc(europeanMusic?'E':'J',f);else europeanMusic=fgetc(f)=='E';fclose(f);}
 syncTrack();
}
static const wchar_t* soundtrackLabels[][3]={
 {L"Bande-son",L"Japon",L"Europe"},{L"Soundtrack",L"Japan",L"Europe"},{L"サウンドトラック",L"日本",L"欧州"},
 {L"Soundtrack",L"Japan",L"Europa"},{L"Banda sonora",L"Japón",L"Europa"},{L"Colonna sonora",L"Giappone",L"Europa"},
 {L"Trilha sonora",L"Japão",L"Europa"},{L"Soundtrack",L"Japan",L"Europa"}};
static int rowIndex(int pos){static const int order[]={0,1,2,16,3,4,5,6,7,8,9,10,11,17,18,12,13,14,15};return order[pos];}
int lang=0,choice=0,oldButtons=0;
void languageSetting(bool save){
 wchar_t path[MAX_PATH]={};DWORD n=GetEnvironmentVariableW(managed?L"RECOMPLAUNCHER_DATA":L"LOCALAPPDATA",path,MAX_PATH);
 if(!n||n>MAX_PATH-40)return;
 lstrcatW(path,L"\\BatmanNES-language.txt");
 FILE*f=_wfopen(path,save?L"wb":L"rb");if(!f)return;
 if(save)fputc('0'+lang,f);else{int i=fgetc(f)-'0';if(i>=0&&i<8)lang=i;}
 fclose(f);
}
bool menu=true,swallow=false;
int triggers=0;
int readPad(){
 Pad p={};static double retry;timeline.rx=0;
 if(!pad||now()<retry)return 0;
 if(pad(0,&p)!=0){retry=now()+1;return 0;}
 timeline.rx=p.rx;triggers=(p.lt>=(triggers&1?60:160)?1:0)|(p.rt>=(triggers&2?60:160)?2:0);
 int b=p.buttons|(triggers<<16);
 if(p.lx>15000)b|=8;if(p.lx< -15000)b|=4;if(p.ly< -15000)b|=2;if(p.ly>15000)b|=1;
 return b;
}
void enterStage(int target,bool carry){if(!carry)timeline.clear();audio.reset();loadStage(target,carry);requested=target;title();stop=false;meter.clear();nextFrame=now();}
void restartGame(){enterStage(stage,false);stop=false;previousWeapon=false;meter.clear();nextFrame=now();}
void toggleMenu(){timeline.locked=true;timeline.speed=1;title();menu=!menu;if(!menu)fresh=false;requested=stage;choice=0;swallow=true;previousWeapon=false;nextFrame=now();meter.clear();}
#include "controls026.inc"
bool home=false;
int saved=-1;
void loadProgress(){
 FILE*f=fopen("../progress.sav","rb");if(!f)return;
 int n=fgetc(f);if(n>=0&&n<18&&fgetc(f)==EOF)saved=n;fclose(f);
}
void saveProgress(){
 if(stage==saved||stage<0||stage>=18)return;
 saved=stage;
 FILE*f=fopen("../progress.tmp","wb");if(!f)return;
 bool ok=fputc(stage,f)!=EOF;
 if(!fclose(f)&&ok)MoveFileExW(L"../progress.tmp",L"../progress.sav",MOVEFILE_REPLACE_EXISTING);
}
const wchar_t* mainRows[][3]={{L"Jouer",L"Charger",L"Options"},{L"Play",L"Load",L"Options"},{L"プレイ",L"ロード",L"オプション"},{L"Spielen",L"Laden",L"Optionen"},{L"Jugar",L"Cargar",L"Opciones"},{L"Gioca",L"Carica",L"Opzioni"},{L"Jogar",L"Carregar",L"Opções"},{L"Spelen",L"Laden",L"Opties"}};
void menuKey(int k){
 if(home){
  if(k==VK_ESCAPE||k==VK_F1){home=false;splash=true;choice=0;return;}
  if(k==VK_UP||k==VK_DOWN){choice=(choice+(k==VK_UP?2:1))%3;return;}
  if(k!=VK_RETURN||(choice==1&&saved<0))return;
  int action=choice;home=false;choice=requested=0;
  if(action==0)play(0,-3);
  if(action==1){enterStage(saved,false);toggleMenu();}
  return;
 }
 if(fresh&&!page&&(k==VK_ESCAPE||k==VK_F1)){home=true;choice=2;return;}

 if(page){controlMenu(k);return;}
 if(k==VK_RETURN&&choice>=12&&choice<=14){
  if(choice==14&&fresh){splash=skyReady;choice=requested=0;return;}
  page=choice-11;choice=0;captureKey=false;return;
 }
 if(k==VK_UP||k==VK_DOWN){int pos=0;while(pos<19&&rowIndex(pos)!=choice)++pos;choice=rowIndex((pos+(k==VK_UP?18:1))%19);return;}
 if(k==VK_ESCAPE||k==VK_F1){if(!fresh)toggleMenu();return;}
 if(k!=VK_RETURN&&k!=VK_RIGHT&&k!=VK_LEFT)return;
 if(choice==17||choice==18){
  if(choice==17){timeline.back=!timeline.back;timeline.clear();if(!timeline.back)std::vector<Timeline::Entry>().swap(timeline.list);}
  else timeline.forward=!timeline.forward;
  timeline.prefs(true);return;
 }
 if(choice==16){europeanMusic=!europeanMusic;soundtrackPref(true);syncTrack();return;}
 if(choice==0&&k!=VK_RETURN){requested=(requested+(k==VK_LEFT?17:1))%18;return;}
 if(choice==7){if(k==VK_RETURN)play(selection,-2);else selection=(selection+(k==VK_LEFT?7:1))%8;return;}
 if(choice==10){infiniteAmmo=!infiniteAmmo;return;} if(choice==11){SendMessage(win,WM_KEYDOWN,VK_F2,0);return;}
 if(choice==8){unlimited=!unlimited;return;}
 if(choice==9){invincible=!invincible;return;}
 if(choice==1){lang=(lang+(k==VK_LEFT?7:1))%8;languageSetting(true);title();return;}
 if(k!=VK_RETURN&&choice!=2&&choice!=3&&choice!=4&&choice!=5)return;
 switch(choice){
 case 0:if(fresh||stop||requested!=stage)timeline.clear();if(fresh&&requested==0){play(0,-3);break;}if((fresh||stop||requested!=stage)&&sceneFor(requested)>0){play(sceneFor(requested),requested);break;}if(stop||requested!=stage)enterStage(requested,false);toggleMenu();break;
 case 2:soundOn=!soundOn;break;
 case 3:SendMessage(win,WM_KEYDOWN,VK_F11,0);break;
 case 4:crt=(crt+(k==VK_LEFT?2:1))%3;break;
 case 5:showStats=!showStats;break;
 case 6:restartGame();toggleMenu();break;
 case 15:DestroyWindow(win);break;}
}
void paintMenu(HDC dc,int w,int h){
 const wchar_t**l=labels[lang];
 int u=h/22;if(u>w/22)u=w/22;if(u>54)u=54;if(u<12)u=12;
 int panelH=page?21*u:21*u+u/3; int left=w/2-9*u,top=(h-panelH)/2;
 int save=SaveDC(dc);SetBkMode(dc,TRANSPARENT);
 HFONT face=CreateFontW(-u*53/100,0,0,0,600,0,0,0,DEFAULT_CHARSET,0,0,ANTIALIASED_QUALITY,0,lang==2?L"Yu Gothic":lang==10?L"Malgun Gothic":lang==11?L"Microsoft YaHei":L"Segoe UI");
 HFONT bold=CreateFontW(-u,0,0,0,900,0,0,0,DEFAULT_CHARSET,0,0,ANTIALIASED_QUALITY,0,L"Arial Black");
 HBRUSH bg=CreateSolidBrush(RGB(9,15,32)),accent=CreateSolidBrush(RGB(255,199,62));
 if(home){
 int x=w/2-5*u,y=h/2-3*u;
 RECT panel={x,y,x+10*u,y+6*u};FillRect(dc,&panel,bg);panel.bottom=y+3;FillRect(dc,&panel,accent);
 SelectObject(dc,face);
 for(int i=0;i<3;i++){
 int t=y+u/2+i*5*u/3;RECT r={x+u/2,t,x+10*u-u/2,t+3*u/2};
 if(i==choice)FillRect(dc,&r,accent);
 SetTextColor(dc,i==choice?RGB(9,15,32):i==1&&saved<0?RGB(132,148,174):RGB(231,239,255));
 std::wstring name=mainRows[lang][i];
 if(i==1){wchar_t suffix[24];if(saved>=0)wsprintfW(suffix,L"    %S",namesJP[saved]);else lstrcpyW(suffix,L"    --");name+=suffix;}
 DrawTextW(dc,name.c_str(),-1,&r,DT_SINGLELINE|DT_CENTER|DT_VCENTER);
 }
 RestoreDC(dc,save);DeleteObject(bg);DeleteObject(accent);DeleteObject(face);DeleteObject(bold);return;
 }
 RECT box={left,top,left+18*u,top+panelH};FillRect(dc,&box,bg);box.bottom=top+3;FillRect(dc,&box,accent);
 SelectObject(dc,bold);SetTextColor(dc,RGB(255,199,62));TextOutW(dc,left+u,top+u/2,L"BATMAN",6);
 SelectObject(dc,face);SetTextColor(dc,RGB(160,184,215));wchar_t hdr[60],pick[60];wsprintfW(hdr,L"%S  /  NTSC",namesJP[stage]);wsprintfW(pick,L"<  %S  >",namesJP[requested]);TextOutW(dc,left+u*12,top+u,hdr,lstrlenW(hdr));
 const wchar_t*gallery[]={L"Cinématiques",L"Cutscenes",L"ムービー",L"Zwischenszenen",L"Cinemáticas",L"Filmati",L"Cenas",L"Tussenfilmpjes"};
 const wchar_t*opening[]={L"Intro",L"Intro",L"序章",L"Vorspann",L"Inicio",L"Intro",L"Início",L"Intro"};
 const wchar_t*ending[]={L"Fin",L"Ending",L"終章",L"Ende",L"Final",L"Finale",L"Fim",L"Einde"};
 const wchar_t*clips[]={opening[lang],L"Batmobile",L"2-1",L"3-1",L"4-1",L"5-1",L"Joker",ending[lang]};
 wchar_t movie[64];wsprintfW(movie,L"<  %d/8   %s  >",selection+1,clips[selection]);
 const wchar_t*assist[][3]={
 {L"Vies infinies",L"Invincibilité",L"Reprendre"},{L"Infinite lives",L"Invincibility",L"Resume"},{L"残機無限",L"無敵",L"再開"},{L"Unendlich viele Leben",L"Unverwundbarkeit",L"Fortsetzen"},
 {L"Vidas infinitas",L"Invencibilidad",L"Continuar"},{L"Vite infinite",L"Invincibilità",L"Riprendi"},{L"Vidas infinitas",L"Invencibilidade",L"Retomar"},{L"Oneindige levens",L"Onkwetsbaarheid",L"Hervatten"}};
 const wchar_t*ammo[]={L"Munitions infinies",L"Infinite ammo",L"弾数無限",L"Unendliche Munition",L"Munición infinita",L"Munizioni infinite",L"Munição infinita",L"Onbeperkte munitie"}; const wchar_t*names[]={(!fresh&&!stop&&requested==stage)?assist[lang][2]:l[1],l[2],l[3],l[4],L"CRT",L"FPS",l[5],gallery[lang],assist[lang][0],assist[lang][1],ammo[lang],L"NES / 16:9",ctlText[lang][0],ctlText[lang][1],ctlText[lang][2],l[6],soundtrackLabels[lang][0],timeRows[lang][0],timeRows[lang][1]};
 const wchar_t*values[]={pick,l[0],l[soundOn?7:8],l[full?7:8],crt==1?L"RGB":crt==2?L"Scanlines":l[8],l[showStats?7:8],L"R",movie,l[unlimited?7:8],l[invincible?7:8],l[infiniteAmmo?7:8],wide?L"16:9":L"NES",L">",L">",L">",L"",soundtrackLabels[lang][1+europeanMusic],l[timeline.back?7:8],l[timeline.forward?7:8]};
 names[0]=L"Select Stage";
 const wchar_t** txt=ctlText[lang];
 const wchar_t* stateLabel[8][2]={{L"Sauvegarde rapide",L"Chargement rapide"},{L"Quick save",L"Quick load"},{L"クイックセーブ",L"クイックロード"},{L"Schnellspeichern",L"Schnellladen"},{L"Guardado rápido",L"Carga rápida"},{L"Salvataggio rapido",L"Caricamento rapido"},{L"Salvamento rápido",L"Carregamento rápido"},{L"Snel opslaan",L"Snel laden"}};
 wchar_t keyNames[11][64]={};
 if(page){
  RECT header={left+u,top+2*u,left+17*u,top+3*u};
  DrawTextW(dc,txt[page==3?14:page-1],-1,&header,DT_LEFT|DT_VCENTER|DT_SINGLELINE);
  if(page==3){names[0]=txt[13];names[1]=txt[2];values[0]=values[1]=L"";}
  else for(int i=0;i<13;i++){
   names[i]=(i==9||i==10)?stateLabel[lang][i-9]:txt[3+i-(i>=11?2:0)];values[i]=L"";
   if(i<11){bindingName(page-1,i,keyNames[i]);values[i]=(captureKey&&choice==i)?txt[14+page]:keyNames[i];}
  }
 }
 for(int pos=0;pos<(page==3?2:page?13:19);pos++){int i=page?pos:rowIndex(pos);
 int y=top+u*((page?4:2)+pos);RECT row={left+u/2,y,left+18*u-u/2,y+u};
 if(i==choice)FillRect(dc,&row,accent);
 SetTextColor(dc,i==choice?RGB(10,14,24):RGB(231,239,255));
 row.left+=u/2;row.right-=u/2;
 DrawTextW(dc,names[i],-1,&row,DT_SINGLELINE|DT_VCENTER|DT_LEFT);
 DrawTextW(dc,values[i],-1,&row,DT_SINGLELINE|DT_VCENTER|DT_RIGHT);
 }
 if(page){
  SetTextColor(dc,RGB(168,189,215));
  TextOutW(dc,left+u,top+u*19,L"ENTER / A",9);
  std::wstring hint=std::wstring(L"ESC / B    ")+txt[13];
  TextOutW(dc,left+u,top+u*20,hint.c_str(),hint.size());
 }
 RestoreDC(dc,save);DeleteObject(bg);DeleteObject(accent);DeleteObject(face);DeleteObject(bold);
}



