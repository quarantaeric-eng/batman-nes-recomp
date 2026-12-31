// Independent of quick.sav. The next write always replaces the abandoned future.
extern void timeTransfer(unsigned char*&,bool);
struct Timeline {
 static constexpr int limit=1803, bytes=24576;
 struct Entry {unsigned char data[bytes];};
 std::vector<Entry> list;
 int head=0,count=0,rx=0,speed=1;
 bool back=true,forward=true,locked=true;
 const char*path="../time-control.cfg";
 void clear(){head=count=0;locked=true;speed=1;}
 void prefs(bool save){
  FILE*f=fopen(path,save?"wb":"rb");if(!f)return;
  if(save)fputc('0'+back+2*forward,f);
  else{int v=fgetc(f)-'0';if(v>=0&&v<4){back=v&1;forward=v&2;}}
  fclose(f);
 }
 int rate(int axis){
  int mag=axis<0?-axis:axis;
  if(mag<=8500){locked=false;return 1;}
  if(locked||mag<10000||(axis<0?!back:!forward))return 1;
  int level=2+(mag-10000)*7/22769;
  return axis<0?-level:level;
 }
 void transfer(Entry &entry,bool load){
  unsigned char*p=entry.data;timeTransfer(p,load);
  #define AUD(v) if(load)memcpy(&audio.v,p,sizeof audio.v);else memcpy(p,&audio.v,sizeof audio.v);p+=sizeof audio.v;
  AUD(reg) AUD(phase) AUD(smooth) AUD(dc) AUD(age) AUD(noise)
  #undef AUD
 }
 void push(){
  if(!back)return;
  if(list.empty())list.resize(limit);
  transfer(list[head],false);head=(head+1)%limit;if(count<limit)++count;
 }
 int rewind(int frames){
  if(!back||!count||frames<=0)return 0;
  if(frames>count)frames=count;
  head=(head+limit-frames)%limit;count-=frames;
  bool format=wide,lives=unlimited,god=invincible,ammo=infiniteAmmo;
  transfer(list[head],true);
  wide=format;unlimited=lives;invincible=god;infiniteAmmo=ammo;
  return frames;
 }
} timeline;
static const wchar_t*timeRows[8][2]={
 {L"Rembobinage",L"Avance rapide"},{L"Rewind",L"Fast forward"},{L"巻き戻し",L"早送り"},
 {L"Zurückspulen",L"Vorspulen"},{L"Rebobinar",L"Avance rápido"},{L"Riavvolgi",L"Avanti veloce"},
 {L"Retroceder",L"Avanço rápido"},{L"Terugspoelen",L"Vooruitspoelen"}};
