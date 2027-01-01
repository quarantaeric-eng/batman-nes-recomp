#include <cstring>
extern "C" unsigned char _binary_initial_bin_start[];
typedef unsigned char u8;
struct Data {u8 r[2048],nt[2048],pal[32],oam[256],banks[8],prog[131072],chr[131072];};
static Data mem;
unsigned pendingSpawn=0;
int prevLeft=-1,nesLeft,nesRight;
#define r mem.r
#define nt mem.nt
#define pal mem.pal
#define oam mem.oam
#define banks mem.banks
#define prog mem.prog
#define chr mem.chr
int (*blocks[131072])();
void Link();void Restore(int);typedef unsigned char byte;
int A,X,Y,S,ctl,key,joy,vaddr,control,scroll,scrollY;
bool C,N,Z,V,I,latch;
bool gameOverScreen=false;int stage=0;void resetActors();void Reset(){gameOverScreen=false;resetActors();memcpy(&mem,_binary_initial_bin_start,sizeof mem);joy=key=0;
 A=192;X=0;Y=24;S=253;ctl=10;Restore(224);control=136;scroll=scrollY=vaddr=0;latch=false;
 }
 int Id(int a){return a>=49152?a+65536:((banks[a>>13|2]&15)<<13)+(a&8191);}
 bool infiniteAmmo=false;
 int Read(int a){
 a&=65535;
 if(a>=32768)return prog[Id(a)];
 if(a<8192)return r[a&2047];
 if(a==8194){latch=false;return 128;}
 if(a==16406){int t=joy>>7;joy=joy*2&255;return t;}
 return 0;}
 int Word(int a){return Read(a)+256*Read(a+1);}
 bool entered[17]={};
#include "capture.inc"
bool previousWeapon=false; void soundWrite(int,int);
bool unlimited=false,invincible=false;
extern bool wide;
bool previousWide=false;bool pendingShot[64],shownShot[64];
#include "boss.inc"
#include "unlimitedSprites.inc"
void Write(int a,int v){
 if(invincible&&a==183&&(v&255)<r[183]&&r[183]<=8)return;

 v&=255;
 if(a<8192){r[a&2047]=(byte)v;return;}
 if(a>=0x4000&&a<=0x4013||a==0x4015)soundWrite(a-0x4000,v);
 switch(a){
 case 32768:ctl=v&15;break;
 case 40960:
 if(ctl==0||ctl==2)banks[ctl/2]=v;
 if(ctl>=4&&ctl<=7)banks[ctl-2]=v;
 if(ctl==9||ctl==10)banks[ctl-3]=v;
 break;
 case 16406:joy=key;break;
 case 16404:swapExtra();memcpy(shownShot,pendingShot,sizeof shownShot);memset(pendingShot,0,sizeof pendingShot);memcpy(shownDX,pendingDX,sizeof shownDX);memset(pendingDX,0,sizeof pendingDX);memcpy(shown,staged,sizeof shown);for(int i=0;i<10;i++)if(shown[i].w&&shown[i].id<17)entered[shown[i].id]=true;memset(staged,0,sizeof staged);memcpy(oam,r+v*256,256);break;
 case 8192:control=v;break;
 case 8197:if(!latch)scroll=v;else scrollY=v;latch=!latch;break;
 case 8198:vaddr=latch?(vaddr&65280)+v:(v&63)*256;latch=!latch;break;
 case 8199:
 int q=vaddr&16383;
 if(q>=16128)pal[q&31]=(byte)v;else if(q>=8192)nt[q&2047]=(byte)v;
 vaddr+=(control&4)!=0?32:1;break;
 }}
 void Push(int a){r[256+S]=(byte)a;S=(S-1)&255;}
 int Pop(){S=(S+1)&255;return r[256+S];}
 int NZ(int v){v&=255;N=v>=128;Z=v==0;return v;}
 void Compare(int a,int b){C=a>=b;NZ(a-b);}
 void Bit(int v){N=v>=128;V=(v&64)!=0;Z=(A&v)==0;}
 void Add(int b){int t=A+b+(C?1:0);C=t>255;V=((A^t)&(b^t)&128)!=0;A=NZ(t);}
 int ASL(int a){C=a>=128;return NZ(a*2);}
 int LSR(int a){C=(a&1)!=0;return NZ(a>>1);}
 int ROL(int a){int t=a*2+(C?1:0);C=a>=128;return NZ(t);}
 int ROR(int a){int t=(a>>1)+(C?128:0);C=(a&1)!=0;return NZ(t);}
 int Flags(){return 32+(N?128:0)+(V?64:0)+(I?4:0)+(Z?2:0)+(C?1:0);}
 void Restore(int v){N=v>=128;V=(v&64)!=0;I=(v&4)!=0;Z=(v&2)!=0;C=(v&1)!=0;}
 bool europeanMusic=false;
static bool changeTrack=false;
int stageTrack(int level){
 if(level<0||level>=18)return -1;
 int id=prog[0x1e0e1+level];
 if(europeanMusic&&(level<=1||(level>=3&&level<=5)))id^=32;
 return id;
}
void syncTrack(){
 int song=stageTrack(stage);
 // Only replace the looping stage music. Do not disturb boss fanfares or other cues.
 changeTrack=false;
 if(gameOverScreen||song<0||song==33||!r[1820])return;
 int current=r[1820];
 int activeSong=current>=175&&current<=177?34:current>=157&&current<=159?2:
                current>=152&&current<=154?1:current>=165&&current<=167?32:-1;
 if(activeSong>=0&&song!=activeSong)changeTrack=true;
}
void Frame(int buttons){
 if(arenaRoom()&&!wide){int x=short(r[211]*256+r[212]-arenaBase());if(x<16||x>235){r[211]=arenaBase()>>8;r[212]=x<16?16:235;}}
 key=buttons;Push(196);Push(130);Push(Flags());I=true;
 int p=0xecb8;
 for(int k=0;k<40000;k++){
 if(p==0xdc49&&r[190]==255){r[136]=255;return;}
 if(p==0xc482&&(r[240]&128)!=0){A=NZ(r[240]);if(r[182]!=0){r[200]=0;banks[2]=r[201];banks[3]=r[202];}return;}

 if(p<32768||p>65535||!blocks[Id(p)])throw p;
 if(p==0x8003&&Id(p)==3&&(A==2||A==34)){
    int song=stageTrack(stage);
    if(song==2||song==34){A=song;changeTrack=false;}
 }
 if(changeTrack&&p==0x8000&&Id(p)==0){
    changeTrack=false;
    // The existing sound driver starts the track, then returns to its regular tick.
    Push(0x7f);Push(0xff);A=stageTrack(stage);p=0x8003;
 }
 p=blocks[Id(p)]();if(r[136]!=stage*2)return;
 }throw p;}
int PopWord(){int lo=Pop();return lo+256*Pop();}

int B0_8000(){
return 34856; // 8000 JMP
}
int B0_8003(){
return 32807; // 8003 JMP
}
int B0_8006(){
return 32777; // 8006 JMP
}
int B0_8009(){
A=NZ(Read(16405)); // 8009 LDA
return 32780;
}
int B0_800C(){
A=NZ(A&224); // 800C AND
return 32782;
}
int B0_800E(){
Write(16405,A); // 800E STA
return 32785;
}
int B0_8011(){
A=NZ(0); // 8011 LDA
return 32787;
}
int B0_8013(){
Write(16401,A); // 8013 STA
return 32790;
}
int B0_8016(){
Write(2031,A); // 8016 STA
return 32793;
}
int B0_8019(){
Write(2042,A); // 8019 STA
return 32796;
}
int B0_801C(){
X=NZ(255); // 801C LDX
return 32798;
}
int B0_801E(){
X=NZ(X -1); // 801E DEX
return 32799;
}
int B0_801F(){
Write(1792+X,A); // 801F STA
return 32802;
}
int B0_8022(){
return !Z?32798:32804; // 8022 BNE
}
int B0_8024(){
return 34838; // 8024 JMP
}
int B0_8027(){
A=ASL(A); // 8027 ASL
return 32808;
}
int B0_8028(){
X=NZ(A); // 8028 TAX
return 32809;
}
int B0_8029(){
A=NZ(Read(48939+X)); // 8029 LDA
return 32812;
}
int B0_802C(){
Write(65,A); // 802C STA
return 32814;
}
int B0_802E(){
A=NZ(Read(48940+X)); // 802E LDA
Write(66,A); // 8031 STA
Y=NZ(0); // 8033 LDY
return Z?32911:32823; // 8035 BEQ
}
int B0_8037(){
X=NZ(A); // 8037 TAX
Y=NZ(Y +1); // 8038 INY
A=NZ(Read(Word(65)+Y)); // 8039 LDA
Write(1792+X,A); // 803B STA
Y=NZ(Y +1); // 803E INY
A=NZ(Read(Word(65)+Y)); // 803F LDA
Write(1799+X,A); // 8041 STA
Y=NZ(Y +1); // 8044 INY
A=NZ(Read(Word(65)+Y)); // 8045 LDA
Write(1806+X,A); // 8047 STA
Y=NZ(Y +1); // 804A INY
A=NZ(Read(Word(65)+Y)); // 804B LDA
Write(1813+X,A); // 804D STA
Y=NZ(Y +1); // 8050 INY
A=NZ(Read(Word(65)+Y)); // 8051 LDA
Write(1820+X,A); // 8053 STA
Y=NZ(Y +1); // 8056 INY
A=NZ(1); // 8057 LDA
Write(1827+X,A); // 8059 STA
A=NZ(0); // 805C LDA
Write(1834+X,A); // 805E STA
Write(1841+X,A); // 8061 STA
Write(1848+X,A); // 8064 STA
Write(1862+X,A); // 8067 STA
Write(1897+X,A); // 806A STA
Write(1911+X,A); // 806D STA
Write(1918+X,A); // 8070 STA
Write(1925+X,A); // 8073 STA
Write(1932+X,A); // 8076 STA
Write(1946+X,A); // 8079 STA
Write(1974+X,A); // 807C STA
A=NZ(X); // 807F TXA
Write(2046,A); // 8080 STA
A=ASL(A); // 8083 ASL
A=ASL(A); // 8084 ASL
A=ASL(A); // 8085 ASL
C=false; // 8086 CLC
Add(Read(2046)); // 8087 ADC
Add(192); // 808A ADC
Write(1883+X,A); // 808C STA
return 32911;
}
int B0_808F(){
A=NZ(Read(Word(65)+Y)); // 808F LDA
return !N?32823:32915; // 8091 BPL
}
int B0_8093(){
Compare(A,255); // 8093 CMP
return Z?32959:32919; // 8095 BEQ
}
int B0_8097(){
Compare(A,250); // 8097 CMP
return Z?32938:32923; // 8099 BEQ
}
int B0_809B(){
Y=NZ(Y +1); // 809B INY
A=NZ(Read(Word(65)+Y)); // 809C LDA
Write(2032,A); // 809E STA
Y=NZ(Y +1); // 80A1 INY
A=NZ(Read(Word(65)+Y)); // 80A2 LDA
Write(2033,A); // 80A4 STA
return 34762; // 80A7 JMP
}
int B0_80AA(){
Y=NZ(Y +1); // 80AA INY
A=NZ(Read(Word(65)+Y)); // 80AB LDA
Write(2030,A); // 80AD STA
Y=NZ(Y +1); // 80B0 INY
A=NZ(Read(Word(65)+Y)); // 80B1 LDA
Write(2029,A); // 80B3 STA
Y=NZ(Y +1); // 80B6 INY
A=NZ(Read(Word(65)+Y)); // 80B7 LDA
Write(2028,A); // 80B9 STA
return 34762; // 80BC JMP
}
int B0_80BF(){
A=NZ(Read(16405)); // 80BF LDA
A=NZ(A|15); // 80C2 ORA
Write(16405,A); // 80C4 STA
return 32967;
}
int B0_80C7(){
return 1+PopWord(); // 80C7 RTS
}
int B0_80C8(){
A=NZ(255); // 80C8 LDA
Write(73,A); // 80CA STA
Write(74,A); // 80CC STA
Write(75,A); // 80CE STA
Write(76,A); // 80D0 STA
X=NZ(6); // 80D2 LDX
return 32980;
}
int B0_80D4(){
Push(128);Push(214);return 32986; // 80D4 JSR
}
int B0_80D7(){
X=NZ(X -1); // 80D7 DEX
return !Z?32980:32986; // 80D8 BNE
}
int B0_80DA(){
A=NZ(Read(1848+X)); // 80DA LDA
A=NZ(A&32); // 80DD AND
return !Z?32967:32993; // 80DF BNE
}
int B0_80E1(){
A=NZ(Read(1820+X)); // 80E1 LDA
return Z?32967:32998; // 80E4 BEQ
}
int B0_80E6(){
Write(66,A); // 80E6 STA
A=NZ(Read(1792+X)); // 80E8 LDA
A=NZ(A&3); // 80EB AND
Y=NZ(A); // 80ED TAY
A=NZ(Read(73+Y)); // 80EE LDA
return !N?33015:33011; // 80F1 BPL
}
int B0_80F3(){
Write((73+Y)&255,X); // 80F3 STX
A=NZ(255); // 80F5 LDA
return 33015;
}
int B0_80F7(){
Write(68,A); // 80F7 STA
return !N?33030:33019; // 80F9 BPL
}
int B0_80FB(){
A=NZ(Read(1904+X)); // 80FB LDA
return Z?33030:33024; // 80FE BEQ
}
int B0_8100(){
Push(129);Push(2);return 33420; // 8100 JSR
}
int B0_8103(){
Push(129);Push(5);return 33614; // 8103 JSR
}
int B0_8106(){
Write(1827+X,NZ(Read(1827+X) -1)); // 8106 DEC
return !Z?32967:33035; // 8109 BNE
}
int B0_810B(){
A=NZ(Read(1813+X)); // 810B LDA
Write(65,A); // 810E STA
return 33040;
}
int B0_8110(){
Y=NZ(0); // 8110 LDY
return 33042;
}
int B0_8112(){
A=NZ(Read(Word(65)+Y)); // 8112 LDA
Y=NZ(Y +1); // 8114 INY
Compare(A,160); // 8115 CMP
return !C?33168:33049; // 8117 BCC
}
int B0_8119(){
Compare(A,240); // 8119 CMP
return !C?33147:33053; // 811B BCC
}
int B0_811D(){
Compare(A,250); // 811D CMP
return !Z?33128:33057; // 811F BNE
}
int B0_8121(){
A=NZ(Read(2031)); // 8121 LDA
return !Z?33128:33062; // 8124 BNE
}
int B0_8126(){
Write(71,X); // 8126 STX
Write(72,Y); // 8128 STY
A=NZ(Read(1792+X)); // 812A LDA
A=NZ(A&3); // 812D AND
X=NZ(A); // 812F TAX
A=ASL(A); // 8130 ASL
A=ASL(A); // 8131 ASL
Y=NZ(A); // 8132 TAY
A=NZ(Read(1890+X)); // 8133 LDA
Write(16387+Y,A); // 8136 STA
A=NZ(Read(1862+X)); // 8139 LDA
C=false; // 813C CLC
Add(Read(1904+X)); // 813D ADC
Write(16386+Y,A); // 8140 STA
A=NZ(Read(1799+X)); // 8143 LDA
Write(16384+Y,A); // 8146 STA
A=NZ(Read(1897+X)); // 8149 LDA
return !N?33107:33102; // 814C BPL
}
int B0_814E(){
A=NZ(176); // 814E LDA
Write(16384+Y,A); // 8150 STA
return 33107;
}
int B0_8153(){
A=NZ(136); // 8153 LDA
Write(16385+Y,A); // 8155 STA
Y=NZ(Read(72)); // 8158 LDY
X=NZ(Read(71)); // 815A LDX
A=NZ(0); // 815C LDA
Write(1869+X,A); // 815E STA
Write(1897+X,A); // 8161 STA
Write(1820+X,A); // 8164 STA
return 1+PopWord(); // 8167 RTS
}
int B0_8168(){
A=NZ(0); // 8168 LDA
Write(1869+X,A); // 816A STA
Write(1897+X,A); // 816D STA
Write(1820+X,A); // 8170 STA
A=NZ(176); // 8173 LDA
Write(1799+X,A); // 8175 STA
return 33311; // 8178 JMP
}
int B0_817B(){
Write(2046,X); // 817B STX
C=true; // 817E SEC
Add(160^255); // 817F SBC
A=ASL(A); // 8181 ASL
X=NZ(A); // 8182 TAX
A=NZ(Read(34496+X)); // 8183 LDA
Write(71,A); // 8186 STA
A=NZ(Read(34497+X)); // 8188 LDA
Write(72,A); // 818B STA
return Word(71); // 818D JMP
}
int B0_8190(){
Write(67,A); // 8190 STA
A=NZ(Read(1946+X)); // 8192 LDA
return !Z?33187:33175; // 8195 BNE
}
int B0_8197(){
A=NZ(Read(1953+X)); // 8197 LDA
return Z?33184:33180; // 819A BEQ
}
int B0_819C(){
A=NZ(Read(67)); // 819C LDA
return !Z?33187:33184; // 819E BNE
}
int B0_81A0(){
A=NZ(Read(Word(65)+Y)); // 81A0 LDA
Y=NZ(Y +1); // 81A2 INY
return 33187;
}
int B0_81A3(){
Write(1827+X,A); // 81A3 STA
A=NZ(Read(1981+X)); // 81A6 LDA
return Z?33217:33195; // 81A9 BEQ
}
int B0_81AB(){
Compare(A,Read(1827+X)); // 81AB CMP
return !C?33204:33200; // 81AE BCC
}
int B0_81B0(){
A=NZ(Read(1827+X)); // 81B0 LDA
A=LSR(A); // 81B3 LSR
return 33204;
}
int B0_81B4(){
Write(2046,A); // 81B4 STA
C=true; // 81B7 SEC
A=NZ(Read(1827+X)); // 81B8 LDA
Add(Read(2046)^255); // 81BB SBC
Write(1967+X,A); // 81BE STA
return 33217;
}
int B0_81C1(){
C=false; // 81C1 CLC
A=NZ(Y); // 81C2 TYA
Add(Read(65)); // 81C3 ADC
Write(1813+X,A); // 81C5 STA
A=NZ(Read(66)); // 81C8 LDA
Add(0); // 81CA ADC
Write(1820+X,A); // 81CC STA
A=NZ(Read(1953+X)); // 81CF LDA
return !Z?33243:33236; // 81D2 BNE
}
int B0_81D4(){
A=NZ(Read(67)); // 81D4 LDA
return !N?33243:33240; // 81D6 BPL
}
int B0_81D8(){
return 33311; // 81D8 JMP
}
int B0_81DB(){
A=ASL(A); // 81DB ASL
Y=NZ(A); // 81DC TAY
A=NZ(Read(34568+Y)); // 81DD LDA
Write(65,A); // 81E0 STA
Write(1904+X,A); // 81E2 STA
A=NZ(Read(34569+Y)); // 81E5 LDA
A=NZ(A|8); // 81E8 ORA
Write(66,A); // 81EA STA
Write(1890+X,A); // 81EC STA
A=NZ(Read(68)); // 81EF LDA
return !N?33351:33267; // 81F1 BPL
}
int B0_81F3(){
A=NZ(Read(1792+X)); // 81F3 LDA
A=ASL(A); // 81F6 ASL
A=ASL(A); // 81F7 ASL
Y=NZ(A); // 81F8 TAY
A=NZ(Read(1799+X)); // 81F9 LDA
Write(16384+Y,A); // 81FC STA
A=NZ(Read(1806+X)); // 81FF LDA
Write(16385+Y,A); // 8202 STA
A=NZ(Read(1792+X)); // 8205 LDA
return N?33295:33290; // 8208 BMI
}
int B0_820A(){
A=NZ(Read(66)); // 820A LDA
Write(16387+Y,A); // 820C STA
return 33295;
}
int B0_820F(){
A=NZ(Read(1862+X)); // 820F LDA
C=false; // 8212 CLC
Add(Read(65)); // 8213 ADC
Write(16386+Y,A); // 8215 STA
A=NZ(Read(1792+X)); // 8218 LDA
A=NZ(A|64); // 821B ORA
return !Z?33356:33311; // 821D BNE
}
int B0_821F(){
A=NZ(Read(1792+X)); // 821F LDA
A=ASL(A); // 8222 ASL
A=ASL(A); // 8223 ASL
Y=NZ(A); // 8224 TAY
A=NZ(0); // 8225 LDA
Write(1890+X,A); // 8227 STA
Write(1904+X,A); // 822A STA
A=NZ(Read(68)); // 822D LDA
return !N?33351:33329; // 822F BPL
}
int B0_8231(){
A=NZ(0); // 8231 LDA
Compare(Y,8); // 8233 CPY
return !Z?33340:33335; // 8235 BNE
}
int B0_8237(){
Write(16384+Y,A); // 8237 STA
return Z?33351:33340; // 823A BEQ
}
int B0_823C(){
Write(16385+Y,A); // 823C STA
Write(16386+Y,A); // 823F STA
A=NZ(16); // 8242 LDA
Write(16384+Y,A); // 8244 STA
return 33351;
}
int B0_8247(){
A=NZ(Read(1792+X)); // 8247 LDA
A=NZ(A&191); // 824A AND
return 33356;
}
int B0_824C(){
Write(1792+X,A); // 824C STA
return N?33419:33361; // 824F BMI
}
int B0_8251(){
A=NZ(Read(1939+X)); // 8251 LDA
Write(1932+X,A); // 8254 STA
A=NZ(0); // 8257 LDA
Write(1911+X,A); // 8259 STA
Write(2047,A); // 825C STA
A=NZ(Read(1897+X)); // 825F LDA
return !N?33419:33380; // 8262 BPL
}
int B0_8264(){
A=NZ(A&64); // 8264 AND
return !Z?33419:33384; // 8266 BNE
}
int B0_8268(){
A=NZ(Read(1897+X)); // 8268 LDA
A=NZ(A&223); // 826B AND
Write(1897+X,A); // 826D STA
A=NZ(A&15); // 8270 AND
Write(1869+X,A); // 8272 STA
A=NZ(Read(1897+X)); // 8275 LDA
A=NZ(A&16); // 8278 AND
return Z?33419:33404; // 827A BEQ
}
int B0_827C(){
A=NZ(Read(1799+X)); // 827C LDA
Write(1876+X,A); // 827F STA
Write(71,A); // 8282 STA
A=NZ(0); // 8284 LDA
Write(72,A); // 8286 STA
return 33693; // 8288 JMP
}
int B0_828B(){
return 1+PopWord(); // 828B RTS
}
int B0_828C(){
A=NZ(Read(1848+X)); // 828C LDA
return !N?33419:33425; // 828F BPL
}
int B0_8291(){
A=NZ(Read(1932+X)); // 8291 LDA
return Z?33435:33430; // 8294 BEQ
}
int B0_8296(){
Write(1932+X,NZ(Read(1932+X) -1)); // 8296 DEC
return !Z?33419:33435; // 8299 BNE
}
int B0_829B(){
A=NZ(Read(1918+X)); // 829B LDA
return !Z?33545:33440; // 829E BNE
}
int B0_82A0(){
A=NZ(Read(1848+X)); // 82A0 LDA
A=NZ(A&64); // 82A3 AND
return !Z?33493:33447; // 82A5 BNE
}
int B0_82A7(){
A=NZ(Read(1848+X)); // 82A7 LDA
A=NZ(A&16); // 82AA AND
return Z?33469:33454; // 82AC BEQ
}
int B0_82AE(){
A=NZ(Read(1848+X)); // 82AE LDA
A=NZ(A&15); // 82B1 AND
C=false; // 82B3 CLC
Add(Read(1911+X)); // 82B4 ADC
Write(1911+X,A); // 82B7 STA
return 33472; // 82BA JMP
}
int B0_82BD(){
Write(1911+X,NZ(Read(1911+X) +1)); // 82BD INC
return 33472;
}
int B0_82C0(){
A=NZ(Read(1848+X)); // 82C0 LDA
A=NZ(A&15); // 82C3 AND
Compare(A,Read(1911+X)); // 82C5 CMP
return !Z?33539:33482; // 82C8 BNE
}
int B0_82CA(){
A=NZ(Read(1848+X)); // 82CA LDA
A=NZ(A^64); // 82CD EOR
Write(1848+X,A); // 82CF STA
return 33539; // 82D2 JMP
}
int B0_82D5(){
A=NZ(Read(1848+X)); // 82D5 LDA
A=NZ(A&16); // 82D8 AND
return Z?33521:33500; // 82DA BEQ
}
int B0_82DC(){
A=NZ(Read(1848+X)); // 82DC LDA
A=NZ(A&15); // 82DF AND
Write(2046,A); // 82E1 STA
A=NZ(Read(1911+X)); // 82E4 LDA
C=true; // 82E7 SEC
Add(Read(2046)^255); // 82E8 SBC
Write(1911+X,A); // 82EB STA
return 33524; // 82EE JMP
}
int B0_82F1(){
Write(1911+X,NZ(Read(1911+X) -1)); // 82F1 DEC
return 33524;
}
int B0_82F4(){
A=NZ(Read(1848+X)); // 82F4 LDA
A=NZ(A&15); // 82F7 AND
A=NZ(A^255); // 82F9 EOR
C=false; // 82FB CLC
Add(1); // 82FC ADC
Compare(A,Read(1911+X)); // 82FE CMP
return Z?33482:33539; // 8301 BEQ
}
int B0_8303(){
A=NZ(Read(1925+X)); // 8303 LDA
Write(1918+X,A); // 8306 STA
return 33545;
}
int B0_8309(){
Write(1918+X,NZ(Read(1918+X) -1)); // 8309 DEC
A=NZ(Read(1848+X)); // 830C LDA
A=NZ(A&15); // 830F AND
Write(2046,A); // 8311 STA
A=NZ(Read(1904+X)); // 8314 LDA
Write(1960+X,A); // 8317 STA
Compare(A,128); // 831A CMP
return !C?33580:33566; // 831C BCC
}
int B0_831E(){
Compare(A,240); // 831E CMP
return !C?33591:33570; // 8320 BCC
}
int B0_8322(){
C=true; // 8322 SEC
Add(Read(2046)^255); // 8323 SBC
Write(1960+X,A); // 8326 STA
return 33591; // 8329 JMP
}
int B0_832C(){
Compare(A,16); // 832C CMP
return C?33591:33584; // 832E BCS
}
int B0_8330(){
C=false; // 8330 CLC
Add(Read(2046)); // 8331 ADC
Write(1960+X,A); // 8334 STA
return 33591;
}
int B0_8337(){
A=NZ(Read(1792+X)); // 8337 LDA
A=NZ(A&3); // 833A AND
A=ASL(A); // 833C ASL
A=ASL(A); // 833D ASL
Y=NZ(A); // 833E TAY
A=NZ(Read(1960+X)); // 833F LDA
C=false; // 8342 CLC
Add(Read(1862+X)); // 8343 ADC
C=false; // 8346 CLC
Add(Read(1911+X)); // 8347 ADC
Write(16386+Y,A); // 834A STA
return 33613;
}
int B0_834D(){
return 1+PopWord(); // 834D RTS
}
int B0_834E(){
A=NZ(Read(1897+X)); // 834E LDA
return !N?33613:33619; // 8351 BPL
}
int B0_8353(){
A=NZ(A&32); // 8353 AND
return !Z?33613:33623; // 8355 BNE
}
int B0_8357(){
A=NZ(Read(1897+X)); // 8357 LDA
A=NZ(A&16); // 835A AND
return Z?33633:33630; // 835C BEQ
}
int B0_835E(){
return 33753; // 835E JMP
}
int B0_8361(){
A=NZ(Read(1855+X)); // 8361 LDA
Write(71,A); // 8364 STA
A=NZ(Read(1876+X)); // 8366 LDA
Write(72,A); // 8369 STA
A=NZ(Read(1988+X)); // 836B LDA
return Z?33673:33648; // 836E BEQ
}
int B0_8370(){
A=NZ(Read(1967+X)); // 8370 LDA
return Z?33663:33653; // 8373 BEQ
}
int B0_8375(){
Write(1967+X,NZ(Read(1967+X) -1)); // 8375 DEC
return !Z?33673:33658; // 8378 BNE
}
int B0_837A(){
A=NZ(0); // 837A LDA
Write(1869+X,A); // 837C STA
return 33663;
}
int B0_837F(){
A=NZ(Read(1974+X)); // 837F LDA
Write(71,A); // 8382 STA
A=NZ(Read(1988+X)); // 8384 LDA
Write(72,A); // 8387 STA
return 33673;
}
int B0_8389(){
A=NZ(Read(1869+X)); // 8389 LDA
Y=NZ(A); // 838C TAY
A=NZ(Read(Word(71)+Y)); // 838D LDA
return Z?33730:33681; // 838F BEQ
}
int B0_8391(){
Write(71,A); // 8391 STA
Write(1869+X,NZ(Read(1869+X) +1)); // 8393 INC
A=NZ(Read(1897+X)); // 8396 LDA
A=NZ(A&15); // 8399 AND
Write(72,A); // 839B STA
return 33693;
}
int B0_839D(){
A=NZ(Read(68)); // 839D LDA
return !N?33729:33697; // 839F BPL
}
int B0_83A1(){
A=NZ(Read(1792+X)); // 83A1 LDA
A=NZ(A&3); // 83A4 AND
A=ASL(A); // 83A6 ASL
A=ASL(A); // 83A7 ASL
Y=NZ(A); // 83A8 TAY
A=NZ(Read(71)); // 83A9 LDA
C=true; // 83AB SEC
Add(Read(72)^255); // 83AC SBC
Write(2046,A); // 83AE STA
Write(16384+Y,A); // 83B1 STA
A=NZ(Read(1897+X)); // 83B4 LDA
A=NZ(A&16); // 83B7 AND
return !Z?33729:33723; // 83B9 BNE
}
int B0_83BB(){
A=NZ(Read(2046)); // 83BB LDA
Write(1799+X,A); // 83BE STA
return 33729;
}
int B0_83C1(){
return 1+PopWord(); // 83C1 RTS
}
int B0_83C2(){
Y=NZ(Y +1); // 83C2 INY
A=NZ(Read(Word(71)+Y)); // 83C3 LDA
return N?33744:33735; // 83C5 BMI
}
int B0_83C7(){
A=NZ(Read(1897+X)); // 83C7 LDA
A=NZ(A|32); // 83CA ORA
Write(1897+X,A); // 83CC STA
return 1+PopWord(); // 83CF RTS
}
int B0_83D0(){
Y=NZ(Y +1); // 83D0 INY
A=NZ(Read(Word(71)+Y)); // 83D1 LDA
Write(1869+X,A); // 83D3 STA
return 33673; // 83D6 JMP
}
int B0_83D9(){
A=NZ(Read(1869+X)); // 83D9 LDA
return Z?33762:33758; // 83DC BEQ
}
int B0_83DE(){
Write(1869+X,NZ(Read(1869+X) -1)); // 83DE DEC
return 1+PopWord(); // 83E1 RTS
}
int B0_83E2(){
Write(72,A); // 83E2 STA
A=NZ(Read(1897+X)); // 83E4 LDA
A=NZ(A&15); // 83E7 AND
Write(1869+X,A); // 83E9 STA
A=NZ(Read(1876+X)); // 83EC LDA
A=NZ(A&32); // 83EF AND
return Z?33802:33779; // 83F1 BEQ
}
int B0_83F3(){
A=NZ(Read(1876+X)); // 83F3 LDA
A=NZ(A&15); // 83F6 AND
return Z?33735:33786; // 83F8 BEQ
}
int B0_83FA(){
Write(1876+X,NZ(Read(1876+X) -1)); // 83FA DEC
A=NZ(Read(1876+X)); // 83FD LDA
A=NZ(A&223); // 8400 AND
Write(71,A); // 8402 STA
A=NZ(0); // 8404 LDA
Write(72,A); // 8406 STA
return Z?33693:33802; // 8408 BEQ
}
int B0_840A(){
A=NZ(Read(1876+X)); // 840A LDA
A=NZ(A&15); // 840D AND
Compare(A,15); // 840F CMP
return Z?33814:33811; // 8411 BEQ
}
int B0_8413(){
Write(1876+X,NZ(Read(1876+X) +1)); // 8413 INC
return 33814;
}
int B0_8416(){
A=NZ(Read(1876+X)); // 8416 LDA
A=NZ(A&223); // 8419 AND
Write(71,A); // 841B STA
A=NZ(0); // 841D LDA
Write(72,A); // 841F STA
return 33693; // 8421 JMP
}
int B0_8424(){
X=NZ(Read(2046)); // 8424 LDX
A=NZ(Read(1792+X)); // 8427 LDA
A=NZ(A&191); // 842A AND
Write(1792+X,A); // 842C STA
A=NZ(Read(Word(65)+Y)); // 842F LDA
Y=NZ(Y +1); // 8431 INY
Write(1799+X,A); // 8432 STA
A=NZ(0); // 8435 LDA
Write(1869+X,A); // 8437 STA
Write(1897+X,A); // 843A STA
return 33042; // 843D JMP
}
int B0_8440(){
X=NZ(Read(2046)); // 8440 LDX
A=NZ(Read(1792+X)); // 8443 LDA
A=NZ(A&191); // 8446 AND
Write(1792+X,A); // 8448 STA
A=NZ(Read(Word(65)+Y)); // 844B LDA
Y=NZ(Y +1); // 844D INY
Write(1806+X,A); // 844E STA
return 33042; // 8451 JMP
}
int B0_848E(){
X=NZ(Read(2046)); // 848E LDX
A=NZ(Read(1834+X)); // 8491 LDA
return !Z?33949:33942; // 8494 BNE
}
int B0_8496(){
A=NZ(Read(Word(65)+Y)); // 8496 LDA
Write(1834+X,A); // 8498 STA
return !N?33986:33949; // 849B BPL
}
int B0_849D(){
Write(1834+X,NZ(Read(1834+X) -1)); // 849D DEC
return !Z?33986:33954; // 84A0 BNE
}
int B0_84A2(){
Y=NZ(Y +1); // 84A2 INY
Y=NZ(Y +1); // 84A3 INY
Y=NZ(Y +1); // 84A4 INY
return 33042; // 84A5 JMP
}
int B0_84A8(){
X=NZ(Read(2046)); // 84A8 LDX
A=NZ(Read(1841+X)); // 84AB LDA
return !Z?33975:33968; // 84AE BNE
}
int B0_84B0(){
A=NZ(Read(Word(65)+Y)); // 84B0 LDA
Write(1841+X,A); // 84B2 STA
return !N?33986:33975; // 84B5 BPL
}
int B0_84B7(){
Write(1841+X,NZ(Read(1841+X) -1)); // 84B7 DEC
return !Z?33986:33980; // 84BA BNE
}
int B0_84BC(){
Y=NZ(Y +1); // 84BC INY
Y=NZ(Y +1); // 84BD INY
Y=NZ(Y +1); // 84BE INY
return 33042; // 84BF JMP
}
int B0_84C2(){
Y=NZ(Y +1); // 84C2 INY
A=NZ(Read(Word(65)+Y)); // 84C3 LDA
Write(67,A); // 84C5 STA
Y=NZ(Y +1); // 84C7 INY
A=NZ(Read(Word(65)+Y)); // 84C8 LDA
Write(66,A); // 84CA STA
A=NZ(Read(67)); // 84CC LDA
Write(65,A); // 84CE STA
return 33040; // 84D0 JMP
}
int B0_8502(){
X=NZ(Read(2046)); // 8502 LDX
A=NZ(Read(Word(65)+Y)); // 8505 LDA
return Z?34076:34057; // 8507 BEQ
}
int B0_8509(){
Write(1981+X,A); // 8509 STA
Y=NZ(Y +1); // 850C INY
A=NZ(Read(Word(65)+Y)); // 850D LDA
Write(1974+X,A); // 850F STA
Y=NZ(Y +1); // 8512 INY
A=NZ(Read(Word(65)+Y)); // 8513 LDA
Write(1988+X,A); // 8515 STA
Y=NZ(Y +1); // 8518 INY
return 33042; // 8519 JMP
}
int B0_851C(){
Y=NZ(Y +1); // 851C INY
A=NZ(0); // 851D LDA
Write(1981+X,A); // 851F STA
Write(1967+X,A); // 8522 STA
Write(1974+X,A); // 8525 STA
Write(1988+X,A); // 8528 STA
return 33042; // 852B JMP
}
int B0_852E(){
X=NZ(Read(2046)); // 852E LDX
A=NZ(Read(Word(65)+Y)); // 8531 LDA
A=NZ(A^128); // 8533 EOR
Write(1897+X,A); // 8535 STA
A=NZ(A&128); // 8538 AND
return Z?34126:34108; // 853A BEQ
}
int B0_853C(){
A=NZ(Read(Word(65)+Y)); // 853C LDA
A=NZ(A&16); // 853E AND
return !Z?34144:34114; // 8540 BNE
}
int B0_8542(){
Y=NZ(Y +1); // 8542 INY
A=NZ(Read(Word(65)+Y)); // 8543 LDA
Write(1855+X,A); // 8545 STA
Y=NZ(Y +1); // 8548 INY
A=NZ(Read(Word(65)+Y)); // 8549 LDA
Write(1876+X,A); // 854B STA
return 34126;
}
int B0_854E(){
A=NZ(0); // 854E LDA
Write(1869+X,A); // 8550 STA
return 34131;
}
int B0_8553(){
Write(2047,Y); // 8553 STY
Push(133);Push(88);return 33614; // 8556 JSR
}
int B0_8559(){
Y=NZ(Read(2047)); // 8559 LDY
Y=NZ(Y +1); // 855C INY
return 33042; // 855D JMP
}
int B0_8560(){
A=NZ(Read(1799+X)); // 8560 LDA
A=NZ(A|16); // 8563 ORA
Write(1799+X,A); // 8565 STA
Write(1876+X,A); // 8568 STA
A=NZ(Read(1897+X)); // 856B LDA
A=NZ(A&15); // 856E AND
Write(1869+X,A); // 8570 STA
return 34131; // 8573 JMP
}
int B0_8576(){
X=NZ(Read(2046)); // 8576 LDX
A=NZ(Read(Word(65)+Y)); // 8579 LDA
Y=NZ(Y +1); // 857B INY
Write(1862+X,A); // 857C STA
return 33042; // 857F JMP
}
int B0_8582(){
X=NZ(Read(2046)); // 8582 LDX
A=NZ(Read(Word(65)+Y)); // 8585 LDA
Y=NZ(Y +1); // 8587 INY
A=NZ(A&31); // 8588 AND
return Z?34190:34188; // 858A BEQ
}
int B0_858C(){
A=NZ(A|128); // 858C ORA
return 34190;
}
int B0_858E(){
Write(1848+X,A); // 858E STA
A=NZ(Read(Word(65)+Y)); // 8591 LDA
Y=NZ(Y +1); // 8593 INY
Write(1925+X,A); // 8594 STA
A=NZ(A&15); // 8597 AND
Write(2046,A); // 8599 STA
A=NZ(0); // 859C LDA
Write(1918+X,A); // 859E STA
Write(1911+X,A); // 85A1 STA
A=NZ(Read(1939+X)); // 85A4 LDA
Write(1932+X,A); // 85A7 STA
return 33042; // 85AA JMP
}
int B0_85AD(){
X=NZ(Read(2046)); // 85AD LDX
A=NZ(Read(Word(65)+Y)); // 85B0 LDA
Y=NZ(Y +1); // 85B2 INY
Write(1939+X,A); // 85B3 STA
return 33042; // 85B6 JMP
}
int B0_85B9(){
X=NZ(Read(2046)); // 85B9 LDX
A=NZ(Read(1946+X)); // 85BC LDA
return Z?34245:34241; // 85BF BEQ
}
int B0_85C1(){
A=NZ(0); // 85C1 LDA
return Z?34248:34245; // 85C3 BEQ
}
int B0_85C5(){
A=NZ(Read(Word(65)+Y)); // 85C5 LDA
Y=NZ(Y +1); // 85C7 INY
return 34248;
}
int B0_85C8(){
Write(1946+X,A); // 85C8 STA
return 33042; // 85CB JMP
}
int B0_85E3(){
X=NZ(Read(2046)); // 85E3 LDX
A=NZ(Y); // 85E6 TYA
Push(A); // 85E7 PHA
A=NZ(Read(1883+X)); // 85E8 LDA
Write(69,A); // 85EB STA
A=NZ(6); // 85ED LDA
Write(70,A); // 85EF STA
A=NZ(Read(65)); // 85F1 LDA
Y=NZ(0); // 85F3 LDY
Write(Word(69)+Y,A); // 85F5 STA
A=NZ(Read(66)); // 85F7 LDA
Y=NZ(Y +1); // 85F9 INY
Write(Word(69)+Y,A); // 85FA STA
A=NZ(Pop()); // 85FC PLA
Y=NZ(Y +1); // 85FD INY
Write(Word(69)+Y,A); // 85FE STA
Write(1883+X,NZ(Read(1883+X) +1)); // 8600 INC
Write(1883+X,NZ(Read(1883+X) +1)); // 8603 INC
Write(1883+X,NZ(Read(1883+X) +1)); // 8606 INC
Y=NZ(A); // 8609 TAY
A=NZ(Read(Word(65)+Y)); // 860A LDA
Y=NZ(Y +1); // 860C INY
Push(A); // 860D PHA
A=NZ(Read(Word(65)+Y)); // 860E LDA
Write(66,A); // 8610 STA
A=NZ(Pop()); // 8612 PLA
Write(65,A); // 8613 STA
return 33040; // 8615 JMP
}
int B0_8618(){
X=NZ(Read(2046)); // 8618 LDX
Write(1883+X,NZ(Read(1883+X) -1)); // 861B DEC
Write(1883+X,NZ(Read(1883+X) -1)); // 861E DEC
Write(1883+X,NZ(Read(1883+X) -1)); // 8621 DEC
A=NZ(Read(1883+X)); // 8624 LDA
Write(69,A); // 8627 STA
A=NZ(6); // 8629 LDA
Write(70,A); // 862B STA
Y=NZ(0); // 862D LDY
A=NZ(Read(Word(69)+Y)); // 862F LDA
Write(65,A); // 8631 STA
Y=NZ(Y +1); // 8633 INY
A=NZ(Read(Word(69)+Y)); // 8634 LDA
Write(66,A); // 8636 STA
Y=NZ(Y +1); // 8638 INY
A=NZ(Read(Word(69)+Y)); // 8639 LDA
Y=NZ(A); // 863B TAY
Y=NZ(Y +1); // 863C INY
Y=NZ(Y +1); // 863D INY
return 33042; // 863E JMP
}
int B0_87CA(){
A=NZ(Read(2030)); // 87CA LDA
return !Z?34793:34767; // 87CD BNE
}
int B0_87CF(){
A=NZ(1); // 87CF LDA
Write(2034,A); // 87D1 STA
return 34772;
}
int B0_87D4(){
A=NZ(0); // 87D4 LDA
Write(2035,A); // 87D6 STA
Write(2036,A); // 87D9 STA
Write(2037,A); // 87DC STA
Write(2040,A); // 87DF STA
Write(2041,A); // 87E2 STA
Write(2045,A); // 87E5 STA
return 1+PopWord(); // 87E8 RTS
}
int B0_87E9(){
A=NZ(Read(2026)); // 87E9 LDA
Compare(A,Read(2028)); // 87EC CMP
return Z?34803:34801; // 87EF BEQ
}
int B0_87F1(){
return !N?34837:34803; // 87F1 BPL
}
int B0_87F3(){
A=NZ(15); // 87F3 LDA
Write(16405,A); // 87F5 STA
A=NZ(Read(2028)); // 87F8 LDA
Write(2026,A); // 87FB STA
A=NZ(Read(2029)); // 87FE LDA
Write(2027,A); // 8801 STA
A=NZ(Read(2030)); // 8804 LDA
Write(1725,A); // 8807 STA
A=NZ(0); // 880A LDA
Write(2030,A); // 880C STA
A=NZ(Read(1725)); // 880F LDA
Push(136);Push(20);return 35006; // 8812 JSR
}
int B0_8815(){
return 1+PopWord(); // 8815 RTS
}
int B0_8816(){
A=NZ(0); // 8816 LDA
Write(2026,A); // 8818 STA
Write(1725,A); // 881B STA
A=NZ(15); // 881E LDA
Write(16405,A); // 8820 STA
return !Z?34772:34853; // 8823 BNE
}
int B0_8825(){
return 32968; // 8825 JMP
}
int B0_8828(){
A=NZ(Read(2031)); // 8828 LDA
return !Z?34853:34861; // 882B BNE
}
int B0_882D(){
A=NZ(Read(1725)); // 882D LDA
return Z?34887:34866; // 8830 BEQ
}
int B0_8832(){
Write(2027,NZ(Read(2027) -1)); // 8832 DEC
return !Z?34887:34871; // 8835 BNE
}
int B0_8837(){
A=NZ(0); // 8837 LDA
Write(1725,A); // 8839 STA
Write(2026,A); // 883C STA
Write(2030,A); // 883F STA
A=NZ(15); // 8842 LDA
Write(16405,A); // 8844 STA
return 34887;
}
int B0_8847(){
A=NZ(Read(2033)); // 8847 LDA
Write(77,A); // 884A STA
return Z?34853:34894; // 884C BEQ
}
int B0_884E(){
Write(2034,NZ(Read(2034) -1)); // 884E DEC
return !Z?34853:34899; // 8851 BNE
}
int B0_8853(){
A=NZ(Read(2032)); // 8853 LDA
Write(76,A); // 8856 STA
return 34904;
}
int B0_8858(){
Y=NZ(0); // 8858 LDY
return 34906;
}
int B0_885A(){
A=NZ(Read(Word(76)+Y)); // 885A LDA
Y=NZ(Y +1); // 885C INY
Compare(A,160); // 885D CMP
return !C?34954:34913; // 885F BCC
}
int B0_8861(){
Compare(A,240); // 8861 CMP
return !C?34933:34917; // 8863 BCC
}
int B0_8865(){
A=NZ(0); // 8865 LDA
Write(16401,A); // 8867 STA
A=NZ(15); // 886A LDA
Write(16405,A); // 886C STA
A=NZ(0); // 886F LDA
Write(2033,A); // 8871 STA
return 1+PopWord(); // 8874 RTS
}
int B0_8875(){
Write(2047,X); // 8875 STX
C=true; // 8878 SEC
Add(160^255); // 8879 SBC
A=ASL(A); // 887B ASL
X=NZ(A); // 887C TAX
A=NZ(Read(35275+X)); // 887D LDA
Write(78,A); // 8880 STA
A=NZ(Read(35276+X)); // 8882 LDA
Write(79,A); // 8885 STA
return Word(78); // 8887 JMP
}
int B0_888A(){
Write(78,A); // 888A STA
A=NZ(Read(2040)); // 888C LDA
return !Z?34964:34961; // 888F BNE
}
int B0_8891(){
A=NZ(Read(Word(76)+Y)); // 8891 LDA
Y=NZ(Y +1); // 8893 INY
return 34964;
}
int B0_8894(){
Write(2034,A); // 8894 STA
C=false; // 8897 CLC
A=NZ(Y); // 8898 TYA
Add(Read(76)); // 8899 ADC
Write(2032,A); // 889B STA
A=NZ(Read(77)); // 889E LDA
Add(0); // 88A0 ADC
Write(2033,A); // 88A2 STA
A=NZ(Read(2037)); // 88A5 LDA
return !Z?35003:34986; // 88A8 BNE
}
int B0_88AA(){
A=NZ(Read(1727)); // 88AA LDA
return !Z?35003:34991; // 88AD BNE
}
int B0_88AF(){
A=NZ(Read(1725)); // 88AF LDA
return !Z?35003:34996; // 88B2 BNE
}
int B0_88B4(){
A=NZ(Read(78)); // 88B4 LDA
return N?35003:35000; // 88B6 BMI
}
int B0_88B8(){
Push(136);Push(186);return 35006; // 88B8 JSR
}
int B0_88BB(){
return 32968; // 88BB JMP
}
int B0_88BE(){
A=ASL(A); // 88BE ASL
X=NZ(A); // 88BF TAX
A=NZ(Read(35293+X)); // 88C0 LDA
Write(76,A); // 88C3 STA
A=NZ(Read(35294+X)); // 88C5 LDA
Write(77,A); // 88C8 STA
Y=NZ(3); // 88CA LDY
A=NZ(Read(2045)); // 88CC LDA
return !Z?35027:35025; // 88CF BNE
}
int B0_88D1(){
A=NZ(Read(Word(76)+Y)); // 88D1 LDA
return 35027;
}
int B0_88D3(){
C=false; // 88D3 CLC
Add(Read(2042)); // 88D4 ADC
return N?35074:35033; // 88D7 BMI
}
int B0_88D9(){
Write(16403,A); // 88D9 STA
Y=NZ(Y -1); // 88DC DEY
A=NZ(Read(Word(76)+Y)); // 88DD LDA
Write(16402,A); // 88DF STA
Y=NZ(Y -1); // 88E2 DEY
A=NZ(Read(2041)); // 88E3 LDA
return !Z?35050:35048; // 88E6 BNE
}
int B0_88E8(){
A=NZ(Read(Word(76)+Y)); // 88E8 LDA
return 35050;
}
int B0_88EA(){
Write(16401,A); // 88EA STA
Y=NZ(Y -1); // 88ED DEY
A=NZ(Read(Word(76)+Y)); // 88EE LDA
Write(16400,A); // 88F0 STA
A=NZ(Read(1725)); // 88F3 LDA
return !Z?35069:35064; // 88F6 BNE
}
int B0_88F8(){
A=NZ(15); // 88F8 LDA
Write(16405,A); // 88FA STA
return 35069;
}
int B0_88FD(){
A=NZ(31); // 88FD LDA
Write(16405,A); // 88FF STA
return 35074;
}
int B0_8902(){
return 1+PopWord(); // 8902 RTS
}
int B0_8903(){
X=NZ(Read(2047)); // 8903 LDX
A=NZ(Read(2035)); // 8906 LDA
return !Z?35090:35083; // 8909 BNE
}
int B0_890B(){
A=NZ(Read(Word(76)+Y)); // 890B LDA
Write(2035,A); // 890D STA
return !N?35127:35090; // 8910 BPL
}
int B0_8912(){
Write(2035,NZ(Read(2035) -1)); // 8912 DEC
return !Z?35127:35095; // 8915 BNE
}
int B0_8917(){
Y=NZ(Y +1); // 8917 INY
Y=NZ(Y +1); // 8918 INY
Y=NZ(Y +1); // 8919 INY
return 34906; // 891A JMP
}
int B0_891D(){
X=NZ(Read(2047)); // 891D LDX
A=NZ(Read(2036)); // 8920 LDA
return !Z?35116:35109; // 8923 BNE
}
int B0_8925(){
A=NZ(Read(Word(76)+Y)); // 8925 LDA
Write(2036,A); // 8927 STA
return !N?35127:35116; // 892A BPL
}
int B0_892C(){
Write(2036,NZ(Read(2036) -1)); // 892C DEC
return !Z?35127:35121; // 892F BNE
}
int B0_8931(){
Y=NZ(Y +1); // 8931 INY
Y=NZ(Y +1); // 8932 INY
Y=NZ(Y +1); // 8933 INY
return 34906; // 8934 JMP
}
int B0_8937(){
Y=NZ(Y +1); // 8937 INY
A=NZ(Read(Word(76)+Y)); // 8938 LDA
Write(78,A); // 893A STA
Y=NZ(Y +1); // 893C INY
A=NZ(Read(Word(76)+Y)); // 893D LDA
Write(77,A); // 893F STA
A=NZ(Read(78)); // 8941 LDA
Write(76,A); // 8943 STA
return 34904; // 8945 JMP
}
int B0_8948(){
X=NZ(Read(2047)); // 8948 LDX
A=NZ(Read(2040)); // 894B LDA
return Z?35156:35152; // 894E BEQ
}
int B0_8950(){
A=NZ(0); // 8950 LDA
return Z?35159:35156; // 8952 BEQ
}
int B0_8954(){
A=NZ(Read(Word(76)+Y)); // 8954 LDA
Y=NZ(Y +1); // 8956 INY
return 35159;
}
int B0_8957(){
Write(2040,A); // 8957 STA
return 34906; // 895A JMP
}
int B0_895D(){
X=NZ(Read(2047)); // 895D LDX
Y=NZ(Y -1); // 8960 DEY
C=false; // 8961 CLC
A=NZ(Y); // 8962 TYA
Add(Read(76)); // 8963 ADC
Write(2038,A); // 8965 STA
A=NZ(Read(77)); // 8968 LDA
Add(0); // 896A ADC
Write(2039,A); // 896C STA
Y=NZ(Y +1); // 896F INY
A=NZ(Read(Word(76)+Y)); // 8970 LDA
Write(78,A); // 8972 STA
Y=NZ(Y +1); // 8974 INY
A=NZ(Read(Word(76)+Y)); // 8975 LDA
Write(77,A); // 8977 STA
A=NZ(Read(78)); // 8979 LDA
Write(76,A); // 897B STA
return 34904; // 897D JMP
}
int B0_8980(){
X=NZ(Read(2047)); // 8980 LDX
A=NZ(Read(2038)); // 8983 LDA
Write(76,A); // 8986 STA
A=NZ(Read(2039)); // 8988 LDA
Write(77,A); // 898B STA
Y=NZ(3); // 898D LDY
C=false; // 898F CLC
A=NZ(Y); // 8990 TYA
Add(Read(76)); // 8991 ADC
Write(2032,A); // 8993 STA
A=NZ(Read(77)); // 8996 LDA
Add(0); // 8998 ADC
Write(2033,A); // 899A STA
return 34906; // 899D JMP
}
int B4_8000(){
return 35936; // 8000 JMP
}
int B4_8003(){
return 34917; // 8003 JMP
}
int B4_8006(){
return 36902; // 8006 JMP
}
int B4_8009(){
Write(18,A); // 8009 STA
return 32779;
}
int B4_800B(){
A=ASL(A); // 800B ASL
return 32780;
}
int B4_800C(){
A=NZ(Read(234)); // 800C LDA
return 32782;
}
int B4_800E(){
A=NZ(A&15); // 800E AND
return 32784;
}
int B4_8010(){
return !C?32792:32786; // 8010 BCC
}
int B4_8012(){
A=NZ(A|Read(226)); // 8012 ORA
return 32788;
}
int B4_8014(){
Y=NZ(Read(227)); // 8014 LDY
return 32790;
}
int B4_8016(){
return C?32796:32792; // 8016 BCS
}
int B4_8018(){
A=NZ(A|Read(224)); // 8018 ORA
return 32794;
}
int B4_801A(){
Y=NZ(Read(225)); // 801A LDY
return 32796;
}
int B4_801C(){
Write(19,A); // 801C STA
return 32798;
}
int B4_801E(){
Write(20,Y); // 801E STY
return 32800;
}
int B4_8020(){
X=NZ(32); // 8020 LDX
return 32802;
}
int B4_8022(){
A=NZ(A&16); // 8022 AND
return 32804;
}
int B4_8024(){
return Z?32808:32806; // 8024 BEQ
}
int B4_8026(){
X=NZ(36); // 8026 LDX
return 32808;
}
int B4_8028(){
Write(17,X); // 8028 STX
return 32810;
}
int B4_802A(){
A=NZ(Read(233)); // 802A LDA
return 32812;
}
int B4_802C(){
return !C?32816:32814; // 802C BCC
}
int B4_802E(){
A=LSR(A); // 802E LSR
return 32815;
}
int B4_802F(){
A=LSR(A); // 802F LSR
return 32816;
}
int B4_8030(){
A=LSR(A); // 8030 LSR
A=LSR(A); // 8031 LSR
A=LSR(A); // 8032 LSR
A=NZ(A&3); // 8033 AND
Write(21,A); // 8035 STA
Write(7,A); // 8037 STA
A=NZ(Y); // 8039 TYA
A=LSR(A); // 803A LSR
A=LSR(A); // 803B LSR
Write(16,A); // 803C STA
A=NZ(Read(18)); // 803E LDA
return N?32844:32834; // 8040 BMI
}
int B4_8042(){
A=NZ(4); // 8042 LDA
C=true; // 8044 SEC
Add(Read(21)^255); // 8045 SBC
A=NZ(A&3); // 8047 AND
return 32848; // 8049 JMP
}
int B4_804C(){
A=NZ(Read(21)); // 804C LDA
A=NZ(A^3); // 804E EOR
return 32848;
}
int B4_8050(){
C=false; // 8050 CLC
Add(Read(16)); // 8051 ADC
Write(16,A); // 8053 STA
return !C?32857:32855; // 8055 BCC
}
int B4_8057(){
Write(17,NZ(Read(17) +1)); // 8057 INC
return 32857;
}
int B4_8059(){
A=NZ(Read(235)); // 8059 LDA
A=ASL(A); // 805B ASL
Y=NZ(A); // 805C TAY
A=NZ(Read(233)); // 805D LDA
A=NZ(A&4); // 805F AND
return Z?32868:32867; // 8061 BEQ
}
int B4_8063(){
Y=NZ(Y +1); // 8063 INY
return 32868;
}
int B4_8064(){
A=NZ(Y); // 8064 TYA
A=NZ(A&24); // 8065 AND
C=false; // 8067 CLC
A=LSR(A); // 8068 LSR
A=LSR(A); // 8069 LSR
A=LSR(A); // 806A LSR
Add(Read(17)); // 806B ADC
X=NZ(A); // 806D TAX
A=NZ(Y); // 806E TYA
A=ASL(A); // 806F ASL
A=ASL(A); // 8070 ASL
A=ASL(A); // 8071 ASL
A=ASL(A); // 8072 ASL
A=ASL(A); // 8073 ASL
C=false; // 8074 CLC
Add(Read(16)); // 8075 ADC
Write(16,A); // 8077 STA
return !C?32892:32891; // 8079 BCC
}
int B4_807B(){
X=NZ(X +1); // 807B INX
return 32892;
}
int B4_807C(){
Write(17,X); // 807C STX
X=NZ(0); // 807E LDX
Write(38,X); // 8080 STX
A=NZ(Read(235)); // 8082 LDA
A=NZ(A&15); // 8084 AND
Write(23,A); // 8086 STA
Push(128);Push(138);return 33171; // 8088 JSR
}
int B4_808B(){
A=NZ(Read(235)); // 808B LDA
A=NZ(A&15); // 808D AND
A=NZ(A^15); // 808F EOR
Write(25,A); // 8091 STA
Y=NZ(0); // 8093 LDY
X=NZ(Read(38)); // 8095 LDX
C=false; // 8097 CLC
return 32920;
}
int B4_8098(){
A=NZ(Read(Word(21)+Y)); // 8098 LDA
Write(1152+X,A); // 809A STA
A=NZ(Y); // 809D TYA
Add(8); // 809E ADC
Y=NZ(A); // 80A0 TAY
X=NZ(X +1); // 80A1 INX
Write(25,NZ(Read(25) -1)); // 80A2 DEC
return !Z?32920:32934; // 80A4 BNE
}
int B4_80A6(){
Write(38,X); // 80A6 STX
Write(19,NZ(Read(19) +1)); // 80A8 INC
A=NZ(0); // 80AA LDA
Write(23,A); // 80AC STA
Push(128);Push(176);return 33171; // 80AE JSR
}
int B4_80B1(){
A=NZ(Read(235)); // 80B1 LDA
A=NZ(A&15); // 80B3 AND
X=NZ(A); // 80B5 TAX
X=NZ(X +1); // 80B6 INX
Write(25,X); // 80B7 STX
X=NZ(Read(38)); // 80B9 LDX
Y=NZ(0); // 80BB LDY
C=false; // 80BD CLC
return 32958;
}
int B4_80BE(){
A=NZ(Read(Word(21)+Y)); // 80BE LDA
Write(1152+X,A); // 80C0 STA
A=NZ(Y); // 80C3 TYA
Add(8); // 80C4 ADC
Y=NZ(A); // 80C6 TAY
X=NZ(X +1); // 80C7 INX
Write(25,NZ(Read(25) -1)); // 80C8 DEC
return !Z?32958:32972; // 80CA BNE
}
int B4_80CC(){
X=NZ(Read(961)); // 80CC LDX
Write(4,X); // 80CF STX
A=NZ(Read(17)); // 80D1 LDA
Write(962+X,A); // 80D3 STA
A=NZ(A&3); // 80D6 AND
Write(2,A); // 80D8 STA
A=NZ(Read(16)); // 80DA LDA
Write(963+X,A); // 80DC STA
Write(2,LSR(Read(2))); // 80DF LSR
A=ROR(A); // 80E1 ROR
Write(2,LSR(Read(2))); // 80E2 LSR
A=ROR(A); // 80E4 ROR
A=LSR(A); // 80E5 LSR
A=LSR(A); // 80E6 LSR
A=LSR(A); // 80E7 LSR
Write(5,A); // 80E8 STA
A=NZ(30); // 80EA LDA
C=true; // 80EC SEC
Add(Read(5)^255); // 80ED SBC
Write(3,A); // 80EF STA
Write(964+X,A); // 80F1 STA
X=NZ(Read(232)); // 80F4 LDX
Y=NZ(Read(18)); // 80F6 LDY
return !N?33025:33018; // 80F8 BPL
}
int B4_80FA(){
A=NZ(Read(7)); // 80FA LDA
A=NZ(A^3); // 80FC EOR
return 33030; // 80FE JMP
}
int B4_8101(){
A=NZ(4); // 8101 LDA
C=true; // 8103 SEC
Add(Read(7)^255); // 8104 SBC
return 33030;
}
int B4_8106(){
A=NZ(A&3); // 8106 AND
C=false; // 8108 CLC
Add(Read(50180+X)); // 8109 ADC
Write(22,A); // 810C STA
A=NZ(0); // 810E LDA
Add(Read(50181+X)); // 8110 ADC
Write(24,A); // 8113 STA
X=NZ(0); // 8115 LDX
Write(31,X); // 8117 STX
Write(1,X); // 8119 STX
return 33051;
}
int B4_811B(){
A=NZ(Read(1152+X)); // 811B LDA
X=NZ(A); // 811E TAX
A=LSR(A); // 811F LSR
A=LSR(A); // 8120 LSR
A=LSR(A); // 8121 LSR
A=LSR(A); // 8122 LSR
A=LSR(A); // 8123 LSR
C=false; // 8124 CLC
Add(Read(24)); // 8125 ADC
Write(23,A); // 8127 STA
A=NZ(X); // 8129 TXA
A=ASL(A); // 812A ASL
A=ASL(A); // 812B ASL
A=ASL(A); // 812C ASL
Y=NZ(A); // 812D TAY
A=NZ(Read(Word(22)+Y)); // 812E LDA
Write(32,A); // 8130 STA
A=NZ(Y); // 8132 TYA
A=NZ(A|4); // 8133 ORA
Y=NZ(A); // 8135 TAY
A=NZ(Read(Word(22)+Y)); // 8136 LDA
Write(33,A); // 8138 STA
Y=NZ(Read(4)); // 813A LDY
X=NZ(Read(31)); // 813C LDX
return !Z?33094:33088; // 813E BNE
}
int B4_8140(){
A=NZ(Read(233)); // 8140 LDA
A=NZ(A&4); // 8142 AND
return !Z?33103:33094; // 8144 BNE
}
int B4_8146(){
A=NZ(Read(32)); // 8146 LDA
Write(965+Y,A); // 8148 STA
Y=NZ(Y +1); // 814B INY
Write(3,NZ(Read(3) -1)); // 814C DEC
X=NZ(X +1); // 814E INX
return 33103;
}
int B4_814F(){
A=NZ(Read(33)); // 814F LDA
Write(965+Y,A); // 8151 STA
Y=NZ(Y +1); // 8154 INY
Write(3,NZ(Read(3) -1)); // 8155 DEC
X=NZ(X +1); // 8157 INX
Write(4,Y); // 8158 STY
Write(31,X); // 815A STX
Compare(X,30); // 815C CPX
return C?33157:33120; // 815E BCS
}
int B4_8160(){
Write(1,NZ(Read(1) +1)); // 8160 INC
X=NZ(Read(1)); // 8162 LDX
A=NZ(Read(3)); // 8164 LDA
return !Z?33051:33128; // 8166 BNE
}
int B4_8168(){
A=NZ(Read(17)); // 8168 LDA
A=NZ(A&252); // 816A AND
Write(965+Y,A); // 816C STA
Y=NZ(Y +1); // 816F INY
A=NZ(Read(16)); // 8170 LDA
A=NZ(A&31); // 8172 AND
Write(965+Y,A); // 8174 STA
Y=NZ(Y +1); // 8177 INY
A=NZ(Read(5)); // 8178 LDA
Write(965+Y,A); // 817A STA
Y=NZ(Y +1); // 817D INY
Write(4,Y); // 817E STY
X=NZ(Read(1)); // 8180 LDX
return 33051; // 8182 JMP
}
int B4_8185(){
Compare(X,31); // 8185 CPX
return !Z?33162:33161; // 8187 BNE
}
int B4_8189(){
Y=NZ(Y -1); // 8189 DEY
return 33162;
}
int B4_818A(){
Write(961,Y); // 818A STY
A=NZ(255); // 818D LDA
Write(965+Y,A); // 818F STA
return 1+PopWord(); // 8192 RTS
}
int B4_8193(){
X=NZ(Read(232)); // 8193 LDX
A=NZ(Read(50211+X)); // 8195 LDA
Y=NZ(A); // 8198 TAY
A=NZ(Read(20)); // 8199 LDA
A=LSR(A); // 819B LSR
A=LSR(A); // 819C LSR
A=LSR(A); // 819D LSR
A=LSR(A); // 819E LSR
C=false; // 819F CLC
Add(Read(50210+X)); // 81A0 ADC
return !C?33190:33189; // 81A3 BCC
}
int B4_81A5(){
Y=NZ(Y +1); // 81A5 INY
return 33190;
}
int B4_81A6(){
Write(21,A); // 81A6 STA
A=NZ(Read(23)); // 81A8 LDA
A=ASL(A); // 81AA ASL
A=ASL(A); // 81AB ASL
A=ASL(A); // 81AC ASL
Add(Read(21)); // 81AD ADC
Write(21,A); // 81AF STA
return !C?33204:33203; // 81B1 BCC
}
int B4_81B3(){
Y=NZ(Y +1); // 81B3 INY
return 33204;
}
int B4_81B4(){
Write(22,Y); // 81B4 STY
A=NZ(Read(19)); // 81B6 LDA
A=LSR(A); // 81B8 LSR
A=LSR(A); // 81B9 LSR
A=LSR(A); // 81BA LSR
A=LSR(A); // 81BB LSR
Write(23,A); // 81BC STA
A=NZ(Read(19)); // 81BE LDA
A=NZ(A&15); // 81C0 AND
A=ASL(A); // 81C2 ASL
A=ASL(A); // 81C3 ASL
A=ASL(A); // 81C4 ASL
Add(Read(176)); // 81C5 ADC
Y=NZ(A); // 81C7 TAY
A=NZ(Read(177)); // 81C8 LDA
Add(0); // 81CA ADC
Write(24,A); // 81CC STA
A=NZ(Read(Word(23)+Y)); // 81CE LDA
X=NZ(A); // 81D0 TAX
A=NZ(Read(34853+X)); // 81D1 LDA
Add(Read(21)); // 81D4 ADC
Write(21,A); // 81D6 STA
A=NZ(Read(34885+X)); // 81D8 LDA
Add(Read(22)); // 81DB ADC
Write(22,A); // 81DD STA
return 1+PopWord(); // 81DF RTS
}
int B4_81E0(){
Write(30,A); // 81E0 STA
Push(129);Push(228);return 33632; // 81E2 JSR
}
int B4_81E5(){
A=NZ(Read(30)); // 81E5 LDA
return N?33263:33257; // 81E7 BMI
}
int B4_81E9(){
Push(129);Push(235);return 33588; // 81E9 JSR
}
int B4_81EC(){
return 33275; // 81EC JMP
}
int B4_81EF(){
A=NZ(Read(235)); // 81EF LDA
A=NZ(A&15); // 81F1 AND
Write(32,A); // 81F3 STA
A=NZ(Read(234)); // 81F5 LDA
A=NZ(A&15); // 81F7 AND
Write(33,A); // 81F9 STA
return 33275;
}
int B4_81FB(){
A=NZ(Read(225)); // 81FB LDA
A=LSR(A); // 81FD LSR
A=LSR(A); // 81FE LSR
A=LSR(A); // 81FF LSR
A=LSR(A); // 8200 LSR
Write(2,A); // 8201 STA
A=NZ(A^7); // 8203 EOR
Add(1); // 8205 ADC
Write(3,A); // 8207 STA
A=NZ(0); // 8209 LDA
Write(29,A); // 820B STA
A=NZ(Read(224)); // 820D LDA
Write(4,A); // 820F STA
A=NZ(Read(33)); // 8211 LDA
A=NZ(A|Read(4)); // 8213 ORA
Write(19,A); // 8215 STA
A=NZ(Read(225)); // 8217 LDA
Write(5,A); // 8219 STA
A=NZ(Read(32)); // 821B LDA
Write(23,A); // 821D STA
A=NZ(A|Read(5)); // 821F ORA
Write(20,A); // 8221 STA
Write(18,LSR(Read(18))); // 8223 LSR
A=NZ(128); // 8225 LDA
Write(6,A); // 8227 STA
return 33321;
}
int B4_8229(){
Push(130);Push(43);return 33397; // 8229 JSR
}
int B4_822C(){
A=ASL(A); // 822C ASL
return C?33396:33327; // 822D BCS
}
int B4_822F(){
A=NZ(Read(6)); // 822F LDA
return !N?33352:33331; // 8231 BPL
}
int B4_8233(){
Write(6,LSR(Read(6))); // 8233 LSR
A=NZ(Read(233)); // 8235 LDA
A=NZ(A&4); // 8237 AND
return Z?33352:33339; // 8239 BEQ
}
int B4_823B(){
X=NZ(15); // 823B LDX
A=NZ(Read(30)); // 823D LDA
return !N?33347:33345; // 823F BPL
}
int B4_8241(){
X=NZ(0); // 8241 LDX
return 33347;
}
int B4_8243(){
A=NZ(Read(0)); // 8243 LDA
Write(1152+X,A); // 8245 STA
return 33352;
}
int B4_8248(){
A=NZ(Read(16)); // 8248 LDA
A=NZ(A&224); // 824A AND
Write(16,A); // 824C STA
A=NZ(Read(17)); // 824E LDA
A=NZ(A^4); // 8250 EOR
Write(17,A); // 8252 STA
A=NZ(Read(4)); // 8254 LDA
C=false; // 8256 CLC
Add(16); // 8257 ADC
Write(4,A); // 8259 STA
A=NZ(Read(19)); // 825B LDA
A=NZ(A&15); // 825D AND
A=NZ(A|Read(4)); // 825F ORA
Write(19,A); // 8261 STA
A=NZ(Read(20)); // 8263 LDA
A=NZ(A&15); // 8265 AND
Write(23,A); // 8267 STA
Write(20,A); // 8269 STA
A=NZ(8); // 826B LDA
Write(3,A); // 826D STA
Write(18,LSR(Read(18))); // 826F LSR
return 33321; // 8271 JMP
}
int B4_8274(){
return 1+PopWord(); // 8274 RTS
}
int B4_8275(){
Push(130);Push(119);return 33171; // 8275 JSR
}
int B4_8278(){
X=NZ(Read(232)); // 8278 LDX
A=NZ(Read(50180+X)); // 827A LDA
Write(25,A); // 827D STA
A=NZ(Read(50181+X)); // 827F LDA
Write(26,A); // 8282 STA
X=NZ(Read(769)); // 8284 LDX
A=NZ(Read(17)); // 8287 LDA
Write(770+X,A); // 8289 STA
X=NZ(X +1); // 828C INX
A=NZ(Read(16)); // 828D LDA
Write(770+X,A); // 828F STA
X=NZ(X +1); // 8292 INX
X=NZ(X +1); // 8293 INX
Write(7,X); // 8294 STX
Y=NZ(0); // 8296 LDY
A=NZ(Read(Word(21)+Y)); // 8298 LDA
Write(0,A); // 829A STA
Write(23,Y); // 829C STY
Write(37,Y); // 829E STY
return 33440;
}
int B4_82A0(){
A=NZ(Read(Word(21)+Y)); // 82A0 LDA
Write(1,A); // 82A2 STA
X=NZ(0); // 82A4 LDX
Write(33,X); // 82A6 STX
A=ASL(A); // 82A8 ASL
Write(33,ROL(Read(33))); // 82A9 ROL
A=ASL(A); // 82AB ASL
Write(33,ROL(Read(33))); // 82AC ROL
A=ASL(A); // 82AE ASL
Write(33,ROL(Read(33))); // 82AF ROL
C=false; // 82B1 CLC
Add(Read(25)); // 82B2 ADC
Write(27,A); // 82B4 STA
A=NZ(Read(33)); // 82B6 LDA
Add(Read(26)); // 82B8 ADC
Write(28,A); // 82BA STA
A=NZ(Read(30)); // 82BC LDA
return N?33478:33472; // 82BE BMI
}
int B4_82C0(){
A=NZ(Read(38)); // 82C0 LDA
return !N?33493:33476; // 82C2 BPL
}
int B4_82C4(){
return N?33482:33478; // 82C4 BMI
}
int B4_82C6(){
A=NZ(Read(38)); // 82C6 LDA
return N?33493:33482; // 82C8 BMI
}
int B4_82CA(){
A=NZ(Read(27)); // 82CA LDA
C=false; // 82CC CLC
Add(4); // 82CD ADC
Write(27,A); // 82CF STA
return !C?33493:33491; // 82D1 BCC
}
int B4_82D3(){
Write(28,NZ(Read(28) +1)); // 82D3 INC
return 33493;
}
int B4_82D5(){
X=NZ(Read(7)); // 82D5 LDX
A=NZ(0); // 82D7 LDA
Y=NZ(Read(23)); // 82D9 LDY
return !Z?33523:33501; // 82DB BNE
}
int B4_82DD(){
Y=NZ(Read(6)); // 82DD LDY
return !N?33523:33505; // 82DF BPL
}
int B4_82E1(){
A=NZ(Read(233)); // 82E1 LDA
A=LSR(A); // 82E3 LSR
A=LSR(A); // 82E4 LSR
A=LSR(A); // 82E5 LSR
A=NZ(A&3); // 82E6 AND
return Z?33523:33514; // 82E8 BEQ
}
int B4_82EA(){
Write(32,A); // 82EA STA
A=NZ(4); // 82EC LDA
C=true; // 82EE SEC
Add(Read(32)^255); // 82EF SBC
A=NZ(A&3); // 82F1 AND
return 33523;
}
int B4_82F3(){
Y=NZ(A); // 82F3 TAY
return 33524;
}
int B4_82F4(){
A=NZ(Read(Word(27)+Y)); // 82F4 LDA
Write(770+X,A); // 82F6 STA
X=NZ(X +1); // 82F9 INX
Y=NZ(Y +1); // 82FA INY
Write(37,NZ(Read(37) +1)); // 82FB INC
Write(29,NZ(Read(29) +1)); // 82FD INC
A=NZ(Read(29)); // 82FF LDA
Compare(A,40); // 8301 CMP
return !C?33549:33541; // 8303 BCC
}
int B4_8305(){
Write(7,X); // 8305 STX
Push(131);Push(9);return 33566; // 8307 JSR
}
int B4_830A(){
A=NZ(128); // 830A LDA
return 1+PopWord(); // 830C RTS
}
int B4_830D(){
Compare(Y,4); // 830D CPY
return !Z?33524:33553; // 830F BNE
}
int B4_8311(){
Write(7,X); // 8311 STX
Write(23,NZ(Read(23) +1)); // 8313 INC
Y=NZ(Read(23)); // 8315 LDY
Compare(Y,Read(3)); // 8317 CPY
return Z?33566:33563; // 8319 BEQ
}
int B4_831B(){
return 33440; // 831B JMP
}
int B4_831E(){
A=NZ(Read(37)); // 831E LDA
X=NZ(Read(769)); // 8320 LDX
X=NZ(X +1); // 8323 INX
X=NZ(X +1); // 8324 INX
Write(770+X,A); // 8325 STA
X=NZ(Read(7)); // 8328 LDX
Write(769,X); // 832A STX
A=NZ(255); // 832D LDA
Write(770+X,A); // 832F STA
A=LSR(A); // 8332 LSR
return 1+PopWord(); // 8333 RTS
}
int B4_8334(){
A=NZ(Read(235)); // 8334 LDA
A=NZ(A&15); // 8336 AND
Write(32,A); // 8338 STA
A=NZ(Read(233)); // 833A LDA
A=NZ(A&4); // 833C AND
return !Z?33611:33600; // 833E BNE
}
int B4_8340(){
A=NZ(Read(32)); // 8340 LDA
C=true; // 8342 SEC
Add(1^255); // 8343 SBC
return !N?33609:33607; // 8345 BPL
}
int B4_8347(){
A=NZ(14); // 8347 LDA
return 33609;
}
int B4_8349(){
Write(32,A); // 8349 STA
return 33611;
}
int B4_834B(){
A=NZ(Read(234)); // 834B LDA
A=NZ(A&15); // 834D AND
Write(33,A); // 834F STA
A=NZ(Read(235)); // 8351 LDA
A=NZ(A&15); // 8353 AND
return !Z?33629:33623; // 8355 BNE
}
int B4_8357(){
A=NZ(Read(233)); // 8357 LDA
A=NZ(A&4); // 8359 AND
return Z?33631:33629; // 835B BEQ
}
int B4_835D(){
Write(33,NZ(Read(33) +1)); // 835D INC
return 33631;
}
int B4_835F(){
return 1+PopWord(); // 835F RTS
}
int B4_8360(){
C=true; // 8360 SEC
A=NZ(Read(233)); // 8361 LDA
A=NZ(A&4); // 8363 AND
return Z?33640:33639; // 8365 BEQ
}
int B4_8367(){
C=false; // 8367 CLC
return 33640;
}
int B4_8368(){
Write(38,ROR(Read(38))); // 8368 ROR
X=NZ(32); // 836A LDX
A=NZ(Read(234)); // 836C LDA
A=NZ(A&16); // 836E AND
return Z?33652:33650; // 8370 BEQ
}
int B4_8372(){
X=NZ(36); // 8372 LDX
return 33652;
}
int B4_8374(){
Write(17,X); // 8374 STX
A=NZ(0); // 8376 LDA
Write(16,A); // 8378 STA
Write(33,A); // 837A STA
A=NZ(Read(235)); // 837C LDA
A=NZ(A&15); // 837E AND
Write(36,A); // 8380 STA
A=ASL(A); // 8382 ASL
A=ASL(A); // 8383 ASL
A=ASL(A); // 8384 ASL
A=ASL(A); // 8385 ASL
A=ASL(A); // 8386 ASL
Write(33,ROL(Read(33))); // 8387 ROL
A=ASL(A); // 8389 ASL
Write(33,ROL(Read(33))); // 838A ROL
C=false; // 838C CLC
Add(Read(16)); // 838D ADC
Write(16,A); // 838F STA
A=NZ(Read(33)); // 8391 LDA
Add(Read(17)); // 8393 ADC
Write(17,A); // 8395 STA
A=NZ(Read(38)); // 8397 LDA
return N?33702:33691; // 8399 BMI
}
int B4_839B(){
A=NZ(Read(16)); // 839B LDA
C=false; // 839D CLC
Add(32); // 839E ADC
Write(16,A); // 83A0 STA
return !C?33702:33700; // 83A2 BCC
}
int B4_83A4(){
Write(17,NZ(Read(17) +1)); // 83A4 INC
return 33702;
}
int B4_83A6(){
A=NZ(Read(30)); // 83A6 LDA
return N?33741:33706; // 83A8 BMI
}
int B4_83AA(){
A=NZ(Read(36)); // 83AA LDA
return !Z?33726:33710; // 83AC BNE
}
int B4_83AE(){
A=NZ(Read(38)); // 83AE LDA
return !N?33726:33714; // 83B0 BPL
}
int B4_83B2(){
X=NZ(160); // 83B2 LDX
Write(16,X); // 83B4 STX
A=NZ(Read(17)); // 83B6 LDA
A=NZ(A|3); // 83B8 ORA
Write(17,A); // 83BA STA
return !Z?33741:33726; // 83BC BNE
}
int B4_83BE(){
X=NZ(32); // 83BE LDX
Write(2,X); // 83C0 STX
A=NZ(Read(16)); // 83C2 LDA
C=true; // 83C4 SEC
Add(Read(2)^255); // 83C5 SBC
Write(16,A); // 83C7 STA
return C?33741:33739; // 83C9 BCS
}
int B4_83CB(){
Write(17,NZ(Read(17) -1)); // 83CB DEC
return 33741;
}
int B4_83CD(){
A=NZ(Read(235)); // 83CD LDA
A=NZ(A&240); // 83CF AND
A=LSR(A); // 83D1 LSR
A=LSR(A); // 83D2 LSR
C=false; // 83D3 CLC
Add(Read(16)); // 83D4 ADC
Write(16,A); // 83D6 STA
return !C?33756:33754; // 83D8 BCC
}
int B4_83DA(){
Write(17,NZ(Read(17) +1)); // 83DA INC
return 33756;
}
int B4_83DC(){
A=NZ(Read(233)); // 83DC LDA
A=LSR(A); // 83DE LSR
A=LSR(A); // 83DF LSR
A=LSR(A); // 83E0 LSR
A=NZ(A&3); // 83E1 AND
return Z?33774:33765; // 83E3 BEQ
}
int B4_83E5(){
Write(32,A); // 83E5 STA
A=NZ(4); // 83E7 LDA
C=true; // 83E9 SEC
Add(Read(32)^255); // 83EA SBC
A=NZ(A&3); // 83EC AND
return 33774;
}
int B4_83EE(){
C=false; // 83EE CLC
Add(Read(16)); // 83EF ADC
Write(16,A); // 83F1 STA
return !C?33783:33781; // 83F3 BCC
}
int B4_83F5(){
Write(17,NZ(Read(17) +1)); // 83F5 INC
return 33783;
}
int B4_83F7(){
A=NZ(Read(234)); // 83F7 LDA
A=NZ(A&240); // 83F9 AND
return !Z?33795:33789; // 83FB BNE
}
int B4_83FD(){
A=NZ(Read(235)); // 83FD LDA
A=NZ(A&240); // 83FF AND
return Z?33828:33795; // 8401 BEQ
}
int B4_8403(){
A=NZ(Read(235)); // 8403 LDA
Compare(A,16); // 8405 CMP
return C?33817:33801; // 8407 BCS
}
int B4_8409(){
A=NZ(Read(16)); // 8409 LDA
C=false; // 840B CLC
Add(28); // 840C ADC
Write(16,A); // 840E STA
A=NZ(Read(17)); // 8410 LDA
Add(0); // 8412 ADC
A=NZ(A^4); // 8414 EOR
Write(17,A); // 8416 STA
return 1+PopWord(); // 8418 RTS
}
int B4_8419(){
A=NZ(Read(16)); // 8419 LDA
C=true; // 841B SEC
Add(4^255); // 841C SBC
Write(16,A); // 841E STA
return C?33828:33826; // 8420 BCS
}
int B4_8422(){
Write(17,NZ(Read(17) -1)); // 8422 DEC
return 33828;
}
int B4_8424(){
return 1+PopWord(); // 8424 RTS
}
int B4_8425(){
Write(16,A); // 8425 STA
X=NZ(Read(34)); // 8427 LDX
Write(17,X); // 8429 STX
Y=NZ(A); // 842B TAY
A=NZ(A&3); // 842C AND
return Z?33880:33840; // 842E BEQ
}
int B4_8430(){
A=NZ(X); // 8430 TXA
A=NZ(A^4); // 8431 EOR
Write(34,A); // 8433 STA
A=NZ(Y); // 8435 TYA
A=NZ(A&1); // 8436 AND
return Z?33860:33850; // 8438 BEQ
}
int B4_843A(){
A=NZ(Read(34)); // 843A LDA
A=NZ(A&4); // 843C AND
return Z?33880:33856; // 843E BEQ
}
int B4_8440(){
A=NZ(0); // 8440 LDA
return Z?33868:33860; // 8442 BEQ
}
int B4_8444(){
A=NZ(Read(34)); // 8444 LDA
A=NZ(A&4); // 8446 AND
return !Z?33880:33866; // 8448 BNE
}
int B4_844A(){
A=NZ(1); // 844A LDA
return 33868;
}
int B4_844C(){
Push(132);Push(78);return 33978; // 844C JSR
}
int B4_844F(){
Compare(A,255); // 844F CMP
return !Z?33879:33875; // 8451 BNE
}
int B4_8453(){
A=NZ(Read(17)); // 8453 LDA
Write(34,A); // 8455 STA
return 33879;
}
int B4_8457(){
return 1+PopWord(); // 8457 RTS
}
int B4_8458(){
A=NZ(Read(16)); // 8458 LDA
A=NZ(A&4); // 845A AND
return Z?33931:33886; // 845C BEQ
}
int B4_845E(){
A=NZ(Read(16)); // 845E LDA
A=NZ(A&16); // 8460 AND
return !Z?33916:33892; // 8462 BNE
}
int B4_8464(){
A=NZ(Read(34)); // 8464 LDA
A=NZ(A&3); // 8466 AND
return !Z?33928:33898; // 8468 BNE
}
int B4_846A(){
A=NZ(1); // 846A LDA
return 33900;
}
int B4_846C(){
Write(34,A); // 846C STA
A=NZ(2); // 846E LDA
Push(132);Push(114);return 33978; // 8470 JSR
}
int B4_8473(){
Compare(A,255); // 8473 CMP
return !Z?33915:33911; // 8475 BNE
}
int B4_8477(){
A=NZ(Read(17)); // 8477 LDA
Write(34,A); // 8479 STA
return 33915;
}
int B4_847B(){
return 1+PopWord(); // 847B RTS
}
int B4_847C(){
A=NZ(Read(34)); // 847C LDA
A=NZ(A&3); // 847E AND
Compare(A,3); // 8480 CMP
return !Z?33928:33924; // 8482 BNE
}
int B4_8484(){
A=NZ(0); // 8484 LDA
return Z?33900:33928; // 8486 BEQ
}
int B4_8488(){
Write(34,NZ(Read(34) +1)); // 8488 INC
return 1+PopWord(); // 848A RTS
}
int B4_848B(){
A=NZ(Read(16)); // 848B LDA
A=NZ(A&8); // 848D AND
return Z?33977:33937; // 848F BEQ
}
int B4_8491(){
A=NZ(Read(16)); // 8491 LDA
A=NZ(A&16); // 8493 AND
return !Z?33955:33943; // 8495 BNE
}
int B4_8497(){
A=NZ(Read(34)); // 8497 LDA
A=NZ(A&3); // 8499 AND
Compare(A,1); // 849B CMP
return !Z?33975:33951; // 849D BNE
}
int B4_849F(){
A=NZ(0); // 849F LDA
return Z?33963:33955; // 84A1 BEQ
}
int B4_84A3(){
A=NZ(Read(34)); // 84A3 LDA
A=NZ(A&3); // 84A5 AND
return !Z?33975:33961; // 84A7 BNE
}
int B4_84A9(){
A=NZ(3); // 84A9 LDA
return 33963;
}
int B4_84AB(){
Write(34,A); // 84AB STA
A=NZ(3); // 84AD LDA
Push(132);Push(177);return 33978; // 84AF JSR
}
int B4_84B2(){
Compare(A,255); // 84B2 CMP
return Z?33911:33974; // 84B4 BEQ
}
int B4_84B6(){
return 1+PopWord(); // 84B6 RTS
}
int B4_84B7(){
Write(34,NZ(Read(34) -1)); // 84B7 DEC
return 33977;
}
int B4_84B9(){
return 1+PopWord(); // 84B9 RTS
}
int B4_84BA(){
Push(132);Push(188);return 50568; // 84BA JSR
}
int B4_84C5(){
A=NZ(Read(33)); // 84C5 LDA
A=NZ(A&15); // 84C7 AND
return !Z?34004:33995; // 84C9 BNE
}
int B4_84CB(){
A=NZ(Read(33)); // 84CB LDA
A=NZ(A|14); // 84CD ORA
Write(33,A); // 84CF STA
Write(32,NZ(Read(32) -1)); // 84D1 DEC
return 1+PopWord(); // 84D3 RTS
}
int B4_84D4(){
Write(33,NZ(Read(33) -1)); // 84D4 DEC
return 1+PopWord(); // 84D6 RTS
}
int B4_84D7(){
A=NZ(Read(33)); // 84D7 LDA
A=NZ(A&15); // 84D9 AND
Compare(A,14); // 84DB CMP
return !Z?34024:34015; // 84DD BNE
}
int B4_84DF(){
A=NZ(Read(33)); // 84DF LDA
A=NZ(A&240); // 84E1 AND
Write(33,A); // 84E3 STA
Write(32,NZ(Read(32) +1)); // 84E5 INC
return 1+PopWord(); // 84E7 RTS
}
int B4_84E8(){
Write(33,NZ(Read(33) +1)); // 84E8 INC
return 1+PopWord(); // 84EA RTS
}
int B4_84EB(){
A=NZ(Read(33)); // 84EB LDA
A=NZ(A&240); // 84ED AND
Compare(A,16); // 84EF CMP
return C?34064:34035; // 84F1 BCS
}
int B4_84F3(){
A=NZ(112); // 84F3 LDA
A=NZ(A|Read(33)); // 84F5 ORA
Write(33,A); // 84F7 STA
A=NZ(Read(32)); // 84F9 LDA
A=NZ(A&240); // 84FB AND
Compare(A,16); // 84FD CMP
return C?34058:34049; // 84FF BCS
}
int B4_8501(){
A=NZ(Read(33)); // 8501 LDA
A=NZ(A&15); // 8503 AND
Write(33,A); // 8505 STA
return 34096; // 8507 JMP
}
int B4_850A(){
A=NZ(Read(32)); // 850A LDA
X=NZ(0); // 850C LDX
return Z?34068:34064; // 850E BEQ
}
int B4_8510(){
A=NZ(Read(33)); // 8510 LDA
X=NZ(1); // 8512 LDX
return 34068;
}
int B4_8514(){
C=true; // 8514 SEC
Add(16^255); // 8515 SBC
Write((32+X)&255,A); // 8517 STA
return 1+PopWord(); // 8519 RTS
}
int B4_851A(){
A=NZ(Read(33)); // 851A LDA
C=false; // 851C CLC
Add(16); // 851D ADC
Write(33,A); // 851F STA
return !N?34098:34083; // 8521 BPL
}
int B4_8523(){
A=NZ(A&15); // 8523 AND
Write(33,A); // 8525 STA
A=NZ(Read(32)); // 8527 LDA
C=false; // 8529 CLC
Add(16); // 852A ADC
Write(32,A); // 852C STA
return !N?34098:34096; // 852E BPL
}
int B4_8530(){
A=NZ(255); // 8530 LDA
return 34098;
}
int B4_8532(){
return 1+PopWord(); // 8532 RTS
}
int B4_8533(){
Write(29,A); // 8533 STA
A=NZ(20); // 8535 LDA
X=NZ(Read(179)); // 8537 LDX
Push(133);Push(59);return 49161; // 8539 JSR
}
int B4_853C(){
X=NZ(Read(232)); // 853C LDX
A=NZ(Read(234)); // 853E LDA
A=NZ(A&15); // 8540 AND
Write(33,A); // 8542 STA
A=NZ(Read(235)); // 8544 LDA
A=NZ(A&15); // 8546 AND
Write(32,A); // 8548 STA
X=NZ(Read(29)); // 854A LDX
X=NZ(X -1); // 854C DEX
return Z?34136:34127; // 854D BEQ
}
int B4_854F(){
X=NZ(X -1); // 854F DEX
return Z?34133:34130; // 8550 BEQ
}
int B4_8552(){
return 34338; // 8552 JMP
}
int B4_8555(){
Push(133);Push(87);return 33588; // 8555 JSR
}
int B4_8558(){
A=NZ(Read(224)); // 8558 LDA
A=NZ(A&240); // 855A AND
A=NZ(A|Read(33)); // 855C ORA
Write(33,A); // 855E STA
A=NZ(Read(225)); // 8560 LDA
A=NZ(A&240); // 8562 AND
A=NZ(A|Read(32)); // 8564 ORA
Write(32,A); // 8566 STA
A=NZ(0); // 8568 LDA
Write(18,A); // 856A STA
A=NZ(Read(769)); // 856C LDA
Write(22,A); // 856F STA
return 34161;
}
int B4_8571(){
Push(133);Push(115);return 34610; // 8571 JSR
}
int B4_8574(){
A=NZ(8); // 8574 LDA
C=true; // 8576 SEC
Add(Read(1)^255); // 8577 SBC
Write(2,A); // 8579 STA
X=NZ(Read(22)); // 857B LDX
A=NZ(Read(33)); // 857D LDA
A=NZ(A&16); // 857F AND
A=LSR(A); // 8581 LSR
A=LSR(A); // 8582 LSR
A=NZ(A|35); // 8583 ORA
Write(21,A); // 8585 STA
Write(770+X,A); // 8587 STA
A=NZ(192); // 858A LDA
C=false; // 858C CLC
Add(Read(36)); // 858D ADC
Write(20,A); // 858F STA
X=NZ(X +1); // 8591 INX
Write(770+X,A); // 8592 STA
X=NZ(X +1); // 8595 INX
X=NZ(X +1); // 8596 INX
Y=NZ(0); // 8597 LDY
return 34201;
}
int B4_8599(){
A=NZ(Read(Word(25)+Y)); // 8599 LDA
Write(36,A); // 859B STA
A=NZ(Read(Word(16)+Y)); // 859D LDA
Write(37,A); // 859F STA
A=NZ(Read(29)); // 85A1 LDA
Compare(A,1); // 85A3 CMP
return !Z?34239:34215; // 85A5 BNE
}
int B4_85A7(){
A=NZ(Read(32)); // 85A7 LDA
A=NZ(A&1); // 85A9 AND
return !Z?34226:34221; // 85AB BNE
}
int B4_85AD(){
A=NZ(Read(36)); // 85AD LDA
return 34256; // 85AF JMP
}
int B4_85B2(){
A=NZ(Read(36)); // 85B2 LDA
A=NZ(A&240); // 85B4 AND
Write(36,A); // 85B6 STA
A=NZ(Read(37)); // 85B8 LDA
A=NZ(A&15); // 85BA AND
return 34254; // 85BC JMP
}
int B4_85BF(){
A=NZ(Read(32)); // 85BF LDA
A=LSR(A); // 85C1 LSR
A=NZ(Read(36)); // 85C2 LDA
return C?34256:34246; // 85C4 BCS
}
int B4_85C6(){
A=NZ(A&15); // 85C6 AND
Write(36,A); // 85C8 STA
A=NZ(Read(37)); // 85CA LDA
A=NZ(A&240); // 85CC AND
return 34254;
}
int B4_85CE(){
A=NZ(A|Read(36)); // 85CE ORA
return 34256;
}
int B4_85D0(){
Write(770+X,A); // 85D0 STA
X=NZ(X +1); // 85D3 INX
Y=NZ(Y +1); // 85D4 INY
Write(18,NZ(Read(18) +1)); // 85D5 INC
A=NZ(Read(18)); // 85D7 LDA
Compare(A,10); // 85D9 CMP
return Z?34314:34269; // 85DB BEQ
}
int B4_85DD(){
Write(2,NZ(Read(2) -1)); // 85DD DEC
return !Z?34201:34273; // 85DF BNE
}
int B4_85E1(){
Write(22,X); // 85E1 STX
X=NZ(Read(769)); // 85E3 LDX
A=NZ(Y); // 85E6 TYA
X=NZ(X +1); // 85E7 INX
X=NZ(X +1); // 85E8 INX
Write(770+X,A); // 85E9 STA
A=NZ(255); // 85EC LDA
X=NZ(Read(22)); // 85EE LDX
Write(770+X,A); // 85F0 STA
Write(769,X); // 85F3 STX
A=NZ(Read(32)); // 85F6 LDA
A=NZ(A&15); // 85F8 AND
Write(32,A); // 85FA STA
A=NZ(Read(33)); // 85FC LDA
C=false; // 85FE CLC
Add(16); // 85FF ADC
Write(33,A); // 8601 STA
A=NZ(0); // 8603 LDA
Write(20,A); // 8605 STA
return 34161; // 8607 JMP
}
int B4_860A(){
Write(22,X); // 860A STX
X=NZ(Read(769)); // 860C LDX
A=NZ(Y); // 860F TYA
X=NZ(X +1); // 8610 INX
X=NZ(X +1); // 8611 INX
Write(770+X,A); // 8612 STA
A=NZ(255); // 8615 LDA
X=NZ(Read(22)); // 8617 LDX
Write(770+X,A); // 8619 STA
Write(769,X); // 861C STX
return 34602; // 861F JMP
}
int B4_8622(){
A=NZ(Read(29)); // 8622 LDA
return !N?34361:34342; // 8624 BPL
}
int B4_8626(){
A=NZ(Read(227)); // 8626 LDA
A=NZ(A&240); // 8628 AND
A=NZ(A|Read(32)); // 862A ORA
Write(32,A); // 862C STA
A=NZ(Read(226)); // 862E LDA
A=NZ(A&240); // 8630 AND
A=NZ(A|Read(33)); // 8632 ORA
Write(33,A); // 8634 STA
return 34377; // 8636 JMP
}
int B4_8639(){
A=NZ(Read(225)); // 8639 LDA
A=NZ(A&240); // 863B AND
A=NZ(A|Read(32)); // 863D ORA
Write(32,A); // 863F STA
A=NZ(Read(224)); // 8641 LDA
A=NZ(A&240); // 8643 AND
A=NZ(A|Read(33)); // 8645 ORA
Write(33,A); // 8647 STA
return 34377;
}
int B4_8649(){
Push(134);Push(75);return 34610; // 8649 JSR
}
int B4_864C(){
A=NZ(Read(235)); // 864C LDA
A=NZ(A&15); // 864E AND
return !Z?34395:34386; // 8650 BNE
}
int B4_8652(){
X=NZ(1); // 8652 LDX
A=NZ(8); // 8654 LDA
Write(37,A); // 8656 STA
return 34438; // 8658 JMP
}
int B4_865B(){
A=LSR(A); // 865B LSR
C=false; // 865C CLC
Add(1); // 865D ADC
Write(36,A); // 865F STA
X=NZ(8); // 8661 LDX
A=NZ(Read(235)); // 8663 LDA
A=NZ(A&15); // 8665 AND
Compare(A,14); // 8667 CMP
return !Z?34413:34411; // 8669 BNE
}
int B4_866B(){
X=NZ(9); // 866B LDX
return 34413;
}
int B4_866D(){
Write(37,X); // 866D STX
X=NZ(0); // 866F LDX
Y=NZ(0); // 8671 LDY
return 34419;
}
int B4_8673(){
A=NZ(Read(Word(16)+Y)); // 8673 LDA
Write(1120+X,A); // 8675 STA
X=NZ(X +1); // 8678 INX
A=NZ(Y); // 8679 TYA
C=false; // 867A CLC
Add(8); // 867B ADC
Y=NZ(A); // 867D TAY
Write(36,NZ(Read(36) -1)); // 867E DEC
return !Z?34419:34434; // 8680 BNE
}
int B4_8682(){
Compare(X,Read(37)); // 8682 CPX
return Z?34486:34438; // 8684 BEQ
}
int B4_8686(){
A=NZ(Read(25)); // 8686 LDA
Write(16,A); // 8688 STA
A=NZ(Read(26)); // 868A LDA
Write(17,A); // 868C STA
Y=NZ(0); // 868E LDY
X=NZ(X -1); // 8690 DEX
A=NZ(Read(235)); // 8691 LDA
A=NZ(A&1); // 8693 AND
return Z?34474:34455; // 8695 BEQ
}
int B4_8697(){
A=NZ(Read(Word(16)+Y)); // 8697 LDA
A=NZ(A&240); // 8699 AND
Write(22,A); // 869B STA
A=NZ(Read(1120+X)); // 869D LDA
A=NZ(A&15); // 86A0 AND
A=NZ(A|Read(22)); // 86A2 ORA
Write(1120+X,A); // 86A4 STA
X=NZ(X +1); // 86A7 INX
Y=NZ(8); // 86A8 LDY
return 34474;
}
int B4_86AA(){
Write(22,X); // 86AA STX
A=NZ(Read(37)); // 86AC LDA
C=true; // 86AE SEC
Add(Read(22)^255); // 86AF SBC
Write(36,A); // 86B1 STA
return 34419; // 86B3 JMP
}
int B4_86B6(){
A=NZ(Read(29)); // 86B6 LDA
return !N?34501:34490; // 86B8 BPL
}
int B4_86BA(){
A=NZ(Read(226)); // 86BA LDA
Write(17,A); // 86BC STA
A=NZ(Read(227)); // 86BE LDA
Write(16,A); // 86C0 STA
return 34509; // 86C2 JMP
}
int B4_86C5(){
A=NZ(Read(224)); // 86C5 LDA
Write(17,A); // 86C7 STA
A=NZ(Read(225)); // 86C9 LDA
Write(16,A); // 86CB STA
return 34509;
}
int B4_86CD(){
A=NZ(Read(17)); // 86CD LDA
X=NZ(35); // 86CF LDX
A=NZ(A&16); // 86D1 AND
return Z?34519:34517; // 86D3 BEQ
}
int B4_86D5(){
X=NZ(39); // 86D5 LDX
return 34519;
}
int B4_86D7(){
Write(17,X); // 86D7 STX
A=NZ(Read(16)); // 86D9 LDA
A=LSR(A); // 86DB LSR
A=LSR(A); // 86DC LSR
A=LSR(A); // 86DD LSR
A=LSR(A); // 86DE LSR
C=false; // 86DF CLC
Add(192); // 86E0 ADC
Write(16,A); // 86E2 STA
A=NZ(16); // 86E4 LDA
Write(36,A); // 86E6 STA
Y=NZ(0); // 86E8 LDY
Write(38,Y); // 86EA STY
X=NZ(Read(961)); // 86EC LDX
return 34543;
}
int B4_86EF(){
A=NZ(Read(17)); // 86EF LDA
Write(962+X,A); // 86F1 STA
X=NZ(X +1); // 86F4 INX
A=NZ(Read(16)); // 86F5 LDA
Write(962+X,A); // 86F7 STA
X=NZ(X +1); // 86FA INX
A=NZ(2); // 86FB LDA
Write(962+X,A); // 86FD STA
X=NZ(X +1); // 8700 INX
Y=NZ(Read(38)); // 8701 LDY
A=NZ(Read(1120+Y)); // 8703 LDA
Write(962+X,A); // 8706 STA
X=NZ(X +1); // 8709 INX
A=NZ(Read(1124+Y)); // 870A LDA
Write(962+X,A); // 870D STA
X=NZ(X +1); // 8710 INX
Write(38,NZ(Read(38) +1)); // 8711 INC
A=NZ(Read(16)); // 8713 LDA
C=false; // 8715 CLC
Add(8); // 8716 ADC
Write(16,A); // 8718 STA
return !C?34590:34588; // 871A BCC
}
int B4_871C(){
Write(17,NZ(Read(17) +1)); // 871C INC
return 34590;
}
int B4_871E(){
Write(36,ROL(Read(36))); // 871E ROL
return !C?34543:34594; // 8720 BCC
}
int B4_8722(){
A=NZ(255); // 8722 LDA
Write(962+X,A); // 8724 STA
Write(961,X); // 8727 STX
return 34602;
}
int B4_872A(){
A=NZ(20); // 872A LDA
X=NZ(Read(178)); // 872C LDX
Push(135);Push(48);return 49161; // 872E JSR
}
int B4_8731(){
return 1+PopWord(); // 8731 RTS
}
int B4_8732(){
A=NZ(Read(33)); // 8732 LDA
A=LSR(A); // 8734 LSR
A=LSR(A); // 8735 LSR
A=LSR(A); // 8736 LSR
A=LSR(A); // 8737 LSR
Write(0,A); // 8738 STA
A=NZ(Read(33)); // 873A LDA
A=NZ(A&15); // 873C AND
A=ASL(A); // 873E ASL
A=ASL(A); // 873F ASL
A=ASL(A); // 8740 ASL
Add(Read(0)); // 8741 ADC
Y=NZ(A); // 8743 TAY
A=NZ(Read(Word(176)+Y)); // 8744 LDA
Write(23,A); // 8746 STA
A=NZ(Read(29)); // 8748 LDA
Compare(A,1); // 874A CMP
return !Z?34695:34638; // 874C BNE
}
int B4_874E(){
A=NZ(Read(32)); // 874E LDA
C=true; // 8750 SEC
Add(1^255); // 8751 SBC
Write(34,A); // 8753 STA
A=NZ(A&15); // 8755 AND
Compare(A,15); // 8757 CMP
return !Z?34664:34651; // 8759 BNE
}
int B4_875B(){
A=NZ(Read(32)); // 875B LDA
A=NZ(A&240); // 875D AND
A=NZ(A|14); // 875F ORA
Write(34,A); // 8761 STA
A=NZ(Read(33)); // 8763 LDA
return 34669; // 8765 JMP
}
int B4_8768(){
A=NZ(Read(33)); // 8768 LDA
C=false; // 876A CLC
Add(1); // 876B ADC
return 34669;
}
int B4_876D(){
Write(35,A); // 876D STA
A=NZ(A&15); // 876F AND
A=ASL(A); // 8771 ASL
A=ASL(A); // 8772 ASL
A=ASL(A); // 8773 ASL
Write(0,A); // 8774 STA
A=NZ(Read(35)); // 8776 LDA
A=LSR(A); // 8778 LSR
A=LSR(A); // 8779 LSR
A=LSR(A); // 877A LSR
A=LSR(A); // 877B LSR
C=false; // 877C CLC
Add(Read(0)); // 877D ADC
Y=NZ(A); // 877F TAY
A=NZ(Read(Word(176)+Y)); // 8780 LDA
Write(24,A); // 8782 STA
return 34756; // 8784 JMP
}
int B4_8787(){
Compare(A,2); // 8787 CMP
return !Z?34731:34699; // 8789 BNE
}
int B4_878B(){
A=NZ(Read(32)); // 878B LDA
C=false; // 878D CLC
Add(1); // 878E ADC
Write(34,A); // 8790 STA
A=NZ(A&15); // 8792 AND
Compare(A,15); // 8794 CMP
return Z?34720:34712; // 8796 BEQ
}
int B4_8798(){
A=NZ(Read(33)); // 8798 LDA
C=true; // 879A SEC
Add(1^255); // 879B SBC
return 34669; // 879D JMP
}
int B4_87A0(){
A=NZ(Read(32)); // 87A0 LDA
A=NZ(A&240); // 87A2 AND
Write(34,A); // 87A4 STA
A=NZ(Read(33)); // 87A6 LDA
return 34669; // 87A8 JMP
}
int B4_87AB(){
A=NZ(Read(32)); // 87AB LDA
A=NZ(A&240); // 87AD AND
Write(34,A); // 87AF STA
A=NZ(Read(32)); // 87B1 LDA
A=NZ(A&15); // 87B3 AND
return Z?34751:34743; // 87B5 BEQ
}
int B4_87B7(){
A=NZ(Read(33)); // 87B7 LDA
C=false; // 87B9 CLC
Add(1); // 87BA ADC
return 34669; // 87BC JMP
}
int B4_87BF(){
A=NZ(Read(33)); // 87BF LDA
return 34669; // 87C1 JMP
}
int B4_87C4(){
A=NZ(Read(32)); // 87C4 LDA
Write(37,A); // 87C6 STA
return 34760;
}
int B4_87C8(){
A=NZ(Read(23)); // 87C8 LDA
X=NZ(0); // 87CA LDX
Write(16,X); // 87CC STX
A=LSR(A); // 87CE LSR
Write(16,ROR(Read(16))); // 87CF ROR
A=LSR(A); // 87D1 LSR
Write(16,ROR(Read(16))); // 87D2 ROR
Write(17,A); // 87D4 STA
A=NZ(Read(32)); // 87D6 LDA
A=LSR(A); // 87D8 LSR
A=LSR(A); // 87D9 LSR
A=LSR(A); // 87DA LSR
A=LSR(A); // 87DB LSR
Write(1,A); // 87DC STA
A=NZ(Read(32)); // 87DE LDA
A=NZ(A&14); // 87E0 AND
A=ASL(A); // 87E2 ASL
A=ASL(A); // 87E3 ASL
Write(0,A); // 87E4 STA
Add(Read(1)); // 87E6 ADC
Write(20,A); // 87E8 STA
Add(Read(16)); // 87EA ADC
Write(16,A); // 87EC STA
return !C?34802:34800; // 87EE BCC
}
int B4_87F0(){
Write(17,NZ(Read(17) +1)); // 87F0 INC
return 34802;
}
int B4_87F2(){
X=NZ(Read(232)); // 87F2 LDX
A=NZ(Read(49672+X)); // 87F4 LDA
C=false; // 87F7 CLC
Add(Read(16)); // 87F8 ADC
Write(16,A); // 87FA STA
A=NZ(Read(49673+X)); // 87FC LDA
Add(Read(17)); // 87FF ADC
Write(17,A); // 8801 STA
A=NZ(Read(24)); // 8803 LDA
return N?34848:34823; // 8805 BMI
}
int B4_8807(){
Write(23,A); // 8807 STA
A=NZ(Read(16)); // 8809 LDA
Write(25,A); // 880B STA
A=NZ(Read(17)); // 880D LDA
Write(26,A); // 880F STA
A=NZ(128); // 8811 LDA
Write(24,A); // 8813 STA
A=NZ(Read(34)); // 8815 LDA
Write(32,A); // 8817 STA
A=NZ(Read(20)); // 8819 LDA
Write(36,A); // 881B STA
return 34760; // 881D JMP
}
int B4_8820(){
A=NZ(Read(37)); // 8820 LDA
Write(32,A); // 8822 STA
return 1+PopWord(); // 8824 RTS
}
int B4_8865(){
A=NZ(Read(198)); // 8865 LDA
X=NZ(Read(178)); // 8867 LDX
Push(136);Push(107);return 49161; // 8869 JSR
}
int B4_886C(){
Push(136);Push(110);return 34940; // 886C JSR
}
int B4_886F(){
Push(136);Push(113);return 35401; // 886F JSR
}
int B4_8872(){
return 35808; // 8872 JMP
}
int B4_887C(){
A=NZ(Read(253)); // 887C LDA
Write(19,A); // 887E STA
A=NZ(Read(252)); // 8880 LDA
Write(20,A); // 8882 STA
A=NZ(0); // 8884 LDA
Write(16,A); // 8886 STA
A=NZ(Read(230)); // 8888 LDA
Write(18,A); // 888A STA
return 34956;
}
int B4_888C(){
A=NZ(Read(229)); // 888C LDA
A=NZ(A&3); // 888E AND
return !Z?34965:34962; // 8890 BNE
}
int B4_8892(){
return 35296; // 8892 JMP
}
int B4_8895(){
Write(17,A); // 8895 STA
A=NZ(Read(16)); // 8897 LDA
return Z?34988:34971; // 8899 BEQ
}
int B4_889B(){
Compare(A,3); // 889B CMP
return !Z?34978:34975; // 889D BNE
}
int B4_889F(){
return 35201; // 889F JMP
}
int B4_88A2(){
Compare(A,2); // 88A2 CMP
return !Z?34985:34982; // 88A4 BNE
}
int B4_88A6(){
return 35106; // 88A6 JMP
}
int B4_88A9(){
return 35061; // 88A9 JMP
}
int B4_88AC(){
A=NZ(Read(17)); // 88AC LDA
C=false; // 88AE CLC
Add(Read(253)); // 88AF ADC
Write(19,A); // 88B1 STA
return !C?35020:34997; // 88B3 BCC
}
int B4_88B5(){
A=NZ(Read(255)); // 88B5 LDA
A=NZ(A^1); // 88B7 EOR
Write(255,A); // 88B9 STA
Write(18,LSR(Read(18))); // 88BB LSR
return !C?35080:35007; // 88BD BCC
}
int B4_88BF(){
A=NZ(Read(253)); // 88BF LDA
Write(19,A); // 88C1 STA
A=NZ(Read(255)); // 88C3 LDA
A=NZ(A^1); // 88C5 EOR
Write(255,A); // 88C7 STA
return 35080; // 88C9 JMP
}
int B4_88CC(){
A=NZ(A&7); // 88CC AND
Compare(A,4); // 88CE CMP
return Z?35036:35026; // 88D0 BEQ
}
int B4_88D2(){
Compare(A,5); // 88D2 CMP
return !Z?35083:35030; // 88D4 BNE
}
int B4_88D6(){
A=NZ(Read(17)); // 88D6 LDA
Compare(A,2); // 88D8 CMP
return !Z?35083:35036; // 88DA BNE
}
int B4_88DC(){
A=NZ(1); // 88DC LDA
return 35038;
}
int B4_88DE(){
Write(32,A); // 88DE STA
A=NZ(Read(231)); // 88E0 LDA
A=NZ(A|Read(32)); // 88E2 ORA
Write(231,A); // 88E4 STA
A=NZ(A&3); // 88E6 AND
Compare(A,3); // 88E8 CMP
return !Z?35083:35052; // 88EA BNE
}
int B4_88EC(){
A=NZ(Read(231)); // 88EC LDA
A=NZ(A&252); // 88EE AND
Write(231,A); // 88F0 STA
return 35083; // 88F2 JMP
}
int B4_88F5(){
A=NZ(Read(253)); // 88F5 LDA
C=true; // 88F7 SEC
Add(Read(17)^255); // 88F8 SBC
Write(19,A); // 88FA STA
return C?35086:35070; // 88FC BCS
}
int B4_88FE(){
A=NZ(Read(255)); // 88FE LDA
A=NZ(A^1); // 8900 EOR
Write(255,A); // 8902 STA
Write(18,LSR(Read(18))); // 8904 LSR
return C?35007:35080; // 8906 BCS
}
int B4_8908(){
return 35298; // 8908 JMP
}
int B4_890B(){
return 35296; // 890B JMP
}
int B4_890E(){
A=NZ(A&7); // 890E AND
Compare(A,3); // 8910 CMP
return Z?35102:35092; // 8912 BEQ
}
int B4_8914(){
Compare(A,2); // 8914 CMP
return !Z?35083:35096; // 8916 BNE
}
int B4_8918(){
A=NZ(Read(17)); // 8918 LDA
Compare(A,2); // 891A CMP
return !Z?35083:35102; // 891C BNE
}
int B4_891E(){
A=NZ(2); // 891E LDA
return !Z?35038:35106; // 8920 BNE
}
int B4_8922(){
A=NZ(Read(252)); // 8922 LDA
C=true; // 8924 SEC
Add(Read(17)^255); // 8925 SBC
Write(20,A); // 8927 STA
Compare(A,240); // 8929 CMP
return !C?35123:35117; // 892B BCC
}
int B4_892D(){
A=NZ(Read(20)); // 892D LDA
A=NZ(A&239); // 892F AND
Write(20,A); // 8931 STA
return 35123;
}
int B4_8933(){
A=NZ(A&7); // 8933 AND
Compare(A,5); // 8935 CMP
return !C?35140:35129; // 8937 BCC
}
int B4_8939(){
Write(18,LSR(Read(18))); // 8939 LSR
return !C?35080:35133; // 893B BCC
}
int B4_893D(){
A=NZ(0); // 893D LDA
Write(20,A); // 893F STA
return 35080; // 8941 JMP
}
int B4_8944(){
Write(18,LSR(Read(18))); // 8944 LSR
A=NZ(Read(20)); // 8946 LDA
A=NZ(A&7); // 8948 AND
Compare(A,2); // 894A CMP
return Z?35170:35150; // 894C BEQ
}
int B4_894E(){
Compare(A,1); // 894E CMP
return !Z?35160:35154; // 8950 BNE
}
int B4_8952(){
X=NZ(Read(17)); // 8952 LDX
Compare(X,1); // 8954 CPX
return !Z?35170:35160; // 8956 BNE
}
int B4_8958(){
Compare(A,0); // 8958 CMP
return !Z?35080:35164; // 895A BNE
}
int B4_895C(){
X=NZ(Read(17)); // 895C LDX
Compare(X,3); // 895E CPX
return !Z?35080:35170; // 8960 BNE
}
int B4_8962(){
A=NZ(Read(20)); // 8962 LDA
X=NZ(16); // 8964 LDX
A=NZ(A&8); // 8966 AND
return !Z?35180:35178; // 8968 BNE
}
int B4_896A(){
X=NZ(32); // 896A LDX
return 35180;
}
int B4_896C(){
A=NZ(X); // 896C TXA
A=NZ(A&Read(230)); // 896D AND
return !Z?35298:35185; // 896F BNE
}
int B4_8971(){
A=NZ(Read(230)); // 8971 LDA
A=NZ(A^240); // 8973 EOR
Write(230,A); // 8975 STA
A=NZ(Read(231)); // 8977 LDA
A=NZ(A&243); // 8979 AND
A=NZ(A|4); // 897B ORA
Write(231,A); // 897D STA
return !Z?35298:35201; // 897F BNE
}
int B4_8981(){
A=NZ(Read(252)); // 8981 LDA
C=false; // 8983 CLC
Add(Read(17)); // 8984 ADC
Write(20,A); // 8986 STA
Compare(A,240); // 8988 CMP
return !C?35216:35212; // 898A BCC
}
int B4_898C(){
A=NZ(A&3); // 898C AND
Write(20,A); // 898E STA
return 35216;
}
int B4_8990(){
A=NZ(A&7); // 8990 AND
Compare(A,4); // 8992 CMP
return C?35233:35222; // 8994 BCS
}
int B4_8996(){
Write(18,LSR(Read(18))); // 8996 LSR
return !C?35298:35226; // 8998 BCC
}
int B4_899A(){
A=NZ(0); // 899A LDA
Write(20,A); // 899C STA
return 35298; // 899E JMP
}
int B4_89A1(){
Write(18,LSR(Read(18))); // 89A1 LSR
A=NZ(Read(20)); // 89A3 LDA
A=NZ(A&7); // 89A5 AND
Compare(A,5); // 89A7 CMP
return Z?35265:35243; // 89A9 BEQ
}
int B4_89AB(){
Compare(A,6); // 89AB CMP
return !Z?35255:35247; // 89AD BNE
}
int B4_89AF(){
X=NZ(Read(17)); // 89AF LDX
Compare(X,1); // 89B1 CPX
return !Z?35265:35253; // 89B3 BNE
}
int B4_89B5(){
return Z?35298:35255; // 89B5 BEQ
}
int B4_89B7(){
Compare(A,7); // 89B7 CMP
return !Z?35298:35259; // 89B9 BNE
}
int B4_89BB(){
X=NZ(Read(17)); // 89BB LDX
Compare(X,3); // 89BD CPX
return !Z?35298:35265; // 89BF BNE
}
int B4_89C1(){
A=NZ(Read(20)); // 89C1 LDA
X=NZ(128); // 89C3 LDX
A=NZ(A&8); // 89C5 AND
return !Z?35275:35273; // 89C7 BNE
}
int B4_89C9(){
X=NZ(64); // 89C9 LDX
return 35275;
}
int B4_89CB(){
A=NZ(X); // 89CB TXA
A=NZ(A&Read(230)); // 89CC AND
return !Z?35298:35280; // 89CE BNE
}
int B4_89D0(){
A=NZ(Read(230)); // 89D0 LDA
A=NZ(A^240); // 89D2 EOR
Write(230,A); // 89D4 STA
A=NZ(Read(231)); // 89D6 LDA
A=NZ(A&243); // 89D8 AND
A=NZ(A|8); // 89DA ORA
Write(231,A); // 89DC STA
return !Z?35298:35296; // 89DE BNE
}
int B4_89E0(){
Write(18,LSR(Read(18))); // 89E0 LSR
return 35298;
}
int B4_89E2(){
Write(16,NZ(Read(16) +1)); // 89E2 INC
A=NZ(Read(229)); // 89E4 LDA
A=LSR(A); // 89E6 LSR
A=LSR(A); // 89E7 LSR
Write(229,A); // 89E8 STA
return Z?35311:35308; // 89EA BEQ
}
int B4_89EC(){
return 34956; // 89EC JMP
}
int B4_89EF(){
A=NZ(Read(215)); // 89EF LDA
Compare(A,107); // 89F1 CMP
return !C?35334:35317; // 89F3 BCC
}
int B4_89F5(){
A=NZ(Read(19)); // 89F5 LDA
C=true; // 89F7 SEC
Add(Read(253)^255); // 89F8 SBC
C=false; // 89FA CLC
Add(Read(219)); // 89FB ADC
Write(219,A); // 89FD STA
return !C?35353:35329; // 89FF BCC
}
int B4_8A01(){
Write(218,NZ(Read(218) +1)); // 8A01 INC
return 35353; // 8A03 JMP
}
int B4_8A06(){
X=NZ(Read(219)); // 8A06 LDX
A=NZ(Read(253)); // 8A08 LDA
C=true; // 8A0A SEC
Add(Read(19)^255); // 8A0B SBC
Write(219,A); // 8A0D STA
A=NZ(X); // 8A0F TXA
C=true; // 8A10 SEC
Add(Read(219)^255); // 8A11 SBC
Write(219,A); // 8A13 STA
return C?35353:35351; // 8A15 BCS
}
int B4_8A17(){
Write(218,NZ(Read(218) -1)); // 8A17 DEC
return 35353;
}
int B4_8A19(){
A=NZ(Read(214)); // 8A19 LDA
Compare(A,96); // 8A1B CMP
return !C?35373:35359; // 8A1D BCC
}
int B4_8A1F(){
A=NZ(Read(20)); // 8A1F LDA
Add(Read(252)^255); // 8A21 SBC
C=false; // 8A23 CLC
Add(Read(217)); // 8A24 ADC
return !C?35390:35368; // 8A26 BCC
}
int B4_8A28(){
Write(216,NZ(Read(216) +1)); // 8A28 INC
return 35390; // 8A2A JMP
}
int B4_8A2D(){
X=NZ(Read(217)); // 8A2D LDX
A=NZ(Read(252)); // 8A2F LDA
C=true; // 8A31 SEC
Add(Read(20)^255); // 8A32 SBC
Write(217,A); // 8A34 STA
A=NZ(X); // 8A36 TXA
C=true; // 8A37 SEC
Add(Read(217)^255); // 8A38 SBC
return C?35390:35388; // 8A3A BCS
}
int B4_8A3C(){
Write(216,NZ(Read(216) -1)); // 8A3C DEC
return 35390;
}
int B4_8A3E(){
Write(217,A); // 8A3E STA
A=NZ(Read(19)); // 8A40 LDA
Write(253,A); // 8A42 STA
A=NZ(Read(20)); // 8A44 LDA
Write(252,A); // 8A46 STA
return 1+PopWord(); // 8A48 RTS
}
int B4_8A49(){
A=NZ(Read(231)); // 8A49 LDA
A=NZ(A&12); // 8A4B AND
return Z?35499:35407; // 8A4D BEQ
}
int B4_8A4F(){
A=NZ(A&4); // 8A4F AND
return !Z?35415:35411; // 8A51 BNE
}
int B4_8A53(){
Y=NZ(2); // 8A53 LDY
return !Z?35419:35415; // 8A55 BNE
}
int B4_8A57(){
A=NZ(128); // 8A57 LDA
Y=NZ(1); // 8A59 LDY
return 35419;
}
int B4_8A5B(){
Push(A); // 8A5B PHA
X=NZ(Read(234)); // 8A5C LDX
Write(32,X); // 8A5E STX
X=NZ(Read(235)); // 8A60 LDX
Write(33,X); // 8A62 STX
X=NZ(Read(233)); // 8A64 LDX
Write(34,X); // 8A66 STX
A=NZ(Y); // 8A68 TYA
Push(138);Push(107);return 33829; // 8A69 JSR
}
int B4_8A6C(){
A=NZ(Read(32)); // 8A6C LDA
Write(234,A); // 8A6E STA
A=NZ(Read(33)); // 8A70 LDA
Write(235,A); // 8A72 STA
A=NZ(Read(34)); // 8A74 LDA
A=NZ(A&4); // 8A76 AND
Write(34,A); // 8A78 STA
A=NZ(Read(233)); // 8A7A LDA
A=NZ(A&251); // 8A7C AND
A=NZ(A|Read(34)); // 8A7E ORA
Write(233,A); // 8A80 STA
X=NZ(2); // 8A82 LDX
A=NZ(Read(231)); // 8A84 LDA
A=NZ(A&8); // 8A86 AND
return !Z?35467:35466; // 8A88 BNE
}
int B4_8A8A(){
X=NZ(X -1); // 8A8A DEX
return 35467;
}
int B4_8A8B(){
A=NZ(X); // 8A8B TXA
Push(138);Push(142);return 34099; // 8A8C JSR
}
int B4_8A8F(){
X=NZ(247); // 8A8F LDX
A=NZ(Read(231)); // 8A91 LDA
A=NZ(A&4); // 8A93 AND
return !Z?35481:35479; // 8A95 BNE
}
int B4_8A97(){
X=NZ(251); // 8A97 LDX
return 35481;
}
int B4_8A99(){
A=NZ(X); // 8A99 TXA
A=NZ(A&Read(230)); // 8A9A AND
Write(230,A); // 8A9C STA
A=NZ(Read(231)); // 8A9E LDA
A=NZ(A&243); // 8AA0 AND
Write(231,A); // 8AA2 STA
A=NZ(Pop()); // 8AA4 PLA
Push(138);Push(167);return 33248; // 8AA5 JSR
}
int B4_8AA8(){
return 35557; // 8AA8 JMP
}
int B4_8AAB(){
A=NZ(Read(231)); // 8AAB LDA
A=NZ(A&3); // 8AAD AND
return Z?35557:35505; // 8AAF BEQ
}
int B4_8AB1(){
A=NZ(A&1); // 8AB1 AND
return Z?35517:35509; // 8AB3 BEQ
}
int B4_8AB5(){
A=NZ(128); // 8AB5 LDA
Write(9,A); // 8AB7 STA
A=NZ(8); // 8AB9 LDA
return !Z?35521:35517; // 8ABB BNE
}
int B4_8ABD(){
Write(9,A); // 8ABD STA
A=NZ(4); // 8ABF LDA
return 35521;
}
int B4_8AC1(){
Write(8,A); // 8AC1 STA
Push(138);Push(197);return 35558; // 8AC3 JSR
}
int B4_8AC6(){
A=NZ(Read(9)); // 8AC6 LDA
Push(138);Push(202);return 34099; // 8AC8 JSR
}
int B4_8ACB(){
A=NZ(Read(9)); // 8ACB LDA
Push(138);Push(207);return 32777; // 8ACD JSR
}
int B4_8AD0(){
X=NZ(253); // 8AD0 LDX
A=NZ(Read(231)); // 8AD2 LDA
A=NZ(A&1); // 8AD4 AND
return !Z?35546:35544; // 8AD6 BNE
}
int B4_8AD8(){
X=NZ(254); // 8AD8 LDX
return 35546;
}
int B4_8ADA(){
A=NZ(X); // 8ADA TXA
A=NZ(A&Read(230)); // 8ADB AND
Write(230,A); // 8ADD STA
A=NZ(Read(231)); // 8ADF LDA
A=NZ(A&252); // 8AE1 AND
Write(231,A); // 8AE3 STA
return 35557;
}
int B4_8AE5(){
return 1+PopWord(); // 8AE5 RTS
}
int B4_8AE6(){
A=NZ(Read(9)); // 8AE6 LDA
return !N?35572:35562; // 8AE8 BPL
}
int B4_8AEA(){
A=NZ(Read(234)); // 8AEA LDA
A=NZ(A|Read(235)); // 8AEC ORA
A=NZ(A&240); // 8AEE AND
return !Z?35586:35570; // 8AF0 BNE
}
int B4_8AF2(){
return Z?35629:35572; // 8AF2 BEQ
}
int B4_8AF4(){
A=NZ(Read(224)); // 8AF4 LDA
A=NZ(A|Read(225)); // 8AF6 ORA
A=NZ(A&240); // 8AF8 AND
return !Z?35586:35580; // 8AFA BNE
}
int B4_8AFC(){
A=NZ(Read(233)); // 8AFC LDA
A=NZ(A&24); // 8AFE AND
return Z?35629:35586; // 8B00 BEQ
}
int B4_8B02(){
A=NZ(Read(224)); // 8B02 LDA
Write(32,A); // 8B04 STA
A=NZ(Read(225)); // 8B06 LDA
Write(33,A); // 8B08 STA
A=NZ(Read(233)); // 8B0A LDA
Push(139);Push(14);return 35800; // 8B0C JSR
}
int B4_8B0F(){
A=NZ(Read(8)); // 8B0F LDA
Push(139);Push(19);return 33829; // 8B11 JSR
}
int B4_8B14(){
A=NZ(Read(233)); // 8B14 LDA
A=NZ(A&231); // 8B16 AND
Write(233,A); // 8B18 STA
A=NZ(Read(34)); // 8B1A LDA
A=NZ(A&3); // 8B1C AND
A=ASL(A); // 8B1E ASL
A=ASL(A); // 8B1F ASL
A=ASL(A); // 8B20 ASL
A=NZ(A|Read(233)); // 8B21 ORA
Write(233,A); // 8B23 STA
A=NZ(Read(32)); // 8B25 LDA
Write(224,A); // 8B27 STA
A=NZ(Read(33)); // 8B29 LDA
Write(225,A); // 8B2B STA
return 35629;
}
int B4_8B2D(){
A=NZ(Read(234)); // 8B2D LDA
Write(32,A); // 8B2F STA
A=NZ(Read(235)); // 8B31 LDA
Write(33,A); // 8B33 STA
A=NZ(Read(233)); // 8B35 LDA
A=NZ(A&3); // 8B37 AND
Write(34,A); // 8B39 STA
A=NZ(Read(8)); // 8B3B LDA
Push(139);Push(63);return 33829; // 8B3D JSR
}
int B4_8B40(){
A=NZ(Read(233)); // 8B40 LDA
A=NZ(A&252); // 8B42 AND
Write(233,A); // 8B44 STA
A=NZ(Read(34)); // 8B46 LDA
A=NZ(A&3); // 8B48 AND
A=NZ(A|Read(233)); // 8B4A ORA
Write(233,A); // 8B4C STA
A=NZ(Read(33)); // 8B4E LDA
Write(235,A); // 8B50 STA
A=NZ(Read(32)); // 8B52 LDA
Write(234,A); // 8B54 STA
A=NZ(Read(9)); // 8B56 LDA
return !N?35718:35674; // 8B58 BPL
}
int B4_8B5A(){
A=NZ(Read(226)); // 8B5A LDA
A=NZ(A&240); // 8B5C AND
Compare(A,112); // 8B5E CMP
return !Z?35750:35682; // 8B60 BNE
}
int B4_8B62(){
A=NZ(Read(227)); // 8B62 LDA
A=NZ(A&240); // 8B64 AND
Compare(A,112); // 8B66 CMP
return !Z?35750:35690; // 8B68 BNE
}
int B4_8B6A(){
A=NZ(Read(234)); // 8B6A LDA
A=NZ(A&240); // 8B6C AND
Compare(A,96); // 8B6E CMP
return !Z?35797:35698; // 8B70 BNE
}
int B4_8B72(){
A=NZ(Read(235)); // 8B72 LDA
A=NZ(A&240); // 8B74 AND
Compare(A,96); // 8B76 CMP
return Z?35750:35706; // 8B78 BEQ
}
int B4_8B7A(){
Compare(A,112); // 8B7A CMP
return !Z?35797:35710; // 8B7C BNE
}
int B4_8B7E(){
A=NZ(Read(233)); // 8B7E LDA
A=NZ(A&3); // 8B80 AND
return !Z?35797:35716; // 8B82 BNE
}
int B4_8B84(){
return Z?35750:35718; // 8B84 BEQ
}
int B4_8B86(){
A=NZ(Read(226)); // 8B86 LDA
A=NZ(A&240); // 8B88 AND
Compare(A,112); // 8B8A CMP
return !Z?35750:35726; // 8B8C BNE
}
int B4_8B8E(){
A=NZ(Read(227)); // 8B8E LDA
A=NZ(A&240); // 8B90 AND
Compare(A,112); // 8B92 CMP
return !Z?35750:35734; // 8B94 BNE
}
int B4_8B96(){
A=NZ(Read(234)); // 8B96 LDA
A=NZ(A&240); // 8B98 AND
Compare(A,96); // 8B9A CMP
return !Z?35797:35742; // 8B9C BNE
}
int B4_8B9E(){
A=NZ(Read(235)); // 8B9E LDA
A=NZ(A&240); // 8BA0 AND
Compare(A,96); // 8BA2 CMP
return !Z?35797:35750; // 8BA4 BNE
}
int B4_8BA6(){
A=NZ(Read(226)); // 8BA6 LDA
Write(32,A); // 8BA8 STA
A=NZ(Read(227)); // 8BAA LDA
Write(33,A); // 8BAC STA
A=NZ(Read(233)); // 8BAE LDA
Push(139);Push(178);return 35798; // 8BB0 JSR
}
int B4_8BB3(){
A=NZ(Read(8)); // 8BB3 LDA
A=NZ(A|16); // 8BB5 ORA
Push(139);Push(185);return 33829; // 8BB7 JSR
}
int B4_8BBA(){
A=NZ(Read(34)); // 8BBA LDA
A=NZ(A&3); // 8BBC AND
A=ASL(A); // 8BBE ASL
A=ASL(A); // 8BBF ASL
A=ASL(A); // 8BC0 ASL
A=ASL(A); // 8BC1 ASL
A=ASL(A); // 8BC2 ASL
Write(34,A); // 8BC3 STA
A=NZ(Read(233)); // 8BC5 LDA
A=NZ(A&159); // 8BC7 AND
A=NZ(A|Read(34)); // 8BC9 ORA
Write(233,A); // 8BCB STA
A=NZ(Read(32)); // 8BCD LDA
Write(226,A); // 8BCF STA
A=NZ(Read(33)); // 8BD1 LDA
Write(227,A); // 8BD3 STA
return 35797;
}
int B4_8BD5(){
return 1+PopWord(); // 8BD5 RTS
}
int B4_8BD6(){
A=LSR(A); // 8BD6 LSR
A=LSR(A); // 8BD7 LSR
return 35800;
}
int B4_8BD8(){
A=LSR(A); // 8BD8 LSR
A=LSR(A); // 8BD9 LSR
A=LSR(A); // 8BDA LSR
A=NZ(A&3); // 8BDB AND
Write(34,A); // 8BDD STA
return 1+PopWord(); // 8BDF RTS
}
int B4_8BE0(){
A=NZ(Read(235)); // 8BE0 LDA
A=NZ(A&240); // 8BE2 AND
return !Z?35837:35814; // 8BE4 BNE
}
int B4_8BE6(){
A=NZ(Read(233)); // 8BE6 LDA
A=NZ(A&3); // 8BE8 AND
return !Z?35837:35820; // 8BEA BNE
}
int B4_8BEC(){
Push(139);Push(238);return 35867; // 8BEC JSR
}
int B4_8BEF(){
A=NZ(Read(19)); // 8BEF LDA
A=NZ(A&3); // 8BF1 AND
Write(19,A); // 8BF3 STA
A=NZ(Read(230)); // 8BF5 LDA
A=NZ(A&252); // 8BF7 AND
A=NZ(A|Read(19)); // 8BF9 ORA
Write(230,A); // 8BFB STA
return 35837;
}
int B4_8BFD(){
A=NZ(Read(235)); // 8BFD LDA
A=NZ(A&15); // 8BFF AND
return !Z?35866:35843; // 8C01 BNE
}
int B4_8C03(){
A=NZ(Read(233)); // 8C03 LDA
A=NZ(A&4); // 8C05 AND
return !Z?35866:35849; // 8C07 BNE
}
int B4_8C09(){
Push(140);Push(11);return 35902; // 8C09 JSR
}
int B4_8C0C(){
A=NZ(Read(19)); // 8C0C LDA
A=NZ(A&12); // 8C0E AND
Write(19,A); // 8C10 STA
A=NZ(Read(230)); // 8C12 LDA
A=NZ(A&243); // 8C14 AND
A=NZ(A|Read(19)); // 8C16 ORA
Write(230,A); // 8C18 STA
return 35866;
}
int B4_8C1A(){
return 1+PopWord(); // 8C1A RTS
}
int B4_8C1B(){
X=NZ(Read(232)); // 8C1B LDX
A=NZ(Read(49194+X)); // 8C1D LDA
Write(16,A); // 8C20 STA
A=NZ(Read(49195+X)); // 8C22 LDA
Write(17,A); // 8C25 STA
A=NZ(Read(234)); // 8C27 LDA
A=LSR(A); // 8C29 LSR
A=LSR(A); // 8C2A LSR
A=LSR(A); // 8C2B LSR
A=LSR(A); // 8C2C LSR
Write(18,A); // 8C2D STA
A=NZ(Read(234)); // 8C2F LDA
A=NZ(A&15); // 8C31 AND
A=ASL(A); // 8C33 ASL
A=ASL(A); // 8C34 ASL
A=ASL(A); // 8C35 ASL
Add(Read(18)); // 8C36 ADC
Y=NZ(A); // 8C38 TAY
A=NZ(Read(Word(16)+Y)); // 8C39 LDA
Write(19,A); // 8C3B STA
return 1+PopWord(); // 8C3D RTS
}
int B4_8C3E(){
Push(140);Push(64);return 35867; // 8C3E JSR
}
int B4_8C41(){
A=NZ(Read(235)); // 8C41 LDA
A=NZ(A&240); // 8C43 AND
return Z?35935:35911; // 8C45 BEQ
}
int B4_8C47(){
A=NZ(Read(226)); // 8C47 LDA
A=LSR(A); // 8C49 LSR
A=LSR(A); // 8C4A LSR
A=LSR(A); // 8C4B LSR
A=LSR(A); // 8C4C LSR
Write(18,A); // 8C4D STA
A=NZ(Read(234)); // 8C4F LDA
A=NZ(A&15); // 8C51 AND
A=ASL(A); // 8C53 ASL
A=ASL(A); // 8C54 ASL
A=ASL(A); // 8C55 ASL
Add(Read(18)); // 8C56 ADC
Y=NZ(A); // 8C58 TAY
A=NZ(Read(Word(16)+Y)); // 8C59 LDA
A=NZ(A|Read(19)); // 8C5B ORA
Write(19,A); // 8C5D STA
return 35935;
}
int B4_8C5F(){
return 1+PopWord(); // 8C5F RTS
}
int B4_8C60(){
Push(140);Push(98);return 49182; // 8C60 JSR
}
int B4_8C63(){
A=NZ(10); // 8C63 LDA
Write(16,A); // 8C65 STA
A=NZ(Read(224)); // 8C67 LDA
A=LSR(A); // 8C69 LSR
A=LSR(A); // 8C6A LSR
A=LSR(A); // 8C6B LSR
A=LSR(A); // 8C6C LSR
Write(17,A); // 8C6D STA
A=NZ(Read(225)); // 8C6F LDA
A=LSR(A); // 8C71 LSR
A=LSR(A); // 8C72 LSR
A=LSR(A); // 8C73 LSR
A=LSR(A); // 8C74 LSR
Write(18,A); // 8C75 STA
X=NZ(Read(232)); // 8C77 LDX
A=NZ(Read(50210+X)); // 8C79 LDA
Write(20,A); // 8C7C STA
A=NZ(Read(50211+X)); // 8C7E LDA
Write(21,A); // 8C81 STA
A=NZ(Read(233)); // 8C83 LDA
A=LSR(A); // 8C85 LSR
A=LSR(A); // 8C86 LSR
A=LSR(A); // 8C87 LSR
A=NZ(A&3); // 8C88 AND
Write(27,A); // 8C8A STA
return !Z?35984:35982; // 8C8C BNE
}
int B4_8C8E(){
A=NZ(4); // 8C8E LDA
return 35984;
}
int B4_8C90(){
Write(22,A); // 8C90 STA
A=NZ(Read(18)); // 8C92 LDA
A=ASL(A); // 8C94 ASL
A=ASL(A); // 8C95 ASL
C=false; // 8C96 CLC
Add(4); // 8C97 ADC
C=true; // 8C99 SEC
Add(Read(22)^255); // 8C9A SBC
Write(22,A); // 8C9C STA
X=NZ(32); // 8C9E LDX
A=NZ(Read(17)); // 8CA0 LDA
A=NZ(A&1); // 8CA2 AND
return Z?36008:36006; // 8CA4 BEQ
}
int B4_8CA6(){
X=NZ(36); // 8CA6 LDX
return 36008;
}
int B4_8CA8(){
Write(23,X); // 8CA8 STX
A=NZ(4); // 8CAA LDA
C=true; // 8CAC SEC
Add(Read(27)^255); // 8CAD SBC
A=NZ(A&3); // 8CAF AND
Write(27,A); // 8CB1 STA
return 36019;
}
int B4_8CB3(){
A=NZ(0); // 8CB3 LDA
Write(36,A); // 8CB5 STA
Push(140);Push(185);return 36205; // 8CB7 JSR
}
int B4_8CBA(){
A=NZ(Read(235)); // 8CBA LDA
A=NZ(A&15); // 8CBC AND
Write(26,A); // 8CBE STA
X=NZ(A); // 8CC0 TAX
A=NZ(Read(233)); // 8CC1 LDA
A=NZ(A&4); // 8CC3 AND
return Z?36040:36039; // 8CC5 BEQ
}
int B4_8CC7(){
X=NZ(X +1); // 8CC7 INX
return 36040;
}
int B4_8CC8(){
A=NZ(15); // 8CC8 LDA
C=true; // 8CCA SEC
Add(Read(26)^255); // 8CCB SBC
Write(39,A); // 8CCD STA
Y=NZ(0); // 8CCF LDY
Write(38,Y); // 8CD1 STY
Write(37,Y); // 8CD3 STY
return 36053;
}
int B4_8CD5(){
Y=NZ(Read(37)); // 8CD5 LDY
A=NZ(Read(Word(24)+Y)); // 8CD7 LDA
Write(1152+X,A); // 8CD9 STA
X=NZ(X +1); // 8CDC INX
A=NZ(Y); // 8CDD TYA
C=false; // 8CDE CLC
Add(8); // 8CDF ADC
Write(37,A); // 8CE1 STA
Write(38,NZ(Read(38) +1)); // 8CE3 INC
Y=NZ(Read(38)); // 8CE5 LDY
Compare(Y,Read(39)); // 8CE7 CPY
return !Z?36053:36075; // 8CE9 BNE
}
int B4_8CEB(){
A=NZ(128); // 8CEB LDA
Write(36,A); // 8CED STA
Push(140);Push(241);return 36205; // 8CEF JSR
}
int B4_8CF2(){
A=NZ(Read(235)); // 8CF2 LDA
A=NZ(A&15); // 8CF4 AND
X=NZ(A); // 8CF6 TAX
A=NZ(Read(233)); // 8CF7 LDA
A=NZ(A&4); // 8CF9 AND
return Z?36094:36093; // 8CFB BEQ
}
int B4_8CFD(){
X=NZ(X +1); // 8CFD INX
return 36094;
}
int B4_8CFE(){
Compare(X,0); // 8CFE CPX
return Z?36125:36098; // 8D00 BEQ
}
int B4_8D02(){
Y=NZ(0); // 8D02 LDY
Write(37,Y); // 8D04 STY
Write(38,Y); // 8D06 STY
return 36104;
}
int B4_8D08(){
Y=NZ(Read(37)); // 8D08 LDY
A=NZ(Read(Word(24)+Y)); // 8D0A LDA
Y=NZ(Read(38)); // 8D0C LDY
Write(1152+Y,A); // 8D0E STA
A=NZ(Read(37)); // 8D11 LDA
C=false; // 8D13 CLC
Add(8); // 8D14 ADC
Write(37,A); // 8D16 STA
Write(38,NZ(Read(38) +1)); // 8D18 INC
X=NZ(X -1); // 8D1A DEX
return !Z?36104:36125; // 8D1B BNE
}
int B4_8D1D(){
Push(141);Push(31);return 36299; // 8D1D JSR
}
int B4_8D20(){
A=NZ(Read(255)); // 8D20 LDA
A=NZ(A|4); // 8D22 ORA
Write(255,A); // 8D24 STA
Push(141);Push(40);return 49182; // 8D26 JSR
}
int B4_8D29(){
A=NZ(Read(27)); // 8D29 LDA
Compare(A,4); // 8D2B CMP
return !C?36125:36143; // 8D2D BCC
}
int B4_8D2F(){
A=NZ(0); // 8D2F LDA
Write(27,A); // 8D31 STA
Write(18,NZ(Read(18) +1)); // 8D33 INC
X=NZ(Read(18)); // 8D35 LDX
Compare(X,8); // 8D37 CPX
return !Z?36170:36155; // 8D39 BNE
}
int B4_8D3B(){
X=NZ(0); // 8D3B LDX
Write(18,X); // 8D3D STX
X=NZ(Read(17)); // 8D3F LDX
X=NZ(X +1); // 8D41 INX
Compare(X,8); // 8D42 CPX
return !Z?36168:36166; // 8D44 BNE
}
int B4_8D46(){
X=NZ(0); // 8D46 LDX
return 36168;
}
int B4_8D48(){
Write(17,X); // 8D48 STX
return 36170;
}
int B4_8D4A(){
Write(16,NZ(Read(16) -1)); // 8D4A DEC
return Z?36177:36174; // 8D4C BEQ
}
int B4_8D4E(){
return 36019; // 8D4E JMP
}
int B4_8D51(){
A=NZ(Read(234)); // 8D51 LDA
A=NZ(A&16); // 8D53 AND
return !Z?36190:36183; // 8D55 BNE
}
int B4_8D57(){
A=NZ(Read(255)); // 8D57 LDA
A=NZ(A&250); // 8D59 AND
return 36196; // 8D5B JMP
}
int B4_8D5E(){
A=NZ(Read(255)); // 8D5E LDA
A=NZ(A&251); // 8D60 AND
A=NZ(A|1); // 8D62 ORA
return 36196;
}
int B4_8D64(){
Write(255,A); // 8D64 STA
Push(141);Push(104);return 49182; // 8D66 JSR
}
int B4_8D69(){
Push(141);Push(107);return 36480; // 8D69 JSR
}
int B4_8D6C(){
return 1+PopWord(); // 8D6C RTS
}
int B4_8D6D(){
Push(141);Push(111);return 36286; // 8D6D JSR
}
int B4_8D70(){
A=NZ(Read(234)); // 8D70 LDA
A=NZ(A&15); // 8D72 AND
X=NZ(Read(36)); // 8D74 LDX
return !N?36219:36216; // 8D76 BPL
}
int B4_8D78(){
C=false; // 8D78 CLC
Add(1); // 8D79 ADC
return 36219;
}
int B4_8D7B(){
A=ASL(A); // 8D7B ASL
A=ASL(A); // 8D7C ASL
A=ASL(A); // 8D7D ASL
C=false; // 8D7E CLC
Add(Read(17)); // 8D7F ADC
Y=NZ(A); // 8D81 TAY
A=NZ(Read(Word(30)+Y)); // 8D82 LDA
X=NZ(120); // 8D84 LDX
Write(32,X); // 8D86 STX
X=NZ(0); // 8D88 LDX
Write(25,X); // 8D8A STX
Write(33,X); // 8D8C STX
Push(141);Push(144);return 49164; // 8D8E JSR
}
int B4_8D91(){
A=NZ(Read(36)); // 8D91 LDA
return N?36259:36245; // 8D93 BMI
}
int B4_8D95(){
A=NZ(Read(235)); // 8D95 LDA
A=NZ(A&15); // 8D97 AND
A=ASL(A); // 8D99 ASL
A=ASL(A); // 8D9A ASL
A=ASL(A); // 8D9B ASL
Add(Read(18)); // 8D9C ADC
Write(24,A); // 8D9E STA
return 36263; // 8DA0 JMP
}
int B4_8DA3(){
A=NZ(Read(18)); // 8DA3 LDA
Write(24,A); // 8DA5 STA
return 36263;
}
int B4_8DA7(){
A=NZ(Read(34)); // 8DA7 LDA
C=false; // 8DA9 CLC
Add(Read(20)); // 8DAA ADC
return !C?36272:36270; // 8DAC BCC
}
int B4_8DAE(){
Write(25,NZ(Read(25) +1)); // 8DAE INC
return 36272;
}
int B4_8DB0(){
C=false; // 8DB0 CLC
Add(Read(24)); // 8DB1 ADC
Write(24,A); // 8DB3 STA
A=NZ(Read(21)); // 8DB5 LDA
Add(Read(25)); // 8DB7 ADC
Add(Read(35)); // 8DB9 ADC
Write(25,A); // 8DBB STA
return 1+PopWord(); // 8DBD RTS
}
int B4_8DBE(){
X=NZ(Read(232)); // 8DBE LDX
A=NZ(Read(49702+X)); // 8DC0 LDA
Write(30,A); // 8DC3 STA
A=NZ(Read(49703+X)); // 8DC5 LDA
Write(31,A); // 8DC8 STA
return 1+PopWord(); // 8DCA RTS
}
int B4_8DCB(){
A=NZ(0); // 8DCB LDA
Write(32,A); // 8DCD STA
Write(33,A); // 8DCF STA
A=NZ(Read(235)); // 8DD1 LDA
A=NZ(A&15); // 8DD3 AND
A=ASL(A); // 8DD5 ASL
X=NZ(A); // 8DD6 TAX
A=NZ(Read(233)); // 8DD7 LDA
A=NZ(A&4); // 8DD9 AND
return Z?36318:36317; // 8DDB BEQ
}
int B4_8DDD(){
X=NZ(X +1); // 8DDD INX
return 36318;
}
int B4_8DDE(){
Write(28,X); // 8DDE STX
return Z?36328:36322; // 8DE0 BEQ
}
int B4_8DE2(){
C=false; // 8DE2 CLC
Write(34,ROR(Read(34))); // 8DE3 ROR
Push(141);Push(231);return 36390; // 8DE5 JSR
}
int B4_8DE8(){
A=NZ(Read(233)); // 8DE8 LDA
A=NZ(A&4); // 8DEA AND
return Z?36336:36334; // 8DEC BEQ
}
int B4_8DEE(){
A=NZ(128); // 8DEE LDA
return 36336;
}
int B4_8DF0(){
Write(34,A); // 8DF0 STA
A=NZ(30); // 8DF2 LDA
Write(28,A); // 8DF4 STA
Push(141);Push(248);return 36390; // 8DF6 JSR
}
int B4_8DF9(){
A=NZ(Read(23)); // 8DF9 LDA
X=NZ(Read(22)); // 8DFB LDX
Y=NZ(30); // 8DFD LDY
Push(142);Push(1);return 50419; // 8DFF JSR
}
int B4_8E02(){
return 1+PopWord(); // 8E02 RTS
}
int B4_8E04(){
A=NZ(Read(22)); // 8E04 LDA
C=false; // 8E06 CLC
Add(1); // 8E07 ADC
Write(22,A); // 8E09 STA
return !C?36367:36365; // 8E0B BCC
}
int B4_8E0D(){
Write(23,NZ(Read(23) +1)); // 8E0D INC
return 36367;
}
int B4_8E0F(){
Compare(A,32); // 8E0F CMP
return !Z?36381:36371; // 8E11 BNE
}
int B4_8E13(){
A=NZ(0); // 8E13 LDA
Write(22,A); // 8E15 STA
A=NZ(Read(23)); // 8E17 LDA
A=NZ(A^4); // 8E19 EOR
Write(23,A); // 8E1B STA
return 36381;
}
int B4_8E1D(){
Write(27,NZ(Read(27) +1)); // 8E1D INC
A=NZ(Read(27)); // 8E1F LDA
A=NZ(A&1); // 8E21 AND
return !Z?36299:36389; // 8E23 BNE
}
int B4_8E25(){
return 1+PopWord(); // 8E25 RTS
}
int B4_8E26(){
X=NZ(Read(32)); // 8E26 LDX
A=NZ(Read(1152+X)); // 8E28 LDA
X=NZ(0); // 8E2B LDX
Write(31,X); // 8E2D STX
A=ASL(A); // 8E2F ASL
Write(31,ROL(Read(31))); // 8E30 ROL
A=ASL(A); // 8E32 ASL
Write(31,ROL(Read(31))); // 8E33 ROL
A=ASL(A); // 8E35 ASL
Write(31,ROL(Read(31))); // 8E36 ROL
Write(30,A); // 8E38 STA
X=NZ(Read(232)); // 8E3A LDX
A=NZ(Read(50180+X)); // 8E3C LDA
C=false; // 8E3F CLC
Add(Read(30)); // 8E40 ADC
Write(30,A); // 8E42 STA
A=NZ(Read(50181+X)); // 8E44 LDA
Add(Read(31)); // 8E47 ADC
Write(31,A); // 8E49 STA
Y=NZ(Read(27)); // 8E4B LDY
A=NZ(Read(34)); // 8E4D LDA
return N?36448:36433; // 8E4F BMI
}
int B4_8E51(){
A=NZ(Read(Word(30)+Y)); // 8E51 LDA
X=NZ(Read(33)); // 8E53 LDX
Write(1120+X,A); // 8E55 STA
Write(33,NZ(Read(33) +1)); // 8E58 INC
A=NZ(Read(33)); // 8E5A LDA
Compare(A,Read(28)); // 8E5C CMP
return Z?36477:36448; // 8E5E BEQ
}
int B4_8E60(){
A=NZ(Y); // 8E60 TYA
C=false; // 8E61 CLC
Add(4); // 8E62 ADC
Y=NZ(A); // 8E64 TAY
A=NZ(Read(Word(30)+Y)); // 8E65 LDA
X=NZ(Read(33)); // 8E67 LDX
Write(1120+X,A); // 8E69 STA
Write(33,NZ(Read(33) +1)); // 8E6C INC
A=NZ(Read(33)); // 8E6E LDA
Compare(A,Read(28)); // 8E70 CMP
return Z?36477:36468; // 8E72 BEQ
}
int B4_8E74(){
A=NZ(0); // 8E74 LDA
Write(34,A); // 8E76 STA
Write(32,NZ(Read(32) +1)); // 8E78 INC
return 36390; // 8E7A JMP
}
int B4_8E7D(){
Write(32,NZ(Read(32) +1)); // 8E7D INC
return 1+PopWord(); // 8E7F RTS
}
int B4_8E80(){
A=NZ(Read(198)); // 8E80 LDA
X=NZ(Read(179)); // 8E82 LDX
Write(199,X); // 8E84 STX
Push(142);Push(136);return 49161; // 8E86 JSR
}
int B4_8E89(){
A=NZ(Read(235)); // 8E89 LDA
A=NZ(A&240); // 8E8B AND
return Z?36567:36495; // 8E8D BEQ
}
int B4_8E8F(){
Push(142);Push(145);return 36687; // 8E8F JSR
}
int B4_8E92(){
X=NZ(35); // 8E92 LDX
A=NZ(Read(234)); // 8E94 LDA
A=NZ(A&16); // 8E96 AND
return Z?36508:36506; // 8E98 BEQ
}
int B4_8E9A(){
X=NZ(39); // 8E9A LDX
return 36508;
}
int B4_8E9C(){
Write(31,X); // 8E9C STX
A=NZ(X); // 8E9E TXA
X=NZ(192); // 8E9F LDX
Y=NZ(64); // 8EA1 LDY
Push(142);Push(165);return 50419; // 8EA3 JSR
}
int B4_8EA6(){
return 1+PopWord(); // 8EA6 RTS
}
int B4_8EA8(){
Push(142);Push(170);return 49182; // 8EA8 JSR
}
int B4_8EAB(){
A=NZ(Read(234)); // 8EAB LDA
A=NZ(A&15); // 8EAD AND
A=NZ(A|Read(224)); // 8EAF ORA
C=false; // 8EB1 CLC
Add(16); // 8EB2 ADC
Write(16,A); // 8EB4 STA
A=NZ(Read(235)); // 8EB6 LDA
A=NZ(A&15); // 8EB8 AND
Write(17,A); // 8EBA STA
Push(142);Push(190);return 36707; // 8EBC JSR
}
int B4_8EBF(){
X=NZ(39); // 8EBF LDX
A=NZ(Read(234)); // 8EC1 LDA
A=NZ(A&16); // 8EC3 AND
return Z?36553:36551; // 8EC5 BEQ
}
int B4_8EC7(){
X=NZ(35); // 8EC7 LDX
return 36553;
}
int B4_8EC9(){
A=NZ(X); // 8EC9 TXA
X=NZ(192); // 8ECA LDX
Y=NZ(64); // 8ECC LDY
Push(142);Push(208);return 50419; // 8ECE JSR
}
int B4_8ED1(){
return 1+PopWord(); // 8ED1 RTS
}
int B4_8ED3(){
Push(142);Push(213);return 49182; // 8ED3 JSR
}
int B4_8ED6(){
return 1+PopWord(); // 8ED6 RTS
}
int B4_8ED7(){
A=NZ(Read(234)); // 8ED7 LDA
Write(16,A); // 8ED9 STA
A=NZ(Read(235)); // 8EDB LDA
Write(17,A); // 8EDD STA
Push(142);Push(225);return 36707; // 8EDF JSR
}
int B4_8EE2(){
X=NZ(35); // 8EE2 LDX
A=NZ(Read(234)); // 8EE4 LDA
A=NZ(A&16); // 8EE6 AND
return Z?36588:36586; // 8EE8 BEQ
}
int B4_8EEA(){
X=NZ(39); // 8EEA LDX
return 36588;
}
int B4_8EEC(){
A=NZ(X); // 8EEC TXA
X=NZ(192); // 8EED LDX
Y=NZ(64); // 8EEF LDY
Push(142);Push(243);return 50419; // 8EF1 JSR
}
int B4_8EF4(){
return 1+PopWord(); // 8EF4 RTS
}
int B4_8EF6(){
Push(142);Push(248);return 49182; // 8EF6 JSR
}
int B4_8EF9(){
Push(142);Push(251);return 36687; // 8EF9 JSR
}
int B4_8EFC(){
X=NZ(7); // 8EFC LDX
Y=NZ(0); // 8EFE LDY
return 36608;
}
int B4_8F00(){
A=NZ(Read(1120+X)); // 8F00 LDA
Write(1184+Y,A); // 8F03 STA
A=NZ(X); // 8F06 TXA
C=false; // 8F07 CLC
Add(8); // 8F08 ADC
X=NZ(A); // 8F0A TAX
Y=NZ(Y +1); // 8F0B INY
Compare(Y,8); // 8F0C CPY
return !Z?36608:36624; // 8F0E BNE
}
int B4_8F10(){
A=NZ(Read(234)); // 8F10 LDA
A=NZ(A&15); // 8F12 AND
A=NZ(A|Read(226)); // 8F14 ORA
Write(16,A); // 8F16 STA
A=NZ(Read(235)); // 8F18 LDA
A=NZ(A&15); // 8F1A AND
A=NZ(A|Read(227)); // 8F1C ORA
Write(17,A); // 8F1E STA
Push(143);Push(34);return 36707; // 8F20 JSR
}
int B4_8F23(){
X=NZ(7); // 8F23 LDX
Y=NZ(0); // 8F25 LDY
return 36647;
}
int B4_8F27(){
A=NZ(Read(1184+Y)); // 8F27 LDA
Write(1120+X,A); // 8F2A STA
A=NZ(X); // 8F2D TXA
C=false; // 8F2E CLC
Add(8); // 8F2F ADC
X=NZ(A); // 8F31 TAX
Y=NZ(Y +1); // 8F32 INY
Compare(Y,8); // 8F33 CPY
return !Z?36647:36663; // 8F35 BNE
}
int B4_8F37(){
X=NZ(39); // 8F37 LDX
A=NZ(Read(234)); // 8F39 LDA
A=NZ(A&16); // 8F3B AND
return Z?36673:36671; // 8F3D BEQ
}
int B4_8F3F(){
X=NZ(35); // 8F3F LDX
return 36673;
}
int B4_8F41(){
A=NZ(X); // 8F41 TXA
X=NZ(192); // 8F42 LDX
Y=NZ(64); // 8F44 LDY
Push(143);Push(72);return 50419; // 8F46 JSR
}
int B4_8F49(){
return 1+PopWord(); // 8F49 RTS
}
int B4_8F4B(){
Push(143);Push(77);return 49182; // 8F4B JSR
}
int B4_8F4E(){
return 1+PopWord(); // 8F4E RTS
}
int B4_8F4F(){
A=NZ(Read(234)); // 8F4F LDA
A=NZ(A&15); // 8F51 AND
A=NZ(A|Read(224)); // 8F53 ORA
Write(16,A); // 8F55 STA
A=NZ(Read(235)); // 8F57 LDA
A=NZ(A&15); // 8F59 AND
A=NZ(A|Read(225)); // 8F5B ORA
Write(17,A); // 8F5D STA
Push(143);Push(97);return 36707; // 8F5F JSR
}
int B4_8F62(){
return 1+PopWord(); // 8F62 RTS
}
int B4_8F63(){
Push(143);Push(101);return 36780; // 8F63 JSR
}
int B4_8F66(){
A=NZ(64); // 8F66 LDA
Write(32,A); // 8F68 STA
Write(23,A); // 8F6A STA
Push(143);Push(110);return 36868; // 8F6C JSR
}
int B4_8F6F(){
A=NZ(Read(16)); // 8F6F LDA
C=false; // 8F71 CLC
Add(1); // 8F72 ADC
Write(16,A); // 8F74 STA
A=NZ(A&15); // 8F76 AND
Compare(A,8); // 8F78 CMP
return Z?36779:36732; // 8F7A BEQ
}
int B4_8F7C(){
A=NZ(Read(17)); // 8F7C LDA
X=NZ(A); // 8F7E TAX
A=NZ(A&240); // 8F7F AND
Write(17,A); // 8F81 STA
A=NZ(X); // 8F83 TXA
A=NZ(A&15); // 8F84 AND
return Z?36779:36744; // 8F86 BEQ
}
int B4_8F88(){
Push(143);Push(138);return 36780; // 8F88 JSR
}
int B4_8F8B(){
A=NZ(Read(235)); // 8F8B LDA
A=NZ(A&14); // 8F8D AND
A=ASL(A); // 8F8F ASL
A=ASL(A); // 8F90 ASL
Write(23,A); // 8F91 STA
A=NZ(Read(235)); // 8F93 LDA
A=NZ(A&1); // 8F95 AND
return Z?36772:36761; // 8F97 BEQ
}
int B4_8F99(){
A=NZ(Read(23)); // 8F99 LDA
Write(32,A); // 8F9B STA
C=false; // 8F9D CLC
Add(8); // 8F9E ADC
Write(23,A); // 8FA0 STA
return !Z?36776:36772; // 8FA2 BNE
}
int B4_8FA4(){
A=NZ(80); // 8FA4 LDA
Write(32,A); // 8FA6 STA
return 36776;
}
int B4_8FA8(){
Push(143);Push(170);return 36868; // 8FA8 JSR
}
int B4_8FAB(){
return 1+PopWord(); // 8FAB RTS
}
int B4_8FAC(){
X=NZ(Read(232)); // 8FAC LDX
A=NZ(Read(49672+X)); // 8FAE LDA
Write(19,A); // 8FB1 STA
A=NZ(Read(49673+X)); // 8FB3 LDA
Write(20,A); // 8FB6 STA
Push(143);Push(186);return 36286; // 8FB8 JSR
}
int B4_8FBB(){
A=NZ(Read(17)); // 8FBB LDA
A=NZ(A&14); // 8FBD AND
A=ASL(A); // 8FBF ASL
A=ASL(A); // 8FC0 ASL
Write(21,A); // 8FC1 STA
A=NZ(Read(16)); // 8FC3 LDA
A=LSR(A); // 8FC5 LSR
A=LSR(A); // 8FC6 LSR
A=LSR(A); // 8FC7 LSR
A=LSR(A); // 8FC8 LSR
Write(23,A); // 8FC9 STA
A=NZ(Read(16)); // 8FCB LDA
A=NZ(A&15); // 8FCD AND
A=ASL(A); // 8FCF ASL
A=ASL(A); // 8FD0 ASL
A=ASL(A); // 8FD1 ASL
C=false; // 8FD2 CLC
Add(Read(23)); // 8FD3 ADC
Y=NZ(A); // 8FD5 TAY
A=NZ(Read(Word(30)+Y)); // 8FD6 LDA
Y=NZ(0); // 8FD8 LDY
Write(23,Y); // 8FDA STY
A=ASL(A); // 8FDC ASL
Write(23,ROL(Read(23))); // 8FDD ROL
A=ASL(A); // 8FDF ASL
Write(23,ROL(Read(23))); // 8FE0 ROL
A=ASL(A); // 8FE2 ASL
Write(23,ROL(Read(23))); // 8FE3 ROL
A=ASL(A); // 8FE5 ASL
Write(23,ROL(Read(23))); // 8FE6 ROL
A=ASL(A); // 8FE8 ASL
Write(23,ROL(Read(23))); // 8FE9 ROL
A=ASL(A); // 8FEB ASL
Write(23,ROL(Read(23))); // 8FEC ROL
Add(Read(19)); // 8FEE ADC
Write(19,A); // 8FF0 STA
A=NZ(Read(23)); // 8FF2 LDA
Add(Read(20)); // 8FF4 ADC
Write(20,A); // 8FF6 STA
A=NZ(Read(19)); // 8FF8 LDA
C=false; // 8FFA CLC
Add(Read(21)); // 8FFB ADC
Write(19,A); // 8FFD STA
return !C?36867:36865; // 8FFF BCC
}
int B4_9001(){
Write(20,NZ(Read(20) +1)); // 9001 INC
return 36867;
}
int B4_9003(){
return 1+PopWord(); // 9003 RTS
}
int B4_9004(){
X=NZ(Read(21)); // 9004 LDX
Y=NZ(0); // 9006 LDY
return 36872;
}
int B4_9008(){
A=NZ(Read(Word(19)+Y)); // 9008 LDA
Compare(X,Read(32)); // 900A CPX
return !C?36889:36878; // 900C BCC
}
int B4_900E(){
A=NZ(A&15); // 900E AND
Write(24,A); // 9010 STA
A=NZ(Read(1120+X)); // 9012 LDA
A=NZ(A&240); // 9015 AND
A=NZ(A|Read(24)); // 9017 ORA
return 36889;
}
int B4_9019(){
Write(1120+X,A); // 9019 STA
Y=NZ(Y +1); // 901C INY
X=NZ(X +1); // 901D INX
Compare(X,Read(23)); // 901E CPX
return !Z?36872:36898; // 9020 BNE
}
int B4_9022(){
return 1+PopWord(); // 9022 RTS
}
int B4_9023(){
return 37844; // 9023 JMP
}
int B4_9026(){
Bit(Read(118)); // 9026 BIT
return !V?36909:36906; // 9028 BVC
}
int B4_902A(){
return 38924; // 902A JMP
}
int B4_902D(){
A=NZ(Read(204)); // 902D LDA
A=NZ(A^128); // 902F EOR
A=NZ(A&224); // 9031 AND
return !Z?36977:36917; // 9033 BNE
}
int B4_9035(){
A=NZ(Read(204)); // 9035 LDA
Compare(A,128); // 9037 CMP
return !Z?36965:36923; // 9039 BNE
}
int B4_903B(){
A=NZ(Read(221)); // 903B LDA
A=NZ(A&3); // 903D AND
Compare(A,1); // 903F CMP
return Z?36965:36931; // 9041 BEQ
}
int B4_9043(){
A=NZ(128); // 9043 LDA
Write(138,A); // 9045 STA
A=NZ(2); // 9047 LDA
X=NZ(Read(221)); // 9049 LDX
return !N?36943:36941; // 904B BPL
}
int B4_904D(){
A=NZ(1); // 904D LDA
return 36943;
}
int B4_904F(){
A=NZ(A|128); // 904F ORA
Write(0,A); // 9051 STA
A=NZ(Read(245)); // 9053 LDA
A=NZ(A&48); // 9055 AND
A=NZ(A|Read(0)); // 9057 ORA
Write(245,A); // 9059 STA
A=NZ(Read(247)); // 905B LDA
A=NZ(A&48); // 905D AND
A=NZ(A|Read(0)); // 905F ORA
Write(247,A); // 9061 STA
return !Z?36977:36965; // 9063 BNE
}
int B4_9065(){
A=NZ(Read(245)); // 9065 LDA
A=NZ(A&52); // 9067 AND
Write(245,A); // 9069 STA
A=NZ(Read(247)); // 906B LDA
A=NZ(A&52); // 906D AND
Write(247,A); // 906F STA
return 36977;
}
int B4_9071(){
Push(144);Push(115);return 39867; // 9071 JSR
}
int B4_9074(){
Push(144);Push(118);return 39880; // 9074 JSR
}
int B4_9077(){
A=NZ(Read(221)); // 9077 LDA
A=NZ(A&3); // 9079 AND
return Z?36996:36989; // 907B BEQ
}
int B4_907D(){
Compare(A,1); // 907D CMP
return Z?36899:36993; // 907F BEQ
}
int B4_9081(){
return 38336; // 9081 JMP
}
int B4_9084(){
A=NZ(0); // 9084 LDA
Write(171,A); // 9086 STA
A=NZ(Read(138)); // 9088 LDA
return N?37044:37004; // 908A BMI
}
int B4_908C(){
A=NZ(Read(247)); // 908C LDA
A=NZ(A&7); // 908E AND
return Z?37044:37010; // 9090 BEQ
}
int B4_9092(){
A=LSR(A); // 9092 LSR
return !C?37021:37013; // 9093 BCC
}
int B4_9095(){
A=NZ(Read(221)); // 9095 LDA
A=NZ(A&127); // 9097 AND
Write(221,A); // 9099 STA
return !N?37030:37021; // 909B BPL
}
int B4_909D(){
A=LSR(A); // 909D LSR
return !C?37030:37024; // 909E BCC
}
int B4_90A0(){
A=NZ(Read(221)); // 90A0 LDA
A=NZ(A|128); // 90A2 ORA
Write(221,A); // 90A4 STA
return 37030;
}
int B4_90A6(){
A=NZ(Read(247)); // 90A6 LDA
A=NZ(A&4); // 90A8 AND
return Z?37044:37036; // 90AA BEQ
}
int B4_90AC(){
A=NZ(Read(167)); // 90AC LDA
A=NZ(A|32); // 90AE ORA
Write(167,A); // 90B0 STA
return !Z?37050:37044; // 90B2 BNE
}
int B4_90B4(){
A=NZ(Read(167)); // 90B4 LDA
A=NZ(A&223); // 90B6 AND
Write(167,A); // 90B8 STA
return 37050;
}
int B4_90BA(){
Bit(Read(245)); // 90BA BIT
return N?37077:37054; // 90BC BMI
}
int B4_90BE(){
return !V?37098:37056; // 90BE BVC
}
int B4_90C0(){
A=NZ(Read(189)); // 90C0 LDA
return !Z?37098:37060; // 90C2 BNE
}
int B4_90C4(){
Write(169,A); // 90C4 STA
A=NZ(4); // 90C6 LDA
Write(168,A); // 90C8 STA
A=NZ(128); // 90CA LDA
Write(189,A); // 90CC STA
A=NZ(A|Read(167)); // 90CE ORA
Write(167,A); // 90D0 STA
return 37098; // 90D2 JMP
}
int B4_90D5(){
A=NZ(Read(221)); // 90D5 LDA
A=NZ(A&3); // 90D7 AND
Compare(A,1); // 90D9 CMP
return Z?37098:37085; // 90DB BEQ
}
int B4_90DD(){
Write(167,A); // 90DD STA
A=NZ(200); // 90DF LDA
Write(171,A); // 90E1 STA
A=NZ(11); // 90E3 LDA
Write(170,A); // 90E5 STA
return 38668; // 90E7 JMP
}
int B4_90EA(){
Write(168,NZ(Read(168) -1)); // 90EA DEC
return !Z?37210:37102; // 90EC BNE
}
int B4_90EE(){
Write(169,NZ(Read(169) +1)); // 90EE INC
A=NZ(3); // 90F0 LDA
Write(168,A); // 90F2 STA
A=NZ(A&Read(167)); // 90F4 AND
return Z?37180:37112; // 90F6 BEQ
}
int B4_90F8(){
Compare(A,2); // 90F8 CMP
return Z?37160:37116; // 90FA BEQ
}
int B4_90FC(){
A=NZ(Read(169)); // 90FC LDA
Compare(A,6); // 90FE CMP
return Z?37136:37122; // 9100 BEQ
}
int B4_9102(){
Compare(A,4); // 9102 CMP
return Z?37204:37126; // 9104 BEQ
}
int B4_9106(){
Compare(A,2); // 9106 CMP
return !Z?37210:37130; // 9108 BNE
}
int B4_910A(){
Push(145);Push(12);return 39893; // 910A JSR
}
int B4_910D(){
return 37210; // 910D JMP
}
int B4_9110(){
A=NZ(0); // 9110 LDA
Write(167,A); // 9112 STA
Write(189,A); // 9114 STA
A=NZ(Read(221)); // 9116 LDA
A=NZ(A&3); // 9118 AND
return Z?37151:37148; // 911A BEQ
}
int B4_911C(){
return 38930; // 911C JMP
}
int B4_911F(){
A=NZ(Read(221)); // 911F LDA
A=NZ(A|3); // 9121 ORA
Write(221,A); // 9123 STA
return 38336; // 9125 JMP
}
int B4_9128(){
A=NZ(Read(169)); // 9128 LDA
Compare(A,8); // 912A CMP
return Z?37136:37166; // 912C BEQ
}
int B4_912E(){
Compare(A,4); // 912E CMP
return Z?37204:37170; // 9130 BEQ
}
int B4_9132(){
Compare(A,2); // 9132 CMP
return !Z?37210:37174; // 9134 BNE
}
int B4_9136(){
Push(145);Push(56);return 39893; // 9136 JSR
}
int B4_9139(){
return 37210; // 9139 JMP
}
int B4_913C(){
A=NZ(Read(169)); // 913C LDA
Compare(A,6); // 913E CMP
return Z?37136:37186; // 9140 BEQ
}
int B4_9142(){
Compare(A,2); // 9142 CMP
return !Z?37210:37190; // 9144 BNE
}
int B4_9146(){
A=NZ(3); // 9146 LDA
Write(189,A); // 9148 STA
A=NZ(Read(132)); // 914A LDA
A=NZ(A|64); // 914C ORA
Write(132,A); // 914E STA
A=NZ(15); // 9150 LDA
Write(133,A); // 9152 STA
return 37204;
}
int B4_9154(){
A=NZ(Read(167)); // 9154 LDA
A=NZ(A&239); // 9156 AND
Write(167,A); // 9158 STA
return 37210;
}
int B4_915A(){
A=NZ(Read(167)); // 915A LDA
A=NZ(A&3); // 915C AND
return Z?37277:37216; // 915E BEQ
}
int B4_9160(){
Compare(A,1); // 9160 CMP
return Z?37249:37220; // 9162 BEQ
}
int B4_9164(){
X=NZ(0); // 9164 LDX
A=NZ(Read(167)); // 9166 LDA
A=NZ(A&96); // 9168 AND
return Z?37235:37228; // 916A BEQ
}
int B4_916C(){
X=NZ(16); // 916C LDX
A=ASL(A); // 916E ASL
return N?37235:37233; // 916F BMI
}
int B4_9171(){
X=NZ(8); // 9171 LDX
return 37235;
}
int B4_9173(){
Write(16,X); // 9173 STX
A=NZ(Read(169)); // 9175 LDA
C=false; // 9177 CLC
Add(Read(16)); // 9178 ADC
X=NZ(A); // 917A TAX
A=NZ(Read(40316+X)); // 917B LDA
return 37312; // 917E JMP
}
int B4_9181(){
X=NZ(0); // 9181 LDX
A=NZ(Read(167)); // 9183 LDA
A=NZ(A&96); // 9185 AND
return Z?37264:37257; // 9187 BEQ
}
int B4_9189(){
X=NZ(6); // 9189 LDX
A=ASL(A); // 918B ASL
return !N?37264:37262; // 918C BPL
}
int B4_918E(){
X=NZ(12); // 918E LDX
return 37264;
}
int B4_9190(){
Write(16,X); // 9190 STX
A=NZ(Read(169)); // 9192 LDA
C=false; // 9194 CLC
Add(Read(16)); // 9195 ADC
X=NZ(A); // 9197 TAX
A=NZ(Read(40298+X)); // 9198 LDA
return !Z?37312:37277; // 919B BNE
}
int B4_919D(){
X=NZ(0); // 919D LDX
A=NZ(Read(167)); // 919F LDA
A=NZ(A&96); // 91A1 AND
return Z?37292:37285; // 91A3 BEQ
}
int B4_91A5(){
X=NZ(6); // 91A5 LDX
A=ASL(A); // 91A7 ASL
return !N?37292:37290; // 91A8 BPL
}
int B4_91AA(){
X=NZ(12); // 91AA LDX
return 37292;
}
int B4_91AC(){
Write(16,X); // 91AC STX
A=NZ(Read(169)); // 91AE LDA
return !Z?37302:37298; // 91B0 BNE
}
int B4_91B2(){
Y=NZ(128); // 91B2 LDY
Write(189,Y); // 91B4 STY
return 37302;
}
int B4_91B6(){
C=false; // 91B6 CLC
Add(Read(16)); // 91B7 ADC
X=NZ(A); // 91B9 TAX
A=NZ(Read(40280+X)); // 91BA LDA
return 37312; // 91BD JMP
}
int B4_91C0(){
Write(222,A); // 91C0 STA
Bit(Read(205)); // 91C2 BIT
return V?37342:37318; // 91C4 BVS
}
int B4_91C6(){
return !N?37356:37320; // 91C6 BPL
}
int B4_91C8(){
A=NZ(Read(21)); // 91C8 LDA
C=true; // 91CA SEC
Add(128^255); // 91CB SBC
Write(21,A); // 91CD STA
A=NZ(Read(22)); // 91CF LDA
Add(0^255); // 91D1 SBC
Write(22,A); // 91D3 STA
A=NZ(Read(23)); // 91D5 LDA
Add(0^255); // 91D7 SBC
Write(23,A); // 91D9 STA
return 37356; // 91DB JMP
}
int B4_91DE(){
A=NZ(Read(21)); // 91DE LDA
A=NZ(A^128); // 91E0 EOR
Write(21,A); // 91E2 STA
return N?37356:37350; // 91E4 BMI
}
int B4_91E6(){
Write(22,NZ(Read(22) +1)); // 91E6 INC
return !Z?37356:37354; // 91E8 BNE
}
int B4_91EA(){
Write(23,NZ(Read(23) +1)); // 91EA INC
return 37356;
}
int B4_91EC(){
Bit(Read(167)); // 91EC BIT
return V?37406:37360; // 91EE BVS
}
int B4_91F0(){
A=NZ(Read(209)); // 91F0 LDA
C=false; // 91F2 CLC
Add(1); // 91F3 ADC
Compare(A,240); // 91F5 CMP
return !C?37373:37369; // 91F7 BCC
}
int B4_91F9(){
A=NZ(A&15); // 91F9 AND
Write(24,NZ(Read(24) +1)); // 91FB INC
return 37373;
}
int B4_91FD(){
Write(25,A); // 91FD STA
Push(146);Push(1);return 39234; // 91FF JSR
}
int B4_9202(){
Bit(Read(36)); // 9202 BIT
return V?37406:37382; // 9204 BVS
}
int B4_9206(){
A=NZ(Read(221)); // 9206 LDA
A=NZ(A&128); // 9208 AND
A=NZ(A|1); // 920A ORA
Write(221,A); // 920C STA
A=NZ(0); // 920E LDA
Write(223,A); // 9210 STA
Write(220,A); // 9212 STA
Write(173,A); // 9214 STA
A=NZ(6); // 9216 LDA
Write(172,A); // 9218 STA
A=NZ(14); // 921A LDA
Write(222,A); // 921C STA
return 37406;
}
int B4_921E(){
return 38930; // 921E JMP
}
int B4_9221(){
A=NZ(Read(220)); // 9221 LDA
A=NZ(A&8); // 9223 AND
return Z?37450:37415; // 9225 BEQ
}
int B4_9227(){
A=NZ(Read(220)); // 9227 LDA
C=false; // 9229 CLC
Add(1); // 922A ADC
Write(220,A); // 922C STA
A=NZ(A&7); // 922E AND
Compare(A,7); // 9230 CMP
return !Z?37450:37428; // 9232 BNE
}
int B4_9234(){
A=NZ(Read(220)); // 9234 LDA
A=NZ(A&240); // 9236 AND
Write(220,A); // 9238 STA
A=NZ(Read(174)); // 923A LDA
A=NZ(A&32); // 923C AND
return !Z?37450:37440; // 923E BNE
}
int B4_9240(){
A=NZ(Read(138)); // 9240 LDA
return N?37450:37444; // 9242 BMI
}
int B4_9244(){
A=NZ(Read(221)); // 9244 LDA
A=NZ(A^128); // 9246 EOR
Write(221,A); // 9248 STA
return 37450;
}
int B4_924A(){
A=NZ(Read(221)); // 924A LDA
A=NZ(A&16); // 924C AND
return Z?37482:37456; // 924E BEQ
}
int B4_9250(){
A=NZ(Read(221)); // 9250 LDA
A=NZ(A&32); // 9252 AND
return !Z?37471:37462; // 9254 BNE
}
int B4_9256(){
Write(22,NZ(Read(22) +1)); // 9256 INC
return !Z?37482:37466; // 9258 BNE
}
int B4_925A(){
Write(23,NZ(Read(23) +1)); // 925A INC
return 37482; // 925C JMP
}
int B4_925F(){
A=NZ(Read(22)); // 925F LDA
C=true; // 9261 SEC
Add(1^255); // 9262 SBC
Write(22,A); // 9264 STA
return C?37482:37480; // 9266 BCS
}
int B4_9268(){
Write(23,NZ(Read(23) -1)); // 9268 DEC
return 37482;
}
int B4_926A(){
A=NZ(Read(220)); // 926A LDA
A=NZ(A&72); // 926C AND
return !Z?37600:37488; // 926E BNE
}
int B4_9270(){
A=NZ(Read(247)); // 9270 LDA
A=LSR(A); // 9272 LSR
return C?37551:37493; // 9273 BCS
}
int B4_9275(){
A=LSR(A); // 9275 LSR
return !C?37600:37496; // 9276 BCC
}
int B4_9278(){
A=NZ(Read(221)); // 9278 LDA
return N?37511:37500; // 927A BMI
}
int B4_927C(){
A=NZ(Read(220)); // 927C LDA
A=NZ(A&240); // 927E AND
A=NZ(A|8); // 9280 ORA
Write(220,A); // 9282 STA
return 37600; // 9284 JMP
}
int B4_9287(){
A=NZ(Read(221)); // 9287 LDA
A=NZ(A&16); // 9289 AND
return !Z?37531:37517; // 928B BNE
}
int B4_928D(){
A=NZ(Read(22)); // 928D LDA
C=true; // 928F SEC
Add(1^255); // 9290 SBC
Write(22,A); // 9292 STA
return C?37600:37526; // 9294 BCS
}
int B4_9296(){
Write(23,NZ(Read(23) -1)); // 9296 DEC
return 37600; // 9298 JMP
}
int B4_929B(){
A=NZ(Read(21)); // 929B LDA
C=true; // 929D SEC
Add(128^255); // 929E SBC
Write(21,A); // 92A0 STA
A=NZ(Read(22)); // 92A2 LDA
Add(0^255); // 92A4 SBC
Write(22,A); // 92A6 STA
return C?37600:37546; // 92A8 BCS
}
int B4_92AA(){
Write(23,NZ(Read(23) -1)); // 92AA DEC
return 37600; // 92AC JMP
}
int B4_92AF(){
A=NZ(Read(221)); // 92AF LDA
return !N?37566:37555; // 92B1 BPL
}
int B4_92B3(){
A=NZ(Read(220)); // 92B3 LDA
A=NZ(A&240); // 92B5 AND
A=NZ(A|8); // 92B7 ORA
Write(220,A); // 92B9 STA
return 37600; // 92BB JMP
}
int B4_92BE(){
A=NZ(Read(221)); // 92BE LDA
A=NZ(A&16); // 92C0 AND
return !Z?37586:37572; // 92C2 BNE
}
int B4_92C4(){
A=NZ(Read(22)); // 92C4 LDA
C=false; // 92C6 CLC
Add(1); // 92C7 ADC
Write(22,A); // 92C9 STA
return !C?37600:37581; // 92CB BCC
}
int B4_92CD(){
Write(23,NZ(Read(23) +1)); // 92CD INC
return 37600; // 92CF JMP
}
int B4_92D2(){
A=NZ(Read(21)); // 92D2 LDA
A=NZ(A^128); // 92D4 EOR
Write(21,A); // 92D6 STA
return N?37600:37594; // 92D8 BMI
}
int B4_92DA(){
Write(22,NZ(Read(22) +1)); // 92DA INC
return !Z?37600:37598; // 92DC BNE
}
int B4_92DE(){
Write(23,NZ(Read(23) +1)); // 92DE INC
return 37600;
}
int B4_92E0(){
A=NZ(Read(221)); // 92E0 LDA
A=NZ(A&16); // 92E2 AND
return Z?37614:37606; // 92E4 BEQ
}
int B4_92E6(){
A=NZ(Read(221)); // 92E6 LDA
A=NZ(A&32); // 92E8 AND
return Z?37625:37612; // 92EA BEQ
}
int B4_92EC(){
return !Z?37639:37614; // 92EC BNE
}
int B4_92EE(){
A=NZ(Read(247)); // 92EE LDA
A=LSR(A); // 92F0 LSR
return C?37625:37619; // 92F1 BCS
}
int B4_92F3(){
A=LSR(A); // 92F3 LSR
return C?37639:37622; // 92F4 BCS
}
int B4_92F6(){
return 37663; // 92F6 JMP
}
int B4_92F9(){
A=NZ(Read(22)); // 92F9 LDA
Compare(A,236); // 92FB CMP
return !C?37663:37631; // 92FD BCC
}
int B4_92FF(){
A=NZ(Read(230)); // 92FF LDA
A=LSR(A); // 9301 LSR
return !C?37663:37636; // 9302 BCC
}
int B4_9304(){
return 37651; // 9304 JMP
}
int B4_9307(){
A=NZ(Read(22)); // 9307 LDA
Compare(A,16); // 9309 CMP
return C?37663:37645; // 930B BCS
}
int B4_930D(){
A=NZ(Read(230)); // 930D LDA
A=NZ(A&2); // 930F AND
return Z?37663:37651; // 9311 BEQ
}
int B4_9313(){
A=NZ(Read(213)); // 9313 LDA
Write(21,A); // 9315 STA
A=NZ(Read(212)); // 9317 LDA
Write(22,A); // 9319 STA
A=NZ(Read(211)); // 931B LDA
Write(23,A); // 931D STA
return 37663;
}
int B4_931F(){
Bit(Read(221)); // 931F BIT
return V?37670:37667; // 9321 BVS
}
int B4_9323(){
return 38068; // 9323 JMP
}
int B4_9326(){
A=NZ(Read(220)); // 9326 LDA
return !N?37677:37674; // 9328 BPL
}
int B4_932A(){
return 38072; // 932A JMP
}
int B4_932D(){
A=NZ(A&32); // 932D AND
return Z?37719:37681; // 932F BEQ
}
int B4_9331(){
A=NZ(Read(247)); // 9331 LDA
return !N?37709:37685; // 9333 BPL
}
int B4_9335(){
A=NZ(Read(223)); // 9335 LDA
Compare(A,9); // 9337 CMP
return Z?37709:37691; // 9339 BEQ
}
int B4_933B(){
Write(223,NZ(Read(223) +1)); // 933B INC
A=NZ(Read(25)); // 933D LDA
C=true; // 933F SEC
Add(3^255); // 9340 SBC
return C?37704:37700; // 9342 BCS
}
int B4_9344(){
Add(15^255); // 9344 SBC
Write(24,NZ(Read(24) -1)); // 9346 DEC
return 37704;
}
int B4_9348(){
Write(25,A); // 9348 STA
return 37760; // 934A JMP
}
int B4_934D(){
A=NZ(Read(220)); // 934D LDA
A=NZ(A&223); // 934F AND
Write(220,A); // 9351 STA
A=NZ(0); // 9353 LDA
Write(223,A); // 9355 STA
return 37719;
}
int B4_9357(){
A=NZ(Read(223)); // 9357 LDA
Compare(A,16); // 9359 CMP
return C?37777:37725; // 935B BCS
}
int B4_935D(){
X=NZ(A); // 935D TAX
A=NZ(Read(26)); // 935E LDA
C=false; // 9360 CLC
Add(Read(40506+X)); // 9361 ADC
Write(26,A); // 9364 STA
A=NZ(Read(25)); // 9366 LDA
Add(Read(40522+X)); // 9368 ADC
Compare(A,240); // 936B CMP
return !C?37747:37743; // 936D BCC
}
int B4_936F(){
A=NZ(A&15); // 936F AND
Write(24,NZ(Read(24) +1)); // 9371 INC
return 37747;
}
int B4_9373(){
Write(223,NZ(Read(223) +1)); // 9373 INC
C=true; // 9375 SEC
Add(3^255); // 9376 SBC
return C?37758:37754; // 9378 BCS
}
int B4_937A(){
Add(15^255); // 937A SBC
Write(24,NZ(Read(24) -1)); // 937C DEC
return 37758;
}
int B4_937E(){
Write(25,A); // 937E STA
return 37760;
}
int B4_9380(){
Push(147);Push(130);return 39234; // 9380 JSR
}
int B4_9383(){
Bit(Read(36)); // 9383 BIT
return V?37777:37767; // 9385 BVS
}
int B4_9387(){
A=NZ(Read(167)); // 9387 LDA
return !N?37774:37771; // 9389 BPL
}
int B4_938B(){
return 36996; // 938B JMP
}
int B4_938E(){
return 38930; // 938E JMP
}
int B4_9391(){
A=NZ(14); // 9391 LDA
Write(222,A); // 9393 STA
A=NZ(Read(221)); // 9395 LDA
A=NZ(A&191); // 9397 AND
Write(221,A); // 9399 STA
A=NZ(0); // 939B LDA
Write(223,A); // 939D STA
Push(147);Push(161);return 39867; // 939F JSR
}
int B4_93A2(){
Push(147);Push(164);return 39880; // 93A2 JSR
}
int B4_93A5(){
A=NZ(Read(167)); // 93A5 LDA
return !N?37804:37801; // 93A7 BPL
}
int B4_93A9(){
return 36996; // 93A9 JMP
}
int B4_93AC(){
return 38930; // 93AC JMP
}
int B4_93AF(){
A=NZ(Read(167)); // 93AF LDA
return N?37841:37811; // 93B1 BMI
}
int B4_93B3(){
Bit(Read(245)); // 93B3 BIT
return !V?37841:37815; // 93B5 BVC
}
int B4_93B7(){
A=NZ(0); // 93B7 LDA
Write(169,A); // 93B9 STA
A=NZ(4); // 93BB LDA
Write(168,A); // 93BD STA
A=NZ(128); // 93BF LDA
Write(189,A); // 93C1 STA
X=NZ(192); // 93C3 LDX
Bit(Read(166)); // 93C5 BIT
return !V?37839:37833; // 93C7 BVC
}
int B4_93C9(){
X=NZ(X +1); // 93C9 INX
A=NZ(Read(166)); // 93CA LDA
return !N?37839:37838; // 93CC BPL
}
int B4_93CE(){
X=NZ(X +1); // 93CE INX
return 37839;
}
int B4_93CF(){
Write(167,X); // 93CF STX
return 37841;
}
int B4_93D1(){
return 37409; // 93D1 JMP
}
int B4_93D4(){
A=NZ(Read(220)); // 93D4 LDA
return !N?37851:37848; // 93D6 BPL
}
int B4_93D8(){
return 37482; // 93D8 JMP
}
int B4_93DB(){
A=NZ(Read(245)); // 93DB LDA
return !N?37807:37855; // 93DD BPL
}
int B4_93DF(){
X=NZ(Read(221)); // 93DF LDX
A=NZ(X); // 93E1 TXA
A=NZ(A&16); // 93E2 AND
return Z?37869:37862; // 93E4 BEQ
}
int B4_93E6(){
A=NZ(X); // 93E6 TXA
A=ASL(A); // 93E7 ASL
A=ASL(A); // 93E8 ASL
A=NZ(A^Read(221)); // 93E9 EOR
return N?37807:37869; // 93EB BMI
}
int B4_93ED(){
A=NZ(Read(211)); // 93ED LDA
Write(17,A); // 93EF STA
A=NZ(X); // 93F1 TXA
A=ASL(A); // 93F2 ASL
return C?37888:37877; // 93F3 BCS
}
int B4_93F5(){
A=NZ(Read(212)); // 93F5 LDA
Add(10); // 93F7 ADC
return !C?37896:37883; // 93F9 BCC
}
int B4_93FB(){
Write(17,NZ(Read(17) +1)); // 93FB INC
return 37896; // 93FD JMP
}
int B4_9400(){
A=NZ(Read(212)); // 9400 LDA
Add(10^255); // 9402 SBC
return C?37896:37894; // 9404 BCS
}
int B4_9406(){
Write(17,NZ(Read(17) -1)); // 9406 DEC
return 37896;
}
int B4_9408(){
Write(16,A); // 9408 STA
A=NZ(Read(208)); // 940A LDA
Write(19,A); // 940C STA
A=NZ(Read(209)); // 940E LDA
C=true; // 9410 SEC
Add(8^255); // 9411 SBC
return C?37913:37909; // 9413 BCS
}
int B4_9415(){
Add(15^255); // 9415 SBC
Write(19,NZ(Read(19) -1)); // 9417 DEC
return 37913;
}
int B4_9419(){
Write(18,A); // 9419 STA
Push(148);Push(29);return 49152; // 941B JSR
}
int B4_941E(){
A=NZ(Read(204)); // 941E LDA
return (invincible||N)?37937:37922; // 9420 BMI
}
int B4_9422(){
Bit(Read(15)); // 9422 BIT
return !V?37937:37926; // 9424 BVC
}
int B4_9426(){
Write(183,NZ(Read(183) -1)); // 9426 DEC
A=NZ(8); // 9428 LDA
Push(148);Push(44);return 51392; // 942A JSR
}
int B4_942D(){
A=NZ(128); // 942D LDA
Write(204,A); // 942F STA
return 37937;
}
int B4_9431(){
A=NZ(Read(15)); // 9431 LDA
return N?37985:37941; // 9433 BMI
}
int B4_9435(){
A=NZ(Read(18)); // 9435 LDA
C=false; // 9437 CLC
Add(16); // 9438 ADC
Compare(A,240); // 943A CMP
return !C?37954:37950; // 943C BCC
}
int B4_943E(){
A=NZ(A&15); // 943E AND
Write(19,NZ(Read(19) +1)); // 9440 INC
return 37954;
}
int B4_9442(){
Write(18,A); // 9442 STA
Push(148);Push(70);return 49152; // 9444 JSR
}
int B4_9447(){
A=NZ(Read(204)); // 9447 LDA
return (invincible||N)?37978:37963; // 9449 BMI
}
int B4_944B(){
Bit(Read(15)); // 944B BIT
return !V?37978:37967; // 944D BVC
}
int B4_944F(){
Write(183,NZ(Read(183) -1)); // 944F DEC
A=NZ(8); // 9451 LDA
Push(148);Push(85);return 51392; // 9453 JSR
}
int B4_9456(){
A=NZ(128); // 9456 LDA
Write(204,A); // 9458 STA
return 37978;
}
int B4_945A(){
A=NZ(Read(15)); // 945A LDA
return N?37985:37982; // 945C BMI
}
int B4_945E(){
return 37807; // 945E JMP
}
int B4_9461(){
A=NZ(Read(220)); // 9461 LDA
A=NZ(A|224); // 9463 ORA
Write(220,A); // 9465 STA
A=NZ(6); // 9467 LDA
Write(223,A); // 9469 STA
A=NZ(19); // 946B LDA
Write(222,A); // 946D STA
A=NZ(Read(167)); // 946F LDA
A=NZ(A&127); // 9471 AND
Write(167,A); // 9473 STA
return 38005;
}
int B4_9475(){
Write(223,NZ(Read(223) -1)); // 9475 DEC
return Z?38012:38009; // 9477 BEQ
}
int B4_9479(){
return 38924; // 9479 JMP
}
int B4_947C(){
Write(222,NZ(Read(222) +1)); // 947C INC
A=NZ(6); // 947E LDA
Write(223,A); // 9480 STA
A=NZ(Read(222)); // 9482 LDA
Compare(A,22); // 9484 CMP
return !Z?38009:38024; // 9486 BNE
}
int B4_9488(){
A=NZ(10); // 9488 LDA
Push(148);Push(140);return 51392; // 948A JSR
}
int B4_948D(){
A=NZ(Read(221)); // 948D LDA
A=NZ(A^128); // 948F EOR
A=NZ(A|80); // 9491 ORA
A=NZ(A&223); // 9493 AND
return !N?38041:38039; // 9495 BPL
}
int B4_9497(){
A=NZ(A|32); // 9497 ORA
return 38041;
}
int B4_9499(){
Write(221,A); // 9499 STA
A=NZ(Read(220)); // 949B LDA
A=NZ(A&55); // 949D AND
A=NZ(A|32); // 949F ORA
Write(220,A); // 94A1 STA
A=NZ(0); // 94A3 LDA
Write(223,A); // 94A5 STA
A=NZ(Read(174)); // 94A7 LDA
A=NZ(A|32); // 94A9 ORA
Write(174,A); // 94AB STA
A=NZ(13); // 94AD LDA
Write(222,A); // 94AF STA
return 37663; // 94B1 JMP
}
int B4_94B4(){
A=NZ(Read(220)); // 94B4 LDA
return !N?38140:38072; // 94B6 BPL
}
int B4_94B8(){
A=NZ(A&64); // 94B8 AND
return !Z?38005:38076; // 94BA BNE
}
int B4_94BC(){
Write(223,NZ(Read(223) -1)); // 94BC DEC
return Z?38113:38080; // 94BE BEQ
}
int B4_94C0(){
Bit(Read(221)); // 94C0 BIT
return V?38091:38084; // 94C2 BVS
}
int B4_94C4(){
A=NZ(Read(245)); // 94C4 LDA
return !N?38091:38088; // 94C6 BPL
}
int B4_94C8(){
return 38668; // 94C8 JMP
}
int B4_94CB(){
Bit(Read(245)); // 94CB BIT
return !V?38110:38095; // 94CD BVC
}
int B4_94CF(){
Bit(Read(221)); // 94CF BIT
return V?38110:38099; // 94D1 BVS
}
int B4_94D3(){
A=NZ(1); // 94D3 LDA
Write(223,A); // 94D5 STA
A=NZ(255); // 94D7 LDA
Write(220,A); // 94D9 STA
return 38336; // 94DB JMP
}
int B4_94DE(){
return 38282; // 94DE JMP
}
int B4_94E1(){
Bit(Read(221)); // 94E1 BIT
return V?38120:38117; // 94E3 BVS
}
int B4_94E5(){
return 38299; // 94E5 JMP
}
int B4_94E8(){
A=NZ(10); // 94E8 LDA
Push(148);Push(236);return 51392; // 94EA JSR
}
int B4_94ED(){
A=NZ(13); // 94ED LDA
Write(222,A); // 94EF STA
A=NZ(Read(220)); // 94F1 LDA
A=NZ(A&31); // 94F3 AND
A=NZ(A|32); // 94F5 ORA
Write(220,A); // 94F7 STA
return 37663; // 94F9 JMP
}
int B4_94FC(){
A=NZ(Read(223)); // 94FC LDA
Compare(A,5); // 94FE CMP
return C?38152:38146; // 9500 BCS
}
int B4_9502(){
A=NZ(14); // 9502 LDA
Write(222,A); // 9504 STA
return !Z?38175:38152; // 9506 BNE
}
int B4_9508(){
Write(172,NZ(Read(172) -1)); // 9508 DEC
return !Z?38168:38156; // 950A BNE
}
int B4_950C(){
A=NZ(4); // 950C LDA
Write(172,A); // 950E STA
Write(173,NZ(Read(173) +1)); // 9510 INC
A=NZ(A^Read(173)); // 9512 EOR
return !Z?38168:38166; // 9514 BNE
}
int B4_9516(){
Write(173,A); // 9516 STA
return 38168;
}
int B4_9518(){
X=NZ(Read(173)); // 9518 LDX
A=NZ(Read(40340+X)); // 951A LDA
Write(222,A); // 951D STA
return 38175;
}
int B4_951F(){
A=NZ(Read(223)); // 951F LDA
Compare(A,16); // 9521 CMP
return !C?38187:38181; // 9523 BCC
}
int B4_9525(){
A=NZ(16); // 9525 LDA
Write(223,A); // 9527 STA
A=NZ(15); // 9529 LDA
return 38187;
}
int B4_952B(){
X=NZ(A); // 952B TAX
A=NZ(Read(26)); // 952C LDA
C=false; // 952E CLC
Add(Read(40506+X)); // 952F ADC
Write(26,A); // 9532 STA
A=NZ(Read(25)); // 9534 LDA
Add(Read(40522+X)); // 9536 ADC
Compare(A,240); // 9539 CMP
return !C?38209:38205; // 953B BCC
}
int B4_953D(){
A=NZ(A&15); // 953D AND
Write(24,NZ(Read(24) +1)); // 953F INC
return 38209;
}
int B4_9541(){
Write(25,A); // 9541 STA
Write(223,NZ(Read(223) +1)); // 9543 INC
Push(149);Push(71);return 39234; // 9545 JSR
}
int B4_9548(){
Bit(Read(36)); // 9548 BIT
return !V?38289:38220; // 954A BVC
}
int B4_954C(){
A=NZ(0); // 954C LDA
Write(167,A); // 954E STA
Write(210,A); // 9550 STA
A=NZ(Read(209)); // 9552 LDA
X=NZ(A); // 9554 TAX
A=NZ(A&15); // 9555 AND
Compare(A,8); // 9557 CMP
return C?38245:38235; // 9559 BCS
}
int B4_955B(){
A=NZ(X); // 955B TXA
Add(15^255); // 955C SBC
X=NZ(A); // 955E TAX
return C?38245:38241; // 955F BCS
}
int B4_9561(){
X=NZ(224); // 9561 LDX
Write(208,NZ(Read(208) -1)); // 9563 DEC
return 38245;
}
int B4_9565(){
A=NZ(X); // 9565 TXA
A=NZ(A|15); // 9566 ORA
Write(209,A); // 9568 STA
A=NZ(Read(221)); // 956A LDA
A=NZ(A&207); // 956C AND
Write(221,A); // 956E STA
A=NZ(Read(174)); // 9570 LDA
A=NZ(A&223); // 9572 AND
Write(174,A); // 9574 STA
A=NZ(Read(223)); // 9576 LDA
Compare(A,17); // 9578 CMP
return !Z?38299:38268; // 957A BNE
}
int B4_957C(){
A=NZ(Read(247)); // 957C LDA
A=NZ(A&7); // 957E AND
return !Z?38299:38274; // 9580 BNE
}
int B4_9582(){
A=NZ(8); // 9582 LDA
Write(223,A); // 9584 STA
A=NZ(128); // 9586 LDA
Write(220,A); // 9588 STA
return 38282;
}
int B4_958A(){
A=NZ(8); // 958A LDA
Write(222,A); // 958C STA
return 38924; // 958E JMP
}
int B4_9591(){
A=NZ(Read(167)); // 9591 LDA
return !N?38296:38293; // 9593 BPL
}
int B4_9595(){
return 36996; // 9595 JMP
}
int B4_9598(){
return 38930; // 9598 JMP
}
int B4_959B(){
A=NZ(Read(221)); // 959B LDA
A=NZ(A&252); // 959D AND
A=NZ(A|2); // 959F ORA
Write(221,A); // 95A1 STA
X=NZ(6); // 95A3 LDX
A=NZ(Read(247)); // 95A5 LDA
A=NZ(A&3); // 95A7 AND
return Z?38317:38315; // 95A9 BEQ
}
int B4_95AB(){
X=NZ(4); // 95AB LDX
return 38317;
}
int B4_95AD(){
Write(222,X); // 95AD STX
A=NZ(1); // 95AF LDA
Write(223,A); // 95B1 STA
A=NZ(255); // 95B3 LDA
Write(220,A); // 95B5 STA
A=NZ(Read(221)); // 95B7 LDA
A=NZ(A|32); // 95B9 ORA
Write(221,A); // 95BB STA
return 38924; // 95BD JMP
}
int B4_95C0(){
Bit(Read(245)); // 95C0 BIT
return !V?38387:38340; // 95C2 BVC
}
int B4_95C4(){
A=NZ(200); // 95C4 LDA
Write(171,A); // 95C6 STA
A=NZ(11); // 95C8 LDA
Write(170,A); // 95CA STA
A=NZ(Read(221)); // 95CC LDA
A=NZ(A&252); // 95CE AND
Write(221,A); // 95D0 STA
A=NZ(0); // 95D2 LDA
Write(169,A); // 95D4 STA
A=NZ(4); // 95D6 LDA
Write(168,A); // 95D8 STA
X=NZ(128); // 95DA LDX
A=NZ(Read(247)); // 95DC LDA
A=NZ(A&4); // 95DE AND
return Z?38372:38370; // 95E0 BEQ
}
int B4_95E2(){
X=NZ(160); // 95E2 LDX
return 38372;
}
int B4_95E4(){
Bit(Read(166)); // 95E4 BIT
return !V?38382:38376; // 95E6 BVC
}
int B4_95E8(){
X=NZ(X +1); // 95E8 INX
A=NZ(Read(166)); // 95E9 LDA
return !N?38382:38381; // 95EB BPL
}
int B4_95ED(){
X=NZ(X +1); // 95ED INX
return 38382;
}
int B4_95EE(){
Write(167,X); // 95EE STX
return 38924; // 95F0 JMP
}
int B4_95F3(){
return !N?38400:38389; // 95F3 BPL
}
int B4_95F5(){
A=NZ(200); // 95F5 LDA
Write(171,A); // 95F7 STA
A=NZ(11); // 95F9 LDA
Write(170,A); // 95FB STA
return 38668; // 95FD JMP
}
int B4_9600(){
A=NZ(Read(247)); // 9600 LDA
A=NZ(A&7); // 9602 AND
return !Z?38409:38406; // 9604 BNE
}
int B4_9606(){
return 38738; // 9606 JMP
}
int B4_9609(){
Compare(A,4); // 9609 CMP
return !Z?38427:38413; // 960B BNE
}
int B4_960D(){
A=NZ(192); // 960D LDA
Write(171,A); // 960F STA
X=NZ(7); // 9611 LDX
Write(170,X); // 9613 STX
X=NZ(X -1); // 9615 DEX
Write(172,X); // 9616 STX
return 38719; // 9618 JMP
}
int B4_961B(){
A=NZ(200); // 961B LDA
Write(171,A); // 961D STA
A=NZ(10); // 961F LDA
Write(170,A); // 9621 STA
A=NZ(Read(247)); // 9623 LDA
A=ROR(A); // 9625 ROR
A=ROR(A); // 9626 ROR
A=NZ(A^Read(221)); // 9627 EOR
return N?38459:38443; // 9629 BMI
}
int B4_962B(){
A=NZ(Read(221)); // 962B LDA
A=NZ(A^128); // 962D EOR
A=NZ(A|32); // 962F ORA
Write(221,A); // 9631 STA
A=NZ(255); // 9633 LDA
Write(220,A); // 9635 STA
A=NZ(1); // 9637 LDA
Write(223,A); // 9639 STA
return 38459;
}
int B4_963B(){
Write(223,NZ(Read(223) -1)); // 963B DEC
return !Z?38484:38463; // 963D BNE
}
int B4_963F(){
X=NZ(Read(220)); // 963F LDX
X=NZ(X +1); // 9641 INX
Compare(X,7); // 9642 CPX
return !C?38472:38470; // 9644 BCC
}
int B4_9646(){
X=NZ(1); // 9646 LDX
return 38472;
}
int B4_9648(){
Write(220,X); // 9648 STX
A=NZ(Read(40344+X)); // 964A LDA
Write(223,A); // 964D STA
A=NZ(Read(40350+X)); // 964F LDA
Write(222,A); // 9652 STA
return 38484;
}
int B4_9654(){
A=NZ(Read(222)); // 9654 LDA
return !Z?38494:38488; // 9656 BNE
}
int B4_9658(){
A=NZ(Read(221)); // 9658 LDA
A=NZ(A&223); // 965A AND
Write(221,A); // 965C STA
return 38494;
}
int B4_965E(){
X=NZ(1); // 965E LDX
Y=NZ(80); // 9660 LDY
A=NZ(Read(247)); // 9662 LDA
A=LSR(A); // 9664 LSR
return !C?38548:38503; // 9665 BCC
}
int B4_9667(){
Bit(Read(205)); // 9667 BIT
return V?38515:38507; // 9669 BVS
}
int B4_966B(){
return !N?38519:38509; // 966B BPL
}
int B4_966D(){
X=NZ(0); // 966D LDX
Y=NZ(192); // 966F LDY
return !Z?38519:38515; // 9671 BNE
}
int B4_9673(){
X=NZ(2); // 9673 LDX
Y=NZ(0); // 9675 LDY
return 38519;
}
int B4_9677(){
A=NZ(Y); // 9677 TYA
C=false; // 9678 CLC
Add(Read(213)); // 9679 ADC
Write(21,A); // 967B STA
A=NZ(X); // 967D TXA
Add(Read(212)); // 967E ADC
Write(22,A); // 9680 STA
return !C?38534:38532; // 9682 BCC
}
int B4_9684(){
Write(23,NZ(Read(23) +1)); // 9684 INC
return 38534;
}
int B4_9686(){if(arenaRoom()&&wide){return short(r[23]*256+r[22]-arenaBase())>=324?38597:38609;}
A=NZ(Read(22)); // 9686 LDA
Compare(A,236); // 9688 CMP
return !C?38609:38540; // 968A BCC
}
int B4_968C(){
A=NZ(Read(230)); // 968C LDA
A=LSR(A); // 968E LSR
return !C?38609:38545; // 968F BCC
}
int B4_9691(){
return 38597; // 9691 JMP
}
int B4_9694(){
Bit(Read(205)); // 9694 BIT
return V?38560:38552; // 9696 BVS
}
int B4_9698(){
return !N?38564:38554; // 9698 BPL
}
int B4_969A(){
X=NZ(1); // 969A LDX
Y=NZ(240); // 969C LDY
return !Z?38564:38560; // 969E BNE
}
int B4_96A0(){
X=NZ(0); // 96A0 LDX
Y=NZ(160); // 96A2 LDY
return 38564;
}
int B4_96A4(){
A=NZ(Read(213)); // 96A4 LDA
Write(34,Y); // 96A6 STY
C=true; // 96A8 SEC
Add(Read(34)^255); // 96A9 SBC
Write(21,A); // 96AB STA
A=NZ(Read(212)); // 96AD LDA
Write(34,X); // 96AF STX
Add(Read(34)^255); // 96B1 SBC
Write(22,A); // 96B3 STA
return C?38585:38583; // 96B5 BCS
}
int B4_96B7(){
Write(23,NZ(Read(23) -1)); // 96B7 DEC
return 38585;
}
int B4_96B9(){if(arenaRoom()&&wide){return short(r[23]*256+r[22]-arenaBase())< -72?38597:38609;}
A=NZ(Read(22)); // 96B9 LDA
Compare(A,16); // 96BB CMP
return C?38609:38591; // 96BD BCS
}
int B4_96BF(){
A=NZ(Read(230)); // 96BF LDA
A=NZ(A&2); // 96C1 AND
return Z?38609:38597; // 96C3 BEQ
}
int B4_96C5(){
A=NZ(Read(213)); // 96C5 LDA
Write(21,A); // 96C7 STA
A=NZ(Read(212)); // 96C9 LDA
Write(22,A); // 96CB STA
A=NZ(Read(211)); // 96CD LDA
Write(23,A); // 96CF STA
return 38609;
}
int B4_96D1(){
A=NZ(Read(208)); // 96D1 LDA
Write(24,A); // 96D3 STA
A=NZ(Read(210)); // 96D5 LDA
Write(26,A); // 96D7 STA
A=NZ(Read(209)); // 96D9 LDA
C=false; // 96DB CLC
Add(1); // 96DC ADC
Write(25,A); // 96DE STA
Compare(A,240); // 96E0 CMP
return !C?38634:38628; // 96E2 BCC
}
int B4_96E4(){
A=NZ(A&15); // 96E4 AND
Write(25,A); // 96E6 STA
Write(24,NZ(Read(24) +1)); // 96E8 INC
return 38634;
}
int B4_96EA(){
Push(150);Push(236);return 39234; // 96EA JSR
}
int B4_96ED(){
Bit(Read(36)); // 96ED BIT
return V?38665:38641; // 96EF BVS
}
int B4_96F1(){
A=NZ(Read(221)); // 96F1 LDA
A=NZ(A&128); // 96F3 AND
A=NZ(A|1); // 96F5 ORA
Write(221,A); // 96F7 STA
A=NZ(0); // 96F9 LDA
Write(223,A); // 96FB STA
Write(220,A); // 96FD STA
Write(173,A); // 96FF STA
A=NZ(6); // 9701 LDA
Write(172,A); // 9703 STA
A=NZ(14); // 9705 LDA
Write(222,A); // 9707 STA
return 38665;
}
int B4_9709(){
return 38930; // 9709 JMP
}
int B4_970C(){
A=NZ(8); // 970C LDA
Write(223,A); // 970E STA
A=NZ(Read(221)); // 9710 LDA
A=NZ(A&156); // 9712 AND
A=NZ(A|65); // 9714 ORA
Write(221,A); // 9716 STA
A=NZ(Read(247)); // 9718 LDA
A=NZ(A&2); // 971A AND
return Z?38688:38686; // 971C BEQ
}
int B4_971E(){
A=NZ(32); // 971E LDA
return 38688;
}
int B4_9720(){
A=NZ(A|Read(221)); // 9720 ORA
Write(221,A); // 9722 STA
A=NZ(Read(247)); // 9724 LDA
A=NZ(A&3); // 9726 AND
return Z?38700:38698; // 9728 BEQ
}
int B4_972A(){
A=NZ(16); // 972A LDA
return 38700;
}
int B4_972C(){
A=NZ(A|Read(221)); // 972C ORA
Write(221,A); // 972E STA
A=NZ(0); // 9730 LDA
Write(173,A); // 9732 STA
A=NZ(6); // 9734 LDA
Write(172,A); // 9736 STA
A=NZ(128); // 9738 LDA
Write(220,A); // 973A STA
return 37844; // 973C JMP
}
int B4_973F(){
A=NZ(255); // 973F LDA
Write(220,A); // 9741 STA
A=NZ(1); // 9743 LDA
Write(223,A); // 9745 STA
A=NZ(Read(221)); // 9747 LDA
A=NZ(A|32); // 9749 ORA
Write(221,A); // 974B STA
A=NZ(8); // 974D LDA
return 38794; // 974F JMP
}
int B4_9752(){
A=NZ(255); // 9752 LDA
Write(220,A); // 9754 STA
A=NZ(1); // 9756 LDA
Write(223,A); // 9758 STA
A=NZ(Read(221)); // 975A LDA
A=NZ(A|32); // 975C ORA
Write(221,A); // 975E STA
A=NZ(Read(171)); // 9760 LDA
return !N?38792:38756; // 9762 BPL
}
int B4_9764(){
X=NZ(Read(170)); // 9764 LDX
Write(172,NZ(Read(172) -1)); // 9766 DEC
return !Z?38786:38762; // 9768 BNE
}
int B4_976A(){
A=NZ(6); // 976A LDA
Write(172,A); // 976C STA
X=NZ(X +1); // 976E INX
Write(170,X); // 976F STX
Compare(X,14); // 9771 CPX
return !Z?38786:38773; // 9773 BNE
}
int B4_9775(){
X=NZ(0); // 9775 LDX
Write(170,X); // 9777 STX
A=NZ(Read(171)); // 9779 LDA
A=NZ(A&56); // 977B AND
Write(171,A); // 977D STA
return 38792; // 977F JMP
}
int B4_9782(){
A=NZ(Read(38910+X)); // 9782 LDA
return 38794; // 9785 JMP
}
int B4_9788(){
A=NZ(6); // 9788 LDA
return 38794;
}
int B4_978A(){
Write(222,A); // 978A STA
Bit(Read(171)); // 978C BIT
return V?38819:38800; // 978E BVS
}
int B4_9790(){
Write(173,NZ(Read(173) +1)); // 9790 INC
return !Z?38819:38804; // 9792 BNE
}
int B4_9794(){
A=NZ(Read(171)); // 9794 LDA
C=false; // 9796 CLC
Add(16); // 9797 ADC
Write(171,A); // 9799 STA
Compare(A,48); // 979B CMP
return !C?38819:38815; // 979D BCC
}
int B4_979F(){
A=NZ(128); // 979F LDA
Write(171,A); // 97A1 STA
return 38819;
}
int B4_97A3(){
A=NZ(Read(209)); // 97A3 LDA
C=false; // 97A5 CLC
Add(1); // 97A6 ADC
Compare(A,240); // 97A8 CMP
return !C?38832:38828; // 97AA BCC
}
int B4_97AC(){
A=NZ(A&15); // 97AC AND
Write(24,NZ(Read(24) +1)); // 97AE INC
return 38832;
}
int B4_97B0(){
Write(25,A); // 97B0 STA
Bit(Read(205)); // 97B2 BIT
return V?38862:38838; // 97B4 BVS
}
int B4_97B6(){
return !N?38876:38840; // 97B6 BPL
}
int B4_97B8(){
A=NZ(Read(21)); // 97B8 LDA
C=true; // 97BA SEC
Add(128^255); // 97BB SBC
Write(21,A); // 97BD STA
A=NZ(Read(22)); // 97BF LDA
Add(0^255); // 97C1 SBC
Write(22,A); // 97C3 STA
A=NZ(Read(23)); // 97C5 LDA
Add(0^255); // 97C7 SBC
Write(23,A); // 97C9 STA
return 38876; // 97CB JMP
}
int B4_97CE(){
A=NZ(Read(21)); // 97CE LDA
A=NZ(A^128); // 97D0 EOR
Write(21,A); // 97D2 STA
return N?38876:38870; // 97D4 BMI
}
int B4_97D6(){
Write(22,NZ(Read(22) +1)); // 97D6 INC
return !Z?38876:38874; // 97D8 BNE
}
int B4_97DA(){
Write(23,NZ(Read(23) +1)); // 97DA INC
return 38876;
}
int B4_97DC(){
Push(151);Push(222);return 39234; // 97DC JSR
}
int B4_97DF(){
Bit(Read(36)); // 97DF BIT
return V?38907:38883; // 97E1 BVS
}
int B4_97E3(){
A=NZ(Read(221)); // 97E3 LDA
A=NZ(A&128); // 97E5 AND
A=NZ(A|1); // 97E7 ORA
Write(221,A); // 97E9 STA
A=NZ(0); // 97EB LDA
Write(223,A); // 97ED STA
Write(220,A); // 97EF STA
Write(173,A); // 97F1 STA
A=NZ(6); // 97F3 LDA
Write(172,A); // 97F5 STA
A=NZ(14); // 97F7 LDA
Write(222,A); // 97F9 STA
return 38907;
}
int B4_97FB(){
return 38930; // 97FB JMP
}
int B4_980C(){
Push(152);Push(14);return 39867; // 980C JSR
}
int B4_980F(){
Push(152);Push(17);return 39880; // 980F JSR
}
int B4_9812(){if(arenaRoom()&&wide){int x=short(r[23]*256+r[22]-arenaBase()); if(x< -72){r[23]=(arenaBase()>>8)-1;r[22]=184;}if(x>323){r[23]=(arenaBase()>>8)+1;r[22]=67;}}
A=NZ(Read(21)); // 9812 LDA
Write(213,A); // 9814 STA
A=NZ(Read(22)); // 9816 LDA
Write(212,A); // 9818 STA
A=NZ(Read(23)); // 981A LDA
Write(211,A); // 981C STA
A=NZ(Read(26)); // 981E LDA
Write(210,A); // 9820 STA
A=NZ(Read(25)); // 9822 LDA
Write(209,A); // 9824 STA
A=NZ(Read(24)); // 9826 LDA
Write(208,A); // 9828 STA
X=NZ(Read(222)); // 982A LDX
A=NZ(Read(209)); // 982C LDA
C=true; // 982E SEC
Add(Read(40456+X)^255); // 982F SBC
return C?38968:38964; // 9832 BCS
}
int B4_9834(){
Add(15^255); // 9834 SBC
Write(24,NZ(Read(24) -1)); // 9836 DEC
return 38968;
}
int B4_9838(){
Write(25,A); // 9838 STA
A=NZ(X); // 983A TXA
A=ASL(A); // 983B ASL
Y=NZ(A); // 983C TAY
A=NZ(Read(221)); // 983D LDA
return N?38978:38977; // 983F BMI
}
int B4_9841(){
Y=NZ(Y +1); // 9841 INY
return 38978;
}
int B4_9842(){
A=NZ(Read(212)); // 9842 LDA
C=true; // 9844 SEC
Add(Read(40357+Y)^255); // 9845 SBC
Write(22,A); // 9848 STA
return C?38990:38988; // 984A BCS
}
int B4_984C(){
Write(23,NZ(Read(23) -1)); // 984C DEC
return 38990;
}
int B4_984E(){
C=true; // 984E SEC
Add(Read(219)^255); // 984F SBC
Write(215,A); // 9851 STA
A=NZ(Read(213)); // 9853 LDA
return !N?39001:38999; // 9855 BPL
}
int B4_9857(){
Write(215,NZ(Read(215) +1)); // 9857 INC
return 39001;
}
int B4_9859(){
A=NZ(Read(25)); // 9859 LDA
C=true; // 985B SEC
Add(Read(217)^255); // 985C SBC
return C?39010:39008; // 985E BCS
}
int B4_9860(){
Add(15^255); // 9860 SBC
return 39010;
}
int B4_9862(){
X=NZ(Read(210)); // 9862 LDX
return !N?39022:39014; // 9864 BPL
}
int B4_9866(){
Add(0); // 9866 ADC
Compare(A,240); // 9868 CMP
return !C?39022:39020; // 986A BCC
}
int B4_986C(){
A=NZ(A&15); // 986C AND
return 39022;
}
int B4_986E(){
Write(214,A); // 986E STA
A=NZ(Read(212)); // 9870 LDA
C=true; // 9872 SEC
Add(Read(219)^255); // 9873 SBC
return !N?39064:39031; // 9875 BPL
}
int B4_9877(){
A=NZ(A^128); // 9877 EOR
X=NZ(A); // 9879 TAX
A=NZ(Read(213)); // 987A LDA
return !N?39039:39038; // 987C BPL
}
int B4_987E(){
X=NZ(X +1); // 987E INX
return 39039;
}
int B4_987F(){
A=NZ(Read(230)); // 987F LDA
A=LSR(A); // 9881 LSR
return C?39100:39044; // 9882 BCS
}
int B4_9884(){
A=NZ(X); // 9884 TXA
A=NZ(A&3); // 9885 AND
X=NZ(A); // 9887 TAX
A=NZ(A|Read(229)); // 9888 ORA
Write(229,A); // 988A STA
A=NZ(Read(215)); // 988C LDA
Write(215,X); // 988E STX
C=true; // 9890 SEC
Add(Read(215)^255); // 9891 SBC
Write(215,A); // 9893 STA
return 39100; // 9895 JMP
}
int B4_9898(){
Compare(A,112); // 9898 CMP
return C?39100:39068; // 989A BCS
}
int B4_989C(){
A=NZ(A&15); // 989C AND
A=NZ(A^15); // 989E EOR
Add(1); // 98A0 ADC
X=NZ(A); // 98A2 TAX
A=NZ(Read(230)); // 98A3 LDA
A=NZ(A&2); // 98A5 AND
return !Z?39100:39081; // 98A7 BNE
}
int B4_98A9(){
A=NZ(Read(213)); // 98A9 LDA
return !N?39086:39085; // 98AB BPL
}
int B4_98AD(){
X=NZ(X -1); // 98AD DEX
return 39086;
}
int B4_98AE(){
A=NZ(X); // 98AE TXA
X=NZ(A); // 98AF TAX
A=ASL(A); // 98B0 ASL
A=ASL(A); // 98B1 ASL
A=NZ(A|Read(229)); // 98B2 ORA
Write(229,A); // 98B4 STA
A=NZ(X); // 98B6 TXA
C=false; // 98B7 CLC
Add(Read(215)); // 98B8 ADC
Write(215,A); // 98BA STA
return 39100;
}
int B4_98BC(){
A=NZ(Read(209)); // 98BC LDA
C=true; // 98BE SEC
Add(Read(217)^255); // 98BF SBC
return C?39109:39107; // 98C1 BCS
}
int B4_98C3(){
Add(15^255); // 98C3 SBC
return 39109;
}
int B4_98C5(){
Compare(A,136); // 98C5 CMP
return !C?39147:39113; // 98C7 BCC
}
int B4_98C9(){
Add(136^255); // 98C9 SBC
X=NZ(A); // 98CB TAX
A=NZ(Read(230)); // 98CC LDA
A=NZ(A&8); // 98CE AND
return !Z?39187:39122; // 98D0 BNE
}
int B4_98D2(){
A=NZ(X); // 98D2 TXA
A=NZ(A&3); // 98D3 AND
C=false; // 98D5 CLC
A=ROR(A); // 98D6 ROR
A=ROR(A); // 98D7 ROR
A=ROR(A); // 98D8 ROR
A=NZ(A|Read(229)); // 98D9 ORA
Write(229,A); // 98DB STA
A=NZ(Read(214)); // 98DD LDA
Write(214,X); // 98DF STX
C=true; // 98E1 SEC
Add(Read(214)^255); // 98E2 SBC
return C?39185:39142; // 98E4 BCS
}
int B4_98E6(){
Add(15^255); // 98E6 SBC
return 39185; // 98E8 JMP
}
int B4_98EB(){
Compare(A,80); // 98EB CMP
return C?39187:39151; // 98ED BCS
}
int B4_98EF(){
A=NZ(A&15); // 98EF AND
A=NZ(A^15); // 98F1 EOR
Add(1); // 98F3 ADC
X=NZ(A); // 98F5 TAX
A=NZ(Read(230)); // 98F6 LDA
A=NZ(A&4); // 98F8 AND
return !Z?39187:39164; // 98FA BNE
}
int B4_98FC(){
A=NZ(X); // 98FC TXA
A=NZ(A&3); // 98FD AND
A=ASL(A); // 98FF ASL
A=ASL(A); // 9900 ASL
A=ASL(A); // 9901 ASL
A=ASL(A); // 9902 ASL
A=NZ(A|Read(229)); // 9903 ORA
Write(229,A); // 9905 STA
A=NZ(X); // 9907 TXA
C=false; // 9908 CLC
Add(Read(214)); // 9909 ADC
Compare(A,240); // 990B CMP
return !C?39185:39183; // 990D BCC
}
int B4_990F(){
A=NZ(A&15); // 990F AND
return 39185;
}
int B4_9911(){
Write(214,A); // 9911 STA
return 39187;
}
int B4_9913(){
A=NZ(Read(221)); // 9913 LDA
A=NZ(A&128); // 9915 AND
A=LSR(A); // 9917 LSR
Write(32,A); // 9918 STA
A=NZ(Read(204)); // 991A LDA
return !N?39228:39198; // 991C BPL
}
int B4_991E(){
Compare(A,192); // 991E CMP
return !C?39210:39202; // 9920 BCC
}
int B4_9922(){
A=NZ(0); // 9922 LDA
Write(204,A); // 9924 STA
Write(138,A); // 9926 STA
return Z?39228:39210; // 9928 BEQ
}
int B4_992A(){
Write(204,NZ(Read(204) +1)); // 992A INC
A=LSR(A); // 992C LSR
A=NZ(A&48); // 992D AND
return Z?39220:39217; // 992F BEQ
}
int B4_9931(){
return !C?39228:39219; // 9931 BCC
}
int B4_9933(){
return 1+PopWord(); // 9933 RTS
}
int B4_9934(){
return C?39228:39222; // 9934 BCS
}
int B4_9936(){
A=NZ(3); // 9936 LDA
A=NZ(A|Read(32)); // 9938 ORA
Write(32,A); // 993A STA
return 39228;
}
int B4_993C(){
Push(153);Push(62);return 49155; // 993C JSR
}
int B4_993F(){
return 51401; // 993F JMP
}
int B4_9942(){
A=NZ(0); // 9942 LDA
Write(36,A); // 9944 STA
Write(37,A); // 9946 STA
Write(38,A); // 9948 STA
X=NZ(Read(222)); // 994A LDX
A=NZ(Read(221)); // 994C LDA
A=NZ(A&18); // 994E AND
Compare(A,16); // 9950 CMP
return !Z?39260:39252; // 9952 BNE
}
int B4_9954(){
A=NZ(Read(221)); // 9954 LDA
A=NZ(A&32); // 9956 AND
return !Z?39323:39258; // 9958 BNE
}
int B4_995A(){
return Z?39286:39260; // 995A BEQ
}
int B4_995C(){
A=NZ(Read(167)); // 995C LDA
return N?39270:39264; // 995E BMI
}
int B4_9960(){
A=NZ(Read(247)); // 9960 LDA
A=NZ(A&3); // 9962 AND
return !Z?39282:39270; // 9964 BNE
}
int B4_9966(){
A=NZ(Read(205)); // 9966 LDA
A=NZ(A&192); // 9968 AND
return Z?39282:39276; // 996A BEQ
}
int B4_996C(){
Compare(A,128); // 996C CMP
return !Z?39286:39280; // 996E BNE
}
int B4_9970(){
return Z?39323:39282; // 9970 BEQ
}
int B4_9972(){
A=NZ(Read(221)); // 9972 LDA
return N?39323:39286; // 9974 BMI
}
int B4_9976(){
A=NZ(Read(22)); // 9976 LDA
C=false; // 9978 CLC
Add(7); // 9979 ADC
Write(16,A); // 997B STA
Write(35,A); // 997D STA
A=NZ(Read(23)); // 997F LDA
Add(0); // 9981 ADC
Write(17,A); // 9983 STA
A=NZ(Read(212)); // 9985 LDA
Add(7); // 9987 ADC
Write(34,A); // 9989 STA
A=NZ(Read(22)); // 998B LDA
C=true; // 998D SEC
Add(7^255); // 998E SBC
Write(28,A); // 9990 STA
A=NZ(Read(23)); // 9992 LDA
Add(0^255); // 9994 SBC
Write(29,A); // 9996 STA
return 39357; // 9998 JMP
}
int B4_999B(){
A=NZ(Read(22)); // 999B LDA
C=true; // 999D SEC
Add(7^255); // 999E SBC
Write(16,A); // 99A0 STA
Write(35,A); // 99A2 STA
A=NZ(Read(23)); // 99A4 LDA
Add(0^255); // 99A6 SBC
Write(17,A); // 99A8 STA
A=NZ(Read(212)); // 99AA LDA
Add(7^255); // 99AC SBC
Write(34,A); // 99AE STA
A=NZ(Read(22)); // 99B0 LDA
C=false; // 99B2 CLC
Add(7); // 99B3 ADC
Write(28,A); // 99B5 STA
A=NZ(Read(23)); // 99B7 LDA
Add(0); // 99B9 ADC
Write(29,A); // 99BB STA
return 39357;
}
int B4_99BD(){
A=NZ(Read(21)); // 99BD LDA
return !N?39375:39361; // 99BF BPL
}
int B4_99C1(){
Write(16,NZ(Read(16) +1)); // 99C1 INC
return !Z?39367:39365; // 99C3 BNE
}
int B4_99C5(){
Write(17,NZ(Read(17) +1)); // 99C5 INC
return 39367;
}
int B4_99C7(){
Write(28,NZ(Read(28) +1)); // 99C7 INC
return !Z?39373:39371; // 99C9 BNE
}
int B4_99CB(){
Write(29,NZ(Read(29) +1)); // 99CB INC
return 39373;
}
int B4_99CD(){
Write(35,NZ(Read(35) +1)); // 99CD INC
return 39375;
}
int B4_99CF(){
A=NZ(Read(213)); // 99CF LDA
return !N?39381:39379; // 99D1 BPL
}
int B4_99D3(){
Write(34,NZ(Read(34) +1)); // 99D3 INC
return 39381;
}
int B4_99D5(){
A=NZ(Read(34)); // 99D5 LDA
A=NZ(A&15); // 99D7 AND
Write(34,A); // 99D9 STA
A=NZ(Read(35)); // 99DB LDA
A=NZ(A&15); // 99DD AND
Write(35,A); // 99DF STA
Bit(Read(221)); // 99E1 BIT
return !V?39425:39397; // 99E3 BVC
}
int B4_99E5(){
A=NZ(Read(25)); // 99E5 LDA
C=true; // 99E7 SEC
Add(16^255); // 99E8 SBC
return C?39454:39404; // 99EA BCS
}
int B4_99EC(){
Compare(A,240); // 99EC CMP
return C?39413:39408; // 99EE BCS
}
int B4_99F0(){
Add(15^255); // 99F0 SBC
return 39415; // 99F2 JMP
}
int B4_99F5(){
A=NZ(A&239); // 99F5 AND
return 39415;
}
int B4_99F7(){
Write(18,A); // 99F7 STA
Write(30,A); // 99F9 STA
X=NZ(Read(24)); // 99FB LDX
X=NZ(X -1); // 99FD DEX
return 39460; // 99FE JMP
}
int B4_9A01(){
A=NZ(Read(25)); // 9A01 LDA
C=false; // 9A03 CLC
Add(16); // 9A04 ADC
return !C?39438:39432; // 9A06 BCC
}
int B4_9A08(){
A=NZ(A&15); // 9A08 AND
Add(15); // 9A0A ADC
return !Z?39444:39438; // 9A0C BNE
}
int B4_9A0E(){
Compare(A,240); // 9A0E CMP
return !C?39454:39442; // 9A10 BCC
}
int B4_9A12(){
A=NZ(A&15); // 9A12 AND
return 39444;
}
int B4_9A14(){
Write(18,A); // 9A14 STA
Write(30,A); // 9A16 STA
X=NZ(Read(24)); // 9A18 LDX
X=NZ(X +1); // 9A1A INX
return 39460; // 9A1B JMP
}
int B4_9A1E(){
Write(18,A); // 9A1E STA
Write(30,A); // 9A20 STA
X=NZ(Read(24)); // 9A22 LDX
return 39460;
}
int B4_9A24(){
Write(19,X); // 9A24 STX
Write(31,X); // 9A26 STX
Push(154);Push(42);return 49152; // 9A28 JSR
}
int B4_9A2B(){
A=NZ(Read(15)); // 9A2B LDA
A=ASL(A); // 9A2D ASL
Write(37,ROR(Read(37))); // 9A2E ROR
A=ASL(A); // 9A30 ASL
Write(38,ROR(Read(38))); // 9A31 ROR
Bit(Read(221)); // 9A33 BIT
return !V?39499:39479; // 9A35 BVC
}
int B4_9A37(){
A=NZ(Read(18)); // 9A37 LDA
C=false; // 9A39 CLC
Add(15); // 9A3A ADC
Write(18,A); // 9A3C STA
Compare(A,240); // 9A3E CMP
return !C?39512:39490; // 9A40 BCC
}
int B4_9A42(){
A=NZ(A&15); // 9A42 AND
Write(18,A); // 9A44 STA
Write(19,NZ(Read(19) +1)); // 9A46 INC
return 39512; // 9A48 JMP
}
int B4_9A4B(){
A=NZ(Read(18)); // 9A4B LDA
C=true; // 9A4D SEC
Add(15^255); // 9A4E SBC
return C?39510:39506; // 9A50 BCS
}
int B4_9A52(){
Add(15^255); // 9A52 SBC
Write(19,NZ(Read(19) -1)); // 9A54 DEC
return 39510;
}
int B4_9A56(){
Write(18,A); // 9A56 STA
return 39512;
}
int B4_9A58(){
Push(154);Push(90);return 49152; // 9A58 JSR
}
int B4_9A5B(){
A=NZ(Read(15)); // 9A5B LDA
A=ASL(A); // 9A5D ASL
Write(37,ROR(Read(37))); // 9A5E ROR
A=ASL(A); // 9A60 ASL
Write(38,ROR(Read(38))); // 9A61 ROR
Bit(Read(221)); // 9A63 BIT
return !V?39547:39527; // 9A65 BVC
}
int B4_9A67(){
A=NZ(Read(18)); // 9A67 LDA
C=false; // 9A69 CLC
Add(15); // 9A6A ADC
Write(18,A); // 9A6C STA
Compare(A,240); // 9A6E CMP
return !C?39560:39538; // 9A70 BCC
}
int B4_9A72(){
A=NZ(A&15); // 9A72 AND
Write(18,A); // 9A74 STA
Write(19,NZ(Read(19) +1)); // 9A76 INC
return 39560; // 9A78 JMP
}
int B4_9A7B(){
A=NZ(Read(18)); // 9A7B LDA
C=true; // 9A7D SEC
Add(15^255); // 9A7E SBC
return C?39558:39554; // 9A80 BCS
}
int B4_9A82(){
Add(15^255); // 9A82 SBC
Write(19,NZ(Read(19) -1)); // 9A84 DEC
return 39558;
}
int B4_9A86(){
Write(18,A); // 9A86 STA
return 39560;
}
int B4_9A88(){
Push(154);Push(138);return 49152; // 9A88 JSR
}
int B4_9A8B(){
A=NZ(Read(15)); // 9A8B LDA
A=ASL(A); // 9A8D ASL
Write(37,ROR(Read(37))); // 9A8E ROR
A=ASL(A); // 9A90 ASL
Write(38,ROR(Read(38))); // 9A91 ROR
A=NZ(Read(28)); // 9A93 LDA
Write(16,A); // 9A95 STA
A=NZ(Read(29)); // 9A97 LDA
Write(17,A); // 9A99 STA
A=NZ(Read(30)); // 9A9B LDA
Write(18,A); // 9A9D STA
A=NZ(Read(31)); // 9A9F LDA
Write(19,A); // 9AA1 STA
A=NZ(Read(37)); // 9AA3 LDA
A=NZ(A&32); // 9AA5 AND
return !Z?39614:39593; // 9AA7 BNE
}
int B4_9AA9(){
Bit(Read(221)); // 9AA9 BIT
return !V?39614:39597; // 9AAB BVC
}
int B4_9AAD(){
A=NZ(Read(18)); // 9AAD LDA
C=false; // 9AAF CLC
Add(8); // 9AB0 ADC
Write(18,A); // 9AB2 STA
Compare(A,240); // 9AB4 CMP
return !C?39614:39608; // 9AB6 BCC
}
int B4_9AB8(){
A=NZ(A&15); // 9AB8 AND
Write(18,A); // 9ABA STA
Write(19,NZ(Read(19) +1)); // 9ABC INC
return 39614;
}
int B4_9ABE(){
Push(154);Push(192);return 49152; // 9ABE JSR
}
int B4_9AC1(){
A=NZ(Read(15)); // 9AC1 LDA
A=ASL(A); // 9AC3 ASL
Write(37,ROR(Read(37))); // 9AC4 ROR
A=ASL(A); // 9AC6 ASL
Write(38,ROR(Read(38))); // 9AC7 ROR
A=NZ(Read(204)); // 9AC9 LDA
return (invincible||N)?39701:39629; // 9ACB BMI
}
int B4_9ACD(){
A=NZ(Read(38)); // 9ACD LDA
return Z?39701:39633; // 9ACF BEQ
}
int B4_9AD1(){
A=NZ(A&96); // 9AD1 AND
return !Z?39690:39637; // 9AD3 BNE
}
int B4_9AD5(){
A=NZ(Read(37)); // 9AD5 LDA
A=NZ(A&144); // 9AD7 AND
return Z?39701:39643; // 9AD9 BEQ
}
int B4_9ADB(){
A=NZ(Read(23)); // 9ADB LDA
Write(17,A); // 9ADD STA
A=NZ(Read(22)); // 9ADF LDA
Write(16,A); // 9AE1 STA
A=NZ(Read(24)); // 9AE3 LDA
Write(19,A); // 9AE5 STA
A=NZ(Read(25)); // 9AE7 LDA
C=false; // 9AE9 CLC
Add(17); // 9AEA ADC
Write(18,A); // 9AEC STA
return !C?39671:39664; // 9AEE BCC
}
int B4_9AF0(){
A=NZ(A&15); // 9AF0 AND
A=NZ(A|16); // 9AF2 ORA
return 39677; // 9AF4 JMP
}
int B4_9AF7(){
Compare(A,240); // 9AF7 CMP
return !C?39681:39675; // 9AF9 BCC
}
int B4_9AFB(){
A=NZ(A&15); // 9AFB AND
return 39677;
}
int B4_9AFD(){
Write(18,A); // 9AFD STA
Write(19,NZ(Read(19) +1)); // 9AFF INC
return 39681;
}
int B4_9B01(){
Push(155);Push(3);return 49152; // 9B01 JSR
}
int B4_9B04(){
Bit(Read(15)); // 9B04 BIT
return !N?39690:39688; // 9B06 BPL
}
int B4_9B08(){
return !V?39701:39690; // 9B08 BVC
}
int B4_9B0A(){
Write(183,NZ(Read(183) -1)); // 9B0A DEC
A=NZ(8); // 9B0C LDA
Push(155);Push(16);return 51392; // 9B0E JSR
}
int B4_9B11(){
A=NZ(128); // 9B11 LDA
Write(204,A); // 9B13 STA
return 39701;
}
int B4_9B15(){
A=NZ(Read(37)); // 9B15 LDA
return !Z?39706:39705; // 9B17 BNE
}
int B4_9B19(){
return 1+PopWord(); // 9B19 RTS
}
int B4_9B1A(){
A=NZ(Read(37)); // 9B1A LDA
A=NZ(A&16); // 9B1C AND
return Z?39813:39712; // 9B1E BEQ
}
int B4_9B20(){
A=NZ(Read(221)); // 9B20 LDA
A=NZ(A&16); // 9B22 AND
return !Z?39736:39718; // 9B24 BNE
}
int B4_9B26(){
A=NZ(Read(221)); // 9B26 LDA
return !N?39742:39722; // 9B28 BPL
}
int B4_9B2A(){
A=NZ(Read(34)); // 9B2A LDA
Compare(A,2); // 9B2C CMP
return C?39770:39728; // 9B2E BCS
}
int B4_9B30(){
A=NZ(Read(35)); // 9B30 LDA
Compare(A,14); // 9B32 CMP
return !C?39770:39734; // 9B34 BCC
}
int B4_9B36(){
return C?39754:39736; // 9B36 BCS
}
int B4_9B38(){
A=NZ(Read(221)); // 9B38 LDA
A=NZ(A&32); // 9B3A AND
return !Z?39722:39742; // 9B3C BNE
}
int B4_9B3E(){
A=NZ(Read(34)); // 9B3E LDA
Compare(A,14); // 9B40 CMP
return !C?39770:39748; // 9B42 BCC
}
int B4_9B44(){
A=NZ(Read(35)); // 9B44 LDA
Compare(A,2); // 9B46 CMP
return C?39770:39754; // 9B48 BCS
}
int B4_9B4A(){
A=NZ(Read(37)); // 9B4A LDA
return N?39770:39758; // 9B4C BMI
}
int B4_9B4E(){
Push(155);Push(80);return 39867; // 9B4E JSR
}
int B4_9B51(){
A=NZ(Read(36)); // 9B51 LDA
A=NZ(A|128); // 9B53 ORA
Write(36,A); // 9B55 STA
return 39794; // 9B57 JMP
}
int B4_9B5A(){
Push(155);Push(92);return 39880; // 9B5A JSR
}
int B4_9B5D(){
A=NZ(Read(36)); // 9B5D LDA
A=NZ(A|64); // 9B5F ORA
Write(36,A); // 9B61 STA
A=NZ(Read(37)); // 9B63 LDA
A=NZ(A&96); // 9B65 AND
return Z?39794:39785; // 9B67 BEQ
}
int B4_9B69(){
Push(155);Push(107);return 39867; // 9B69 JSR
}
int B4_9B6C(){
A=NZ(Read(36)); // 9B6C LDA
A=NZ(A|128); // 9B6E ORA
Write(36,A); // 9B70 STA
return 39794;
}
int B4_9B72(){
A=NZ(Read(37)); // 9B72 LDA
A=NZ(A&32); // 9B74 AND
return Z?39812:39800; // 9B76 BEQ
}
int B4_9B78(){
A=NZ(Read(221)); // 9B78 LDA
A=NZ(A&239); // 9B7A AND
Write(221,A); // 9B7C STA
A=NZ(Read(174)); // 9B7E LDA
A=NZ(A&223); // 9B80 AND
Write(174,A); // 9B82 STA
return 39812;
}
int B4_9B84(){
return 1+PopWord(); // 9B84 RTS
}
int B4_9B85(){
A=NZ(Read(37)); // 9B85 LDA
A=NZ(A&96); // 9B87 AND
return Z?39828:39819; // 9B89 BEQ
}
int B4_9B8B(){
Push(155);Push(141);return 39867; // 9B8B JSR
}
int B4_9B8E(){
A=NZ(Read(36)); // 9B8E LDA
A=NZ(A|128); // 9B90 ORA
Write(36,A); // 9B92 STA
return 39828;
}
int B4_9B94(){
A=NZ(Read(37)); // 9B94 LDA
return !N?39841:39832; // 9B96 BPL
}
int B4_9B98(){
Push(155);Push(154);return 39880; // 9B98 JSR
}
int B4_9B9B(){
A=NZ(Read(36)); // 9B9B LDA
A=NZ(A|64); // 9B9D ORA
Write(36,A); // 9B9F STA
return 39841;
}
int B4_9BA1(){
return 1+PopWord(); // 9BA1 RTS
}
int B4_9BBB(){
A=NZ(Read(211)); // 9BBB LDA
Write(23,A); // 9BBD STA
A=NZ(Read(212)); // 9BBF LDA
Write(22,A); // 9BC1 STA
A=NZ(Read(213)); // 9BC3 LDA
Write(21,A); // 9BC5 STA
return 1+PopWord(); // 9BC7 RTS
}
int B4_9BC8(){
A=NZ(Read(208)); // 9BC8 LDA
Write(24,A); // 9BCA STA
A=NZ(Read(209)); // 9BCC LDA
Write(25,A); // 9BCE STA
A=NZ(Read(210)); // 9BD0 LDA
Write(26,A); // 9BD2 STA
return 1+PopWord(); // 9BD4 RTS
}
int B4_9BD5(){
A=NZ(Read(166)); // 9BD5 LDA
return N?39944:39897; // 9BD7 BMI
}
int B4_9BD9(){
A=NZ(A&16); // 9BD9 AND
return Z?39904:39901; // 9BDB BEQ
}
int B4_9BDD(){
return 40015; // 9BDD JMP
}
int B4_9BE0(){
A=NZ(3); // 9BE0 LDA
Write(7,A); // 9BE2 STA
Push(155);Push(230);return 40056; // 9BE4 JSR
}
int B4_9BE7(){
return !N?39914:39913; // 9BE7 BPL
}
int B4_9BE9(){
return 1+PopWord(); // 9BE9 RTS
}
int B4_9BEA(){
A=NZ(Read(166)); // 9BEA LDA
A=LSR(A); // 9BEC LSR
return C?39943:39919; // 9BED BCS
}
int B4_9BEF(){
A=NZ(Read(166)); // 9BEF LDA
A=NZ(A&7); // 9BF1 AND
return !Z?39943:39925; // 9BF3 BNE
}
int B4_9BF5(){
Push(155);Push(247);return 40086; // 9BF5 JSR
}
int B4_9BF8(){
A=NZ(0); // 9BF8 LDA
Write(1402+X,A); // 9BFA STA
A=NZ(3); // 9BFD LDA
Write(1354+X,A); // 9BFF STA
A=NZ(13); // 9C02 LDA
Push(156);Push(6);return 51392; // 9C04 JSR
}
int B4_9C07(){
return 1+PopWord(); // 9C07 RTS
}
int B4_9C08(){
A=NZ(2); // 9C08 LDA
Write(7,A); // 9C0A STA
Push(156);Push(14);return 40056; // 9C0C JSR
}
int B4_9C0F(){
return !N?39954:39953; // 9C0F BPL
}
int B4_9C11(){
return 1+PopWord(); // 9C11 RTS
}
int B4_9C12(){
Push(156);Push(20);return 40086; // 9C12 JSR
}
int B4_9C15(){
A=NZ(0); // 9C15 LDA
Write(1482+X,A); // 9C17 STA
A=NZ(13); // 9C1A LDA
Write(1402+X,A); // 9C1C STA
A=NZ(1); // 9C1F LDA
Write(1354+X,A); // 9C21 STA
A=NZ(Read(1370+X)); // 9C24 LDA
A=ASL(A); // 9C27 ASL
return !N?39995:39978; // 9C28 BPL
}
int B4_9C2A(){
A=NZ(Read(1434+X)); // 9C2A LDA
C=false; // 9C2D CLC
Add(2); // 9C2E ADC
Write(1434+X,A); // 9C30 STA
return !C?40009:39989; // 9C33 BCC
}
int B4_9C35(){
Write(1418+X,NZ(Read(1418+X) +1)); // 9C35 INC
return 40009; // 9C38 JMP
}
int B4_9C3B(){
A=NZ(Read(1434+X)); // 9C3B LDA
C=true; // 9C3E SEC
Add(2^255); // 9C3F SBC
Write(1434+X,A); // 9C41 STA
return C?40009:40006; // 9C44 BCS
}
int B4_9C46(){
Write(1418+X,NZ(Read(1418+X) -1)); // 9C46 DEC
return 40009;
}
int B4_9C49(){
A=NZ(6); // 9C49 LDA
Push(156);Push(77);return 51392; // 9C4B JSR
}
int B4_9C4E(){
return 1+PopWord(); // 9C4E RTS
}
int B4_9C4F(){
A=NZ(1); // 9C4F LDA
Write(7,A); // 9C51 STA
Push(156);Push(85);return 40056; // 9C53 JSR
}
int B4_9C56(){
return !N?40025:40024; // 9C56 BPL
}
int B4_9C58(){
return 1+PopWord(); // 9C58 RTS
}
int B4_9C59(){
Push(156);Push(91);return 40086; // 9C59 JSR
}
int B4_9C5C(){
A=NZ(14); // 9C5C LDA
Push(156);Push(96);return 51392; // 9C5E JSR
}
int B4_9C61(){
A=NZ(3); // 9C61 LDA
Write(1402+X,A); // 9C63 STA
A=NZ(2); // 9C66 LDA
Write(1354+X,A); // 9C68 STA
A=NZ(Read(221)); // 9C6B LDA
A=NZ(A&128); // 9C6D AND
A=NZ(A^128); // 9C6F EOR
A=NZ(A|Read(1386+X)); // 9C71 ORA
Write(1386+X,A); // 9C74 STA
return 40055;
}
int B4_9C77(){
return 1+PopWord(); // 9C77 RTS
}
int B4_9C78(){
A=NZ(infiniteAmmo?99:Read(184)); // 9C78 LDA
C=true; // 9C7A SEC
Add(Read(7)^255); // 9C7B SBC
Compare(A,100); // 9C7D CMP
return C?40081:40065; // 9C7F BCS
}
int B4_9C81(){
if(!infiniteAmmo)Write(184,A); // 9C81 STA
C=true; // 9C83 SEC
Add(Read(7)^255); // 9C84 SBC
Compare(A,100); // 9C86 CMP
return !C?40078:40074; // 9C88 BCC
}
int B4_9C8A(){
A=NZ(128); // 9C8A LDA
Write(185,A); // 9C8C STA
return 40078;
}
int B4_9C8E(){
A=NZ(0); // 9C8E LDA
return 1+PopWord(); // 9C90 RTS
}
int B4_9C91(){
A=NZ(128); // 9C91 LDA
Write(185,A); // 9C93 STA
return 1+PopWord(); // 9C95 RTS
}
int B4_9C96(){
A=NZ(Read(1264)); // 9C96 LDA
A=NZ(A&224); // 9C99 AND
return Z?40055:40093; // 9C9B BEQ
}
int B4_9C9D(){
X=NZ(255); // 9C9D LDX
return 40095;
}
int B4_9C9F(){
A=ASL(A); // 9C9F ASL
X=NZ(X +1); // 9CA0 INX
return !C?40095:40099; // 9CA1 BCC
}
int B4_9CA3(){
A=NZ(0); // 9CA3 LDA
Write(1386+X,A); // 9CA5 STA
A=NZ(Read(40274+X)); // 9CA8 LDA
A=NZ(A|Read(165)); // 9CAB ORA
Write(165,A); // 9CAD STA
A=NZ(Read(40277+X)); // 9CAF LDA
A=NZ(A|Read(166)); // 9CB2 ORA
Write(166,A); // 9CB4 STA
A=NZ(Read(40271+X)); // 9CB6 LDA
A=NZ(A&Read(1264)); // 9CB9 AND
Write(1264,A); // 9CBC STA
Y=NZ(Read(211)); // 9CBF LDY
A=NZ(Read(221)); // 9CC1 LDA
return N?40152:40133; // 9CC3 BMI
}
int B4_9CC5(){
A=NZ(0); // 9CC5 LDA
Write(1370+X,A); // 9CC7 STA
A=NZ(Read(212)); // 9CCA LDA
C=false; // 9CCC CLC
Add(16); // 9CCD ADC
Write(1434+X,A); // 9CCF STA
return !C?40168:40148; // 9CD2 BCC
}
int B4_9CD4(){
Y=NZ(Y +1); // 9CD4 INY
return 40168; // 9CD5 JMP
}
int B4_9CD8(){
A=NZ(64); // 9CD8 LDA
Write(1370+X,A); // 9CDA STA
A=NZ(Read(212)); // 9CDD LDA
C=true; // 9CDF SEC
Add(16^255); // 9CE0 SBC
Write(1434+X,A); // 9CE2 STA
return C?40168:40167; // 9CE5 BCS
}
int B4_9CE7(){
Y=NZ(Y -1); // 9CE7 DEY
return 40168;
}
int B4_9CE8(){
A=NZ(Y); // 9CE8 TYA
Write(1418+X,A); // 9CE9 STA
Y=NZ(Read(208)); // 9CEC LDY
A=NZ(Read(247)); // 9CEE LDA
A=NZ(A&4); // 9CF0 AND
return !Z?40203:40180; // 9CF2 BNE
}
int B4_9CF4(){
A=NZ(Read(209)); // 9CF4 LDA
C=true; // 9CF6 SEC
Add(6^255); // 9CF7 SBC
Write(1466+X,A); // 9CF9 STA
return C?40196:40190; // 9CFC BCS
}
int B4_9CFE(){
Add(15^255); // 9CFE SBC
Write(1466+X,A); // 9D00 STA
Y=NZ(Y -1); // 9D03 DEY
return 40196;
}
int B4_9D04(){
A=NZ(Y); // 9D04 TYA
Write(1450+X,A); // 9D05 STA
return 40225; // 9D08 JMP
}
int B4_9D0B(){
A=NZ(Read(209)); // 9D0B LDA
C=false; // 9D0D CLC
Add(2); // 9D0E ADC
Write(1466+X,A); // 9D10 STA
Compare(A,240); // 9D13 CMP
return !C?40221:40215; // 9D15 BCC
}
int B4_9D17(){
A=NZ(A&15); // 9D17 AND
Write(1466+X,A); // 9D19 STA
Y=NZ(Y +1); // 9D1C INY
return 40221;
}
int B4_9D1D(){
A=NZ(Y); // 9D1D TYA
Write(1450+X,A); // 9D1E STA
return 40225;
}
int B4_9D21(){
A=NZ(Read(1418+X)); // 9D21 LDA
Write(1290+X,A); // 9D24 STA
A=NZ(Read(1434+X)); // 9D27 LDA
C=true; // 9D2A SEC
Add(4^255); // 9D2B SBC
Write(1306+X,A); // 9D2D STA
return C?40245:40242; // 9D30 BCS
}
int B4_9D32(){
Write(1290+X,NZ(Read(1290+X) -1)); // 9D32 DEC
return 40245;
}
int B4_9D35(){
A=NZ(Read(1450+X)); // 9D35 LDA
Write(1322+X,A); // 9D38 STA
A=NZ(Read(1466+X)); // 9D3B LDA
C=true; // 9D3E SEC
Add(4^255); // 9D3F SBC
Write(1338+X,A); // 9D41 STA
return C?40270:40262; // 9D44 BCS
}
int B4_9D46(){
Add(15^255); // 9D46 SBC
Write(1338+X,A); // 9D48 STA
Write(1322+X,NZ(Read(1322+X) -1)); // 9D4B DEC
return 40270;
}
int B4_9D4E(){
return 1+PopWord(); // 9D4E RTS
}
int B6_9BB0(){
Y=NZ(Read(214)); // 9BB0 LDY
Write(7,Y); // 9BB2 STY
X=NZ(Read(222)); // 9BB4 LDX
A=NZ(Read(40251+X)); // 9BB6 LDA
Write(195,A); // 9BB9 STA
A=NZ(Read(40201+X)); // 9BBB LDA
Write(8,A); // 9BBE STA
Bit(Read(32)); // 9BC0 BIT
return !V?39900:39876; // 9BC2 BVC
}
int B6_9BC4(){
A=NZ(Read(215)); // 9BC4 LDA
Write(144,A); // 9BC6 STA
C=false; // 9BC8 CLC
Add(8); // 9BC9 ADC
Write(145,A); // 9BCB STA
Add(8); // 9BCD ADC
Write(146,A); // 9BCF STA
Add(8); // 9BD1 ADC
Write(147,A); // 9BD3 STA
Add(8); // 9BD5 ADC
Write(148,A); // 9BD7 STA
return 39924; // 9BD9 JMP
}
int B6_9BDC(){
A=ASL(A); // 9BDC ASL
A=ASL(A); // 9BDD ASL
A=ASL(A); // 9BDE ASL
Add(Read(215)); // 9BDF ADC
Write(144,A); // 9BE1 STA
C=true; // 9BE3 SEC
Add(8^255); // 9BE4 SBC
Write(145,A); // 9BE6 STA
Add(8^255); // 9BE8 SBC
Write(146,A); // 9BEA STA
Add(8^255); // 9BEC SBC
Write(147,A); // 9BEE STA
Add(8^255); // 9BF0 SBC
Write(148,A); // 9BF2 STA
return 39924;
}
int B6_9BF4(){
Y=NZ(8); // 9BF4 LDY
Write(33,Y); // 9BF6 STY
Y=NZ(0); // 9BF8 LDY
Write(5,Y); // 9BFA STY
Write(13,Y); // 9BFC STY
A=NZ(X); // 9BFE TXA
A=ASL(A); // 9BFF ASL
X=NZ(A); // 9C00 TAX
A=NZ(Read(40101+X)); // 9C01 LDA
Write(0,A); // 9C04 STA
A=NZ(Read(40102+X)); // 9C06 LDA
Write(1,A); // 9C09 STA
X=NZ(Read(239)); // 9C0B LDX
A=NZ(Read(174)); // 9C0D LDA
return N?40027:39953; // 9C0F BMI
}
int B6_9C11(){
C=false; // 9C11 CLC
return 39954;
}
int B6_9C12(){
Y=NZ(Read(5)); // 9C12 LDY
A=NZ(Read(Word(0)+Y)); // 9C14 LDA
return Z?39994:39960; // 9C16 BEQ
}
int B6_9C18(){
Write(513+X,A); // 9C18 STA
A=NZ(Read(7)); // 9C1B LDA
Write(512+X,A); // 9C1D STA
Y=NZ(Read(13)); // 9C20 LDY
A=NZ(Read(128+Y)); // 9C22 LDA
A=NZ(A|Read(32)); // 9C25 ORA
Write(514+X,A); // 9C27 STA
Y=NZ(Read(8)); // 9C2A LDY
A=NZ(Read(144+Y)); // 9C2C LDA
Write(515+X,A); // 9C2F STA
A=NZ(X); // 9C32 TXA
Add(4); // 9C33 ADC
X=NZ(A); // 9C35 TAX
Write(228,NZ(Read(228) -1)); // 9C36 DEC
return Z?40026:39994; // 9C38 BEQ
}
int B6_9C3A(){
Write(5,NZ(Read(5) +1)); // 9C3A INC
Write(13,NZ(Read(13) +1)); // 9C3C INC
A=NZ(Read(7)); // 9C3E LDA
Add(8); // 9C40 ADC
Write(7,A); // 9C42 STA
Write(33,LSR(Read(33))); // 9C44 LSR
return !C?39954:40008; // 9C46 BCC
}
int B6_9C48(){
A=NZ(0); // 9C48 LDA
Write(13,A); // 9C4A STA
A=NZ(8); // 9C4C LDA
Write(33,A); // 9C4E STA
A=NZ(Read(214)); // 9C50 LDA
Write(7,A); // 9C52 STA
Write(8,NZ(Read(8) -1)); // 9C54 DEC
return !N?39953:40024; // 9C56 BPL
}
int B6_9C58(){
Write(239,X); // 9C58 STX
return 40026;
}
int B6_9C5A(){
return 1+PopWord(); // 9C5A RTS
}
int B6_9C5B(){
C=false; // 9C5B CLC
return 40028;
}
int B6_9C5C(){
Y=NZ(Read(5)); // 9C5C LDY
A=NZ(Read(Word(0)+Y)); // 9C5E LDA
return Z?40068:40034; // 9C60 BEQ
}
int B6_9C62(){
Write(513+X,A); // 9C62 STA
A=NZ(Read(7)); // 9C65 LDA
Write(512+X,A); // 9C67 STA
Y=NZ(Read(13)); // 9C6A LDY
A=NZ(Read(128+Y)); // 9C6C LDA
A=NZ(A|Read(32)); // 9C6F ORA
Write(514+X,A); // 9C71 STA
Y=NZ(Read(8)); // 9C74 LDY
A=NZ(Read(144+Y)); // 9C76 LDA
Write(515+X,A); // 9C79 STA
X=NZ(X -1); // 9C7C DEX
X=NZ(X -1); // 9C7D DEX
X=NZ(X -1); // 9C7E DEX
X=NZ(X -1); // 9C7F DEX
Write(228,NZ(Read(228) -1)); // 9C80 DEC
return Z?40026:40068; // 9C82 BEQ
}
int B6_9C84(){
Write(5,NZ(Read(5) +1)); // 9C84 INC
Write(13,NZ(Read(13) +1)); // 9C86 INC
A=NZ(Read(7)); // 9C88 LDA
Add(8); // 9C8A ADC
Write(7,A); // 9C8C STA
Write(33,LSR(Read(33))); // 9C8E LSR
return !C?40028:40082; // 9C90 BCC
}
int B6_9C92(){
A=NZ(0); // 9C92 LDA
Write(13,A); // 9C94 STA
A=NZ(8); // 9C96 LDA
Write(33,A); // 9C98 STA
A=NZ(Read(214)); // 9C9A LDA
Write(7,A); // 9C9C STA
Write(8,NZ(Read(8) -1)); // 9C9E DEC
return !N?40027:40098; // 9CA0 BPL
}
int B6_9CA2(){
Write(239,X); // 9CA2 STX
return 1+PopWord(); // 9CA4 RTS
}
int B7_8000(){
return 35504; // 8000 JMP
}
int B7_8003(){
return 39225; // 8003 JMP
}
int B7_8AB0(){
A=NZ(Read(234)); // 8AB0 LDA
A=NZ(A&15); // 8AB2 AND
Write(16,A); // 8AB4 STA
X=NZ(A); // 8AB6 TAX
A=NZ(Read(235)); // 8AB7 LDA
A=NZ(A&15); // 8AB9 AND
Write(17,A); // 8ABB STA
C=true; // 8ABD SEC
Add(4^255); // 8ABE SBC
return C?35530:35522; // 8AC0 BCS
}
int B7_8AC2(){
A=NZ(A&15); // 8AC2 AND
X=NZ(X -1); // 8AC4 DEX
return !N?35530:35527; // 8AC5 BPL
}
int B7_8AC7(){
A=NZ(0); // 8AC7 LDA
X=NZ(A); // 8AC9 TAX
return 35530;
}
int B7_8ACA(){
Write(28,A); // 8ACA STA
A=NZ(X); // 8ACC TXA
A=ASL(A); // 8ACD ASL
A=ASL(A); // 8ACE ASL
A=ASL(A); // 8ACF ASL
A=ASL(A); // 8AD0 ASL
A=NZ(A|Read(28)); // 8AD1 ORA
Write(28,A); // 8AD3 STA
X=NZ(Read(16)); // 8AD5 LDX
A=NZ(Read(17)); // 8AD7 LDA
C=false; // 8AD9 CLC
Add(4); // 8ADA ADC
Compare(A,15); // 8ADC CMP
return !C?35557:35552; // 8ADE BCC
}
int B7_8AE0(){
Add(0); // 8AE0 ADC
A=NZ(A&15); // 8AE2 AND
X=NZ(X +1); // 8AE4 INX
return 35557;
}
int B7_8AE5(){
X=NZ(X +1); // 8AE5 INX
Compare(X,8); // 8AE6 CPX
return !C?35566:35562; // 8AE8 BCC
}
int B7_8AEA(){
A=NZ(14); // 8AEA LDA
X=NZ(7); // 8AEC LDX
return 35566;
}
int B7_8AEE(){
Write(30,A); // 8AEE STA
A=NZ(X); // 8AF0 TXA
A=ASL(A); // 8AF1 ASL
A=ASL(A); // 8AF2 ASL
A=ASL(A); // 8AF3 ASL
A=ASL(A); // 8AF4 ASL
A=NZ(A|Read(30)); // 8AF5 ORA
Write(30,A); // 8AF7 STA
A=NZ(Read(234)); // 8AF9 LDA
Write(17,A); // 8AFB STA
A=NZ(Read(235)); // 8AFD LDA
C=true; // 8AFF SEC
Add(32^255); // 8B00 SBC
Write(16,A); // 8B02 STA
return !N?35609:35590; // 8B04 BPL
}
int B7_8B06(){
A=NZ(A&112); // 8B06 AND
Write(16,A); // 8B08 STA
A=NZ(Read(234)); // 8B0A LDA
C=true; // 8B0C SEC
Add(16^255); // 8B0D SBC
Write(17,A); // 8B0F STA
return !N?35609:35603; // 8B11 BPL
}
int B7_8B13(){
A=NZ(0); // 8B13 LDA
Write(17,A); // 8B15 STA
Write(16,A); // 8B17 STA
return 35609;
}
int B7_8B19(){
A=NZ(Read(16)); // 8B19 LDA
A=LSR(A); // 8B1B LSR
A=LSR(A); // 8B1C LSR
A=LSR(A); // 8B1D LSR
A=LSR(A); // 8B1E LSR
Write(16,A); // 8B1F STA
A=NZ(Read(17)); // 8B21 LDA
A=NZ(A&240); // 8B23 AND
A=NZ(A|Read(16)); // 8B25 ORA
Write(29,A); // 8B27 STA
A=NZ(Read(234)); // 8B29 LDA
C=false; // 8B2B CLC
Add(16); // 8B2C ADC
return N?35656:35632; // 8B2E BMI
}
int B7_8B30(){
Write(17,A); // 8B30 STA
A=NZ(Read(235)); // 8B32 LDA
C=false; // 8B34 CLC
Add(32); // 8B35 ADC
Write(16,A); // 8B37 STA
return !N?35662:35643; // 8B39 BPL
}
int B7_8B3B(){
A=NZ(A&112); // 8B3B AND
Write(16,A); // 8B3D STA
A=NZ(Read(17)); // 8B3F LDA
C=false; // 8B41 CLC
Add(16); // 8B42 ADC
Write(17,A); // 8B44 STA
return !N?35662:35656; // 8B46 BPL
}
int B7_8B48(){
A=NZ(112); // 8B48 LDA
Write(16,A); // 8B4A STA
Write(17,A); // 8B4C STA
return 35662;
}
int B7_8B4E(){
A=NZ(Read(16)); // 8B4E LDA
A=LSR(A); // 8B50 LSR
A=LSR(A); // 8B51 LSR
A=LSR(A); // 8B52 LSR
A=LSR(A); // 8B53 LSR
Write(16,A); // 8B54 STA
A=NZ(Read(17)); // 8B56 LDA
A=NZ(A&240); // 8B58 AND
A=NZ(A|Read(16)); // 8B5A ORA
Write(31,A); // 8B5C STA
 if(wide&&!(r[137]&128)){
 nesLeft=r[29];nesRight=r[31];
 int camera=r[218]*256+r[219];
 int left=camera<88?0:camera>1704?1616:camera-88;
 int lo=left<64?0:(left-64)/32,hi=(left+496)/32;
 if(hi>63)hi=63;
 r[29]=(lo/8)*16+lo%8;r[31]=(hi/8)*16+hi%8;
 }
A=NZ(0); // 8B5E LDA
Write(16,A); // 8B60 STA
A=NZ(Read(164)); // 8B62 LDA
Write(17,A); // 8B64 STA
A=NZ(Read(165)); // 8B66 LDA
Write(18,A); // 8B68 STA
return 35690;
}
int B7_8B6A(){
Write(18,LSR(Read(18))); // 8B6A LSR
Write(17,ROR(Read(17))); // 8B6C ROR
return C?35707:35696; // 8B6E BCS
}
int B7_8B70(){
Write(16,NZ(Read(16) +1)); // 8B70 INC
A=NZ(Read(16)); // 8B72 LDA
Compare(A,10); // 8B74 CMP
return !Z?35690:35704; // 8B76 BNE
}
int B7_8B78(){
return 35873; // 8B78 JMP
}
int B7_8B7B(){
X=NZ(Read(16)); // 8B7B LDX
A=NZ(Read(1280+X)); // 8B7D LDA
A=ASL(A); // 8B80 ASL
A=ASL(A); // 8B81 ASL
A=ASL(A); // 8B82 ASL
A=ASL(A); // 8B83 ASL
Write(19,A); // 8B84 STA
A=NZ(Read(1296+X)); // 8B86 LDA
A=LSR(A); // 8B89 LSR
A=LSR(A); // 8B8A LSR
A=LSR(A); // 8B8B LSR
A=LSR(A); // 8B8C LSR
A=LSR(A); // 8B8D LSR
A=NZ(A|Read(19)); // 8B8E ORA
Write(19,A); // 8B90 STA
A=NZ(Read(1312+X)); // 8B92 LDA
A=ASL(A); // 8B95 ASL
A=ASL(A); // 8B96 ASL
A=ASL(A); // 8B97 ASL
A=ASL(A); // 8B98 ASL
Write(20,A); // 8B99 STA
A=NZ(Read(1328+X)); // 8B9B LDA
A=LSR(A); // 8B9E LSR
A=LSR(A); // 8B9F LSR
A=LSR(A); // 8BA0 LSR
A=LSR(A); // 8BA1 LSR
A=NZ(A|Read(20)); // 8BA2 ORA
Write(20,A); // 8BA4 STA
A=NZ(Read(28)); // 8BA6 LDA
return Z?35764:35754; // 8BA8 BEQ
}
int B7_8BAA(){
X=NZ(0); // 8BAA LDX
Compare(A,Read(160)); // 8BAC CMP
return Z?35786:35760; // 8BAE BEQ
}
int B7_8BB0(){
return C?35774:35762; // 8BB0 BCS
}
int B7_8BB2(){
return !C?35772:35764; // 8BB2 BCC
}
int B7_8BB4(){
A=NZ(Read(162)); // 8BB4 LDA
Compare(A,Read(30)); // 8BB6 CMP
return Z?35786:35770; // 8BB8 BEQ
}
int B7_8BBA(){
return !C?35774:35772; // 8BBA BCC
}
int B7_8BBC(){
X=NZ(2); // 8BBC LDX
return 35774;
}
int B7_8BBE(){
A=NZ(Read((28+X)&255)); // 8BBE LDA
Compare(A,Read(20)); // 8BC0 CMP
return !Z?35786:35780; // 8BC2 BNE
}
int B7_8BC4(){
Push(139);Push(198);return 51413; // 8BC4 JSR
}
int B7_8BC7(){
return 35839; // 8BC7 JMP
}
int B7_8BCA(){
X=NZ(1); // 8BCA LDX
A=NZ(Read(29)); // 8BCC LDA
return Z?35810:35792; // 8BCE BEQ
}
int B7_8BD0(){
Compare(A,Read(161)); // 8BD0 CMP
return Z?35839:35796; // 8BD2 BEQ
}
int B7_8BD4(){
return !C?35828:35798; // 8BD4 BCC
}
int B7_8BD6(){
A=NZ(Read((28+X)&255)); // 8BD6 LDA
Compare(A,Read(19)); // 8BD8 CMP
return !C?35839:35804; // 8BDA BCC
}
int B7_8BDC(){
Push(139);Push(222);return 51413; // 8BDC JSR
}
int B7_8BDF(){
return 35839; // 8BDF JMP
}
int B7_8BE2(){
A=NZ(Read(31)); // 8BE2 LDA
Compare(A,Read(163)); // 8BE4 CMP
return C?35839:35816; // 8BE6 BCS
}
int B7_8BE8(){
A=NZ(Read((28+X)&255)); // 8BE8 LDA
Compare(A,Read(19)); // 8BEA CMP
return !Z?35839:35822; // 8BEC BNE
}
int B7_8BEE(){
Push(139);Push(240);return 51413; // 8BEE JSR
}
int B7_8BF1(){
return 35839; // 8BF1 JMP
}
int B7_8BF4(){
X=NZ(3); // 8BF4 LDX
A=NZ(Read((28+X)&255)); // 8BF6 LDA
Compare(A,Read(19)); // 8BF8 CMP
return C?35839:35836; // 8BFA BCS
}
int B7_8BFC(){
Push(139);Push(254);return 51413; // 8BFC JSR
}
int B7_8BFF(){
Write(16,NZ(Read(16) +1)); // 8BFF INC
A=NZ(Read(16)); // 8C01 LDA
Compare(A,10); // 8C03 CMP
return Z?35873:35847; // 8C05 BEQ
}
int B7_8C07(){
return 35690; // 8C07 JMP
}
int B7_8C17(){prevLeft=wide?nesLeft:-1;if(!wide)pendingSpawn=0;previousWide=wide;
X=NZ(3); // 8C17 LDX
return 35865;
}
int B7_8C19(){
A=NZ(Read((28+X)&255)); // 8C19 LDA
Write((160+X)&255,A); // 8C1B STA
X=NZ(X -1); // 8C1D DEX
return !N?35865:35872; // 8C1E BPL
}
int B7_8C20(){
return 1+PopWord(); // 8C20 RTS
}
int B7_8C21(){
X=NZ(Read(136)); // 8C21 LDX
A=NZ(Read(36139+X)); // 8C23 LDA
Write(16,A); // 8C26 STA
A=NZ(Read(36140+X)); // 8C28 LDA
Write(17,A); // 8C2B STA
A=NZ(Read(36173+X)); // 8C2D LDA
Write(18,A); // 8C30 STA
A=NZ(0); // 8C32 LDA
Write(19,A); // 8C34 STA
return 35894;
}
int B7_8C36(){
A=NZ(Read(19)); // 8C36 LDA
Compare(A,Read(18)); // 8C38 CMP
return Z?35863:35900; // 8C3A BEQ
}
int B7_8C3C(){
A=ASL(A); // 8C3C ASL
Y=NZ(A); // 8C3D TAY
A=NZ(Read(Word(16)+Y)); // 8C3E LDA
Write(20,A); // 8C40 STA
Y=NZ(Y +1); // 8C42 INY
A=NZ(Read(Word(16)+Y)); // 8C43 LDA
Write(21,A); // 8C45 STA
 if((wide||previousWide)&&!(r[137]&128)){
 int x=Read(Word(20)),y=Read(Word(20)+1);
 bool before=x>=r[161]&&x<=r[163]&&y>=r[160]&&y<=r[162];
 bool inside=x>=r[29]&&x<=r[31]&&y>=r[28]&&y<=r[30];
 // A full pool must defer the trigger, not consume it.
 unsigned bit=1u<<(r[19]&31);
 bool retry=(pendingSpawn&bit)!=0;
 pendingSpawn&=~bit;
 // The wider window can still contain the original spawn point on a U-turn.
 // Reapply the native left-edge crossing only for absent actors.
 bool back=wide&&prevLeft>nesLeft&&nesLeft!=0&&x==nesLeft&&y>=r[28]&&y<r[30];
 if(inside&&(!before||retry||back)){
  for(int slot=0;slot<10;slot++)if(r[1488+slot]==r[19])return 36004;
  // Jetpacks discard their target beyond one page. Keep their trigger live until in range.
  if(Read(Word(20)+8)==14){
   int dx=Read(Word(20)+2)*256+Read(Word(20)+3)-r[211]*256-r[212];
   if(dx<=-256||dx>=256||y<r[28]+2){pendingSpawn|=bit;return 36004;}
  }
  int cameraY=r[216]*240+r[217];
  int targetY=Read(Word(20)+4)*240+Read(Word(20)+5)-cameraY;
  // Off-floor actors may expire before the original horizontal entry point.
  if((targetY>=240||targetY<0)&&x>nesRight){pendingSpawn|=bit;return 36004;}
  if((r[164]&127)==127){
   pendingSpawn|=bit;
   if(targetY<0||targetY>=240)return 36004;
   int cam=r[218]*256+r[219],left=cam<88?0:cam>1704?1616:cam-88;
   int target=Read(Word(20)+2)*256+Read(Word(20)+3);
   if((target<cam-32&&x<nesLeft)||target>cam+287)return 36004;
   // A concurrent duplicate at the same origin can wait for an ordinary vacancy.
   for(int k=0;k<7;k++){
    int id=r[1488+k];if(id>=r[18])continue;
    int origin=Word(Word(16)+id*2);
    if(Word(origin+2)==Word(Word(20)+2)&&Word(origin+4)==Word(Word(20)+4))return 36004;
   }
   int discard=-1,margin=16;
   for(int k=0;k<7;k++){
    int id=r[1488+k],pos=short(r[1408+k]*256+r[1424+k])-left;
    if(id>=r[18])continue;
    int d=pos<0?-pos:pos-432;
    int dy=r[1440+k]*240+r[1456+k]-cameraY;
    if(targetY>=0&&targetY<240){int gap=dy<0?-dy:dy-240;if(gap>d)d=gap;}
    Actor &actor=shown[k];int sx=actor.x+cam-left;
    if(actor.id==id&&actor.w&&actor.y<240&&sx<432&&sx+actor.w*8>0)continue;
    if(d>margin){discard=k;margin=d;}
   }
   if(discard<0)return 36004;
   // Same bookkeeping as C8D5. Keep the displaced trigger eligible until it exits the window.
   pendingSpawn|=1u<<r[1488+discard];
   pendingSpawn&=~bit;
   r[175]--;r[1488+discard]=255;r[1472+discard]=0;r[164]&=Read(51444+discard);
  }
  Push(140);Push(163);return 36009;
 }
 return 36004;
 }
A=NZ(Read(28)); // 8C47 LDA
return Z?35927:35915; // 8C49 BEQ
}
int B7_8C4B(){
X=NZ(2); // 8C4B LDX
Y=NZ(1); // 8C4D LDY
Compare(A,Read(160)); // 8C4F CMP
return Z?35957:35923; // 8C51 BEQ
}
int B7_8C53(){
return C?35937:35925; // 8C53 BCS
}
int B7_8C55(){
return !C?35935:35927; // 8C55 BCC
}
int B7_8C57(){
A=NZ(Read(162)); // 8C57 LDA
Compare(A,Read(30)); // 8C59 CMP
return Z?35957:35933; // 8C5B BEQ
}
int B7_8C5D(){
return !C?35937:35935; // 8C5D BCC
}
int B7_8C5F(){
X=NZ(0); // 8C5F LDX
return 35937;
}
int B7_8C61(){
A=NZ(Read(Word(20)+Y)); // 8C61 LDA
A=NZ(A^Read((28+X)&255)); // 8C63 EOR
return !Z?35957:35943; // 8C65 BNE
}
int B7_8C67(){
Y=NZ(A); // 8C67 TAY
A=NZ(Read(Word(20)+Y)); // 8C68 LDA
Compare(A,Read(29)); // 8C6A CMP
return !C?35957:35950; // 8C6C BCC
}
int B7_8C6E(){
Compare(A,Read(31)); // 8C6E CMP
return C?35957:35954; // 8C70 BCS
}
int B7_8C72(){
Push(140);Push(116);return 36009; // 8C72 JSR
}
int B7_8C75(){
X=NZ(3); // 8C75 LDX
A=NZ(Read(29)); // 8C77 LDA
return Z?35971:35963; // 8C79 BEQ
}
int B7_8C7B(){
Compare(A,Read(161)); // 8C7B CMP
return Z?36004:35967; // 8C7D BEQ
}
int B7_8C7F(){
return C?35981:35969; // 8C7F BCS
}
int B7_8C81(){
return !C?35979:35971; // 8C81 BCC
}
int B7_8C83(){
A=NZ(Read(31)); // 8C83 LDA
Compare(A,Read(163)); // 8C85 CMP
return Z?36004:35977; // 8C87 BEQ
}
int B7_8C89(){
return C?35981:35979; // 8C89 BCS
}
int B7_8C8B(){
X=NZ(1); // 8C8B LDX
return 35981;
}
int B7_8C8D(){
Y=NZ(0); // 8C8D LDY
A=NZ(Read(Word(20)+Y)); // 8C8F LDA
Compare(A,Read((28+X)&255)); // 8C91 CMP
return !Z?36004:35989; // 8C93 BNE
}
int B7_8C95(){
Y=NZ(1); // 8C95 LDY
A=NZ(Read(Word(20)+Y)); // 8C97 LDA
Compare(A,Read(28)); // 8C99 CMP
return !C?36004:35997; // 8C9B BCC
}
int B7_8C9D(){
Compare(A,Read(30)); // 8C9D CMP
return C?36004:36001; // 8C9F BCS
}
int B7_8CA1(){
Push(140);Push(163);return 36009; // 8CA1 JSR
}
int B7_8CA4(){
Write(19,NZ(Read(19) +1)); // 8CA4 INC
return 35894; // 8CA6 JMP
}
int B7_8CA9(){
X=NZ(9); // 8CA9 LDX
A=NZ(Read(19)); // 8CAB LDA
return 36013;
}
int B7_8CAD(){
Compare(A,Read(1488+X)); // 8CAD CMP
return Z?36041:36018; // 8CB0 BEQ
}
int B7_8CB2(){
X=NZ(X -1); // 8CB2 DEX
return !N?36013:36021; // 8CB3 BPL
}
int B7_8CB5(){
A=NZ(Read(164)); // 8CB5 LDA
Write(32,A); // 8CB7 STA
A=NZ(Read(165)); // 8CB9 LDA
Write(33,A); // 8CBB STA
X=NZ(X +1); // 8CBD INX
return 36030;
}
int B7_8CBE(){
Write(33,LSR(Read(33))); // 8CBE LSR
Write(32,ROR(Read(32))); // 8CC0 ROR
return !C?36044:36036; // 8CC2 BCC
}
int B7_8CC4(){
X=NZ(X +1); // 8CC4 INX
Compare(X,7); // 8CC5 CPX
return !Z?36030:36041; // 8CC7 BNE
}
int B7_8CC9(){
return 35863; // 8CC9 JMP
}
int B7_8CCC(){
Write(175,NZ(Read(175) +1)); // 8CCC INC
A=NZ(Read(35850+X)); // 8CCE LDA
Compare(X,8); // 8CD1 CPX
return C?36060:36053; // 8CD3 BCS
}
int B7_8CD5(){
A=NZ(A|Read(164)); // 8CD5 ORA
Write(164,A); // 8CD7 STA
return 36064; // 8CD9 JMP
}
int B7_8CDC(){
A=NZ(A|Read(165)); // 8CDC ORA
Write(165,A); // 8CDE STA
return 36064;
}
int B7_8CE0(){
Y=NZ(2); // 8CE0 LDY
A=NZ(Read(Word(20)+Y)); // 8CE2 LDA
Write(1408+X,A); // 8CE4 STA
Y=NZ(Y +1); // 8CE7 INY
A=NZ(Read(Word(20)+Y)); // 8CE8 LDA
Write(1424+X,A); // 8CEA STA
Y=NZ(Y +1); // 8CED INY
A=NZ(Read(Word(20)+Y)); // 8CEE LDA
Write(1440+X,A); // 8CF0 STA
Y=NZ(Y +1); // 8CF3 INY
A=NZ(Read(Word(20)+Y)); // 8CF4 LDA
Write(1456+X,A); // 8CF6 STA
Y=NZ(Y +1); // 8CF9 INY
A=NZ(Read(Word(20)+Y)); // 8CFA LDA
Write(1360+X,A); // 8CFC STA
Y=NZ(Y +1); // 8CFF INY
A=NZ(Read(Word(20)+Y)); // 8D00 LDA
Write(1472+X,A); // 8D02 STA
Y=NZ(Y +1); // 8D05 INY
A=NZ(Read(Word(20)+Y)); // 8D06 LDA
Write(1344+X,A); // 8D08 STA
Y=NZ(Y +1); // 8D0B INY
A=NZ(Read(19)); // 8D0C LDA
Write(1488+X,A); // 8D0E STA
A=NZ(0); // 8D11 LDA
Write(1376+X,A); // 8D13 STA
Write(1520+X,A); // 8D16 STA
A=NZ(Read(Word(20)+Y)); // 8D19 LDA
Write(1504+X,A); // 8D1B STA
Y=NZ(Y +1); // 8D1E INY
A=NZ(Read(Word(20)+Y)); // 8D1F LDA
Write(1392+X,A); // 8D21 STA
Y=NZ(Y +1); // 8D24 INY
A=NZ(0); // 8D25 LDA
Write(1268+X,A); // 8D27 STA
return 1+PopWord(); // 8D2A RTS
}
int B7_9939(){
A=NZ(Read(222)); // 9939 LDA
Compare(A,41); // 993B CMP
return C?39243:39231; // 993D BCS
}
int B7_993F(){
Compare(A,32); // 993F CMP
return C?39239:39235; // 9941 BCS
}
int B7_9943(){
Compare(A,8); // 9943 CMP
return !Z?39243:39239; // 9945 BNE
}
int B7_9947(){
A=NZ(4); // 9947 LDA
return !Z?39245:39243; // 9949 BNE
}
int B7_994B(){
A=NZ(12); // 994B LDA
return 39245;
}
int B7_994D(){
Write(16,A); // 994D STA
X=NZ(0); // 994F LDX
Write(17,X); // 9951 STX
Write(19,X); // 9953 STX
A=NZ(Read(166)); // 9955 LDA
A=NZ(A&7); // 9958 AND
return !Z?39286:39260; // 995A BNE
}
int B7_995C(){
A=NZ(Read(222)); // 995C LDA
Compare(A,23); // 995E CMP
return Z?39274:39266; // 9960 BEQ
}
int B7_9962(){
Compare(A,33); // 9962 CMP
return Z?39274:39270; // 9964 BEQ
}
int B7_9966(){
Compare(A,42); // 9966 CMP
return !Z?39288:39274; // 9968 BNE
}
int B7_996A(){
A=NZ(Read(189)); // 996A LDA
return Z?39288:39278; // 996C BEQ
}
int B7_996E(){
return N?39288:39280; // 996E BMI
}
int B7_9970(){
Write(189,LSR(Read(189))); // 9970 LSR
return !C?39288:39284; // 9972 BCC
}
int B7_9974(){
A=NZ(8); // 9974 LDA
return 39286;
}
int B7_9976(){
Write(19,A); // 9976 STA
return 39288;
}
int B7_9978(){
A=NZ(Read(164)); // 9978 LDA
Write(32,A); // 997A STA
A=NZ(Read(165)); // 997C LDA
Write(33,A); // 997E STA
return 39296;
}
int B7_9980(){
Write(33,LSR(Read(33))); // 9980 LSR
Write(32,ROR(Read(32))); // 9982 ROR
return C?39327:39302; // 9984 BCS
}
int B7_9986(){
Write(17,NZ(Read(17) +1)); // 9986 INC
X=NZ(Read(17)); // 9988 LDX
Compare(X,10); // 998A CPX
return !Z?39296:39310; // 998C BNE
}
int B7_998E(){
X=NZ(2); // 998E LDX
return 39312;
}
int B7_9990(){
A=NZ(Read((0+X)&255)); // 9990 LDA
return Z?39320:39316; // 9992 BEQ
}
int B7_9994(){
return N?39323:39318; // 9994 BMI
}
int B7_9996(){
A=NZ(130); // 9996 LDA
return 39320;
}
int B7_9998(){
Write(1265+X,A); // 9998 STA
return 39323;
}
int B7_999B(){
X=NZ(X -1); // 999B DEX
return !N?39312:39326; // 999C BPL
}
int B7_999E(){
return 1+PopWord(); // 999E RTS
}
int B7_999F(){
A=NZ(Read(1392+X)); // 999F LDA
Y=NZ(A); // 99A2 TAY
A=NZ(Read(137)); // 99A3 LDA
return !N?39341:39335; // 99A5 BPL
}
int B7_99A7(){
A=NZ(Read(40153+Y)); // 99A7 LDA
return 39344; // 99AA JMP
}
int B7_99AD(){
A=NZ(Read(39958+Y)); // 99AD LDA
return 39344;
}
int B7_99B0(){
A=ASL(A); // 99B0 ASL
A=ASL(A); // 99B1 ASL
Write(18,A); // 99B2 STA
A=NZ(X); // 99B4 TXA
A=NZ(A^Read(180)); // 99B5 EOR
A=LSR(A); // 99B7 LSR
return C?39357:39354; // 99B8 BCS
}
int B7_99BA(){
return 39446; // 99BA JMP
}
int B7_99BD(){
A=NZ(Read(1472+X)); // 99BD LDA
A=NZ(A&96); // 99C0 AND
return !Z?39446:39364; // 99C2 BNE
}
int B7_99C4(){
A=NZ(Read(211)); // 99C4 LDA
Write(8,A); // 99C6 STA
A=NZ(Read(212)); // 99C8 LDA
Write(9,A); // 99CA STA
A=NZ(Read(208)); // 99CC LDA
Write(10,A); // 99CE STA
A=NZ(Read(209)); // 99D0 LDA
Write(11,A); // 99D2 STA
A=NZ(Read(16)); // 99D4 LDA
Write(12,A); // 99D6 STA
A=NZ(12); // 99D8 LDA
Write(13,A); // 99DA STA
Push(153);Push(222);return 39798; // 99DC JSR
}
int B7_99DF(){
return !N?39446:39393; // 99DF BPL
}
int B7_99E1(){
A=NZ(Read(1344+X)); // 99E1 LDA
Compare(A,4); // 99E4 CMP
return !Z?39429:39400; // 99E6 BNE
}
int B7_99E8(){
A=NZ(11); // 99E8 LDA
Push(153);Push(236);return 51392; // 99EA JSR
}
int B7_99ED(){
X=NZ(Read(17)); // 99ED LDX
A=NZ(Read(1520+X)); // 99EF LDA
Push(153);Push(244);return 40527; // 99F2 JSR
}
int B7_99F5(){
A=NZ(Read(16)); // 99F5 LDA
Push(A); // 99F7 PHA
A=NZ(Read(17)); // 99F8 LDA
Write(16,A); // 99FA STA
Push(153);Push(254);return 51413; // 99FC JSR
}
int B7_99FF(){
A=NZ(Pop()); // 99FF PLA
Write(16,A); // 9A00 STA
return 39302; // 9A02 JMP
}
int B7_9A05(){
A=NZ(Read(204)); // 9A05 LDA
return (invincible||N)?39446:39433; // 9A07 BMI
}
int B7_9A09(){
A=NZ(8); // 9A09 LDA
Push(154);Push(13);return 51392; // 9A0B JSR
}
int B7_9A0E(){
X=NZ(Read(17)); // 9A0E LDX
Write(183,NZ(Read(183) -1)); // 9A10 DEC
A=NZ(128); // 9A12 LDA
Write(204,A); // 9A14 STA
return 39446;
}
int B7_9A16(){
A=NZ(Read(1472+X)); // 9A16 LDA
A=ASL(A); // 9A19 ASL
return N?39496:39452; // 9A1A BMI
}
int B7_9A1C(){
A=NZ(Read(1344+X)); // 9A1C LDA
Compare(A,4); // 9A1F CMP
return Z?39496:39459; // 9A21 BEQ
}
int B7_9A23(){
Compare(A,17); // 9A23 CMP
return Z?39467:39463; // 9A25 BEQ
}
int B7_9A27(){
Compare(X,7); // 9A27 CPX
return C?39496:39467; // 9A29 BCS
}
int B7_9A2B(){
A=NZ(Read(19)); // 9A2B LDA
return Z?39496:39471; // 9A2D BEQ
}
int B7_9A2F(){
A=NZ(A&7); // 9A2F AND
return !Z?39478:39475; // 9A31 BNE
}
int B7_9A33(){
return 39647; // 9A33 JMP
}
int B7_9A36(){
Write(20,A); // 9A36 STA
X=NZ(0); // 9A38 LDX
Write(21,X); // 9A3A STX
return 39484;
}
int B7_9A3C(){
Write(20,LSR(Read(20))); // 9A3C LSR
return C?39499:39488; // 9A3E BCS
}
int B7_9A40(){
Write(21,NZ(Read(21) +1)); // 9A40 INC
X=NZ(Read(21)); // 9A42 LDX
Compare(X,3); // 9A44 CPX
return !Z?39484:39496; // 9A46 BNE
}
int B7_9A48(){
return 39302; // 9A48 JMP
}
int B7_9A4B(){
A=NZ(Read(1418+X)); // 9A4B LDA
Write(8,A); // 9A4E STA
A=NZ(Read(1434+X)); // 9A50 LDA
Write(9,A); // 9A53 STA
A=NZ(Read(1450+X)); // 9A55 LDA
Write(10,A); // 9A58 STA
A=NZ(Read(1466+X)); // 9A5A LDA
Write(11,A); // 9A5D STA
A=NZ(4); // 9A5F LDA
Write(12,A); // 9A61 STA
Write(13,A); // 9A63 STA
X=NZ(Read(17)); // 9A65 LDX
Push(154);Push(105);return 39798; // 9A67 JSR
}
int B7_9A6A(){
return !N?39488:39532; // 9A6A BPL
}
int B7_9A6C(){
X=NZ(Read(21)); // 9A6C LDX
A=NZ(Read(166)); // 9A6E LDA
return N?39580:39539; // 9A71 BMI
}
int B7_9A73(){
A=NZ(A&32); // 9A73 AND
return Z?39557:39543; // 9A75 BEQ
}
int B7_9A77(){
X=NZ(Read(17)); // 9A77 LDX
A=NZ(Read(1472+X)); // 9A79 LDA
A=NZ(A&96); // 9A7C AND
return !Z?39488:39552; // 9A7E BNE
}
int B7_9A80(){
X=NZ(Read(21)); // 9A80 LDX
return 39580; // 9A82 JMP
}
int B7_9A85(){
A=NZ(Read(166)); // 9A85 LDA
return N?39580:39562; // 9A88 BMI
}
int B7_9A8A(){
A=NZ(1); // 9A8A LDA
Write((0+X)&255,A); // 9A8C STA
A=NZ(Read(1265+X)); // 9A8E LDA
return !N?39580:39571; // 9A91 BPL
}
int B7_9A93(){
A=NZ(128); // 9A93 LDA
Write((0+X)&255,A); // 9A95 STA
Write(1265+X,NZ(Read(1265+X) -1)); // 9A97 DEC
return !Z?39488:39580; // 9A9A BNE
}
int B7_9A9C(){
A=NZ(1); // 9A9C LDA
Compare(A,Read(1354+X)); // 9A9E CMP
return !Z?39592:39587; // 9AA1 BNE
}
int B7_9AA3(){
A=NZ(139); // 9AA3 LDA
Write(1386+X,A); // 9AA5 STA
return 39592;
}
int B7_9AA8(){
X=NZ(Read(17)); // 9AA8 LDX
Y=NZ(0); // 9AAA LDY
A=NZ(Read(166)); // 9AAC LDA
return N?39607:39601; // 9AAF BMI
}
int B7_9AB1(){
Y=NZ(Y +1); // 9AB1 INY
A=NZ(A&32); // 9AB2 AND
return !Z?39607:39606; // 9AB4 BNE
}
int B7_9AB6(){
Y=NZ(Y +1); // 9AB6 INY
return 39607;
}
int B7_9AB7(){
A=NZ(Read(1504+X)); // 9AB7 LDA
C=true; // 9ABA SEC
Add(Read(39792+Y)^255); // 9ABB SBC
Write(1504+X,A); // 9ABE STA
A=NZ(32); // 9AC1 LDA
return C?39633:39621; // 9AC3 BCS
}
int B7_9AC5(){
A=NZ(5); // 9AC5 LDA
Push(154);Push(201);return 51392; // 9AC7 JSR
}
int B7_9ACA(){
A=NZ(0); // 9ACA LDA
Write(1376+X,A); // 9ACC STA
A=NZ(64); // 9ACF LDA
return 39633;
}
int B7_9AD1(){
A=NZ(A|Read(1472+X)); // 9AD1 ORA
Write(1472+X,A); // 9AD4 STA
A=NZ(9); // 9AD7 LDA
Push(154);Push(219);return 51392; // 9AD9 JSR
}
int B7_9ADC(){
return 39488; // 9ADC JMP
}
int B7_9ADF(){
A=NZ(Read(221)); // 9ADF LDA
return !N?39665:39651; // 9AE1 BPL
}
int B7_9AE3(){
A=NZ(Read(212)); // 9AE3 LDA
C=true; // 9AE5 SEC
Add(15^255); // 9AE6 SBC
Write(9,A); // 9AE8 STA
A=NZ(Read(211)); // 9AEA LDA
Add(0^255); // 9AEC SBC
return 39676; // 9AEE JMP
}
int B7_9AF1(){
A=NZ(Read(212)); // 9AF1 LDA
C=false; // 9AF3 CLC
Add(15); // 9AF4 ADC
Write(9,A); // 9AF6 STA
A=NZ(Read(211)); // 9AF8 LDA
Add(0); // 9AFA ADC
return 39676;
}
int B7_9AFC(){
Write(8,A); // 9AFC STA
A=NZ(Read(208)); // 9AFE LDA
Write(10,A); // 9B00 STA
A=NZ(Read(209)); // 9B02 LDA
Write(11,A); // 9B04 STA
A=NZ(Read(16)); // 9B06 LDA
return N?39701:39690; // 9B08 BMI
}
int B7_9B0A(){
A=NZ(1); // 9B0A LDA
Write(12,A); // 9B0C STA
A=NZ(7); // 9B0E LDA
Write(13,A); // 9B10 STA
return 39709; // 9B12 JMP
}
int B7_9B15(){
A=NZ(7); // 9B15 LDA
Write(12,A); // 9B17 STA
A=NZ(1); // 9B19 LDA
Write(13,A); // 9B1B STA
return 39709;
}
int B7_9B1D(){
Push(155);Push(31);return 39798; // 9B1D JSR
}
int B7_9B20(){
return !N?39751:39714; // 9B20 BPL
}
int B7_9B22(){
A=NZ(Read(1376+X)); // 9B22 LDA
A=NZ(A&96); // 9B25 AND
Write(1376+X,A); // 9B27 STA
A=NZ(Read(136)); // 9B2A LDA
A=LSR(A); // 9B2C LSR
Y=NZ(A); // 9B2D TAY
A=NZ(Read(1504+X)); // 9B2E LDA
C=true; // 9B31 SEC
Add(Read(39775+Y)^255); // 9B32 SBC
Write(1504+X,A); // 9B35 STA
return !C?39754:39738; // 9B38 BCC
}
int B7_9B3A(){
A=NZ(32); // 9B3A LDA
A=NZ(A|Read(1472+X)); // 9B3C ORA
Write(1472+X,A); // 9B3F STA
A=NZ(9); // 9B42 LDA
Push(155);Push(70);return 51392; // 9B44 JSR
}
int B7_9B47(){
return 39302; // 9B47 JMP
}
int B7_9B4A(){
A=NZ(0); // 9B4A LDA
Write(1376+X,A); // 9B4C STA
A=NZ(64); // 9B4F LDA
A=NZ(A|Read(1472+X)); // 9B51 ORA
Write(1472+X,A); // 9B54 STA
A=NZ(5); // 9B57 LDA
Push(155);Push(91);return 51392; // 9B59 JSR
}
int B7_9B5C(){
return 39302; // 9B5C JMP
}
int B7_9B76(){
A=NZ(Read(9)); // 9B76 LDA
C=true; // 9B78 SEC
Add((arenaX(X)&255)^255); // 9B79 SBC
Write(26,A); // 9B7C STA
A=NZ(Read(8)); // 9B7E LDA
Add((arenaX(X)>>8)^255); // 9B80 SBC
Write(27,A); // 9B83 STA
Y=NZ(A); // 9B85 TAY
return C?39835:39816; // 9B86 BCS
}
int B7_9B88(){
A=NZ(Read(26)); // 9B88 LDA
A=NZ(A^255); // 9B8A EOR
Add(1); // 9B8C ADC
Write(26,A); // 9B8E STA
return !C?39827:39826; // 9B90 BCC
}
int B7_9B92(){
Y=NZ(Y -1); // 9B92 DEY
return 39827;
}
int B7_9B93(){
A=NZ(Y); // 9B93 TYA
A=NZ(A^255); // 9B94 EOR
return Z?39838:39832; // 9B96 BEQ
}
int B7_9B98(){
return 39952; // 9B98 JMP
}
int B7_9B9B(){
A=NZ(Y); // 9B9B TYA
return !Z?39952:39838; // 9B9C BNE
}
int B7_9B9E(){
Y=NZ(Read(18)); // 9B9E LDY
Y=NZ(Y +1); // 9BA0 INY
Y=NZ(Y +1); // 9BA1 INY
A=NZ(Read(27)); // 9BA2 LDA
return !N?39855:39846; // 9BA4 BPL
}
int B7_9BA6(){
A=NZ(Read(1360+X)); // 9BA6 LDA
A=ASL(A); // 9BA9 ASL
return N?39862:39852; // 9BAA BMI
}
int B7_9BAC(){
Y=NZ(Y +1); // 9BAC INY
return !Z?39862:39855; // 9BAD BNE
}
int B7_9BAF(){
A=NZ(Read(1360+X)); // 9BAF LDA
A=ASL(A); // 9BB2 ASL
return !N?39862:39861; // 9BB3 BPL
}
int B7_9BB5(){
Y=NZ(Y +1); // 9BB5 INY
return 39862;
}
int B7_9BB6(){
A=NZ(Read(40331+Y)); // 9BB6 LDA
C=false; // 9BB9 CLC
Add(7); // 9BBA ADC
Compare(A,Read(26)); // 9BBC CMP
return !C?39952:39872; // 9BBE BCC
}
int B7_9BC0(){
A=NZ(Read(11)); // 9BC0 LDA
C=true; // 9BC2 SEC
Add(Read(1456+X)^255); // 9BC3 SBC
Write(29,A); // 9BC6 STA
A=NZ(Read(10)); // 9BC8 LDA
Add(Read(1440+X)^255); // 9BCA SBC
Write(28,A); // 9BCD STA
Y=NZ(A); // 9BCF TAY
return C?39909:39890; // 9BD0 BCS
}
int B7_9BD2(){
A=NZ(Read(29)); // 9BD2 LDA
A=NZ(A^255); // 9BD4 EOR
Add(1); // 9BD6 ADC
Write(29,A); // 9BD8 STA
return !C?39901:39900; // 9BDA BCC
}
int B7_9BDC(){
Y=NZ(Y -1); // 9BDC DEY
return 39901;
}
int B7_9BDD(){
A=NZ(Y); // 9BDD TYA
A=NZ(A^255); // 9BDE EOR
return Z?39912:39906; // 9BE0 BEQ
}
int B7_9BE2(){
return 39952; // 9BE2 JMP
}
int B7_9BE5(){
A=NZ(Y); // 9BE5 TYA
return !Z?39952:39912; // 9BE6 BNE
}
int B7_9BE8(){
A=NZ(Read(10)); // 9BE8 LDA
Compare(A,Read(1440+X)); // 9BEA CMP
return Z?39926:39919; // 9BED BEQ
}
int B7_9BEF(){
A=NZ(Read(29)); // 9BEF LDA
C=true; // 9BF1 SEC
Add(16^255); // 9BF2 SBC
Write(29,A); // 9BF4 STA
return 39926;
}
int B7_9BF6(){
Y=NZ(Read(18)); // 9BF6 LDY
A=NZ(Read(28)); // 9BF8 LDA
return N?39942:39932; // 9BFA BMI
}
int B7_9BFC(){
Y=NZ(Y +1); // 9BFC INY
A=NZ(Read(40331+Y)); // 9BFD LDA
C=false; // 9C00 CLC
Add(Read(12)); // 9C01 ADC
return 39948; // 9C03 JMP
}
int B7_9C06(){
A=NZ(Read(40331+Y)); // 9C06 LDA
C=false; // 9C09 CLC
Add(Read(13)); // 9C0A ADC
return 39948;
}
int B7_9C0C(){
Compare(A,Read(29)); // 9C0C CMP
return C?39955:39952; // 9C0E BCS
}
int B7_9C10(){
A=NZ(0); // 9C10 LDA
return 1+PopWord(); // 9C12 RTS
}
int B7_9C13(){
A=NZ(128); // 9C13 LDA
return 1+PopWord(); // 9C15 RTS
}
int B7_9E4F(){
Write(8,A); // 9E4F STA
A=NZ(10); // 9E51 LDA
Write(9,A); // 9E53 STA
A=NZ(Read(8)); // 9E55 LDA
A=LSR(A); // 9E57 LSR
A=LSR(A); // 9E58 LSR
A=NZ(A&7); // 9E59 AND
A=LSR(A); // 9E5B LSR
return Z?40573:40542; // 9E5C BEQ
}
int B7_9E5E(){
A=LSR(A); // 9E5E LSR
return C?40561:40545; // 9E5F BCS
}
int B7_9E61(){
A=NZ(Read(184)); // 9E61 LDA
C=false; // 9E63 CLC
Add(Read(9)); // 9E64 ADC
Write(184,A); // 9E66 STA
Compare(A,100); // 9E68 CMP
return !C?40560:40556; // 9E6A BCC
}
int B7_9E6C(){
A=NZ(99); // 9E6C LDA
Write(184,A); // 9E6E STA
return 40560;
}
int B7_9E70(){
return 1+PopWord(); // 9E70 RTS
}
int B7_9E71(){
A=NZ(Read(187)); // 9E71 LDA
C=false; // 9E73 CLC
Add(Read(9)); // 9E74 ADC
Write(187,A); // 9E76 STA
return !C?40560:40570; // 9E78 BCC
}
int B7_9E7A(){
Write(188,NZ(Read(188) +1)); // 9E7A INC
return 1+PopWord(); // 9E7C RTS
}
int B7_9E7D(){
A=NZ(Read(183)); // 9E7D LDA
C=false; // 9E7F CLC
Add(1); // 9E80 ADC
Write(183,A); // 9E82 STA
Compare(A,8); // 9E84 CMP
return !C?40560:40584; // 9E86 BCC
}
int B7_9E88(){
A=NZ(8); // 9E88 LDA
Write(183,A); // 9E8A STA
return 1+PopWord(); // 9E8C RTS
}
int B8_8000(){
return 38037; // 8000 JMP
}
int B8_8003(){
return 39790; // 8003 JMP
}
int B8_8006(){
return 37719; // 8006 JMP
}
int B8_8009(){
return 40097; // 8009 JMP
}
int B8_800C(){
return 40520; // 800C JMP
}
int B8_9357(){
A=NZ(Read(136)); // 9357 LDA
A=LSR(A); // 9359 LSR
X=NZ(A); // 935A TAX
A=NZ(Read(37947+X)); // 935B LDA
Write(32,A); // 935E STA
return !N?37735:37730; // 9360 BPL
}
int B8_9362(){
A=NZ(Read(206)); // 9362 LDA
return N?37735:37734; // 9364 BMI
}
int B8_9366(){
return 1+PopWord(); // 9366 RTS
}
int B8_9367(){
A=NZ(Read(211)); // 9367 LDA
Compare(A,Read(37965+X)); // 9369 CMP
return !Z?37849:37742; // 936C BNE
}
int B8_936E(){
A=NZ(Read(208)); // 936E LDA
Compare(A,Read(37983+X)); // 9370 CMP
return !Z?37849:37749; // 9373 BNE
}
int B8_9375(){
Compare(X,12); // 9375 CPX
return !Z?37762:37753; // 9377 BNE
}
int B8_9379(){
A=NZ(Read(209)); // 9379 LDA
Compare(A,Read(38001+X)); // 937B CMP
return !C?37849:37760; // 937E BCC
}
int B8_9380(){
return C?37769:37762; // 9380 BCS
}
int B8_9382(){
A=NZ(Read(209)); // 9382 LDA
Compare(A,Read(38001+X)); // 9384 CMP
return C?37849:37769; // 9387 BCS
}
int B8_9389(){
A=NZ(Read(38019+X)); // 9389 LDA
Bit(Read(32)); // 938C BIT
return !V?37781:37776; // 938E BVC
}
int B8_9390(){
Compare(A,Read(212)); // 9390 CMP
return C?37786:37780; // 9392 BCS
}
int B8_9394(){
return 1+PopWord(); // 9394 RTS
}
int B8_9395(){
Compare(A,Read(212)); // 9395 CMP
return !C?37786:37785; // 9397 BCC
}
int B8_9399(){
return 1+PopWord(); // 9399 RTS
}
int B8_939A(){
Compare(X,13); // 939A CPX
return !Z?37796:37790; // 939C BNE
}
int B8_939E(){
A=NZ(Read(212)); // 939E LDA
Compare(A,216); // 93A0 CMP
return !C?37849:37796; // 93A2 BCC
}
int B8_93A4(){
A=NZ(Read(32)); // 93A4 LDA
A=NZ(A&32); // 93A6 AND
return Z?37805:37802; // 93A8 BEQ
}
int B8_93AA(){
return 37850; // 93AA JMP
}
int B8_93AD(){
A=NZ(16); // 93AD LDA
Write(18,A); // 93AF STA
A=NZ(5); // 93B1 LDA
Write(19,A); // 93B3 STA
Push(147);Push(183);return 39712; // 93B5 JSR
}
int B8_93B8(){
A=NZ(0); // 93B8 LDA
Write(206,A); // 93BA STA
Write(18,A); // 93BC STA
A=NZ(3); // 93BE LDA
Write(19,A); // 93C0 STA
Push(147);Push(196);return 39712; // 93C2 JSR
}
int B8_93C5(){
Push(147);Push(199);return 49173; // 93C5 JSR
}
int B8_93C8(){
A=NZ(64); // 93C8 LDA
A=NZ(A|Read(207)); // 93CA ORA
Write(207,A); // 93CC STA
A=NZ(16); // 93CE LDA
Write(20,A); // 93D0 STA
return 37842;
}
int B8_93D2(){
Push(147);Push(212);return 49182; // 93D2 JSR
}
int B8_93D5(){
Write(20,NZ(Read(20) -1)); // 93D5 DEC
return !Z?37842:37849; // 93D7 BNE
}
int B8_93D9(){
return 1+PopWord(); // 93D9 RTS
}
int B8_93DA(){
Write(1311,NZ(Read(1311) -1)); // 93DA DEC
return Z?37805:37855; // 93DD BEQ
}
int B8_93DF(){
return 1+PopWord(); // 93DF RTS
}
int B8_93E4(){
A=NZ(52); // 93E4 LDA
Write(194,A); // 93E6 STA
X=NZ(0); // 93E8 LDX
Write(18,X); // 93EA STX
return 37868;
}
int B8_93EC(){
Y=NZ(Read(18)); // 93EC LDY
A=NZ(Read(37915+X)); // 93EE LDA
Write(1280+Y,A); // 93F1 STA
A=NZ(Read(37931+X)); // 93F4 LDA
Write(1281+Y,A); // 93F7 STA
X=NZ(X +1); // 93FA INX
A=NZ(Read(18)); // 93FB LDA
C=false; // 93FD CLC
Add(16); // 93FE ADC
Write(18,A); // 9400 STA
return !C?37868:37892; // 9402 BCC
}
int B8_9404(){
A=NZ(3); // 9404 LDA
Write(164,A); // 9406 STA
A=NZ(67); // 9408 LDA
Write(197,A); // 940A STA
A=NZ(0); // 940C LDA
Write(206,A); // 940E STA
Write(166,A); // 9410 STA
Write(1268,A); // 9412 STA
Push(148);Push(23);return 40091; // 9415 JSR
}
int B8_9418(){
return 40079; // 9418 JMP
}
int B8_9495(){
Push(148);Push(151);return 49173; // 9495 JSR
}
int B8_9498(){
A=NZ(52); // 9498 LDA
Write(194,A); // 949A STA
A=NZ(50); // 949C LDA
Write(195,A); // 949E STA
X=NZ(84); // 94A0 LDX
Write(196,X); // 94A2 STX
X=NZ(X +1); // 94A4 INX
Write(197,X); // 94A5 STX
Y=NZ(1); // 94A7 LDY
Write(19,Y); // 94A9 STY
Y=NZ(Y -1); // 94AB DEY
Write(18,Y); // 94AC STY
Write(252,Y); // 94AE STY
A=NZ(Read(136)); // 94B0 LDA
return !Z?38072:38068; // 94B2 BNE
}
int B8_94B4(){
X=NZ(207); // 94B4 LDX
Write(252,X); // 94B6 STX
return 38072;
}
int B8_94B8(){
Push(148);Push(186);return 39569; // 94B8 JSR
}
int B8_94BB(){
X=NZ(Read(136)); // 94BB LDX
return !Z?38141:38079; // 94BD BNE
}
int B8_94BF(){
A=NZ(16); // 94BF LDA
Write(18,A); // 94C1 STA
A=NZ(1); // 94C3 LDA
Write(19,A); // 94C5 STA
A=NZ(128); // 94C7 LDA
Push(148);Push(203);return 39569; // 94C9 JSR
}
int B8_94CC(){
A=NZ(71); // 94CC LDA
Write(16,A); // 94CE STA
A=NZ(64); // 94D0 LDA
Write(17,A); // 94D2 STA
A=NZ(5); // 94D4 LDA
Write(22,A); // 94D6 STA
return 38104;
}
int B8_94D8(){
Push(148);Push(218);return 49173; // 94D8 JSR
}
int B8_94DB(){
A=NZ(0); // 94DB LDA
Write(239,A); // 94DD STA
Write(33,A); // 94DF STA
X=NZ(Read(16)); // 94E1 LDX
Y=NZ(Read(17)); // 94E3 LDY
A=NZ(3); // 94E5 LDA
Push(148);Push(233);return 49176; // 94E7 JSR
}
int B8_94EA(){
A=NZ(Read(17)); // 94EA LDA
Compare(A,144); // 94EC CMP
return C?38131:38128; // 94EE BCS
}
int B8_94F0(){
return 38256; // 94F0 JMP
}
int B8_94F3(){
Push(148);Push(245);return 38271; // 94F3 JSR
}
int B8_94F6(){
Write(22,NZ(Read(22) -1)); // 94F6 DEC
return Z?38141:38138; // 94F8 BEQ
}
int B8_94FA(){
return 38265; // 94FA JMP
}
int B8_94FD(){
A=NZ(0); // 94FD LDA
Write(253,A); // 94FF STA
Write(252,A); // 9501 STA
Write(239,A); // 9503 STA
Push(149);Push(7);return 49173; // 9505 JSR
}
int B8_9508(){
Push(149);Push(10);return 49182; // 9508 JSR
}
int B8_950B(){
A=NZ(Read(136)); // 950B LDA
A=LSR(A); // 950D LSR
X=NZ(A); // 950E TAX
return !Z?38169:38161; // 950F BNE
}
int B8_9511(){
A=NZ(49); // 9511 LDA
Write(195,A); // 9513 STA
A=NZ(4); // 9515 LDA
return !Z?38181:38169; // 9517 BNE
}
int B8_9519(){
A=NZ(50); // 9519 LDA
Write(195,A); // 951B STA
A=NZ(25); // 951D LDA
Compare(X,8); // 951F CPX
return !Z?38181:38179; // 9521 BNE
}
int B8_9523(){
A=NZ(3); // 9523 LDA
return 38181;
}
int B8_9525(){
Write(34,A); // 9525 STA
Push(149);Push(41);return 40091; // 9527 JSR
}
int B8_952A(){
A=NZ(Read(136)); // 952A LDA
A=LSR(A); // 952C LSR
X=NZ(A); // 952D TAX
A=NZ(Read(39467+X)); // 952E LDA
return Z?38202:38195; // 9531 BEQ
}
int B8_9533(){
Push(149);Push(53);return 39355; // 9533 JSR
}
int B8_9536(){
A=NZ(Read(136)); // 9536 LDA
A=LSR(A); // 9538 LSR
X=NZ(A); // 9539 TAX
return 38202;
}
int B8_953A(){
Compare(X,6); // 953A CPX
return Z?38223:38206; // 953C BEQ
}
int B8_953E(){
A=NZ(Read(39449+X)); // 953E LDA
Y=NZ(A); // 9541 TAY
A=NZ(Read(39431+X)); // 9542 LDA
X=NZ(A); // 9545 TAX
A=NZ(0); // 9546 LDA
Write(33,A); // 9548 STA
A=NZ(Read(34)); // 954A LDA
Push(149);Push(78);return 49176; // 954C JSR
}
int B8_954F(){
Push(149);Push(81);return 39543; // 954F JSR
}
int B8_9552(){
Push(149);Push(84);return 40079; // 9552 JSR
}
int B8_9555(){
A=NZ(60); // 9555 LDA
Write(18,A); // 9557 STA
return 38233;
}
int B8_9559(){
Push(149);Push(91);return 49182; // 9559 JSR
}
int B8_955C(){
Write(18,NZ(Read(18) -1)); // 955C DEC
return !Z?38233:38240; // 955E BNE
}
int B8_9560(){
Push(149);Push(98);return 40091; // 9560 JSR
}
int B8_9563(){
Push(149);Push(101);return 40079; // 9563 JSR
}
int B8_9566(){
A=NZ(Read(136)); // 9566 LDA
A=LSR(A); // 9568 LSR
X=NZ(A); // 9569 TAX
A=NZ(Read(39467+X)); // 956A LDA
return !Z?38279:38255; // 956D BNE
}
int B8_956F(){
return 1+PopWord(); // 956F RTS
}
int B8_9570(){
Push(149);Push(114);return 38271; // 9570 JSR
}
int B8_9573(){
Write(16,NZ(Read(16) +1)); // 9573 INC
Write(252,NZ(Read(252) +1)); // 9575 INC
Write(252,NZ(Read(252) +1)); // 9577 INC
return 38265;
}
int B8_9579(){
Push(149);Push(123);return 49182; // 9579 JSR
}
int B8_957C(){
return 38104; // 957C JMP
}
int B8_957F(){
A=NZ(Read(17)); // 957F LDA
C=false; // 9581 CLC
Add(Read(22)); // 9582 ADC
Write(17,A); // 9584 STA
return 1+PopWord(); // 9586 RTS
}
int B8_9587(){
Compare(A,2); // 9587 CMP
return !Z?38376:38283; // 9589 BNE
}
int B8_958B(){
Push(149);Push(141);return 39274; // 958B JSR
}
int B8_958E(){
X=NZ(160); // 958E LDX
A=NZ(4); // 9590 LDA
Push(149);Push(148);return 39264; // 9592 JSR
}
int B8_9595(){
X=NZ(32); // 9595 LDX
A=NZ(4); // 9597 LDA
Push(149);Push(155);return 39264; // 9599 JSR
}
int B8_959C(){
X=NZ(128); // 959C LDX
A=NZ(0); // 959E LDA
Push(149);Push(162);return 39264; // 95A0 JSR
}
int B8_95A3(){
A=NZ(52); // 95A3 LDA
Write(194,A); // 95A5 STA
X=NZ(0); // 95A7 LDX
return 38313;
}
int B8_95A9(){
A=NZ(Read(39287+X)); // 95A9 LDA
Write(1344+X,A); // 95AC STA
A=NZ(Read(39293+X)); // 95AF LDA
Write(1424+X,A); // 95B2 STA
A=NZ(Read(39299+X)); // 95B5 LDA
Write(1456+X,A); // 95B8 STA
A=NZ(16); // 95BB LDA
Write(1504+X,A); // 95BD STA
A=NZ(Read(39305+X)); // 95C0 LDA
Write(1392+X,A); // 95C3 STA
A=NZ(Read(39311+X)); // 95C6 LDA
Write(1296+X,A); // 95C9 STA
A=NZ(Read(39317+X)); // 95CC LDA
Write(1328+X,A); // 95CF STA
X=NZ(X +1); // 95D2 INX
Compare(X,6); // 95D3 CPX
return !Z?38313:38359; // 95D5 BNE
}
int B8_95D7(){
A=NZ(Read(164)); // 95D7 LDA
A=NZ(A|59); // 95D9 ORA
Write(164,A); // 95DB STA
A=NZ(224); // 95DD LDA
Write(1523,A); // 95DF STA
A=NZ(192); // 95E2 LDA
Write(1295,A); // 95E4 STA
return 1+PopWord(); // 95E7 RTS
}
int B8_95E8(){
Compare(A,3); // 95E8 CMP
return !Z?38420:38380; // 95EA BNE
}
int B8_95EC(){
A=NZ(68); // 95EC LDA
Write(197,A); // 95EE STA
Push(149);Push(242);return 39274; // 95F0 JSR
}
int B8_95F3(){
X=NZ(0); // 95F3 LDX
Y=NZ(0); // 95F5 LDY
return 38391;
}
int B8_95F7(){
A=NZ(Read(39323+Y)); // 95F7 LDA
Write(1280+X,A); // 95FA STA
A=NZ(Read(39339+Y)); // 95FD LDA
Write(1281+X,A); // 9600 STA
Y=NZ(Y +1); // 9603 INY
A=NZ(X); // 9604 TXA
C=false; // 9605 CLC
Add(16); // 9606 ADC
X=NZ(A); // 9608 TAX
return !Z?38391:38411; // 9609 BNE
}
int B8_960B(){
A=NZ(3); // 960B LDA
Write(164,A); // 960D STA
A=NZ(52); // 960F LDA
Write(194,A); // 9611 STA
return 1+PopWord(); // 9613 RTS
}
int B8_9614(){
Compare(A,1); // 9614 CMP
return !Z?38530:38424; // 9616 BNE
}
int B8_9618(){
A=NZ(5); // 9618 LDA
Write(16,A); // 961A STA
A=NZ(26); // 961C LDA
Write(17,A); // 961E STA
A=NZ(17); // 9620 LDA
Push(150);Push(36);return 51392; // 9622 JSR
}
int B8_9625(){
Push(150);Push(39);return 49173; // 9625 JSR
}
int B8_9628(){
A=NZ(Read(180)); // 9628 LDA
A=LSR(A); // 962A LSR
return !C?38466:38445; // 962B BCC
}
int B8_962D(){
Write(17,NZ(Read(17) +1)); // 962D INC
A=NZ(Read(17)); // 962F LDA
Compare(A,31); // 9631 CMP
return !C?38466:38453; // 9633 BCC
}
int B8_9635(){
A=NZ(4); // 9635 LDA
Push(150);Push(57);return 51392; // 9637 JSR
}
int B8_963A(){
A=NZ(26); // 963A LDA
Write(17,A); // 963C STA
Write(16,NZ(Read(16) -1)); // 963E DEC
return Z?38494:38466; // 9640 BEQ
}
int B8_9642(){
A=NZ(0); // 9642 LDA
Write(33,A); // 9644 STA
X=NZ(172); // 9646 LDX
Y=NZ(175); // 9648 LDY
A=NZ(Read(17)); // 964A LDA
Push(150);Push(78);return 49176; // 964C JSR
}
int B8_964F(){
A=NZ(25); // 964F LDA
X=NZ(41); // 9651 LDX
Y=NZ(175); // 9653 LDY
Push(150);Push(87);return 49176; // 9655 JSR
}
int B8_9658(){
Push(150);Push(90);return 49182; // 9658 JSR
}
int B8_965B(){
return 38437; // 965B JMP
}
int B8_965E(){
Y=NZ(0); // 965E LDY
X=NZ(0); // 9660 LDX
return 38498;
}
int B8_9662(){
A=NZ(Read(39527+Y)); // 9662 LDA
Write(1280+X,A); // 9665 STA
Y=NZ(Y +1); // 9668 INY
A=NZ(X); // 9669 TXA
C=false; // 966A CLC
Add(16); // 966B ADC
X=NZ(A); // 966D TAX
return !Z?38498:38512; // 966E BNE
}
int B8_9670(){
A=NZ(1); // 9670 LDA
Write(164,A); // 9672 STA
A=NZ(52); // 9674 LDA
Write(194,A); // 9676 STA
A=NZ(66); // 9678 LDA
Write(197,A); // 967A STA
A=NZ(4); // 967C LDA
Write(1268,A); // 967E STA
return 1+PopWord(); // 9681 RTS
}
int B8_9682(){
Compare(A,4); // 9682 CMP
return !Z?38656:38534; // 9684 BNE
}
int B8_9686(){
Push(150);Push(136);return 39274; // 9686 JSR
}
int B8_9689(){
Y=NZ(5); // 9689 LDY
Write(17,Y); // 968B STY
X=NZ(0); // 968D LDX
Write(16,X); // 968F STX
Write(18,X); // 9691 STX
return 38547;
}
int B8_9693(){
Y=NZ(Read(18)); // 9693 LDY
A=NZ(Read(38596+Y)); // 9695 LDA
Write(16,A); // 9698 STA
Y=NZ(0); // 969A LDY
return 38556;
}
int B8_969C(){
A=NZ(Read(38608+X)); // 969C LDA
X=NZ(X +1); // 969F INX
Write(Word(16)+Y,A); // 96A0 STA
Y=NZ(Y +1); // 96A2 INY
Compare(Y,4); // 96A3 CPY
return !Z?38556:38567; // 96A5 BNE
}
int B8_96A7(){
Write(18,NZ(Read(18) +1)); // 96A7 INC
Y=NZ(Read(18)); // 96A9 LDY
Compare(Y,12); // 96AB CPY
return !Z?38547:38575; // 96AD BNE
}
int B8_96AF(){
A=NZ(0); // 96AF LDA
Write(1268,A); // 96B1 STA
Write(1269,A); // 96B4 STA
A=NZ(15); // 96B7 LDA
Write(164,A); // 96B9 STA
A=NZ(52); // 96BB LDA
Write(194,A); // 96BD STA
A=NZ(80); // 96BF LDA
Write(197,A); // 96C1 STA
return 1+PopWord(); // 96C3 RTS
}
int B8_9700(){
Compare(A,5); // 9700 CMP
return Z?38663:38660; // 9702 BEQ
}
int B8_9704(){
return 39283; // 9704 JMP
}
int B8_9707(){
Push(151);Push(9);return 49173; // 9707 JSR
}
int B8_970A(){
A=NZ(79); // 970A LDA
Write(197,A); // 970C STA
A=NZ(0); // 970E LDA
Write(16,A); // 9710 STA
Write(18,A); // 9712 STA
return 38676;
}
int B8_9714(){
X=NZ(Read(16)); // 9714 LDX
A=NZ(Read(38901+X)); // 9716 LDA
Write(20,A); // 9719 STA
A=NZ(Read(38844+X)); // 971B LDA
Write(17,A); // 971E STA
return 38688;
}
int B8_9720(){
X=NZ(Read(18)); // 9720 LDX
Compare(X,1); // 9722 CPX
return Z?38698:38694; // 9724 BEQ
}
int B8_9726(){
Compare(X,25); // 9726 CPX
return !Z?38703:38698; // 9728 BNE
}
int B8_972A(){
A=NZ(28); // 972A LDA
Push(151);Push(46);return 51392; // 972C JSR
}
int B8_972F(){
Compare(X,53); // 972F CPX
return !Z?38712:38707; // 9731 BNE
}
int B8_9733(){
A=NZ(29); // 9733 LDA
Push(151);Push(55);return 51392; // 9735 JSR
}
int B8_9738(){
A=NZ(Read(38958+X)); // 9738 LDA
Write(19,A); // 973B STA
A=NZ(Read(39027+X)); // 973D LDA
Y=NZ(A); // 9740 TAY
A=NZ(Read(39165+X)); // 9741 LDA
Write(33,A); // 9744 STA
A=NZ(Read(39096+X)); // 9746 LDA
Write(31,A); // 9749 STA
C=true; // 974B SEC
Add(36^255); // 974C SBC
X=NZ(A); // 974E TAX
A=NZ(Read(38825+X)); // 974F LDA
return Z?38742:38740; // 9752 BEQ
}
int B8_9754(){
Write(196,A); // 9754 STA
return 38742;
}
int B8_9756(){
A=NZ(Read(31)); // 9756 LDA
X=NZ(Read(19)); // 9758 LDX
Push(151);Push(92);return 49176; // 975A JSR
}
int B8_975D(){
A=NZ(0); // 975D LDA
Write(33,A); // 975F STA
A=NZ(25); // 9761 LDA
X=NZ(33); // 9763 LDX
Y=NZ(159); // 9765 LDY
Push(151);Push(105);return 49176; // 9767 JSR
}
int B8_976A(){
Write(18,NZ(Read(18) +1)); // 976A INC
Write(17,NZ(Read(17) -1)); // 976C DEC
return !Z?38688:38768; // 976E BNE
}
int B8_9770(){
Push(151);Push(114);return 50300; // 9770 JSR
}
int B8_9773(){
Write(20,NZ(Read(20) -1)); // 9773 DEC
return !Z?38768:38775; // 9775 BNE
}
int B8_9777(){
Push(151);Push(121);return 49173; // 9777 JSR
}
int B8_977A(){
Write(16,NZ(Read(16) +1)); // 977A INC
A=NZ(Read(16)); // 977C LDA
Compare(A,57); // 977E CMP
return !Z?38676:38786; // 9780 BNE
}
int B8_9782(){
Y=NZ(0); // 9782 LDY
Write(16,Y); // 9784 STY
return 38790;
}
int B8_9786(){
X=NZ(Read(16)); // 9786 LDX
A=NZ(Read(39234+Y)); // 9788 LDA
Write(1280+X,A); // 978B STA
A=NZ(Read(39249+Y)); // 978E LDA
Write(1281+X,A); // 9791 STA
Y=NZ(Y +1); // 9794 INY
A=NZ(Read(16)); // 9795 LDA
C=false; // 9797 CLC
Add(16); // 9798 ADC
Write(16,A); // 979A STA
Compare(Y,15); // 979C CPY
return !Z?38790:38816; // 979E BNE
}
int B8_97A0(){
A=NZ(3); // 97A0 LDA
Write(164,A); // 97A2 STA
A=NZ(52); // 97A4 LDA
Write(194,A); // 97A6 STA
return 1+PopWord(); // 97A8 RTS
}
int B8_9960(){
Y=NZ(6); // 9960 LDY
return 39266;
}
int B8_9962(){
Write(1280+X,A); // 9962 STA
X=NZ(X +1); // 9965 INX
Y=NZ(Y -1); // 9966 DEY
return !Z?39266:39273; // 9967 BNE
}
int B8_9969(){
return 1+PopWord(); // 9969 RTS
}
int B8_996A(){
A=NZ(0); // 996A LDA
X=NZ(5); // 996C LDX
Y=NZ(5); // 996E LDY
return 49170; // 9970 JMP
}
int B8_9973(){
Push(153);Push(117);return 37860; // 9973 JSR
}
int B8_9976(){
return 1+PopWord(); // 9976 RTS
}
int B8_99BB(){
Compare(A,4); // 99BB CMP
return !C?39376:39359; // 99BD BCC
}
int B8_99BF(){
Compare(A,6); // 99BF CMP
return !Z?39430:39363; // 99C1 BNE
}
int B8_99C3(){
A=NZ(Read(39493)); // 99C3 LDA
Write(30,A); // 99C6 STA
A=NZ(Read(39494)); // 99C8 LDA
Write(31,A); // 99CB STA
return 39388; // 99CD JMP
}
int B8_99D0(){
A=ASL(A); // 99D0 ASL
X=NZ(A); // 99D1 TAX
A=NZ(Read(39485+X)); // 99D2 LDA
Write(30,A); // 99D5 STA
A=NZ(Read(39486+X)); // 99D7 LDA
Write(31,A); // 99DA STA
return 39388;
}
int B8_99DC(){
Y=NZ(0); // 99DC LDY
A=NZ(Read(Word(30)+Y)); // 99DE LDA
Write(29,A); // 99E0 STA
Y=NZ(Y +1); // 99E2 INY
A=NZ(Read(Word(30)+Y)); // 99E3 LDA
Write(196,A); // 99E5 STA
Y=NZ(Y +1); // 99E7 INY
return 39400;
}
int B8_99E8(){
A=NZ(0); // 99E8 LDA
Write(33,A); // 99EA STA
A=NZ(Read(Word(30)+Y)); // 99EC LDA
X=NZ(A); // 99EE TAX
Y=NZ(Y +1); // 99EF INY
A=NZ(Read(Word(30)+Y)); // 99F0 LDA
Write(26,A); // 99F2 STA
Y=NZ(Y +1); // 99F4 INY
A=NZ(Read(Word(30)+Y)); // 99F5 LDA
Y=NZ(Y +1); // 99F7 INY
Write(28,Y); // 99F8 STY
Y=NZ(A); // 99FA TAY
A=NZ(Read(26)); // 99FB LDA
Push(153);Push(255);return 49176; // 99FD JSR
}
int B8_9A00(){
Y=NZ(Read(28)); // 9A00 LDY
Write(29,NZ(Read(29) -1)); // 9A02 DEC
return !Z?39400:39430; // 9A04 BNE
}
int B8_9A06(){
return 1+PopWord(); // 9A06 RTS
}
int B8_9A77(){
A=NZ(3); // 9A77 LDA
Write(33,A); // 9A79 STA
X=NZ(24); // 9A7B LDX
Y=NZ(32); // 9A7D LDY
A=NZ(5); // 9A7F LDA
Push(154);Push(131);return 49176; // 9A81 JSR
}
int B8_9A84(){
A=NZ(Read(136)); // 9A84 LDA
A=LSR(A); // 9A86 LSR
Add(58); // 9A87 ADC
X=NZ(72); // 9A89 LDX
Y=NZ(32); // 9A8B LDY
Push(154);Push(143);return 49176; // 9A8D JSR
}
int B8_9A90(){
return 1+PopWord(); // 9A90 RTS
}
int B8_9A91(){
Write(16,A); // 9A91 STA
Push(154);Push(149);return 40091; // 9A93 JSR
}
int B8_9A96(){
Y=NZ(32); // 9A96 LDY
return 39576;
}
int B8_9A98(){
A=NZ(Read(1535+Y)); // 9A98 LDA
Write(1567+Y,A); // 9A9B STA
Y=NZ(Y -1); // 9A9E DEY
return !Z?39576:39585; // 9A9F BNE
}
int B8_9AA1(){
A=NZ(Read(16)); // 9AA1 LDA
return !N?39615:39589; // 9AA3 BPL
}
int B8_9AA5(){
A=NZ(A&127); // 9AA5 AND
X=NZ(A); // 9AA7 TAX
A=NZ(Read(39676+X)); // 9AA8 LDA
Write(16,A); // 9AAB STA
A=NZ(Read(39677+X)); // 9AAD LDA
Write(17,A); // 9AB0 STA
X=NZ(Read(18)); // 9AB2 LDX
return 39604;
}
int B8_9AB4(){
A=NZ(Read(Word(16)+Y)); // 9AB4 LDA
Write(1568+X,A); // 9AB6 STA
X=NZ(X +1); // 9AB9 INX
Y=NZ(Y +1); // 9ABA INY
Compare(Y,16); // 9ABB CPY
return !Z?39604:39615; // 9ABD BNE
}
int B8_9ABF(){
A=NZ(0); // 9ABF LDA
Write(16,A); // 9AC1 STA
A=NZ(Read(19)); // 9AC3 LDA
Write(20,A); // 9AC5 STA
return 39623;
}
int B8_9AC7(){
X=NZ(Read(18)); // 9AC7 LDX
Y=NZ(0); // 9AC9 LDY
return 39627;
}
int B8_9ACB(){
A=NZ(Read(1568+X)); // 9ACB LDA
Compare(A,Read(16)); // 9ACE CMP
return !C?39644:39634; // 9AD0 BCC
}
int B8_9AD2(){
A=NZ(Read(1568+X)); // 9AD2 LDA
A=NZ(A&15); // 9AD5 AND
A=NZ(A|Read(16)); // 9AD7 ORA
Write(1536+X,A); // 9AD9 STA
return 39644;
}
int B8_9ADC(){
X=NZ(X +1); // 9ADC INX
Y=NZ(Y +1); // 9ADD INY
Compare(Y,16); // 9ADE CPY
return !Z?39627:39650; // 9AE0 BNE
}
int B8_9AE2(){
Push(154);Push(228);return 40079; // 9AE2 JSR
}
int B8_9AE5(){
Push(154);Push(231);return 49182; // 9AE5 JSR
}
int B8_9AE8(){
Write(20,NZ(Read(20) -1)); // 9AE8 DEC
return !Z?39653:39660; // 9AEA BNE
}
int B8_9AEC(){
A=NZ(Read(19)); // 9AEC LDA
Write(20,A); // 9AEE STA
A=NZ(Read(16)); // 9AF0 LDA
C=false; // 9AF2 CLC
Add(16); // 9AF3 ADC
Write(16,A); // 9AF5 STA
Compare(A,64); // 9AF7 CMP
return !Z?39623:39675; // 9AF9 BNE
}
int B8_9AFB(){
return 1+PopWord(); // 9AFB RTS
}
int B8_9B20(){
A=NZ(32); // 9B20 LDA
Write(16,A); // 9B22 STA
A=NZ(Read(19)); // 9B24 LDA
Write(20,A); // 9B26 STA
return 39720;
}
int B8_9B28(){
X=NZ(Read(18)); // 9B28 LDX
Y=NZ(15); // 9B2A LDY
return 39724;
}
int B8_9B2C(){
A=NZ(Read(1536+X)); // 9B2C LDA
A=NZ(A&240); // 9B2F AND
Compare(A,Read(16)); // 9B31 CMP
return !C?39743:39733; // 9B33 BCC
}
int B8_9B35(){
A=NZ(Read(1536+X)); // 9B35 LDA
A=NZ(A&15); // 9B38 AND
A=NZ(A|Read(16)); // 9B3A ORA
Write(1536+X,A); // 9B3C STA
return 39743;
}
int B8_9B3F(){
X=NZ(X +1); // 9B3F INX
Y=NZ(Y -1); // 9B40 DEY
return !N?39724:39747; // 9B41 BPL
}
int B8_9B43(){
Push(155);Push(69);return 40079; // 9B43 JSR
}
int B8_9B46(){
Push(155);Push(72);return 49182; // 9B46 JSR
}
int B8_9B49(){
Write(20,NZ(Read(20) -1)); // 9B49 DEC
return !Z?39750:39757; // 9B4B BNE
}
int B8_9B4D(){
A=NZ(Read(19)); // 9B4D LDA
Write(20,A); // 9B4F STA
A=NZ(Read(16)); // 9B51 LDA
C=true; // 9B53 SEC
Add(16^255); // 9B54 SBC
Write(16,A); // 9B56 STA
return !N?39720:39770; // 9B58 BPL
}
int B8_9B5A(){
Compare(A,224); // 9B5A CMP
return Z?39789:39774; // 9B5C BEQ
}
int B8_9B5E(){
A=NZ(15); // 9B5E LDA
X=NZ(Read(18)); // 9B60 LDX
Y=NZ(15); // 9B62 LDY
return 39780;
}
int B8_9B64(){
Write(1536+X,A); // 9B64 STA
X=NZ(X +1); // 9B67 INX
Y=NZ(Y -1); // 9B68 DEY
return !N?39780:39787; // 9B69 BPL
}
int B8_9B6B(){
return N?39747:39789; // 9B6B BMI
}
int B8_9B6D(){
return 1+PopWord(); // 9B6D RTS
}
int B8_9B6E(){
Push(155);Push(112);return 49173; // 9B6E JSR
}
int B8_9B71(){
A=NZ(Read(132)); // 9B71 LDA
A=NZ(A|192); // 9B73 ORA
Write(132,A); // 9B75 STA
A=NZ(3); // 9B77 LDA
Write(133,A); // 9B79 STA
Push(155);Push(125);return 40091; // 9B7B JSR
}
int B8_9B7E(){
X=NZ(0); // 9B7E LDX
Write(18,X); // 9B80 STX
X=NZ(X +1); // 9B82 INX
Write(19,X); // 9B83 STX
Push(155);Push(135);return 39712; // 9B85 JSR
}
int B8_9B88(){
A=NZ(0); // 9B88 LDA
Write(253,A); // 9B8A STA
Write(17,A); // 9B8C STA
Write(252,A); // 9B8E STA
A=NZ(Read(255)); // 9B90 LDA
A=NZ(A&252); // 9B92 AND
Write(255,A); // 9B94 STA
A=NZ(32); // 9B96 LDA
Write(16,A); // 9B98 STA
return 39834;
}
int B8_9B9A(){
A=NZ(Read(16)); // 9B9A LDA
X=NZ(Read(17)); // 9B9C LDX
Y=NZ(64); // 9B9E LDY
Push(155);Push(162);return 50419; // 9BA0 JSR
}
int B8_9BA3(){
throw -1; // 9BA3 ???
}
int B8_9BA5(){
A=NZ(Read(17)); // 9BA5 LDA
C=false; // 9BA7 CLC
Add(64); // 9BA8 ADC
Write(17,A); // 9BAA STA
return !C?39862:39854; // 9BAC BCC
}
int B8_9BAE(){
Write(16,NZ(Read(16) +1)); // 9BAE INC
A=NZ(Read(16)); // 9BB0 LDA
Compare(A,36); // 9BB2 CMP
return Z?39868:39862; // 9BB4 BEQ
}
int B8_9BB6(){
Push(155);Push(184);return 49182; // 9BB6 JSR
}
int B8_9BB9(){
return 39834; // 9BB9 JMP
}
int B8_9BBC(){
Push(155);Push(190);return 49182; // 9BBC JSR
}
int B8_9BBF(){
A=NZ(84); // 9BBF LDA
Write(192,A); // 9BC1 STA
A=NZ(33); // 9BC3 LDA
X=NZ(107); // 9BC5 LDX
Y=NZ(9); // 9BC7 LDY
Push(155);Push(203);return 50419; // 9BC9 JSR
}
int B8_9BCC(){
Write(156,LSR(Read(156))); // 9BCC LSR
return 39886;
}
int B8_9BCE(){
A=NZ(34); // 9BCE LDA
X=NZ(44); // 9BD0 LDX
Y=NZ(8); // 9BD2 LDY
Push(155);Push(214);return 50419; // 9BD4 JSR
}
int B8_9BD7(){
throw -1; // 9BD7 ???
}
int B8_9BD9(){
A=NZ(34); // 9BD9 LDA
X=NZ(108); // 9BDB LDX
Y=NZ(3); // 9BDD LDY
Push(155);Push(225);return 50419; // 9BDF JSR
}
int B8_9BE2(){
throw -1; // 9BE2 ???
}
int B8_9BE4(){
A=NZ(0); // 9BE4 LDA
Write(18,A); // 9BE6 STA
A=NZ(4); // 9BE8 LDA
Write(19,A); // 9BEA STA
A=NZ(130); // 9BEC LDA
Push(155);Push(240);return 39569; // 9BEE JSR
}
int B8_9BF1(){
A=NZ(53); // 9BF1 LDA
Write(195,A); // 9BF3 STA
A=NZ(136); // 9BF5 LDA
Write(16,A); // 9BF7 STA
return 39929;
}
int B8_9BF9(){
Push(155);Push(251);return 49173; // 9BF9 JSR
}
int B8_9BFC(){
X=NZ(76); // 9BFC LDX
Y=NZ(Read(16)); // 9BFE LDY
A=NZ(0); // 9C00 LDA
Write(33,A); // 9C02 STA
A=NZ(34); // 9C04 LDA
Push(156);Push(8);return 49176; // 9C06 JSR
}
int B8_9C09(){
Push(156);Push(11);return 49182; // 9C09 JSR
}
int B8_9C0C(){
A=NZ(Read(245)); // 9C0C LDA
A=NZ(A&208); // 9C0E AND
return !Z?39969:39954; // 9C10 BNE
}
int B8_9C12(){
A=NZ(Read(245)); // 9C12 LDA
A=NZ(A&44); // 9C14 AND
return Z?39929:39960; // 9C16 BEQ
}
int B8_9C18(){
A=NZ(Read(16)); // 9C18 LDA
A=NZ(A^16); // 9C1A EOR
Write(16,A); // 9C1C STA
return 39929; // 9C1E JMP
}
int B8_9C21(){
A=NZ(Read(16)); // 9C21 LDA
Compare(A,136); // 9C23 CMP
return Z?39988:39975; // 9C25 BEQ
}
int B8_9C27(){
A=NZ(0); // 9C27 LDA
Write(184,A); // 9C29 STA
Write(187,A); // 9C2B STA
Write(188,A); // 9C2D STA
Write(232,A); // 9C2F STA
Write(136,A); // 9C31 STA
return 1+PopWord(); // 9C33 RTS
}
int B8_9C34(){
A=NZ(Read(181)); // 9C34 LDA
A=NZ(A|64); // 9C36 ORA
Write(181,A); // 9C38 STA
return 1+PopWord(); // 9C3A RTS
}
int B8_9C8F(){
A=NZ(63); // 9C8F LDA
X=NZ(0); // 9C91 LDX
Y=NZ(32); // 9C93 LDY
Push(156);Push(151);return 50419; // 9C95 JSR
}
int B8_9C98(){
throw -1; // 9C98 BRK
}
int B8_9C9A(){
return 1+PopWord(); // 9C9A RTS
}
int B8_9C9B(){
A=NZ(Read(136)); // 9C9B LDA
A=LSR(A); // 9C9D LSR
return 49179; // 9C9E JMP
}
int B8_9CA1(){
A=NZ(Read(136)); // 9CA1 LDA
A=LSR(A); // 9CA3 LSR
Push(156);Push(166);return 50568; // 9CA4 JSR
}
int B8_9CCB(){
A=NZ(Read(180)); // 9CCB LDA
A=LSR(A); // 9CCD LSR
return C?40155:40144; // 9CCE BCS
}
int B8_9CD0(){
A=LSR(A); // 9CD0 LSR
return C?40155:40147; // 9CD1 BCS
}
int B8_9CD3(){
A=NZ(A&15); // 9CD3 AND
Y=NZ(A); // 9CD5 TAY
A=NZ(Read(40156+Y)); // 9CD6 LDA
Write(193,A); // 9CD9 STA
return 40155;
}
int B8_9CDB(){
return 1+PopWord(); // 9CDB RTS
}
int B8_9CEC(){
A=NZ(0); // 9CEC LDA
Write(205,A); // 9CEE STA
A=NZ(Read(209)); // 9CF0 LDA
Compare(A,175); // 9CF2 CMP
return !Z?40203:40182; // 9CF4 BNE
}
int B8_9CF6(){
A=NZ(Read(208)); // 9CF6 LDA
Compare(A,3); // 9CF8 CMP
return !Z?40203:40188; // 9CFA BNE
}
int B8_9CFC(){
A=NZ(Read(211)); // 9CFC LDA
Compare(A,1); // 9CFE CMP
return !Z?40200:40194; // 9D00 BNE
}
int B8_9D02(){
A=NZ(Read(212)); // 9D02 LDA
Compare(A,16); // 9D04 CMP
return !C?40203:40200; // 9D06 BCC
}
int B8_9D08(){
Push(157);Push(10);return 40424; // 9D08 JSR
}
int B8_9D0B(){
A=NZ(28); // 9D0B LDA
Write(17,A); // 9D0D STA
A=NZ(36); // 9D0F LDA
return !Z?40225:40211; // 9D11 BNE
}
int B8_9D13(){
A=NZ(28); // 9D13 LDA
Write(17,A); // 9D15 STA
A=NZ(34); // 9D17 LDA
return !Z?40225:40219; // 9D19 BNE
}
int B8_9D1B(){
A=NZ(16); // 9D1B LDA
Write(17,A); // 9D1D STA
A=NZ(24); // 9D1F LDA
return 40225;
}
int B8_9D21(){
Write(16,A); // 9D21 STA
A=NZ(Read(180)); // 9D23 LDA
A=NZ(A&3); // 9D25 AND
return !Z?40246:40233; // 9D27 BNE
}
int B8_9D29(){
A=NZ(Read(193)); // 9D29 LDA
C=false; // 9D2B CLC
Add(2); // 9D2C ADC
Compare(A,Read(16)); // 9D2E CMP
return !Z?40244:40242; // 9D30 BNE
}
int B8_9D32(){
A=NZ(Read(17)); // 9D32 LDA
return 40244;
}
int B8_9D34(){
Write(193,A); // 9D34 STA
return 40246;
}
int B8_9D36(){
return 1+PopWord(); // 9D36 RTS
}
int B8_9D37(){
Push(157);Push(57);return 40429; // 9D37 JSR
}
int B8_9D3A(){
A=NZ(0); // 9D3A LDA
Write(205,A); // 9D3C STA
A=NZ(Read(209)); // 9D3E LDA
Compare(A,175); // 9D40 CMP
return Z?40284:40260; // 9D42 BEQ
}
int B8_9D44(){
Compare(A,95); // 9D44 CMP
return Z?40314:40264; // 9D46 BEQ
}
int B8_9D48(){
Compare(A,31); // 9D48 CMP
return Z?40347:40268; // 9D4A BEQ
}
int B8_9D4C(){
Compare(A,111); // 9D4C CMP
return Z?40360:40272; // 9D4E BEQ
}
int B8_9D50(){
Compare(A,127); // 9D50 CMP
return Z?40399:40276; // 9D52 BEQ
}
int B8_9D54(){
Compare(A,143); // 9D54 CMP
return !Z?40283:40280; // 9D56 BNE
}
int B8_9D58(){
return 40412; // 9D58 JMP
}
int B8_9D5B(){
return 1+PopWord(); // 9D5B RTS
}
int B8_9D5C(){
A=NZ(Read(208)); // 9D5C LDA
Compare(A,2); // 9D5E CMP
return Z?40291:40290; // 9D60 BEQ
}
int B8_9D62(){
return 1+PopWord(); // 9D62 RTS
}
int B8_9D63(){
A=NZ(Read(211)); // 9D63 LDA
Compare(A,1); // 9D65 CMP
return Z?40306:40297; // 9D67 BEQ
}
int B8_9D69(){
return !C?40419:40299; // 9D69 BCC
}
int B8_9D6B(){
A=NZ(Read(212)); // 9D6B LDA
Compare(A,180); // 9D6D CMP
return !C?40424:40305; // 9D6F BCC
}
int B8_9D71(){
return 1+PopWord(); // 9D71 RTS
}
int B8_9D72(){
A=NZ(Read(212)); // 9D72 LDA
Compare(A,64); // 9D74 CMP
return !C?40419:40312; // 9D76 BCC
}
int B8_9D78(){
return C?40424:40314; // 9D78 BCS
}
int B8_9D7A(){
A=NZ(Read(208)); // 9D7A LDA
Compare(A,3); // 9D7C CMP
return Z?40321:40320; // 9D7E BEQ
}
int B8_9D80(){
return 1+PopWord(); // 9D80 RTS
}
int B8_9D81(){
A=NZ(Read(211)); // 9D81 LDA
return !Z?40332:40325; // 9D83 BNE
}
int B8_9D85(){
A=NZ(Read(212)); // 9D85 LDA
Compare(A,224); // 9D87 CMP
return C?40419:40331; // 9D89 BCS
}
int B8_9D8B(){
return 1+PopWord(); // 9D8B RTS
}
int B8_9D8C(){
Compare(A,1); // 9D8C CMP
return Z?40419:40336; // 9D8E BEQ
}
int B8_9D90(){
Compare(A,2); // 9D90 CMP
return !Z?40346:40340; // 9D92 BNE
}
int B8_9D94(){
A=NZ(Read(212)); // 9D94 LDA
Compare(A,140); // 9D96 CMP
return !C?40424:40346; // 9D98 BCC
}
int B8_9D9A(){
return 1+PopWord(); // 9D9A RTS
}
int B8_9D9B(){
A=NZ(Read(208)); // 9D9B LDA
Compare(A,4); // 9D9D CMP
return !Z?40398:40353; // 9D9F BNE
}
int B8_9DA1(){
A=NZ(Read(212)); // 9DA1 LDA
Compare(A,157); // 9DA3 CMP
return C?40424:40359; // 9DA5 BCS
}
int B8_9DA7(){
return 1+PopWord(); // 9DA7 RTS
}
int B8_9DA8(){
A=NZ(Read(208)); // 9DA8 LDA
Compare(A,4); // 9DAA CMP
return !Z?40398:40366; // 9DAC BNE
}
int B8_9DAE(){
A=NZ(Read(211)); // 9DAE LDA
return !Z?40377:40370; // 9DB0 BNE
}
int B8_9DB2(){
A=NZ(Read(212)); // 9DB2 LDA
Compare(A,178); // 9DB4 CMP
return C?40424:40376; // 9DB6 BCS
}
int B8_9DB8(){
return 1+PopWord(); // 9DB8 RTS
}
int B8_9DB9(){
Compare(A,1); // 9DB9 CMP
return !Z?40388:40381; // 9DBB BNE
}
int B8_9DBD(){
A=NZ(Read(212)); // 9DBD LDA
Compare(A,48); // 9DBF CMP
return !C?40424:40387; // 9DC1 BCC
}
int B8_9DC3(){
return 1+PopWord(); // 9DC3 RTS
}
int B8_9DC4(){
A=NZ(Read(212)); // 9DC4 LDA
Compare(A,140); // 9DC6 CMP
return C?40398:40394; // 9DC8 BCS
}
int B8_9DCA(){
Compare(A,40); // 9DCA CMP
return C?40419:40398; // 9DCC BCS
}
int B8_9DCE(){
return 1+PopWord(); // 9DCE RTS
}
int B8_9DCF(){
A=NZ(Read(208)); // 9DCF LDA
Compare(A,4); // 9DD1 CMP
return !Z?40398:40405; // 9DD3 BNE
}
int B8_9DD5(){
A=NZ(Read(211)); // 9DD5 LDA
Compare(A,1); // 9DD7 CMP
return Z?40419:40411; // 9DD9 BEQ
}
int B8_9DDB(){
return 1+PopWord(); // 9DDB RTS
}
int B8_9DDC(){
A=NZ(Read(208)); // 9DDC LDA
Compare(A,4); // 9DDE CMP
return Z?40419:40418; // 9DE0 BEQ
}
int B8_9DE2(){
return 1+PopWord(); // 9DE2 RTS
}
int B8_9DE3(){
A=NZ(128); // 9DE3 LDA
Write(205,A); // 9DE5 STA
return 1+PopWord(); // 9DE7 RTS
}
int B8_9DE8(){
A=NZ(64); // 9DE8 LDA
Write(205,A); // 9DEA STA
return 1+PopWord(); // 9DEC RTS
}
int B8_9DED(){
A=NZ(Read(180)); // 9DED LDA
A=LSR(A); // 9DEF LSR
return C?40447:40434; // 9DF0 BCS
}
int B8_9DF2(){
A=NZ(Read(193)); // 9DF2 LDA
C=false; // 9DF4 CLC
Add(2); // 9DF5 ADC
Compare(A,24); // 9DF7 CMP
return !C?40445:40443; // 9DF9 BCC
}
int B8_9DFB(){
A=NZ(16); // 9DFB LDA
return 40445;
}
int B8_9DFD(){
Write(193,A); // 9DFD STA
return 40447;
}
int B8_9DFF(){
return 1+PopWord(); // 9DFF RTS
}
int B8_9E00(){
A=NZ(Read(206)); // 9E00 LDA
return !N?40453:40452; // 9E02 BPL
}
int B8_9E04(){
return 1+PopWord(); // 9E04 RTS
}
int B8_9E05(){
Push(158);Push(7);return 40429; // 9E05 JSR
}
int B8_9E08(){
A=NZ(Read(1295)); // 9E08 LDA
return !N?40499:40461; // 9E0B BPL
}
int B8_9E0D(){
A=NZ(Read(209)); // 9E0D LDA
Compare(A,112); // 9E0F CMP
return C?40499:40467; // 9E11 BCS
}
int B8_9E13(){
A=NZ(Read(212)); // 9E13 LDA
Compare(A,181); // 9E15 CMP
return !C?40499:40473; // 9E17 BCC
}
int B8_9E19(){
A=NZ(181); // 9E19 LDA
Write(212,A); // 9E1B STA
A=NZ(165); // 9E1D LDA
Write(215,A); // 9E1F STA
A=NZ(Read(1295)); // 9E21 LDA
A=ASL(A); // 9E24 ASL
return !N?40499:40487; // 9E25 BPL
}
int B8_9E27(){
A=NZ(Read(204)); // 9E27 LDA
return (invincible||N)?40499:40491; // 9E29 BMI
}
int B8_9E2B(){
A=NZ(Read(204)); // 9E2B LDA
A=NZ(A|128); // 9E2D ORA
Write(204,A); // 9E2F STA
Write(183,NZ(Read(183) -1)); // 9E31 DEC
return 40499;
}
int B8_9E33(){
A=NZ(0); // 9E33 LDA
Write(205,A); // 9E35 STA
A=NZ(Read(209)); // 9E37 LDA
Compare(A,175); // 9E39 CMP
return Z?40419:40509; // 9E3B BEQ
}
int B8_9E3D(){
Compare(A,95); // 9E3D CMP
return !Z?40519:40513; // 9E3F BNE
}
int B8_9E41(){
A=NZ(Read(212)); // 9E41 LDA
Compare(A,160); // 9E43 CMP
return !C?40424:40519; // 9E45 BCC
}
int B8_9E47(){
return 1+PopWord(); // 9E47 RTS
}
int B8_9E48(){
A=NZ(Read(190)); // 9E48 LDA
return N?40534:40524; // 9E4A BMI
}
int B8_9E4C(){
A=NZ(Read(132)); // 9E4C LDA
A=NZ(A|192); // 9E4E ORA
Write(132,A); // 9E50 STA
A=NZ(25); // 9E52 LDA
Write(133,A); // 9E54 STA
return 40534;
}
int B8_9E56(){
A=NZ(0); // 9E56 LDA
Write(206,A); // 9E58 STA
A=NZ(128); // 9E5A LDA
Write(207,A); // 9E5C STA
A=NZ(Read(212)); // 9E5E LDA
C=true; // 9E60 SEC
Add(Read(219)^255); // 9E61 SBC
Write(215,A); // 9E63 STA
A=NZ(Read(209)); // 9E65 LDA
C=true; // 9E67 SEC
Add(Read(217)^255); // 9E68 SBC
return C?40558:40556; // 9E6A BCS
}
int B8_9E6C(){
Add(15^255); // 9E6C SBC
return 40558;
}
int B8_9E6E(){
Add(16^255); // 9E6E SBC
Write(214,A); // 9E70 STA
A=NZ(Read(221)); // 9E72 LDA
A=NZ(A&128); // 9E74 AND
A=ASL(A); // 9E76 ASL
A=ROL(A); // 9E77 ROL
X=NZ(A); // 9E78 TAX
A=NZ(76); // 9E79 LDA
Write(195,A); // 9E7B STA
A=NZ(Read(215)); // 9E7D LDA
C=true; // 9E7F SEC
Add(Read(40736+X)^255); // 9E80 SBC
Write(215,A); // 9E83 STA
A=NZ(4); // 9E85 LDA
Write(16,A); // 9E87 STA
A=NZ(0); // 9E89 LDA
Write(17,A); // 9E8B STA
return 40589;
}
int B8_9E8D(){
Push(158);Push(143);return 50628; // 9E8D JSR
}
int B8_9E90(){
X=NZ(Read(17)); // 9E90 LDX
A=NZ(Read(40758+X)); // 9E92 LDA
Write(196,A); // 9E95 STA
A=NZ(Read(214)); // 9E97 LDA
C=true; // 9E99 SEC
Add(Read(40729+X)^255); // 9E9A SBC
Write(18,A); // 9E9D STA
A=NZ(Read(221)); // 9E9F LDA
return N?40620:40611; // 9EA1 BMI
}
int B8_9EA3(){
A=NZ(Read(215)); // 9EA3 LDA
C=true; // 9EA5 SEC
Add(Read(40738+X)^255); // 9EA6 SBC
return 40626; // 9EA9 JMP
}
int B8_9EAC(){
A=NZ(Read(215)); // 9EAC LDA
C=false; // 9EAE CLC
Add(Read(40738+X)); // 9EAF ADC
return 40626;
}
int B8_9EB2(){
Write(19,A); // 9EB2 STA
A=NZ(Read(221)); // 9EB4 LDA
A=NZ(A&128); // 9EB6 AND
A=LSR(A); // 9EB8 LSR
Write(33,A); // 9EB9 STA
A=NZ(Read(40746+X)); // 9EBB LDA
X=NZ(Read(19)); // 9EBE LDX
Y=NZ(Read(18)); // 9EC0 LDY
Push(158);Push(196);return 51573; // 9EC2 JSR
}
int B8_9EC5(){
Write(16,NZ(Read(16) -1)); // 9EC5 DEC
return !Z?40685:40649; // 9EC7 BNE
}
int B8_9EC9(){
Write(17,NZ(Read(17) +1)); // 9EC9 INC
X=NZ(Read(17)); // 9ECB LDX
Compare(X,8); // 9ECD CPX
return Z?40691:40657; // 9ECF BEQ
}
int B8_9ED1(){
A=NZ(5); // 9ED1 LDA
Write(16,A); // 9ED3 STA
Compare(X,5); // 9ED5 CPX
return !Z?40685:40665; // 9ED7 BNE
}
int B8_9ED9(){
A=NZ(Read(136)); // 9ED9 LDA
A=LSR(A); // 9EDB LSR
Push(158);Push(222);return 51460; // 9EDC JSR
}
int B8_9EDF(){
X=NZ(3); // 9EDF LDX
return 40673;
}
int B8_9EE1(){
A=NZ(Read(40754+X)); // 9EE1 LDA
Write(1564+X,A); // 9EE4 STA
X=NZ(X -1); // 9EE7 DEX
return !N?40673:40682; // 9EE8 BPL
}
int B8_9EEA(){
Push(158);Push(236);return 40717; // 9EEA JSR
}
int B8_9EED(){
Push(158);Push(239);return 50300; // 9EED JSR
}
int B8_9EF0(){
return 40589; // 9EF0 JMP
}
int B8_9EF3(){
Push(158);Push(245);return 50628; // 9EF3 JSR
}
int B8_9EF6(){
A=NZ(112); // 9EF6 LDA
Write(16,A); // 9EF8 STA
return 40698;
}
int B8_9EFA(){
Push(158);Push(252);return 50300; // 9EFA JSR
}
int B8_9EFD(){
Write(16,NZ(Read(16) -1)); // 9EFD DEC
return !Z?40698:40705; // 9EFF BNE
}
int B8_9F01(){
A=NZ(Read(136)); // 9F01 LDA
A=LSR(A); // 9F03 LSR
Push(159);Push(6);return 51460; // 9F04 JSR
}
int B8_9F07(){
Push(159);Push(9);return 40717; // 9F07 JSR
}
int B8_9F0A(){
return 50300; // 9F0A JMP
}
int B8_9F0D(){
A=NZ(63); // 9F0D LDA
X=NZ(0); // 9F0F LDX
Y=NZ(32); // 9F11 LDY
Push(159);Push(21);return 50419; // 9F13 JSR
}
int B8_9F16(){
throw -1; // 9F16 BRK
}
int B8_9F18(){
return 1+PopWord(); // 9F18 RTS
}
int B12_80A2(){
A=NZ(Read(164)); // 80A2 LDA
Write(29,A); // 80A4 STA
A=NZ(Read(165)); // 80A6 LDA
Write(30,A); // 80A8 STA
X=NZ(0); // 80AA LDX
Write(31,X); // 80AC STX
return 32942;
}
int B12_80AE(){
Write(30,LSR(Read(30))); // 80AE LSR
Write(29,ROR(Read(29))); // 80B0 ROR
return !C?33046:32948; // 80B2 BCC
}
int B12_80B4(){
A=NZ(Read(1344+X)); // 80B4 LDA
Push(128);Push(185);return 50568; // 80B7 JSR
}
int B12_8116(){
Write(31,NZ(Read(31) +1)); // 8116 INC
X=NZ(Read(31)); // 8118 LDX
Compare(X,13); // 811A CPX
return !Z?32942:33054; // 811C BNE
}
int B12_811E(){
return 1+PopWord(); // 811E RTS
}
int B12_811F(){
X=NZ(Read(31)); // 811F LDX
Write(33,X); // 8121 STX
Push(129);Push(37);return 41113; // 8123 JSR
}
int B12_8126(){
A=NZ(A&96); // 8126 AND
return Z?33072:33066; // 8128 BEQ
}
int B12_812A(){
A=NZ(Read(26)); // 812A LDA
A=NZ(A&159); // 812C AND
Write(26,A); // 812E STA
return 33072;
}
int B12_8130(){
A=NZ(Read(26)); // 8130 LDA
A=LSR(A); // 8132 LSR
return C?33111:33077; // 8133 BCS
}
int B12_8135(){
A=NZ(Read(26)); // 8135 LDA
A=NZ(A&224); // 8137 AND
A=NZ(A|1); // 8139 ORA
Write(1472+X,A); // 813B STA
A=NZ(Read(1520+X)); // 813E LDA
A=NZ(A&224); // 8141 AND
Write(1520+X,A); // 8143 STA
A=NZ(162); // 8146 LDA
Write(1392+X,A); // 8148 STA
A=NZ(4); // 814B LDA
Write(34,A); // 814D STA
Write(35,A); // 814F STA
Push(129);Push(83);return 48149; // 8151 JSR
}
int B12_8154(){
return 33046; // 8154 JMP
}
int B12_8157(){
A=LSR(A); // 8157 LSR
return !C?33190:33114; // 8158 BCC
}
int B12_815A(){
A=NZ(161); // 815A LDA
Write(1392+X,A); // 815C STA
A=NZ(3); // 815F LDA
Write(35,A); // 8161 STA
A=NZ(0); // 8163 LDA
Write(34,A); // 8165 STA
A=NZ(16); // 8167 LDA
Write(32,A); // 8169 STA
Push(129);Push(109);return 47973; // 816B JSR
}
int B12_816E(){
A=NZ(Read(1440+X)); // 816E LDA
Compare(A,2); // 8171 CMP
return !Z?33167:33141; // 8173 BNE
}
int B12_8175(){
A=NZ(Read(1456+X)); // 8175 LDA
Compare(A,188); // 8178 CMP
return !C?33167:33148; // 817A BCC
}
int B12_817C(){
A=NZ(Read(26)); // 817C LDA
A=NZ(A&224); // 817E AND
A=NZ(A|5); // 8180 ORA
Write(26,A); // 8182 STA
A=NZ(Read(1520+X)); // 8184 LDA
A=NZ(A&224); // 8187 AND
Write(1520+X,A); // 8189 STA
return 33244; // 818C JMP
}
int B12_818F(){
A=NZ(Read(26)); // 818F LDA
Write(1472+X,A); // 8191 STA
A=NZ(161); // 8194 LDA
Write(1392+X,A); // 8196 STA
A=NZ(4); // 8199 LDA
Write(34,A); // 819B STA
A=ASL(A); // 819D ASL
Write(35,A); // 819E STA
Push(129);Push(162);return 48149; // 81A0 JSR
}
int B12_81A3(){
return 33046; // 81A3 JMP
}
int B12_81A6(){
A=LSR(A); // 81A6 LSR
return !C?33276:33193; // 81A7 BCC
}
int B12_81A9(){
A=NZ(Read(180)); // 81A9 LDA
A=NZ(A&3); // 81AB AND
return !Z?33244:33199; // 81AD BNE
}
int B12_81AF(){
Write(1520+X,NZ(Read(1520+X) +1)); // 81AF INC
A=NZ(Read(1520+X)); // 81B2 LDA
A=NZ(A&31); // 81B5 AND
Compare(A,12); // 81B7 CMP
return !C?33244:33211; // 81B9 BCC
}
int B12_81BB(){
A=NZ(Read(26)); // 81BB LDA
A=NZ(A&224); // 81BD AND
Write(1472+X,A); // 81BF STA
A=NZ(Read(1520+X)); // 81C2 LDA
A=NZ(A&224); // 81C5 AND
Write(1520+X,A); // 81C7 STA
A=NZ(162); // 81CA LDA
Write(1392+X,A); // 81CC STA
A=NZ(Read(1488+X)); // 81CF LDA
Y=NZ(A); // 81D2 TAY
A=NZ(Read(33415+Y)); // 81D3 LDA
Write(1456+X,A); // 81D6 STA
return 33046; // 81D9 JMP
}
int B12_81DC(){
A=NZ(Read(26)); // 81DC LDA
Write(1472+X,A); // 81DE STA
A=NZ(Read(1520+X)); // 81E1 LDA
A=NZ(A&31); // 81E4 AND
Y=NZ(A); // 81E6 TAY
A=NZ(Read(33377+Y)); // 81E7 LDA
Write(1392+X,A); // 81EA STA
A=NZ(4); // 81ED LDA
Write(35,A); // 81EF STA
A=NZ(Read(33389+Y)); // 81F1 LDA
Write(34,A); // 81F4 STA
Push(129);Push(248);return 48149; // 81F6 JSR
}
int B12_81F9(){
return 33046; // 81F9 JMP
}
int B12_81FC(){
A=NZ(Read(1360+X)); // 81FC LDA
A=NZ(A&191); // 81FF AND
Write(1360+X,A); // 8201 STA
A=NZ(Read(180)); // 8204 LDA
A=NZ(A&3); // 8206 AND
return !Z?33342:33290; // 8208 BNE
}
int B12_820A(){
Write(1520+X,NZ(Read(1520+X) +1)); // 820A INC
A=NZ(Read(1520+X)); // 820D LDA
A=NZ(A&31); // 8210 AND
Compare(A,14); // 8212 CMP
return !C?33342:33302; // 8214 BCC
}
int B12_8216(){
A=NZ(Read(26)); // 8216 LDA
A=NZ(A&224); // 8218 AND
A=NZ(A|3); // 821A ORA
Write(26,A); // 821C STA
A=NZ(Read(1520+X)); // 821E LDA
A=NZ(A&224); // 8221 AND
Write(1520+X,A); // 8223 STA
A=NZ(Read(1456+X)); // 8226 LDA
C=false; // 8229 CLC
Add(15); // 822A ADC
Write(1456+X,A); // 822C STA
Compare(A,240); // 822F CMP
return !C?33339:33331; // 8231 BCC
}
int B12_8233(){
A=NZ(A&15); // 8233 AND
Write(1456+X,A); // 8235 STA
Write(1440+X,NZ(Read(1440+X) +1)); // 8238 INC
return 33339;
}
int B12_823B(){
return 33167; // 823B JMP
}
int B12_823E(){
A=NZ(Read(26)); // 823E LDA
Write(1472+X,A); // 8240 STA
A=NZ(Read(1520+X)); // 8243 LDA
A=NZ(A&31); // 8246 AND
Y=NZ(A); // 8248 TAY
A=NZ(Read(33401+Y)); // 8249 LDA
Write(1392+X,A); // 824C STA
A=NZ(4); // 824F LDA
Write(34,A); // 8251 STA
Compare(Y,13); // 8253 CPY
return !C?33369:33367; // 8255 BCC
}
int B12_8257(){
A=NZ(6); // 8257 LDA
return 33369;
}
int B12_8259(){
Write(35,A); // 8259 STA
Push(130);Push(93);return 48149; // 825B JSR
}
int B12_825E(){
return 33046; // 825E JMP
}
int B12_828B(){
Push(130);Push(141);return 41067; // 828B JSR
}
int B12_828E(){
Push(130);Push(144);return 41113; // 828E JSR
}
int B12_8291(){
A=ASL(A); // 8291 ASL
A=NZ(A&192); // 8292 AND
return Z?33444:33430; // 8294 BEQ
}
int B12_8296(){
return N?33438:33432; // 8296 BMI
}
int B12_8298(){
Push(130);Push(154);return 47852; // 8298 JSR
}
int B12_829B(){
return 33552; // 829B JMP
}
int B12_829E(){
Push(130);Push(160);return 47690; // 829E JSR
}
int B12_82A1(){
return 33046; // 82A1 JMP
}
int B12_82A4(){
A=NZ(Read(26)); // 82A4 LDA
A=NZ(A&16); // 82A6 AND
return !Z?33516:33450; // 82A8 BNE
}
int B12_82AA(){
Write(1376+X,NZ(Read(1376+X) +1)); // 82AA INC
A=NZ(Read(1376+X)); // 82AD LDA
Compare(A,32); // 82B0 CMP
return !C?33547:33460; // 82B2 BCC
}
int B12_82B4(){
A=NZ(0); // 82B4 LDA
Write(1376+X,A); // 82B6 STA
A=NZ(Read(26)); // 82B9 LDA
A=NZ(A&7); // 82BB AND
A=ASL(A); // 82BD ASL
Y=NZ(A); // 82BE TAY
A=NZ(Read(33589+Y)); // 82BF LDA
Write(34,A); // 82C2 STA
A=NZ(Read(33590+Y)); // 82C4 LDA
Write(35,A); // 82C7 STA
A=NZ(Read(1520+X)); // 82C9 LDA
A=LSR(A); // 82CC LSR
A=LSR(A); // 82CD LSR
A=LSR(A); // 82CE LSR
A=LSR(A); // 82CF LSR
A=LSR(A); // 82D0 LSR
Y=NZ(A); // 82D1 TAY
A=NZ(Read(1520+X)); // 82D2 LDA
A=NZ(A&224); // 82D5 AND
C=false; // 82D7 CLC
Add(32); // 82D8 ADC
Write(1520+X,A); // 82DA STA
A=NZ(Read(Word(34)+Y)); // 82DD LDA
return Z?33547:33505; // 82DF BEQ
}
int B12_82E1(){
A=NZ(14); // 82E1 LDA
Push(130);Push(229);return 51392; // 82E3 JSR
}
int B12_82E6(){
A=NZ(Read(26)); // 82E6 LDA
A=NZ(A|16); // 82E8 ORA
Write(26,A); // 82EA STA
return 33516;
}
int B12_82EC(){
Write(1520+X,NZ(Read(1520+X) +1)); // 82EC INC
A=NZ(Read(1520+X)); // 82EF LDA
A=NZ(A&31); // 82F2 AND
Compare(A,26); // 82F4 CMP
return !C?33547:33528; // 82F6 BCC
}
int B12_82F8(){
A=NZ(Read(1520+X)); // 82F8 LDA
A=NZ(A&224); // 82FB AND
Write(1520+X,A); // 82FD STA
A=NZ(Read(26)); // 8300 LDA
A=NZ(A&239); // 8302 AND
Write(26,A); // 8304 STA
A=NZ(0); // 8306 LDA
Write(1376+X,A); // 8308 STA
return 33547;
}
int B12_830B(){
A=NZ(Read(26)); // 830B LDA
Write(1472+X,A); // 830D STA
return 33552;
}
int B12_8310(){
A=NZ(Read(1520+X)); // 8310 LDA
A=NZ(A&31); // 8313 AND
Y=NZ(A); // 8315 TAY
A=NZ(Read(33625+Y)); // 8316 LDA
Write(1392+X,A); // 8319 STA
A=NZ(Read(1360+X)); // 831C LDA
A=ASL(A); // 831F ASL
return N?33574:33570; // 8320 BMI
}
int B12_8322(){
A=NZ(8); // 8322 LDA
return !Z?33577:33574; // 8324 BNE
}
int B12_8326(){
A=NZ(Read(33651+Y)); // 8326 LDA
return 33577;
}
int B12_8329(){
Write(34,A); // 8329 STA
A=NZ(8); // 832B LDA
Write(35,A); // 832D STA
Push(131);Push(49);return 48149; // 832F JSR
}
int B12_8332(){
return 33046; // 8332 JMP
}
int B12_838D(){
X=NZ(Read(31)); // 838D LDX
Write(33,X); // 838F STX
Push(131);Push(147);return 41113; // 8391 JSR
}
int B12_8394(){
A=ASL(A); // 8394 ASL
A=NZ(A&192); // 8395 AND
return Z?33709:33689; // 8397 BEQ
}
int B12_8399(){
A=NZ(Read(26)); // 8399 LDA
A=LSR(A); // 839B LSR
return !C?33703:33694; // 839C BCC
}
int B12_839E(){
A=NZ(Read(26)); // 839E LDA
A=NZ(A&159); // 83A0 AND
Write(26,A); // 83A2 STA
return 33714; // 83A4 JMP
}
int B12_83A7(){
Push(131);Push(169);return 47690; // 83A7 JSR
}
int B12_83AA(){
return 33046; // 83AA JMP
}
int B12_83AD(){
A=NZ(Read(26)); // 83AD LDA
A=LSR(A); // 83AF LSR
return !C?33735:33714; // 83B0 BCC
}
int B12_83B2(){
Write(1268+X,NZ(Read(1268+X) +1)); // 83B2 INC
A=NZ(Read(1268+X)); // 83B5 LDA
Compare(A,80); // 83B8 CMP
return !C?33732:33724; // 83BA BCC
}
int B12_83BC(){
Write(16,X); // 83BC STX
Push(131);Push(192);return 51413; // 83BE JSR
}
int B12_83C1(){
return 33046; // 83C1 JMP
}
int B12_83C4(){
return 33906; // 83C4 JMP
}
int B12_83C7(){
A=NZ(A&8); // 83C7 AND
return !Z?33762:33739; // 83C9 BNE
}
int B12_83CB(){
Write(1520+X,NZ(Read(1520+X) +1)); // 83CB INC
A=NZ(Read(1520+X)); // 83CE LDA
Compare(A,16); // 83D1 CMP
return !C?33757:33749; // 83D3 BCC
}
int B12_83D5(){
A=NZ(Read(26)); // 83D5 LDA
A=NZ(A&224); // 83D7 AND
A=NZ(A|16); // 83D9 ORA
Write(26,A); // 83DB STA
return 33757;
}
int B12_83DD(){
A=NZ(15); // 83DD LDA
Write(1520+X,A); // 83DF STA
return 33762;
}
int B12_83E2(){
A=NZ(Read(1520+X)); // 83E2 LDA
Y=NZ(A); // 83E5 TAY
A=NZ(Read(26)); // 83E6 LDA
A=NZ(A&8); // 83E8 AND
return Z?33801:33772; // 83EA BEQ
}
int B12_83EC(){
A=NZ(Read(34008+Y)); // 83EC LDA
Write(34,A); // 83EF STA
A=NZ(0); // 83F1 LDA
Write(35,A); // 83F3 STA
A=NZ(Read(26)); // 83F5 LDA
A=NZ(A&4); // 83F7 AND
return !Z?33791:33787; // 83F9 BNE
}
int B12_83FB(){
A=NZ(32); // 83FB LDA
return !Z?33793:33791; // 83FD BNE
}
int B12_83FF(){
A=NZ(160); // 83FF LDA
return 33793;
}
int B12_8401(){
Write(32,A); // 8401 STA
Push(132);Push(5);return 47973; // 8403 JSR
}
int B12_8406(){
return 33817; // 8406 JMP
}
int B12_8409(){
A=NZ(Read(33992+Y)); // 8409 LDA
Write(35,A); // 840C STA
A=NZ(0); // 840E LDA
Write(34,A); // 8410 STA
A=NZ(16); // 8412 LDA
Write(32,A); // 8414 STA
Push(132);Push(24);return 47973; // 8416 JSR
}
int B12_8419(){
A=NZ(8); // 8419 LDA
Write(35,A); // 841B STA
Push(132);Push(31);return 48067; // 841D JSR
}
int B12_8420(){
X=NZ(Read(31)); // 8420 LDX
A=NZ(Read(15)); // 8422 LDA
return N?33948:33830; // 8424 BMI
}
int B12_8426(){
A=NZ(Read(26)); // 8426 LDA
A=NZ(A&8); // 8428 AND
return Z?33853:33836; // 842A BEQ
}
int B12_842C(){
A=NZ(11); // 842C LDA
Write(35,A); // 842E STA
A=NZ(0); // 8430 LDA
Write(34,A); // 8432 STA
Push(132);Push(54);return 48067; // 8434 JSR
}
int B12_8437(){
X=NZ(Read(31)); // 8437 LDX
A=NZ(Read(15)); // 8439 LDA
return !N?33948:33853; // 843B BPL
}
int B12_843D(){
Push(132);Push(63);return 48237; // 843D JSR
}
int B12_8440(){
A=NZ(Read(36)); // 8440 LDA
A=NZ(A|Read(37)); // 8442 ORA
return !Z?33874:33862; // 8444 BNE
}
int B12_8446(){
A=NZ(Read(38)); // 8446 LDA
Compare(A,4); // 8448 CMP
return C?33874:33868; // 844A BCS
}
int B12_844C(){
A=NZ(Read(39)); // 844C LDA
Compare(A,16); // 844E CMP
return !C?33923:33874; // 8450 BCC
}
int B12_8452(){
A=NZ(Read(180)); // 8452 LDA
A=LSR(A); // 8454 LSR
return !C?33906:33879; // 8455 BCC
}
int B12_8457(){
Write(1392+X,NZ(Read(1392+X) +1)); // 8457 INC
A=NZ(Read(1392+X)); // 845A LDA
Compare(A,136); // 845D CMP
return !C?33906:33889; // 845F BCC
}
int B12_8461(){
Push(132);Push(99);return 48194; // 8461 JSR
}
int B12_8464(){
A=NZ(Read(34)); // 8464 LDA
return !Z?33901:33896; // 8466 BNE
}
int B12_8468(){
A=NZ(13); // 8468 LDA
Push(132);Push(108);return 51392; // 846A JSR
}
int B12_846D(){
A=NZ(133); // 846D LDA
Write(1392+X,A); // 846F STA
return 33906;
}
int B12_8472(){
A=NZ(Read(26)); // 8472 LDA
Write(1472+X,A); // 8474 STA
A=NZ(8); // 8477 LDA
Write(34,A); // 8479 STA
Write(35,A); // 847B STA
Push(132);Push(127);return 48149; // 847D JSR
}
int B12_8480(){
return 33046; // 8480 JMP
}
int B12_8483(){
Push(132);Push(133);return 48194; // 8483 JSR
}
int B12_8486(){
A=NZ(Read(34)); // 8486 LDA
return !Z?33935:33930; // 8488 BNE
}
int B12_848A(){
A=NZ(5); // 848A LDA
Push(132);Push(142);return 51392; // 848C JSR
}
int B12_848F(){
A=NZ(11); // 848F LDA
Write(1344+X,A); // 8491 STA
A=NZ(0); // 8494 LDA
Write(1472+X,A); // 8496 STA
return 33046; // 8499 JMP
}
int B12_849C(){
A=NZ(Read(26)); // 849C LDA
A=NZ(A&8); // 849E AND
return !Z?33923:33954; // 84A0 BNE
}
int B12_84A2(){
A=NZ(Read(1456+X)); // 84A2 LDA
A=NZ(A&240); // 84A5 AND
A=NZ(A|5); // 84A7 ORA
Write(1456+X,A); // 84A9 STA
A=NZ(0); // 84AC LDA
Write(1472+X,A); // 84AE STA
Push(132);Push(179);return 47892; // 84B1 JSR
}
int B12_84B4(){
A=NZ(Read(26)); // 84B4 LDA
Y=NZ(Read(32)); // 84B6 LDY
return N?33983:33978; // 84B8 BMI
}
int B12_84BA(){
A=NZ(A&251); // 84BA AND
return 33985; // 84BC JMP
}
int B12_84BF(){
A=NZ(A|4); // 84BF ORA
return 33985;
}
int B12_84C1(){
A=NZ(A|24); // 84C1 ORA
Write(26,A); // 84C3 STA
return 33906; // 84C5 JMP
}
int B12_84E8(){
Push(132);Push(234);return 41067; // 84E8 JSR
}
int B12_84EB(){
Push(132);Push(237);return 41113; // 84EB JSR
}
int B12_84EE(){
A=ASL(A); // 84EE ASL
A=NZ(A&192); // 84EF AND
return Z?34078:34035; // 84F1 BEQ
}
int B12_84F3(){
return N?34072:34037; // 84F3 BMI
}
int B12_84F5(){
Push(132);Push(247);return 47852; // 84F5 JSR
}
int B12_84F8(){
A=NZ(Read(26)); // 84F8 LDA
A=NZ(A&3); // 84FA AND
Y=NZ(A); // 84FC TAY
A=NZ(Read(1351+Y)); // 84FD LDA
Compare(A,17); // 8500 CMP
return !Z?34069:34052; // 8502 BNE
}
int B12_8504(){
A=NZ(Read(1479+Y)); // 8504 LDA
A=LSR(A); // 8507 LSR
return !C?34069:34058; // 8508 BCC
}
int B12_850A(){
A=NZ(Read(1275+Y)); // 850A LDA
return Z?34069:34063; // 850D BEQ
}
int B12_850F(){
C=true; // 850F SEC
Add(1^255); // 8510 SBC
Write(1275+Y,A); // 8512 STA
return 34069;
}
int B12_8515(){
return 34313; // 8515 JMP
}
int B12_8518(){
Push(133);Push(26);return 47690; // 8518 JSR
}
int B12_851B(){
return 33046; // 851B JMP
}
int B12_851E(){
A=NZ(Read(26)); // 851E LDA
A=NZ(A&8); // 8520 AND
return Z?34087:34084; // 8522 BEQ
}
int B12_8524(){
return 34224; // 8524 JMP
}
int B12_8527(){
A=NZ(Read(26)); // 8527 LDA
A=NZ(A&16); // 8529 AND
return !Z?34206:34093; // 852B BNE
}
int B12_852D(){
Push(133);Push(47);return 48237; // 852D JSR
}
int B12_8530(){
A=NZ(Read(36)); // 8530 LDA
return Z?34123:34100; // 8532 BEQ
}
int B12_8534(){
Compare(A,2); // 8534 CMP
return C?34110:34104; // 8536 BCS
}
int B12_8538(){
A=NZ(Read(37)); // 8538 LDA
Compare(A,2); // 853A CMP
return !C?34120:34110; // 853C BCC
}
int B12_853E(){
X=NZ(Read(31)); // 853E LDX
Write(16,X); // 8540 STX
Push(133);Push(68);return 51413; // 8542 JSR
}
int B12_8545(){
return 33046; // 8545 JMP
}
int B12_8548(){
return 34308; // 8548 JMP
}
int B12_854B(){
A=NZ(Read(38)); // 854B LDA
Compare(A,48); // 854D CMP
return C?34120:34129; // 854F BCS
}
int B12_8551(){
Push(133);Push(83);return 41089; // 8551 JSR
}
int B12_8554(){
A=NZ(Read(3)); // 8554 LDA
C=true; // 8556 SEC
Add(4^255); // 8557 SBC
return C?34143:34139; // 8559 BCS
}
int B12_855B(){
A=NZ(A&15); // 855B AND
Write(2,NZ(Read(2) -1)); // 855D DEC
return 34143;
}
int B12_855F(){
Write(3,A); // 855F STA
A=NZ(4); // 8561 LDA
Push(133);Push(101);return 38928; // 8563 JSR
}
int B12_8566(){
A=NZ(Read(4)); // 8566 LDA
return !N?34157:34154; // 8568 BPL
}
int B12_856A(){
return 34308; // 856A JMP
}
int B12_856D(){
A=NZ(Read(26)); // 856D LDA
A=NZ(A&252); // 856F AND
Write(26,A); // 8571 STA
A=NZ(X); // 8573 TXA
A=NZ(A|Read(26)); // 8574 ORA
Write(26,A); // 8576 STA
A=NZ(X); // 8578 TXA
C=false; // 8579 CLC
Add(7); // 857A ADC
Write(33,A); // 857C STA
X=NZ(A); // 857E TAX
A=NZ(0); // 857F LDA
Write(1504+X,A); // 8581 STA
A=NZ(8); // 8584 LDA
Write(34,A); // 8586 STA
Write(35,A); // 8588 STA
Push(133);Push(140);return 48149; // 858A JSR
}
int B12_858D(){
X=NZ(Read(31)); // 858D LDX
Write(33,X); // 858F STX
A=NZ(Read(26)); // 8591 LDA
A=NZ(A&231); // 8593 AND
A=NZ(A|16); // 8595 ORA
Write(26,A); // 8597 STA
A=NZ(0); // 8599 LDA
Write(1268+X,A); // 859B STA
return 34206;
}
int B12_859E(){
Write(1268+X,NZ(Read(1268+X) +1)); // 859E INC
A=NZ(Read(1268+X)); // 85A1 LDA
Compare(A,64); // 85A4 CMP
return !C?34308:34216; // 85A6 BCC
}
int B12_85A8(){
A=NZ(Read(26)); // 85A8 LDA
A=NZ(A&231); // 85AA AND
A=NZ(A|8); // 85AC ORA
Write(26,A); // 85AE STA
return 34224;
}
int B12_85B0(){
A=NZ(Read(180)); // 85B0 LDA
A=LSR(A); // 85B2 LSR
return !C?34308:34229; // 85B3 BCC
}
int B12_85B5(){
Write(1520+X,NZ(Read(1520+X) +1)); // 85B5 INC
A=NZ(Read(1520+X)); // 85B8 LDA
Compare(A,11); // 85BB CMP
return Z?34337:34239; // 85BD BEQ
}
int B12_85BF(){
Compare(A,4); // 85BF CMP
return !Z?34308:34243; // 85C1 BNE
}
int B12_85C3(){
A=NZ(Read(26)); // 85C3 LDA
A=NZ(A&3); // 85C5 AND
Y=NZ(A); // 85C7 TAY
A=NZ(Read(1351+Y)); // 85C8 LDA
Compare(A,17); // 85CB CMP
return !Z?34308:34255; // 85CD BNE
}
int B12_85CF(){
A=NZ(Read(1463+Y)); // 85CF LDA
C=false; // 85D2 CLC
Add(4); // 85D3 ADC
Write(1463+Y,A); // 85D5 STA
Compare(A,240); // 85D8 CMP
return !C?34285:34268; // 85DA BCC
}
int B12_85DC(){
A=NZ(A&15); // 85DC AND
Write(1463+Y,A); // 85DE STA
A=NZ(Read(1447+Y)); // 85E1 LDA
C=false; // 85E4 CLC
Add(1); // 85E5 ADC
Write(1447+Y,A); // 85E7 STA
return 34288; // 85EA JMP
}
int B12_85ED(){
Write(1463+Y,A); // 85ED STA
return 34288;
}
int B12_85F0(){
A=NZ(Read(1479+Y)); // 85F0 LDA
A=NZ(A&96); // 85F3 AND
return !Z?34308:34295; // 85F5 BNE
}
int B12_85F7(){
A=NZ(Read(1479+Y)); // 85F7 LDA
A=NZ(A&254); // 85FA AND
Write(1479+Y,A); // 85FC STA
A=NZ(133); // 85FF LDA
Write(1399+Y,A); // 8601 STA
return 34308;
}
int B12_8604(){
A=NZ(Read(26)); // 8604 LDA
Write(1472+X,A); // 8606 STA
return 34313;
}
int B12_8609(){
A=NZ(Read(1520+X)); // 8609 LDA
Y=NZ(A); // 860C TAY
A=NZ(Read(34351+Y)); // 860D LDA
Write(1392+X,A); // 8610 STA
A=NZ(8); // 8613 LDA
Write(35,A); // 8615 STA
A=NZ(12); // 8617 LDA
Write(34,A); // 8619 STA
Push(134);Push(29);return 48149; // 861B JSR
}
int B12_861E(){
return 33046; // 861E JMP
}
int B12_8621(){
A=NZ(Read(26)); // 8621 LDA
A=NZ(A&231); // 8623 AND
Write(26,A); // 8625 STA
A=NZ(0); // 8627 LDA
Write(1520+X,A); // 8629 STA
return 34308; // 862C JMP
}
int B12_8FAB(){
X=NZ(Read(31)); // 8FAB LDX
Write(33,X); // 8FAD STX
A=NZ(Read(1472+X)); // 8FAF LDA
A=NZ(A&15); // 8FB2 AND
Y=NZ(A); // 8FB4 TAY
Compare(Y,11); // 8FB5 CPY
return Z?36815:36793; // 8FB7 BEQ
}
int B12_8FB9(){
A=NZ(Read(36844+Y)); // 8FB9 LDA
Write(1392+X,A); // 8FBC STA
A=NZ(Read(36855+Y)); // 8FBF LDA
Write(34,A); // 8FC2 STA
Write(35,A); // 8FC4 STA
Push(143);Push(200);return 48149; // 8FC6 JSR
}
int B12_8FC9(){
Write(1472+X,NZ(Read(1472+X) +1)); // 8FC9 INC
return 33046; // 8FCC JMP
}
int B12_8FCF(){
Write(16,X); // 8FCF STX
A=NZ(Read(1268+X)); // 8FD1 LDA
A=NZ(A&127); // 8FD4 AND
Write(1268+X,A); // 8FD6 STA
Compare(X,10); // 8FD9 CPX
return !C?36838:36829; // 8FDB BCC
}
int B12_8FDD(){
A=NZ(Read(36856+X)); // 8FDD LDA
A=NZ(A|Read(1264)); // 8FE0 ORA
Write(1264,A); // 8FE3 STA
return 36838;
}
int B12_8FE6(){
Push(143);Push(232);return 51413; // 8FE6 JSR
}
int B12_8FE9(){
return 33046; // 8FE9 JMP
}
int B12_9005(){
A=NZ(5); // 9005 LDA
Push(144);Push(9);return 51392; // 9007 JSR
}
int B12_900A(){
A=NZ(11); // 900A LDA
Write(1344+X,A); // 900C STA
A=NZ(0); // 900F LDA
Write(1472+X,A); // 9011 STA
return 33046; // 9014 JMP
}
int B12_9017(){
A=NZ(15); // 9017 LDA
A=NZ(A&Read(180)); // 9019 AND
return !Z?36908:36893; // 901B BNE
}
int B12_901D(){
A=NZ(Read(1392+X)); // 901D LDA
C=false; // 9020 CLC
Add(1); // 9021 ADC
Compare(A,112); // 9023 CMP
return !C?36905:36903; // 9025 BCC
}
int B12_9027(){
A=NZ(110); // 9027 LDA
return 36905;
}
int B12_9029(){
Write(1392+X,A); // 9029 STA
return 36908;
}
int B12_902C(){
A=NZ(8); // 902C LDA
Write(34,A); // 902E STA
Write(35,A); // 9030 STA
Push(144);Push(52);return 48149; // 9032 JSR
}
int B12_9035(){
return 33046; // 9035 JMP
}
int B12_9038(){
X=NZ(Read(31)); // 9038 LDX
Write(33,X); // 903A STX
Push(144);Push(62);return 48237; // 903C JSR
}
int B12_903F(){
A=NZ(Read(1472+X)); // 903F LDA
return !Z?36962:36932; // 9042 BNE
}
int B12_9044(){
A=NZ(Read(36)); // 9044 LDA
A=NZ(A|Read(37)); // 9046 ORA
return !Z?36887:36938; // 9048 BNE
}
int B12_904A(){
A=NZ(64); // 904A LDA
Compare(A,Read(38)); // 904C CMP
return !C?36887:36944; // 904E BCC
}
int B12_9050(){
A=LSR(A); // 9050 LSR
Compare(A,Read(39)); // 9051 CMP
return !C?36887:36949; // 9053 BCC
}
int B12_9055(){
A=NZ(1); // 9055 LDA
Write(1520+X,A); // 9057 STA
A=NZ(A|Read(1472+X)); // 905A ORA
Write(1472+X,A); // 905D STA
return !Z?36971:36962; // 9060 BNE
}
int B12_9062(){
A=NZ(Read(38)); // 9062 LDA
Compare(A,8); // 9064 CMP
return !C?36869:36968; // 9066 BCC
}
int B12_9068(){
A=NZ(Read(1472+X)); // 9068 LDA
return 36971;
}
int B12_906B(){
A=NZ(A&96); // 906B AND
return !Z?36869:36975; // 906D BNE
}
int B12_906F(){
Write(1520+X,NZ(Read(1520+X) +1)); // 906F INC
A=NZ(Read(1520+X)); // 9072 LDA
Compare(A,32); // 9075 CMP
return !C?37004:36985; // 9077 BCC
}
int B12_9079(){
A=NZ(Read(1472+X)); // 9079 LDA
A=NZ(A^3); // 907C EOR
Write(1472+X,A); // 907E STA
A=LSR(A); // 9081 LSR
Write(1520+X,A); // 9082 STA
return !C?37004:36999; // 9085 BCC
}
int B12_9087(){
A=NZ(64); // 9087 LDA
Write(1472+X,A); // 9089 STA
return 37004;
}
int B12_908C(){
A=NZ(3); // 908C LDA
A=NZ(A&Read(180)); // 908E AND
return !Z?37025:37010; // 9090 BNE
}
int B12_9092(){
A=NZ(Read(1392+X)); // 9092 LDA
C=false; // 9095 CLC
Add(1); // 9096 ADC
Compare(A,115); // 9098 CMP
return !C?37022:37020; // 909A BCC
}
int B12_909C(){
A=NZ(111); // 909C LDA
return 37022;
}
int B12_909E(){
Write(1392+X,A); // 909E STA
return 37025;
}
int B12_90A1(){
A=NZ(Read(1472+X)); // 90A1 LDA
A=NZ(A&2); // 90A4 AND
return !Z?37035:37032; // 90A6 BNE
}
int B12_90A8(){
return 36908; // 90A8 JMP
}
int B12_90AB(){
Push(144);Push(173);return 47892; // 90AB JSR
}
int B12_90AE(){
Y=NZ(2); // 90AE LDY
Write(34,Y); // 90B0 STY
Y=NZ(0); // 90B2 LDY
Write(35,Y); // 90B4 STY
A=NZ(Read(1520+X)); // 90B6 LDA
return N?37055:37051; // 90B9 BMI
}
int B12_90BB(){
A=NZ(48); // 90BB LDA
return !Z?37057:37055; // 90BD BNE
}
int B12_90BF(){
A=NZ(16); // 90BF LDA
return 37057;
}
int B12_90C1(){
A=NZ(A|Read(32)); // 90C1 ORA
A=NZ(A&191); // 90C3 AND
Write(32,A); // 90C5 STA
Push(144);Push(201);return 47973; // 90C7 JSR
}
int B12_90CA(){
A=NZ(10); // 90CA LDA
Write(35,A); // 90CC STA
A=NZ(4); // 90CE LDA
Write(34,A); // 90D0 STA
Push(144);Push(212);return 48067; // 90D2 JSR
}
int B12_90D5(){
X=NZ(Read(31)); // 90D5 LDX
A=NZ(Read(15)); // 90D7 LDA
return N?37086:37083; // 90D9 BMI
}
int B12_90DB(){
return 36869; // 90DB JMP
}
int B12_90DE(){
A=NZ(0); // 90DE LDA
Write(35,A); // 90E0 STA
Push(144);Push(228);return 48067; // 90E2 JSR
}
int B12_90E5(){
X=NZ(Read(31)); // 90E5 LDX
A=NZ(Read(15)); // 90E7 LDA
return N?37083:37099; // 90E9 BMI
}
int B12_90EB(){
return 36908; // 90EB JMP
}
int B12_90EE(){
Push(144);Push(240);return 41067; // 90EE JSR
}
int B12_90F1(){
Push(144);Push(243);return 41113; // 90F1 JSR
}
int B12_90F4(){
A=ASL(A); // 90F4 ASL
A=NZ(A&192); // 90F5 AND
return Z?37127:37113; // 90F7 BEQ
}
int B12_90F9(){
return N?37121:37115; // 90F9 BMI
}
int B12_90FB(){
Push(144);Push(253);return 47852; // 90FB JSR
}
int B12_90FE(){
return 37261; // 90FE JMP
}
int B12_9101(){
Push(145);Push(3);return 47690; // 9101 JSR
}
int B12_9104(){
return 33046; // 9104 JMP
}
int B12_9107(){
A=NZ(Read(1520+X)); // 9107 LDA
Write(27,A); // 910A STA
Push(145);Push(14);return 48237; // 910C JSR
}
int B12_910F(){
A=NZ(Read(39)); // 910F LDA
Compare(A,9); // 9111 CMP
return C?37154:37141; // 9113 BCS
}
int B12_9115(){
A=NZ(Read(180)); // 9115 LDA
A=LSR(A); // 9117 LSR
A=NZ(1); // 9118 LDA
Add(0); // 911A ADC
Write(37,A); // 911C STA
A=NZ(3); // 911E LDA
return !Z?37162:37154; // 9120 BNE
}
int B12_9122(){
A=NZ(Read(180)); // 9122 LDA
A=NZ(A&1); // 9124 AND
Write(37,A); // 9126 STA
A=NZ(7); // 9128 LDA
return 37162;
}
int B12_912A(){
A=NZ(A&Read(180)); // 912A AND
return !Z?37182:37166; // 912C BNE
}
int B12_912E(){
Write(26,NZ(Read(26) +1)); // 912E INC
A=NZ(Read(26)); // 9130 LDA
A=NZ(A&15); // 9132 AND
Compare(A,12); // 9134 CMP
return !Z?37182:37176; // 9136 BNE
}
int B12_9138(){
A=NZ(Read(26)); // 9138 LDA
A=NZ(A&240); // 913A AND
Write(26,A); // 913C STA
return 37182;
}
int B12_913E(){
A=NZ(Read(26)); // 913E LDA
A=NZ(A&15); // 9140 AND
Y=NZ(A); // 9142 TAY
A=NZ(Read(37273+Y)); // 9143 LDA
Write(1392+X,A); // 9146 STA
A=NZ(Read(1360+X)); // 9149 LDA
A=NZ(A&64); // 914C AND
A=ASL(A); // 914E ASL
A=NZ(A|32); // 914F ORA
Write(32,A); // 9151 STA
A=NZ(0); // 9153 LDA
Write(35,A); // 9155 STA
A=NZ(8); // 9157 LDA
Write(34,A); // 9159 STA
Push(145);Push(93);return 48067; // 915B JSR
}
int B12_915E(){
A=NZ(Read(15)); // 915E LDA
return N?37233:37218; // 9160 BMI
}
int B12_9162(){
A=NZ(10); // 9162 LDA
Write(35,A); // 9164 STA
A=NZ(8); // 9166 LDA
Write(34,A); // 9168 STA
Push(145);Push(108);return 48067; // 916A JSR
}
int B12_916D(){
A=NZ(Read(15)); // 916D LDA
return N?37244:37233; // 916F BMI
}
int B12_9171(){
X=NZ(Read(31)); // 9171 LDX
Push(145);Push(117);return 41080; // 9173 JSR
}
int B12_9176(){
A=NZ(Read(32)); // 9176 LDA
A=NZ(A^128); // 9178 EOR
Write(32,A); // 917A STA
return 37244;
}
int B12_917C(){
A=NZ(Read(37)); // 917C LDA
Write(34,A); // 917E STA
Push(145);Push(130);return 47973; // 9180 JSR
}
int B12_9183(){
A=NZ(Read(26)); // 9183 LDA
Write(1472+X,A); // 9185 STA
A=NZ(Read(27)); // 9188 LDA
Write(1520+X,A); // 918A STA
return 37261;
}
int B12_918D(){
A=NZ(8); // 918D LDA
Write(35,A); // 918F STA
Write(34,A); // 9191 STA
Push(145);Push(149);return 48149; // 9193 JSR
}
int B12_9196(){
return 33046; // 9196 JMP
}
int B12_91A5(){
Push(145);Push(167);return 41067; // 91A5 JSR
}
int B12_91A8(){
Push(145);Push(170);return 41113; // 91A8 JSR
}
int B12_91AB(){
return !Z?37311:37293; // 91AB BNE
}
int B12_91AD(){
Write(1520+X,A); // 91AD STA
Push(145);Push(178);return 47892; // 91B0 JSR
}
int B12_91B3(){
A=NZ(Read(32)); // 91B3 LDA
A=NZ(A&128); // 91B5 AND
A=LSR(A); // 91B7 LSR
Write(1360+X,A); // 91B8 STA
A=NZ(18); // 91BB LDA
Write(26,A); // 91BD STA
return 37311;
}
int B12_91BF(){
A=ASL(A); // 91BF ASL
A=NZ(A&192); // 91C0 AND
return Z?37337:37316; // 91C2 BEQ
}
int B12_91C4(){
return N?37331:37318; // 91C4 BMI
}
int B12_91C6(){
Push(145);Push(200);return 41110; // 91C6 JSR
}
int B12_91C9(){
A=NZ(A&16); // 91C9 AND
return Z?37328:37325; // 91CB BEQ
}
int B12_91CD(){
return 37579; // 91CD JMP
}
int B12_91D0(){
return 37632; // 91D0 JMP
}
int B12_91D3(){
Push(145);Push(213);return 47690; // 91D3 JSR
}
int B12_91D6(){
return 33046; // 91D6 JMP
}
int B12_91D9(){
Write(1376+X,NZ(Read(1376+X) +1)); // 91D9 INC
A=NZ(Read(26)); // 91DC LDA
A=NZ(A&16); // 91DE AND
return !Z?37349:37346; // 91E0 BNE
}
int B12_91E2(){
return 37632; // 91E2 JMP
}
int B12_91E5(){
A=NZ(Read(1360+X)); // 91E5 LDA
A=NZ(A&64); // 91E8 AND
A=ASL(A); // 91EA ASL
A=NZ(A|32); // 91EB ORA
Write(32,A); // 91ED STA
A=NZ(10); // 91EF LDA
Write(34,A); // 91F1 STA
A=NZ(2); // 91F3 LDA
Write(35,A); // 91F5 STA
Push(145);Push(249);return 48067; // 91F7 JSR
}
int B12_91FA(){
A=NZ(Read(15)); // 91FA LDA
return N?37387:37374; // 91FC BMI
}
int B12_91FE(){
A=NZ(Read(32)); // 91FE LDA
A=NZ(A|64); // 9200 ORA
Write(32,A); // 9202 STA
Push(146);Push(6);return 48067; // 9204 JSR
}
int B12_9207(){
A=NZ(Read(15)); // 9207 LDA
return !N?37392:37387; // 9209 BPL
}
int B12_920B(){
X=NZ(Read(31)); // 920B LDX
Push(146);Push(15);return 41080; // 920D JSR
}
int B12_9210(){
A=NZ(Read(32)); // 9210 LDA
A=NZ(A&176); // 9212 AND
Write(32,A); // 9214 STA
A=NZ(8); // 9216 LDA
Write(34,A); // 9218 STA
A=NZ(17); // 921A LDA
Write(35,A); // 921C STA
Push(146);Push(32);return 48067; // 921E JSR
}
int B12_9221(){
Bit(Read(15)); // 9221 BIT
return !V?37445:37413; // 9223 BVC
}
int B12_9225(){
A=NZ(Read(26)); // 9225 LDA
A=NZ(A|32); // 9227 ORA
Write(26,A); // 9229 STA
X=NZ(Read(31)); // 922B LDX
A=NZ(Read(1504+X)); // 922D LDA
C=true; // 9230 SEC
Add(1^255); // 9231 SBC
Write(1504+X,A); // 9233 STA
return C?37445:37432; // 9236 BCS
}
int B12_9238(){
A=NZ(0); // 9238 LDA
Write(1376+X,A); // 923A STA
A=NZ(Read(26)); // 923D LDA
A=NZ(A&159); // 923F AND
A=NZ(A|64); // 9241 ORA
Write(26,A); // 9243 STA
return 37445;
}
int B12_9245(){
return N?37503:37447; // 9245 BMI
}
int B12_9247(){
A=NZ(Read(32)); // 9247 LDA
A=NZ(A^128); // 9249 EOR
Write(32,A); // 924B STA
Push(146);Push(79);return 48067; // 924D JSR
}
int B12_9250(){
A=NZ(Read(15)); // 9250 LDA
return !N?37469:37460; // 9252 BPL
}
int B12_9254(){
A=NZ(Read(32)); // 9254 LDA
A=NZ(A^128); // 9256 EOR
Write(32,A); // 9258 STA
return 37503; // 925A JMP
}
int B12_925D(){
A=NZ(Read(26)); // 925D LDA
A=NZ(A&231); // 925F AND
A=NZ(A|8); // 9261 ORA
Write(26,A); // 9263 STA
A=NZ(0); // 9265 LDA
Write(1520+X,A); // 9267 STA
Write(1376+X,A); // 926A STA
A=NZ(Read(232)); // 926D LDA
Compare(A,9); // 926F CMP
return C?37495:37491; // 9271 BCS
}
int B12_9273(){
A=NZ(171); // 9273 LDA
return !Z?37497:37495; // 9275 BNE
}
int B12_9277(){
A=NZ(91); // 9277 LDA
return 37497;
}
int B12_9279(){
Write(1392+X,A); // 9279 STA
return 37632; // 927C JMP
}
int B12_927F(){
A=NZ(Read(180)); // 927F LDA
A=LSR(A); // 9281 LSR
A=NZ(0); // 9282 LDA
Write(35,A); // 9284 STA
Add(1); // 9286 ADC
Write(34,A); // 9288 STA
Push(146);Push(140);return 47973; // 928A JSR
}
int B12_928D(){
Push(146);Push(143);return 48194; // 928D JSR
}
int B12_9290(){
A=NZ(Read(34)); // 9290 LDA
A=NZ(A&Read(26)); // 9292 AND
A=LSR(A); // 9294 LSR
return !C?37537:37527; // 9295 BCC
}
int B12_9297(){
A=NZ(Read(31)); // 9297 LDA
Write(16,A); // 9299 STA
Push(146);Push(157);return 51413; // 929B JSR
}
int B12_929E(){
return 33046; // 929E JMP
}
int B12_92A1(){
A=NZ(Read(34)); // 92A1 LDA
A=NZ(A|Read(26)); // 92A3 ORA
A=LSR(A); // 92A5 LSR
return C?37550:37544; // 92A6 BCS
}
int B12_92A8(){
A=NZ(Read(26)); // 92A8 LDA
A=NZ(A|1); // 92AA ORA
Write(26,A); // 92AC STA
return 37550;
}
int B12_92AE(){
A=NZ(Read(1376+X)); // 92AE LDA
A=NZ(A&7); // 92B1 AND
Compare(A,6); // 92B3 CMP
return !C?37579:37559; // 92B5 BCC
}
int B12_92B7(){
A=NZ(0); // 92B7 LDA
Write(1376+X,A); // 92B9 STA
Write(1520+X,NZ(Read(1520+X) +1)); // 92BC INC
A=NZ(Read(1520+X)); // 92BF LDA
A=NZ(A&15); // 92C2 AND
A=NZ(A^6); // 92C4 EOR
return !Z?37579:37576; // 92C6 BNE
}
int B12_92C8(){
Write(1520+X,A); // 92C8 STA
return 37579;
}
int B12_92CB(){
A=NZ(Read(1520+X)); // 92CB LDA
Y=NZ(A); // 92CE TAY
A=NZ(Read(232)); // 92CF LDA
Compare(A,9); // 92D1 CMP
return C?37594:37589; // 92D3 BCS
}
int B12_92D5(){
A=NZ(Read(37862+Y)); // 92D5 LDA
return !Z?37597:37594; // 92D8 BNE
}
int B12_92DA(){
A=NZ(Read(37856+Y)); // 92DA LDA
return 37597;
}
int B12_92DD(){
Write(1392+X,A); // 92DD STA
A=NZ(Read(37900+Y)); // 92E0 LDA
Write(35,A); // 92E3 STA
A=NZ(Read(1360+X)); // 92E5 LDA
A=ASL(A); // 92E8 ASL
return N?37616:37611; // 92E9 BMI
}
int B12_92EB(){
A=NZ(Read(37888+Y)); // 92EB LDA
return !Z?37619:37616; // 92EE BNE
}
int B12_92F0(){
A=NZ(Read(37894+Y)); // 92F0 LDA
return 37619;
}
int B12_92F3(){
Write(34,A); // 92F3 STA
Push(146);Push(247);return 48149; // 92F5 JSR
}
int B12_92F8(){
A=NZ(Read(26)); // 92F8 LDA
Write(1472+X,A); // 92FA STA
return 33046; // 92FD JMP
}
int B12_9300(){
A=NZ(Read(1520+X)); // 9300 LDA
return N?37758:37637; // 9303 BMI
}
int B12_9305(){
Y=NZ(3); // 9305 LDY
A=NZ(A&15); // 9307 AND
Compare(A,9); // 9309 CMP
return !Z?37650:37645; // 930B BNE
}
int B12_930D(){
A=NZ(8); // 930D LDA
Write(1520+X,A); // 930F STA
return 37650;
}
int B12_9312(){
Y=NZ(A); // 9312 TAY
A=NZ(Read(37878+Y)); // 9313 LDA
Y=NZ(A); // 9316 TAY
Write(35,Y); // 9317 STY
A=NZ(0); // 9319 LDA
Write(34,A); // 931B STA
A=NZ(16); // 931D LDA
Write(32,A); // 931F STA
Push(147);Push(35);return 47973; // 9321 JSR
}
int B12_9324(){
A=NZ(17); // 9324 LDA
Write(35,A); // 9326 STA
Push(147);Push(42);return 48067; // 9328 JSR
}
int B12_932B(){
A=NZ(Read(15)); // 932B LDA
return N?37682:37679; // 932D BMI
}
int B12_932F(){
return 37835; // 932F JMP
}
int B12_9332(){
A=NZ(A&64); // 9332 AND
return Z?37718:37686; // 9334 BEQ
}
int B12_9336(){
A=NZ(Read(26)); // 9336 LDA
A=NZ(A|32); // 9338 ORA
Write(26,A); // 933A STA
X=NZ(Read(31)); // 933C LDX
A=NZ(Read(1504+X)); // 933E LDA
C=true; // 9341 SEC
Add(1^255); // 9342 SBC
Write(1504+X,A); // 9344 STA
return C?37718:37705; // 9347 BCS
}
int B12_9349(){
A=NZ(0); // 9349 LDA
Write(1376+X,A); // 934B STA
A=NZ(Read(26)); // 934E LDA
A=NZ(A&159); // 9350 AND
A=NZ(A|64); // 9352 ORA
Write(26,A); // 9354 STA
return 37718;
}
int B12_9356(){
X=NZ(Read(31)); // 9356 LDX
A=NZ(128); // 9358 LDA
Write(1520+X,A); // 935A STA
A=NZ(Read(1456+X)); // 935D LDA
A=NZ(A&15); // 9360 AND
Compare(A,7); // 9362 CMP
return !C?37740:37734; // 9364 BCC
}
int B12_9366(){
A=NZ(Read(1456+X)); // 9366 LDA
return 37753; // 9369 JMP
}
int B12_936C(){
A=NZ(Read(1456+X)); // 936C LDA
C=true; // 936F SEC
Add(16^255); // 9370 SBC
return C?37753:37748; // 9372 BCS
}
int B12_9374(){
Add(15^255); // 9374 SBC
Write(1440+X,NZ(Read(1440+X) -1)); // 9376 DEC
return 37753;
}
int B12_9379(){
A=NZ(A|15); // 9379 ORA
Write(1456+X,A); // 937B STA
return 37758;
}
int B12_937E(){
Write(1520+X,NZ(Read(1520+X) +1)); // 937E INC
A=NZ(Read(1520+X)); // 9381 LDA
A=NZ(A^145); // 9384 EOR
return !Z?37782:37768; // 9386 BNE
}
int B12_9388(){
Write(1520+X,A); // 9388 STA
Write(1376+X,A); // 938B STA
A=NZ(Read(26)); // 938E LDA
A=NZ(A&231); // 9390 AND
A=NZ(A|16); // 9392 ORA
Write(26,A); // 9394 STA
return 37782;
}
int B12_9396(){
A=NZ(Read(232)); // 9396 LDA
Compare(A,9); // 9398 CMP
return C?37792:37788; // 939A BCS
}
int B12_939C(){
A=NZ(172); // 939C LDA
return !Z?37794:37792; // 939E BNE
}
int B12_93A0(){
A=NZ(92); // 93A0 LDA
return 37794;
}
int B12_93A2(){
Write(1392+X,A); // 93A2 STA
Y=NZ(8); // 93A5 LDY
A=NZ(Read(1360+X)); // 93A7 LDA
A=NZ(A&64); // 93AA AND
return Z?37808:37806; // 93AC BEQ
}
int B12_93AE(){
Y=NZ(16); // 93AE LDY
return 37808;
}
int B12_93B0(){
Write(34,Y); // 93B0 STY
A=NZ(14); // 93B2 LDA
return 37819; // 93B4 JMP
}
int B12_93BB(){
Write(35,A); // 93BB STA
Push(147);Push(191);return 48149; // 93BD JSR
}
int B12_93C0(){
A=NZ(Read(26)); // 93C0 LDA
Write(1472+X,A); // 93C2 STA
Write(1520+X,NZ(Read(1520+X) +1)); // 93C5 INC
return 33046; // 93C8 JMP
}
int B12_93CB(){
A=NZ(16); // 93CB LDA
Write(35,A); // 93CD STA
A=LSR(A); // 93CF LSR
Write(34,A); // 93D0 STA
Push(147);Push(212);return 48149; // 93D2 JSR
}
int B12_93D5(){
A=NZ(Read(26)); // 93D5 LDA
Write(1472+X,A); // 93D7 STA
Write(1520+X,NZ(Read(1520+X) +1)); // 93DA INC
return 33046; // 93DD JMP
}
int B12_9412(){
Push(148);Push(20);return 41067; // 9412 JSR
}
int B12_9415(){
Push(148);Push(23);return 41113; // 9415 JSR
}
int B12_9418(){
A=ASL(A); // 9418 ASL
A=NZ(A&192); // 9419 AND
return Z?37931:37917; // 941B BEQ
}
int B12_941D(){
return N?37925:37919; // 941D BMI
}
int B12_941F(){
Push(148);Push(33);return 47852; // 941F JSR
}
int B12_9422(){
return 38117; // 9422 JMP
}
int B12_9425(){
Push(148);Push(39);return 47690; // 9425 JSR
}
int B12_9428(){
return 33046; // 9428 JMP
}
int B12_942B(){
return C?37977:37933; // 942B BCS
}
int B12_942D(){
Push(148);Push(47);return 47892; // 942D JSR
}
int B12_9430(){
A=NZ(Read(32)); // 9430 LDA
A=NZ(A&128); // 9432 AND
A=LSR(A); // 9434 LSR
Write(1360+X,A); // 9435 STA
A=NZ(49); // 9438 LDA
Write(1392+X,A); // 943A STA
Push(148);Push(63);return 48194; // 943D JSR
}
int B12_9440(){
A=NZ(Read(34)); // 9440 LDA
return !Z?37965:37956; // 9442 BNE
}
int B12_9444(){
Push(148);Push(70);return 48237; // 9444 JSR
}
int B12_9447(){
A=NZ(Read(39)); // 9447 LDA
Compare(A,8); // 9449 CMP
return !C?37968:37965; // 944B BCC
}
int B12_944D(){
return 38117; // 944D JMP
}
int B12_9450(){
A=NZ(Read(26)); // 9450 LDA
A=NZ(A|128); // 9452 ORA
Write(26,A); // 9454 STA
return 38112; // 9456 JMP
}
int B12_9459(){
A=NZ(Read(1520+X)); // 9459 LDA
A=NZ(A&15); // 945C AND
Y=NZ(A); // 945E TAY
A=NZ(Read(38148+Y)); // 945F LDA
Write(1392+X,A); // 9462 STA
A=NZ(Read(180)); // 9465 LDA
A=NZ(A&7); // 9467 AND
return !Z?38015:37995; // 9469 BNE
}
int B12_946B(){
Write(1520+X,NZ(Read(1520+X) +1)); // 946B INC
A=NZ(Read(1520+X)); // 946E LDA
Y=NZ(A); // 9471 TAY
A=NZ(A^16); // 9472 EOR
return !Z?38018:38006; // 9474 BNE
}
int B12_9476(){
Write(1520+X,A); // 9476 STA
A=NZ(Read(26)); // 9479 LDA
A=NZ(A&96); // 947B AND
Write(26,A); // 947D STA
return 38015;
}
int B12_947F(){
return 38112; // 947F JMP
}
int B12_9482(){
Compare(Y,8); // 9482 CPY
return !Z?38112:38022; // 9484 BNE
}
int B12_9486(){
Push(148);Push(136);return 41089; // 9486 JSR
}
int B12_9489(){
A=NZ(Read(1360+X)); // 9489 LDA
A=NZ(A&64); // 948C AND
Write(28,A); // 948E STA
return !Z?38046:38034; // 9490 BNE
}
int B12_9492(){
A=NZ(Read(1)); // 9492 LDA
C=false; // 9494 CLC
Add(22); // 9495 ADC
return !C?38055:38041; // 9497 BCC
}
int B12_9499(){
Write(0,NZ(Read(0) +1)); // 9499 INC
return 38055; // 949B JMP
}
int B12_949E(){
A=NZ(Read(1)); // 949E LDA
C=true; // 94A0 SEC
Add(24^255); // 94A1 SBC
return C?38055:38053; // 94A3 BCS
}
int B12_94A5(){
Write(0,NZ(Read(0) -1)); // 94A5 DEC
return 38055;
}
int B12_94A7(){
Write(1,A); // 94A7 STA
A=NZ(Read(3)); // 94A9 LDA
C=true; // 94AB SEC
Add(8^255); // 94AC SBC
return C?38068:38064; // 94AE BCS
}
int B12_94B0(){
Write(2,NZ(Read(2) -1)); // 94B0 DEC
Add(15^255); // 94B2 SBC
return 38068;
}
int B12_94B4(){
Write(3,A); // 94B4 STA
A=NZ(1); // 94B6 LDA
Push(148);Push(186);return 38928; // 94B8 JSR
}
int B12_94BB(){
X=NZ(Read(31)); // 94BB LDX
A=NZ(Read(4)); // 94BD LDA
return N?38112:38081; // 94BF BMI
}
int B12_94C1(){
C=false; // 94C1 CLC
Add(7); // 94C2 ADC
Write(33,A); // 94C4 STA
X=NZ(A); // 94C6 TAX
A=NZ(Read(28)); // 94C7 LDA
Write(1360+X,A); // 94C9 STA
A=NZ(4); // 94CC LDA
Write(34,A); // 94CE STA
A=NZ(0); // 94D0 LDA
Write(35,A); // 94D2 STA
Push(148);Push(214);return 48149; // 94D4 JSR
}
int B12_94D7(){
A=NZ(7); // 94D7 LDA
Push(148);Push(219);return 51392; // 94D9 JSR
}
int B12_94DC(){
X=NZ(Read(31)); // 94DC LDX
Write(33,X); // 94DE STX
return 38112;
}
int B12_94E0(){
A=NZ(Read(26)); // 94E0 LDA
Write(1472+X,A); // 94E2 STA
return 38117;
}
int B12_94E5(){
Y=NZ(8); // 94E5 LDY
A=NZ(Read(1360+X)); // 94E7 LDA
A=ASL(A); // 94EA ASL
return !N?38136:38125; // 94EB BPL
}
int B12_94ED(){
Y=NZ(16); // 94ED LDY
A=NZ(Read(1392+X)); // 94EF LDA
Compare(A,47); // 94F2 CMP
return !Z?38136:38134; // 94F4 BNE
}
int B12_94F6(){
Y=NZ(24); // 94F6 LDY
return 38136;
}
int B12_94F8(){
Write(34,Y); // 94F8 STY
A=NZ(17); // 94FA LDA
Write(35,A); // 94FC STA
Push(149);Push(0);return 48149; // 94FE JSR
}
int B12_9501(){
return 33046; // 9501 JMP
}
int B12_9514(){
X=NZ(Read(31)); // 9514 LDX
Write(33,X); // 9516 STX
Push(149);Push(26);return 48237; // 9518 JSR
}
int B12_951B(){
A=NZ(Read(36)); // 951B LDA
Compare(A,2); // 951D CMP
return C?38183:38177; // 951F BCS
}
int B12_9521(){
A=NZ(Read(37)); // 9521 LDA
Compare(A,2); // 9523 CMP
return !C?38191:38183; // 9525 BCC
}
int B12_9527(){
Write(16,X); // 9527 STX
Push(149);Push(43);return 51413; // 9529 JSR
}
int B12_952C(){
return 33046; // 952C JMP
}
int B12_952F(){
A=NZ(Read(1472+X)); // 952F LDA
A=ASL(A); // 9532 ASL
return !N?38200:38197; // 9533 BPL
}
int B12_9535(){
return 38379; // 9535 JMP
}
int B12_9538(){
A=NZ(Read(180)); // 9538 LDA
A=LSR(A); // 953A LSR
return !C?38208:38205; // 953B BCC
}
int B12_953D(){
return 38354; // 953D JMP
}
int B12_9540(){
A=NZ(Read(1360+X)); // 9540 LDA
A=NZ(A&252); // 9543 AND
Write(1360+X,A); // 9545 STA
A=NZ(Read(1268+X)); // 9548 LDA
A=ASL(A); // 954B ASL
return N?38233:38222; // 954C BMI
}
int B12_954E(){
A=NZ(Read(1472+X)); // 954E LDA
A=NZ(A&127); // 9551 AND
Write(1472+X,A); // 9553 STA
return 38230;
}
int B12_9556(){
return 38354; // 9556 JMP
}
int B12_9559(){
A=NZ(Read(1472+X)); // 9559 LDA
return N?38230:38238; // 955C BMI
}
int B12_955E(){
A=NZ(A|128); // 955E ORA
Write(1472+X,A); // 9560 STA
Push(149);Push(101);return 41089; // 9563 JSR
}
int B12_9566(){
A=NZ(Read(1360+X)); // 9566 LDA
A=NZ(A&96); // 9569 AND
Write(26,A); // 956B STA
A=ASL(A); // 956D ASL
return N?38268:38256; // 956E BMI
}
int B12_9570(){
A=NZ(Read(1)); // 9570 LDA
C=false; // 9572 CLC
Add(12); // 9573 ADC
return !C?38277:38263; // 9575 BCC
}
int B12_9577(){
Write(0,NZ(Read(0) +1)); // 9577 INC
return 38277; // 9579 JMP
}
int B12_957C(){
A=NZ(Read(1)); // 957C LDA
C=true; // 957E SEC
Add(20^255); // 957F SBC
return C?38277:38275; // 9581 BCS
}
int B12_9583(){
Write(0,NZ(Read(0) -1)); // 9583 DEC
return 38277;
}
int B12_9585(){
Write(1,A); // 9585 STA
A=NZ(Read(1472+X)); // 9587 LDA
A=NZ(A&252); // 958A AND
Write(1472+X,A); // 958C STA
A=NZ(0); // 958F LDA
Write(34,A); // 9591 STA
Write(35,A); // 9593 STA
Push(149);Push(151);return 38928; // 9595 JSR
}
int B12_9598(){
X=NZ(Read(31)); // 9598 LDX
A=NZ(Read(4)); // 959A LDA
return !N?38318:38302; // 959C BPL
}
int B12_959E(){
A=NZ(0); // 959E LDA
Write(1268+X,A); // 95A0 STA
A=NZ(Read(1472+X)); // 95A3 LDA
A=NZ(A&124); // 95A6 AND
Write(1472+X,A); // 95A8 STA
return 38354; // 95AB JMP
}
int B12_95AE(){
A=NZ(A|Read(1472+X)); // 95AE ORA
Write(1472+X,A); // 95B1 STA
A=NZ(17); // 95B4 LDA
Push(149);Push(184);return 51392; // 95B6 JSR
}
int B12_95B9(){
A=NZ(Read(4)); // 95B9 LDA
C=false; // 95BB CLC
Add(7); // 95BC ADC
Write(33,A); // 95BE STA
X=NZ(A); // 95C0 TAX
A=NZ(Read(26)); // 95C1 LDA
Write(1360+X,A); // 95C3 STA
Push(149);Push(200);return 48149; // 95C6 JSR
}
int B12_95C9(){
X=NZ(Read(31)); // 95C9 LDX
Write(33,X); // 95CB STX
A=NZ(59); // 95CD LDA
Write(1392+X,A); // 95CF STA
return 38354;
}
int B12_95D2(){
A=NZ(Read(1472+X)); // 95D2 LDA
A=NZ(A&224); // 95D5 AND
return Z?38424:38361; // 95D7 BEQ
}
int B12_95D9(){
A=ASL(A); // 95D9 ASL
return N?38379:38364; // 95DA BMI
}
int B12_95DC(){
A=NZ(A&64); // 95DC AND
return Z?38371:38368; // 95DE BEQ
}
int B12_95E0(){
Push(149);Push(226);return 47852; // 95E0 JSR
}
int B12_95E3(){
A=NZ(Read(1472+X)); // 95E3 LDA
return N?38444:38376; // 95E6 BMI
}
int B12_95E8(){
return 38455; // 95E8 JMP
}
int B12_95EB(){
A=NZ(Read(1472+X)); // 95EB LDA
return !N?38416:38384; // 95EE BPL
}
int B12_95F0(){
A=NZ(A&3); // 95F0 AND
Y=NZ(A); // 95F2 TAY
C=false; // 95F3 CLC
Add(7); // 95F4 ADC
Write(16,A); // 95F6 STA
A=NZ(Read(38507+Y)); // 95F8 LDA
X=NZ(A); // 95FB TAX
A=NZ(Read(38510+Y)); // 95FC LDA
A=NZ(A&Read((164+X)&255)); // 95FF AND
return Z?38416:38403; // 9601 BEQ
}
int B12_9603(){
Push(150);Push(5);return 51413; // 9603 JSR
}
int B12_9606(){
X=NZ(Read(31)); // 9606 LDX
A=NZ(Read(1472+X)); // 9608 LDA
A=NZ(A&127); // 960B AND
Write(1472+X,A); // 960D STA
return 38416;
}
int B12_9610(){
X=NZ(Read(31)); // 9610 LDX
Push(150);Push(20);return 47690; // 9612 JSR
}
int B12_9615(){
return 33046; // 9615 JMP
}
int B12_9618(){
Push(150);Push(26);return 47892; // 9618 JSR
}
int B12_961B(){
A=NZ(Read(1360+X)); // 961B LDA
A=NZ(A&32); // 961E AND
Write(37,A); // 9620 STA
A=NZ(Read(32)); // 9622 LDA
A=NZ(A&128); // 9624 AND
A=LSR(A); // 9626 LSR
A=NZ(A|Read(37)); // 9627 ORA
Write(1360+X,A); // 9629 STA
return 38444;
}
int B12_962C(){
A=NZ(Read(1268+X)); // 962C LDA
C=false; // 962F CLC
Add(1); // 9630 ADC
A=NZ(A&127); // 9632 AND
Write(1268+X,A); // 9634 STA
return 38455;
}
int B12_9637(){
A=NZ(8); // 9637 LDA
Write(34,A); // 9639 STA
A=NZ(9); // 963B LDA
Write(35,A); // 963D STA
A=NZ(Read(1472+X)); // 963F LDA
return N?38487:38468; // 9642 BMI
}
int B12_9644(){
A=NZ(58); // 9644 LDA
Write(1392+X,A); // 9646 STA
A=NZ(Read(1360+X)); // 9649 LDA
A=ASL(A); // 964C ASL
return !N?38481:38479; // 964D BPL
}
int B12_964F(){
Write(34,ASL(Read(34))); // 964F ASL
return 38481;
}
int B12_9651(){
Push(150);Push(83);return 48149; // 9651 JSR
}
int B12_9654(){
return 33046; // 9654 JMP
}
int B12_9657(){
A=NZ(Read(180)); // 9657 LDA
A=NZ(A&3); // 9659 AND
return !Z?38481:38493; // 965B BNE
}
int B12_965D(){
A=NZ(Read(1392+X)); // 965D LDA
A=NZ(A^7); // 9660 EOR
Write(1392+X,A); // 9662 STA
Push(150);Push(103);return 48149; // 9665 JSR
}
int B12_9668(){
return 33046; // 9668 JMP
}
int B12_9673(){
X=NZ(Read(31)); // 9673 LDX
Write(33,X); // 9675 STX
A=NZ(X); // 9677 TXA
Write(1472+X,A); // 9678 STA
Y=NZ(2); // 967B LDY
Write(34,Y); // 967D STY
A=NZ(Read(1360+X)); // 967F LDA
A=NZ(A&64); // 9682 AND
A=ASL(A); // 9684 ASL
A=NZ(A|32); // 9685 ORA
Write(32,A); // 9687 STA
Push(150);Push(139);return 47973; // 9689 JSR
}
int B12_968C(){
A=NZ(4); // 968C LDA
Write(34,A); // 968E STA
A=NZ(0); // 9690 LDA
Write(35,A); // 9692 STA
Push(150);Push(150);return 48067; // 9694 JSR
}
int B12_9697(){
A=NZ(Read(15)); // 9697 LDA
return !N?38565:38555; // 9699 BPL
}
int B12_969B(){
A=NZ(Read(31)); // 969B LDA
Write(16,A); // 969D STA
Push(150);Push(161);return 51413; // 969F JSR
}
int B12_96A2(){
return 33046; // 96A2 JMP
}
int B12_96A5(){
Push(150);Push(167);return 48237; // 96A5 JSR
}
int B12_96A8(){
Write(16,X); // 96A8 STX
A=NZ(Read(38)); // 96AA LDA
Compare(A,6); // 96AC CMP
return C?38600:38576; // 96AE BCS
}
int B12_96B0(){
Y=NZ(12); // 96B0 LDY
A=NZ(Read(247)); // 96B2 LDA
A=NZ(A&4); // 96B4 AND
return Z?38586:38584; // 96B6 BEQ
}
int B12_96B8(){
Y=NZ(6); // 96B8 LDY
return 38586;
}
int B12_96BA(){
Compare(Y,Read(39)); // 96BA CPY
return !C?38600:38590; // 96BC BCC
}
int B12_96BE(){
A=NZ(Read(204)); // 96BE LDA
return !N?38600:38594; // 96C0 BPL
}
int B12_96C2(){
Push(150);Push(196);return 51413; // 96C2 JSR
}
int B12_96C5(){
return 33046; // 96C5 JMP
}
int B12_96C8(){
Push(150);Push(202);return 48194; // 96C8 JSR
}
int B12_96CB(){
A=NZ(Read(34)); // 96CB LDA
return Z?38615:38607; // 96CD BEQ
}
int B12_96CF(){
Write(16,X); // 96CF STX
Push(150);Push(211);return 51413; // 96D1 JSR
}
int B12_96D4(){
return 33046; // 96D4 JMP
}
int B12_96D7(){
A=NZ(4); // 96D7 LDA
Write(34,A); // 96D9 STA
A=NZ(0); // 96DB LDA
Write(35,A); // 96DD STA
Push(150);Push(225);return 48149; // 96DF JSR
}
int B12_96E2(){
return 33046; // 96E2 JMP
}
int B12_96E5(){
X=NZ(Read(31)); // 96E5 LDX
Write(33,X); // 96E7 STX
A=NZ(X); // 96E9 TXA
Write(1472+X,A); // 96EA STA
A=NZ(Read(1520+X)); // 96ED LDA
Y=NZ(A); // 96F0 TAY
A=NZ(Read(38746+Y)); // 96F1 LDA
Write(32,A); // 96F4 STA
A=NZ(Read(38762+Y)); // 96F6 LDA
Write(34,A); // 96F9 STA
A=NZ(Read(38778+Y)); // 96FB LDA
Write(35,A); // 96FE STA
Push(151);Push(2);return 47973; // 9700 JSR
}
int B12_9703(){
A=NZ(4); // 9703 LDA
Write(34,A); // 9705 STA
A=NZ(0); // 9707 LDA
Write(35,A); // 9709 STA
Push(151);Push(13);return 48067; // 970B JSR
}
int B12_970E(){
A=NZ(Read(15)); // 970E LDA
return !N?38684:38674; // 9710 BPL
}
int B12_9712(){
A=NZ(Read(31)); // 9712 LDA
Write(16,A); // 9714 STA
Push(151);Push(24);return 51413; // 9716 JSR
}
int B12_9719(){
return 33046; // 9719 JMP
}
int B12_971C(){
Push(151);Push(30);return 48237; // 971C JSR
}
int B12_971F(){
Write(16,X); // 971F STX
A=NZ(Read(38)); // 9721 LDA
Compare(A,6); // 9723 CMP
return C?38719:38695; // 9725 BCS
}
int B12_9727(){
Y=NZ(12); // 9727 LDY
A=NZ(Read(247)); // 9729 LDA
A=NZ(A&4); // 972B AND
return Z?38705:38703; // 972D BEQ
}
int B12_972F(){
Y=NZ(6); // 972F LDY
return 38705;
}
int B12_9731(){
Compare(Y,Read(39)); // 9731 CPY
return !C?38719:38709; // 9733 BCC
}
int B12_9735(){
A=NZ(Read(204)); // 9735 LDA
return !N?38719:38713; // 9737 BPL
}
int B12_9739(){
Push(151);Push(59);return 51413; // 9739 JSR
}
int B12_973C(){
return 33046; // 973C JMP
}
int B12_973F(){
Push(151);Push(65);return 48194; // 973F JSR
}
int B12_9742(){
A=NZ(Read(34)); // 9742 LDA
return Z?38732:38726; // 9744 BEQ
}
int B12_9746(){
Push(151);Push(72);return 51413; // 9746 JSR
}
int B12_9749(){
return 33046; // 9749 JMP
}
int B12_974C(){
A=NZ(4); // 974C LDA
Write(34,A); // 974E STA
A=NZ(0); // 9750 LDA
Write(35,A); // 9752 STA
Push(151);Push(86);return 48149; // 9754 JSR
}
int B12_9757(){
return 33046; // 9757 JMP
}
int B12_978A(){
X=NZ(Read(31)); // 978A LDX
Write(33,X); // 978C STX
A=NZ(Read(1520+X)); // 978E LDA
Write(26,A); // 9791 STA
Y=NZ(A); // 9793 TAY
A=NZ(Read(38898+Y)); // 9794 LDA
Write(1392+X,A); // 9797 STA
A=NZ(Read(38908+Y)); // 979A LDA
Write(34,A); // 979D STA
Y=NZ(160); // 979F LDY
A=NZ(Read(1360+X)); // 97A1 LDA
A=NZ(A&64); // 97A4 AND
return !Z?38826:38824; // 97A6 BNE
}
int B12_97A8(){
Y=NZ(32); // 97A8 LDY
return 38826;
}
int B12_97AA(){
Write(32,Y); // 97AA STY
Push(151);Push(174);return 47973; // 97AC JSR
}
int B12_97AF(){
Y=NZ(Read(26)); // 97AF LDY
A=NZ(4); // 97B1 LDA
Write(34,A); // 97B3 STA
A=NZ(Read(38918+Y)); // 97B5 LDA
Write(35,A); // 97B8 STA
Push(151);Push(188);return 48149; // 97BA JSR
}
int B12_97BD(){
X=NZ(Read(31)); // 97BD LDX
Write(1520+X,NZ(Read(1520+X) +1)); // 97BF INC
A=NZ(Read(1520+X)); // 97C2 LDA
A=NZ(A^10); // 97C5 EOR
return !Z?38895:38857; // 97C7 BNE
}
int B12_97C9(){
Write(1520+X,A); // 97C9 STA
A=NZ(Read(32)); // 97CC LDA
A=NZ(A^128); // 97CE EOR
Write(32,A); // 97D0 STA
A=NZ(26); // 97D2 LDA
Write(34,A); // 97D4 STA
Push(151);Push(216);return 47973; // 97D6 JSR
}
int B12_97D9(){
X=NZ(Read(31)); // 97D9 LDX
A=NZ(Read(1472+X)); // 97DB LDA
C=false; // 97DE CLC
Add(1); // 97DF ADC
Write(1472+X,A); // 97E1 STA
A=NZ(A&7); // 97E4 AND
Compare(A,6); // 97E6 CMP
return !C?38895:38890; // 97E8 BCC
}
int B12_97EA(){
Write(16,X); // 97EA STX
Push(151);Push(238);return 51413; // 97EC JSR
}
int B12_97EF(){
return 33046; // 97EF JMP
}
int B12_9810(){
A=ASL(A); // 9810 ASL
A=ASL(A); // 9811 ASL
Y=NZ(A); // 9812 TAY
A=NZ(128); // 9813 LDA
Write(4,A); // 9815 STA
A=NZ(Read(165)); // 9817 LDA
Write(27,A); // 9819 STA
A=NZ(Read(164)); // 981B LDA
A=ASL(A); // 981D ASL
Write(27,ROL(Read(27))); // 981E ROL
A=NZ(Read(27)); // 9820 LDA
A=NZ(A&7); // 9822 AND
A=NZ(A^7); // 9824 EOR
return Z?39037:38952; // 9826 BEQ
}
int B12_9828(){
X=NZ(255); // 9828 LDX
return 38954;
}
int B12_982A(){
A=LSR(A); // 982A LSR
X=NZ(X +1); // 982B INX
return !C?38954:38958; // 982C BCC
}
int B12_982E(){
Write(4,X); // 982E STX
A=NZ(Read(0)); // 9830 LDA
Write(1415+X,A); // 9832 STA
A=NZ(Read(1)); // 9835 LDA
Write(1431+X,A); // 9837 STA
A=NZ(Read(2)); // 983A LDA
Write(1447+X,A); // 983C STA
A=NZ(Read(3)); // 983F LDA
Write(1463+X,A); // 9841 STA
A=NZ(Read(39038+Y)); // 9844 LDA
Write(1351+X,A); // 9847 STA
A=NZ(Read(39039+Y)); // 984A LDA
Write(1367+X,A); // 984D STA
A=NZ(Read(39040+Y)); // 9850 LDA
Write(1399+X,A); // 9853 STA
A=NZ(Read(39041+Y)); // 9856 LDA
Write(1479+X,A); // 9859 STA
A=NZ(255); // 985C LDA
Write(1495+X,A); // 985E STA
Write(1511+X,A); // 9861 STA
A=NZ(0); // 9864 LDA
Write(1383+X,A); // 9866 STA
Write(1527+X,A); // 9869 STA
Write(1275+X,A); // 986C STA
A=NZ(X); // 986F TXA
return Z?39031:39026; // 9870 BEQ
}
int B12_9872(){
A=NZ(A|Read(165)); // 9872 ORA
Write(165,A); // 9874 STA
return 1+PopWord(); // 9876 RTS
}
int B12_9877(){
A=NZ(128); // 9877 LDA
A=NZ(A|Read(164)); // 9879 ORA
Write(164,A); // 987B STA
return 39037;
}
int B12_987D(){
return 1+PopWord(); // 987D RTS
}
int B12_98A6(){
Push(152);Push(168);return 41067; // 98A6 JSR
}
int B12_98A9(){
A=NZ(Read(1472+X)); // 98A9 LDA
A=NZ(A&96); // 98AC AND
return Z?39131:39088; // 98AE BEQ
}
int B12_98B0(){
A=ASL(A); // 98B0 ASL
return N?39125:39091; // 98B1 BMI
}
int B12_98B3(){
Push(152);Push(181);return 47892; // 98B3 JSR
}
int B12_98B6(){
A=NZ(Read(32)); // 98B6 LDA
A=NZ(A&128); // 98B8 AND
A=LSR(A); // 98BA LSR
Write(1360+X,A); // 98BB STA
Push(152);Push(192);return 41110; // 98BE JSR
}
int B12_98C1(){
A=NZ(Read(1520+X)); // 98C1 LDA
return N?39113:39110; // 98C4 BMI
}
int B12_98C6(){
return 39279; // 98C6 JMP
}
int B12_98C9(){
A=NZ(A&7); // 98C9 AND
Y=NZ(A); // 98CB TAY
A=NZ(Read(39480+Y)); // 98CC LDA
Write(1392+X,A); // 98CF STA
return 39448; // 98D2 JMP
}
int B12_98D5(){
Push(152);Push(215);return 47690; // 98D5 JSR
}
int B12_98D8(){
return 33046; // 98D8 JMP
}
int B12_98DB(){
Push(152);Push(221);return 41113; // 98DB JSR
}
int B12_98DE(){
A=NZ(Read(1520+X)); // 98DE LDA
return !N?39142:39139; // 98E1 BPL
}
int B12_98E3(){
return 39392; // 98E3 JMP
}
int B12_98E6(){
A=NZ(X); // 98E6 TXA
A=LSR(A); // 98E7 LSR
return !C?39154:39146; // 98E8 BCC
}
int B12_98EA(){
A=NZ(Read(180)); // 98EA LDA
A=LSR(A); // 98EC LSR
return C?39162:39151; // 98ED BCS
}
int B12_98EF(){
return 39279; // 98EF JMP
}
int B12_98F2(){
A=NZ(Read(180)); // 98F2 LDA
A=LSR(A); // 98F4 LSR
return !C?39162:39159; // 98F5 BCC
}
int B12_98F7(){
return 39279; // 98F7 JMP
}
int B12_98FA(){
A=LSR(A); // 98FA LSR
return C?39193:39165; // 98FB BCS
}
int B12_98FD(){
A=NZ(Read(26)); // 98FD LDA
Add(1); // 98FF ADC
Write(26,A); // 9901 STA
A=NZ(A&15); // 9903 AND
return !Z?39183:39175; // 9905 BNE
}
int B12_9907(){
A=NZ(Read(26)); // 9907 LDA
A=NZ(A&240); // 9909 AND
Write(26,A); // 990B STA
A=NZ(0); // 990D LDA
return 39183;
}
int B12_990F(){
Write(1472+X,A); // 990F STA
Y=NZ(A); // 9912 TAY
A=NZ(Read(39485+Y)); // 9913 LDA
Write(1392+X,A); // 9916 STA
return 39193;
}
int B12_9919(){
A=NZ(Read(1376+X)); // 9919 LDA
C=false; // 991C CLC
Add(64); // 991D ADC
Write(1376+X,A); // 991F STA
return !C?39279:39204; // 9922 BCC
}
int B12_9924(){
A=NZ(A&63); // 9924 AND
Write(1376+X,A); // 9926 STA
Add(0); // 9929 ADC
A=NZ(A&63); // 992B AND
return !Z?39221:39215; // 992D BNE
}
int B12_992F(){
Write(1376+X,A); // 992F STA
return 39264; // 9932 JMP
}
int B12_9935(){
Write(1376+X,NZ(Read(1376+X) +1)); // 9935 INC
Y=NZ(3); // 9938 LDY
Write(35,Y); // 993A STY
A=NZ(Read(1360+X)); // 993C LDA
A=NZ(A&64); // 993F AND
A=ASL(A); // 9941 ASL
Write(32,A); // 9942 STA
A=NZ(9); // 9944 LDA
Write(34,A); // 9946 STA
Push(153);Push(74);return 48067; // 9948 JSR
}
int B12_994B(){
A=NZ(Read(15)); // 994B LDA
return N?39264:39247; // 994D BMI
}
int B12_994F(){
A=NZ(Read(32)); // 994F LDA
A=NZ(A&191); // 9951 AND
Write(32,A); // 9953 STA
A=NZ(17); // 9955 LDA
Write(35,A); // 9957 STA
Push(153);Push(91);return 48067; // 9959 JSR
}
int B12_995C(){
A=NZ(Read(15)); // 995C LDA
return N?39305:39264; // 995E BMI
}
int B12_9960(){
X=NZ(Read(31)); // 9960 LDX
A=NZ(Read(26)); // 9962 LDA
Write(1472+X,A); // 9964 STA
A=NZ(0); // 9967 LDA
Write(1376+X,A); // 9969 STA
Push(153);Push(110);return 41080; // 996C JSR
}
int B12_996F(){
Y=NZ(16); // 996F LDY
A=NZ(Read(1392+X)); // 9971 LDA
Compare(A,52); // 9974 CMP
return Z?39292:39288; // 9976 BEQ
}
int B12_9978(){
Compare(A,54); // 9978 CMP
return !Z?39293:39292; // 997A BNE
}
int B12_997C(){
Y=NZ(Y +1); // 997C INY
return 39293;
}
int B12_997D(){
Write(35,Y); // 997D STY
A=NZ(8); // 997F LDA
Write(34,A); // 9981 STA
Push(153);Push(133);return 48149; // 9983 JSR
}
int B12_9986(){
return 33046; // 9986 JMP
}
int B12_9989(){
A=NZ(Read(32)); // 9989 LDA
A=NZ(A&128); // 998B AND
A=NZ(A|32); // 998D ORA
Write(32,A); // 998F STA
A=NZ(1); // 9991 LDA
Write(34,A); // 9993 STA
Push(153);Push(151);return 47973; // 9995 JSR
}
int B12_9998(){
Push(153);Push(154);return 48237; // 9998 JSR
}
int B12_999B(){
A=NZ(Read(39)); // 999B LDA
Compare(A,16); // 999D CMP
return C?39384:39329; // 999F BCS
}
int B12_99A1(){
A=NZ(Read(38)); // 99A1 LDA
Compare(A,24); // 99A3 CMP
return C?39384:39335; // 99A5 BCS
}
int B12_99A7(){
X=NZ(Read(31)); // 99A7 LDX
A=NZ(Read(212)); // 99A9 LDA
C=true; // 99AB SEC
Add(Read(1424+X)^255); // 99AC SBC
A=NZ(Read(211)); // 99AF LDA
Add(Read(1408+X)^255); // 99B1 SBC
return !C?39361:39350; // 99B4 BCC
}
int B12_99B6(){
A=NZ(Read(1360+X)); // 99B6 LDA
A=NZ(A&191); // 99B9 AND
Write(1360+X,A); // 99BB STA
return 39369; // 99BE JMP
}
int B12_99C1(){
A=NZ(Read(1360+X)); // 99C1 LDA
A=NZ(A|64); // 99C4 ORA
Write(1360+X,A); // 99C6 STA
return 39369;
}
int B12_99C9(){
A=NZ(Read(1520+X)); // 99C9 LDA
A=NZ(A|128); // 99CC ORA
Write(1520+X,A); // 99CE STA
A=NZ(Read(26)); // 99D1 LDA
A=NZ(A&240); // 99D3 AND
return 39386; // 99D5 JMP
}
int B12_99D8(){
A=NZ(Read(26)); // 99D8 LDA
return 39386;
}
int B12_99DA(){
Write(1472+X,A); // 99DA STA
return 39279; // 99DD JMP
}
int B12_99E0(){
A=NZ(Read(26)); // 99E0 LDA
A=NZ(A&7); // 99E2 AND
Y=NZ(A); // 99E4 TAY
Write(34,Y); // 99E5 STY
A=NZ(Read(39480+Y)); // 99E7 LDA
Write(1392+X,A); // 99EA STA
A=NZ(Read(180)); // 99ED LDA
A=LSR(A); // 99EF LSR
return !C?39446:39410; // 99F0 BCC
}
int B12_99F2(){
A=NZ(Read(1376+X)); // 99F2 LDA
Add(63); // 99F5 ADC
Write(1376+X,A); // 99F7 STA
return !C?39446:39420; // 99FA BCC
}
int B12_99FC(){
A=NZ(Read(26)); // 99FC LDA
Add(0); // 99FE ADC
Write(26,A); // 9A00 STA
A=NZ(A&15); // 9A02 AND
Compare(A,7); // 9A04 CMP
return !Z?39446:39432; // 9A06 BNE
}
int B12_9A08(){
A=NZ(0); // 9A08 LDA
Write(1376+X,A); // 9A0A STA
Write(1520+X,A); // 9A0D STA
A=NZ(Read(26)); // 9A10 LDA
A=NZ(A&112); // 9A12 AND
Write(26,A); // 9A14 STA
return 39446;
}
int B12_9A16(){
Y=NZ(Read(34)); // 9A16 LDY
return 39448;
}
int B12_9A18(){
A=NZ(Read(1360+X)); // 9A18 LDA
A=ASL(A); // 9A1B ASL
return N?39460:39454; // 9A1C BMI
}
int B12_9A1E(){
A=NZ(Read(39501+Y)); // 9A1E LDA
return 39463; // 9A21 JMP
}
int B12_9A24(){
A=NZ(Read(39508+Y)); // 9A24 LDA
return 39463;
}
int B12_9A27(){
Write(34,A); // 9A27 STA
A=NZ(Read(26)); // 9A29 LDA
Write(1472+X,A); // 9A2B STA
A=NZ(16); // 9A2E LDA
Write(35,A); // 9A30 STA
Push(154);Push(52);return 48149; // 9A32 JSR
}
int B12_9A35(){
return 33046; // 9A35 JMP
}
int B12_9A5B(){
A=NZ(Read(1472+X)); // 9A5B LDA
A=NZ(A&7); // 9A5E AND
A=NZ(A^7); // 9A60 EOR
A=NZ(A&Read(191)); // 9A62 AND
return !Z?39534:39526; // 9A64 BNE
}
int B12_9A66(){
Write(16,X); // 9A66 STX
Push(154);Push(106);return 51413; // 9A68 JSR
}
int B12_9A6B(){
return 33046; // 9A6B JMP
}
int B12_9A6E(){
A=NZ(Read(180)); // 9A6E LDA
A=NZ(A&3); // 9A70 AND
return !Z?39548:39540; // 9A72 BNE
}
int B12_9A74(){
A=NZ(Read(1360+X)); // 9A74 LDA
A=NZ(A^3); // 9A77 EOR
Write(1360+X,A); // 9A79 STA
return 39548;
}
int B12_9A7C(){
A=NZ(136); // 9A7C LDA
Write(1392+X,A); // 9A7E STA
A=NZ(8); // 9A81 LDA
Write(34,A); // 9A83 STA
Write(35,A); // 9A85 STA
Push(154);Push(137);return 48149; // 9A87 JSR
}
int B12_9A8A(){
return 33046; // 9A8A JMP
}
int B12_9A8D(){
X=NZ(Read(31)); // 9A8D LDX
Write(33,X); // 9A8F STX
A=NZ(Read(1376+X)); // 9A91 LDA
A=NZ(A&31); // 9A94 AND
Y=NZ(A); // 9A96 TAY
A=NZ(Read(1472+X)); // 9A97 LDA
A=NZ(A&24); // 9A9A AND
Compare(A,24); // 9A9C CMP
return Z?39515:39584; // 9A9E BEQ
}
int B12_9AA0(){
A=NZ(Read(1520+X)); // 9AA0 LDA
Write(26,A); // 9AA3 STA
A=NZ(A&3); // 9AA5 AND
return Z?39689:39593; // 9AA7 BEQ
}
int B12_9AA9(){
A=LSR(A); // 9AA9 LSR
A=NZ(A&1); // 9AAA AND
return Z?39612:39598; // 9AAC BEQ
}
int B12_9AAE(){
return !C?39606:39600; // 9AAE BCC
}
int B12_9AB0(){
A=NZ(Read(39817+Y)); // 9AB0 LDA
return 39614; // 9AB3 JMP
}
int B12_9AB6(){
A=NZ(Read(39833+Y)); // 9AB6 LDA
return 39614; // 9AB9 JMP
}
int B12_9ABC(){
A=NZ(3); // 9ABC LDA
return 39614;
}
int B12_9ABE(){
Y=NZ(16); // 9ABE LDY
A=NZ(A|0); // 9AC0 ORA
return !N?39622:39620; // 9AC2 BPL
}
int B12_9AC4(){
Y=NZ(80); // 9AC4 LDY
return 39622;
}
int B12_9AC6(){
A=NZ(A&127); // 9AC6 AND
Write(35,A); // 9AC8 STA
Write(34,A); // 9ACA STA
Write(32,Y); // 9ACC STY
A=NZ(Read(26)); // 9ACE LDA
A=NZ(A&3); // 9AD0 AND
Compare(A,2); // 9AD2 CMP
return Z?39686:39638; // 9AD4 BEQ
}
int B12_9AD6(){
Push(154);Push(216);return 47973; // 9AD6 JSR
}
int B12_9AD9(){
A=NZ(0); // 9AD9 LDA
Write(32,A); // 9ADB STA
Write(34,A); // 9ADD STA
A=NZ(12); // 9ADF LDA
Write(35,A); // 9AE1 STA
Push(154);Push(229);return 48067; // 9AE3 JSR
}
int B12_9AE6(){
A=NZ(Read(15)); // 9AE6 LDA
return !N?39689:39658; // 9AE8 BPL
}
int B12_9AEA(){
X=NZ(Read(31)); // 9AEA LDX
A=NZ(Read(26)); // 9AEC LDA
A=NZ(A&252); // 9AEE AND
A=NZ(A|2); // 9AF0 ORA
Write(26,A); // 9AF2 STA
A=NZ(0); // 9AF4 LDA
Write(1376+X,A); // 9AF6 STA
A=NZ(Read(1456+X)); // 9AF9 LDA
A=NZ(A&240); // 9AFC AND
A=NZ(A|1); // 9AFE ORA
Write(1456+X,A); // 9B00 STA
return 39689; // 9B03 JMP
}
int B12_9B06(){
Push(155);Push(8);return 47973; // 9B06 JSR
}
int B12_9B09(){
A=NZ(4); // 9B09 LDA
Write(34,A); // 9B0B STA
Write(35,A); // 9B0D STA
Push(155);Push(17);return 48149; // 9B0F JSR
}
int B12_9B12(){
X=NZ(Read(31)); // 9B12 LDX
A=NZ(Read(26)); // 9B14 LDA
A=NZ(A&24); // 9B16 AND
return !Z?39721:39706; // 9B18 BNE
}
int B12_9B1A(){
Write(1392+X,NZ(Read(1392+X) +1)); // 9B1A INC
A=NZ(Read(1392+X)); // 9B1D LDA
Compare(A,28); // 9B20 CMP
return !Z?39721:39716; // 9B22 BNE
}
int B12_9B24(){
A=NZ(26); // 9B24 LDA
Write(1392+X,A); // 9B26 STA
return 39721;
}
int B12_9B29(){
Write(1376+X,NZ(Read(1376+X) +1)); // 9B29 INC
A=NZ(Read(26)); // 9B2C LDA
A=NZ(A&3); // 9B2E AND
return Z?39753:39730; // 9B30 BEQ
}
int B12_9B32(){
Compare(A,1); // 9B32 CMP
return Z?39806:39734; // 9B34 BEQ
}
int B12_9B36(){
A=NZ(Read(1376+X)); // 9B36 LDA
A=NZ(A^16); // 9B39 EOR
return !Z?39779:39741; // 9B3B BNE
}
int B12_9B3D(){
Write(1376+X,A); // 9B3D STA
A=NZ(Read(26)); // 9B40 LDA
A=NZ(A&253); // 9B42 AND
Write(26,A); // 9B44 STA
return 39779; // 9B46 JMP
}
int B12_9B49(){
A=NZ(Read(1376+X)); // 9B49 LDA
return !N?39779:39758; // 9B4C BPL
}
int B12_9B4E(){
A=NZ(0); // 9B4E LDA
Write(1376+X,A); // 9B50 STA
A=NZ(Read(26)); // 9B53 LDA
A=NZ(A^128); // 9B55 EOR
Write(26,A); // 9B57 STA
return N?39779:39771; // 9B59 BMI
}
int B12_9B5B(){
Write(16,X); // 9B5B STX
Push(155);Push(95);return 51413; // 9B5D JSR
}
int B12_9B60(){
return 33046; // 9B60 JMP
}
int B12_9B63(){
A=NZ(Read(26)); // 9B63 LDA
return !N?39808:39783; // 9B65 BPL
}
int B12_9B67(){
Y=NZ(10); // 9B67 LDY
A=NZ(Read(180)); // 9B69 LDA
A=LSR(A); // 9B6B LSR
return !C?39802:39790; // 9B6C BCC
}
int B12_9B6E(){
A=NZ(Read(26)); // 9B6E LDA
A=LSR(A); // 9B70 LSR
A=LSR(A); // 9B71 LSR
A=LSR(A); // 9B72 LSR
A=NZ(A&3); // 9B73 AND
Y=NZ(A); // 9B75 TAY
A=NZ(Read(39814+Y)); // 9B76 LDA
Y=NZ(A); // 9B79 TAY
return 39802;
}
int B12_9B7A(){
A=NZ(Y); // 9B7A TYA
Write(1392+X,A); // 9B7B STA
return 39806;
}
int B12_9B7E(){
A=NZ(Read(26)); // 9B7E LDA
return 39808;
}
int B12_9B80(){
Write(1520+X,A); // 9B80 STA
return 33046; // 9B83 JMP
}
int B12_9BA9(){
X=NZ(Read(31)); // 9BA9 LDX
Write(33,X); // 9BAB STX
A=NZ(Read(1376+X)); // 9BAD LDA
return N?39935:39858; // 9BB0 BMI
}
int B12_9BB2(){
Y=NZ(A); // 9BB2 TAY
A=NZ(Read(40113+Y)); // 9BB3 LDA
Write(1402,A); // 9BB6 STA
A=NZ(Read(40098+Y)); // 9BB9 LDA
Write(34,A); // 9BBC STA
Write(35,A); // 9BBE STA
A=NZ(32); // 9BC0 LDA
Compare(Y,11); // 9BC2 CPY
return !C?39880:39878; // 9BC4 BCC
}
int B12_9BC6(){
A=NZ(A^128); // 9BC6 EOR
return 39880;
}
int B12_9BC8(){
Write(32,A); // 9BC8 STA
Bit(Read(1370)); // 9BCA BIT
return !V?39893:39887; // 9BCD BVC
}
int B12_9BCF(){
A=NZ(Read(32)); // 9BCF LDA
A=NZ(A^128); // 9BD1 EOR
Write(32,A); // 9BD3 STA
return 39893;
}
int B12_9BD5(){
Push(155);Push(215);return 47973; // 9BD5 JSR
}
int B12_9BD8(){
Push(155);Push(218);return 48194; // 9BD8 JSR
}
int B12_9BDB(){
A=NZ(Read(34)); // 9BDB LDA
return Z?39906:39903; // 9BDD BEQ
}
int B12_9BDF(){
return 40919; // 9BDF JMP
}
int B12_9BE2(){
X=NZ(Read(31)); // 9BE2 LDX
A=NZ(Read(1386)); // 9BE4 LDA
C=false; // 9BE7 CLC
Add(1); // 9BE8 ADC
Compare(A,15); // 9BEA CMP
return !Z?39920:39918; // 9BEC BNE
}
int B12_9BEE(){
A=NZ(128); // 9BEE LDA
return 39920;
}
int B12_9BF0(){
Write(1376+X,A); // 9BF0 STA
return 39923;
}
int B12_9BF3(){
A=NZ(4); // 9BF3 LDA
Write(34,A); // 9BF5 STA
Write(35,A); // 9BF7 STA
Push(155);Push(251);return 48149; // 9BF9 JSR
}
int B12_9BFC(){
return 33046; // 9BFC JMP
}
int B12_9BFF(){
A=NZ(A&15); // 9BFF AND
return Z?40036:39939; // 9C01 BEQ
}
int B12_9C03(){
A=NZ(Read(180)); // 9C03 LDA
A=NZ(A&1); // 9C05 AND
return !Z?39960:39945; // 9C07 BNE
}
int B12_9C09(){
A=NZ(Read(1392+X)); // 9C09 LDA
C=false; // 9C0C CLC
Add(1); // 9C0D ADC
Compare(A,25); // 9C0F CMP
return !Z?39957:39955; // 9C11 BNE
}
int B12_9C13(){
A=NZ(23); // 9C13 LDA
return 39957;
}
int B12_9C15(){
Write(1392+X,A); // 9C15 STA
return 39960;
}
int B12_9C18(){
A=NZ(Read(1360+X)); // 9C18 LDA
A=NZ(A&64); // 9C1B AND
A=ASL(A); // 9C1D ASL
Write(32,A); // 9C1E STA
A=NZ(7); // 9C20 LDA
Write(34,A); // 9C22 STA
Y=NZ(32); // 9C24 LDY
A=NZ(Read(1386)); // 9C26 LDA
A=NZ(A&15); // 9C29 AND
Compare(A,15); // 9C2B CMP
return Z?39995:39983; // 9C2D BEQ
}
int B12_9C2F(){
Compare(X,10); // 9C2F CPX
return Z?39995:39987; // 9C31 BEQ
}
int B12_9C33(){
Y=NZ(48); // 9C33 LDY
Compare(X,11); // 9C35 CPX
return Z?39995:39993; // 9C37 BEQ
}
int B12_9C39(){
Y=NZ(112); // 9C39 LDY
return 39995;
}
int B12_9C3B(){
A=NZ(Y); // 9C3B TYA
A=NZ(A|Read(32)); // 9C3C ORA
Write(32,A); // 9C3E STA
Push(156);Push(66);return 47973; // 9C40 JSR
}
int B12_9C43(){
Push(156);Push(69);return 48194; // 9C43 JSR
}
int B12_9C46(){
A=NZ(Read(34)); // 9C46 LDA
return Z?40013:40010; // 9C48 BEQ
}
int B12_9C4A(){
return 40919; // 9C4A JMP
}
int B12_9C4D(){
A=NZ(Read(1386)); // 9C4D LDA
C=false; // 9C50 CLC
Add(1); // 9C51 ADC
Write(1386,A); // 9C53 STA
A=NZ(A&31); // 9C56 AND
Compare(A,16); // 9C58 CMP
return !Z?39923:40028; // 9C5A BNE
}
int B12_9C5C(){
A=NZ(143); // 9C5C LDA
Write(1386,A); // 9C5E STA
return 39923; // 9C61 JMP
}
int B12_9C64(){
A=NZ(10); // 9C64 LDA
Write(26,A); // 9C66 STA
A=NZ(5); // 9C68 LDA
Write(27,A); // 9C6A STA
Y=NZ(0); // 9C6C LDY
X=NZ(12); // 9C6E LDX
return 40048;
}
int B12_9C70(){
A=NZ(Read(Word(26)+Y)); // 9C70 LDA
Y=NZ(Y +1); // 9C72 INY
Write(Word(26)+Y,A); // 9C73 STA
Y=NZ(Y +1); // 9C75 INY
Write(Word(26)+Y,A); // 9C76 STA
A=NZ(Y); // 9C78 TYA
C=false; // 9C79 CLC
Add(14); // 9C7A ADC
Y=NZ(A); // 9C7C TAY
X=NZ(X -1); // 9C7D DEX
return !Z?40048:40064; // 9C7E BNE
}
int B12_9C80(){
A=NZ(129); // 9C80 LDA
Write(1388,A); // 9C82 STA
Write(1386,A); // 9C85 STA
A=NZ(193); // 9C88 LDA
Write(1387,A); // 9C8A STA
A=NZ(Read(166)); // 9C8D LDA
A=NZ(A|7); // 9C8F ORA
Write(166,A); // 9C91 STA
A=NZ(Read(165)); // 9C93 LDA
A=NZ(A|28); // 9C95 ORA
Write(165,A); // 9C97 STA
A=NZ(3); // 9C99 LDA
Write(29,A); // 9C9B STA
X=NZ(Read(31)); // 9C9D LDX
return 39939; // 9C9F JMP
}
int B12_9CC0(){
X=NZ(Read(31)); // 9CC0 LDX
A=NZ(Read(1376+X)); // 9CC2 LDA
Write(28,A); // 9CC5 STA
A=NZ(A&31); // 9CC7 AND
Y=NZ(A); // 9CC9 TAY
A=NZ(Read(28)); // 9CCA LDA
A=NZ(A&32); // 9CCC AND
return !Z?40156:40144; // 9CCE BNE
}
int B12_9CD0(){
A=NZ(5); // 9CD0 LDA
Compare(Y,4); // 9CD2 CPY
return !C?40165:40150; // 9CD4 BCC
}
int B12_9CD6(){
A=NZ(Read(40653+Y)); // 9CD6 LDA
return 40165; // 9CD9 JMP
}
int B12_9CDC(){
A=NZ(5); // 9CDC LDA
Compare(Y,4); // 9CDE CPY
return C?40165:40162; // 9CE0 BCS
}
int B12_9CE2(){
A=NZ(Read(40637+Y)); // 9CE2 LDA
return 40165;
}
int B12_9CE5(){
Y=NZ(Read(28)); // 9CE5 LDY
return N?40188:40169; // 9CE7 BMI
}
int B12_9CE9(){
Write(26,A); // 9CE9 STA
A=NZ(Read(1424+X)); // 9CEB LDA
C=true; // 9CEE SEC
Add(Read(26)^255); // 9CEF SBC
Write(1424+X,A); // 9CF1 STA
return C?40200:40182; // 9CF4 BCS
}
int B12_9CF6(){
Write(1408+X,NZ(Read(1408+X) -1)); // 9CF6 DEC
return 40200; // 9CF9 JMP
}
int B12_9CFC(){
C=false; // 9CFC CLC
Add(Read(1424+X)); // 9CFD ADC
Write(1424+X,A); // 9D00 STA
return !C?40200:40197; // 9D03 BCC
}
int B12_9D05(){
Write(1408+X,NZ(Read(1408+X) +1)); // 9D05 INC
return 40200;
}
int B12_9D08(){
Y=NZ(Read(28)); // 9D08 LDY
Y=NZ(Y +1); // 9D0A INY
A=NZ(Y); // 9D0B TYA
A=NZ(A&31); // 9D0C AND
Compare(A,20); // 9D0E CMP
return !Z?40250:40210; // 9D10 BNE
}
int B12_9D12(){
A=NZ(Read(28)); // 9D12 LDA
A=NZ(A&224); // 9D14 AND
A=NZ(A|80); // 9D16 ORA
Write(28,A); // 9D18 STA
A=NZ(A&32); // 9D1A AND
return !Z?40252:40222; // 9D1C BNE
}
int B12_9D1E(){
A=NZ(Read(28)); // 9D1E LDA
A=NZ(A^176); // 9D20 EOR
Write(28,A); // 9D22 STA
return !N?40244:40230; // 9D24 BPL
}
int B12_9D26(){
A=NZ(Read(1424+X)); // 9D26 LDA
C=false; // 9D29 CLC
Add(8); // 9D2A ADC
Write(1424+X,A); // 9D2C STA
return !C?40244:40241; // 9D2F BCC
}
int B12_9D31(){
Write(1408+X,NZ(Read(1408+X) +1)); // 9D31 INC
return 40244;
}
int B12_9D34(){
Push(157);Push(54);return 41080; // 9D34 JSR
}
int B12_9D37(){
return 40252; // 9D37 JMP
}
int B12_9D3A(){
Write(28,NZ(Read(28) +1)); // 9D3A INC
return 40252;
}
int B12_9D3C(){
A=NZ(Read(28)); // 9D3C LDA
A=NZ(A&31); // 9D3E AND
Y=NZ(A); // 9D40 TAY
Bit(Read(28)); // 9D41 BIT
return V?40264:40261; // 9D43 BVS
}
int B12_9D45(){
return 40411; // 9D45 JMP
}
int B12_9D48(){
A=NZ(Read(1360+X)); // 9D48 LDA
A=NZ(A&127); // 9D4B AND
Write(1360+X,A); // 9D4D STA
Push(157);Push(82);return 40580; // 9D50 JSR
}
int B12_9D53(){
Bit(Read(18)); // 9D53 BIT
return !N?40349:40279; // 9D55 BPL
}
int B12_9D57(){
return !V?40320:40281; // 9D57 BVC
}
int B12_9D59(){
A=NZ(Read(1392+X)); // 9D59 LDA
Compare(A,4); // 9D5C CMP
return !Z?40296:40288; // 9D5E BNE
}
int B12_9D60(){
A=NZ(Read(1360+X)); // 9D60 LDA
A=NZ(A|128); // 9D63 ORA
Write(1360+X,A); // 9D65 STA
return 40296;
}
int B12_9D68(){
A=NZ(Read(1456+X)); // 9D68 LDA
C=false; // 9D6B CLC
Add(4); // 9D6C ADC
Write(1456+X,A); // 9D6E STA
Compare(A,240); // 9D71 CMP
return !C?40346:40309; // 9D73 BCC
}
int B12_9D75(){
A=NZ(A&15); // 9D75 AND
Write(1456+X,A); // 9D77 STA
Write(1440+X,NZ(Read(1440+X) +1)); // 9D7A INC
return 40346; // 9D7D JMP
}
int B12_9D80(){
A=NZ(Read(1392+X)); // 9D80 LDA
Compare(A,4); // 9D83 CMP
return !Z?40327:40327; // 9D85 BNE
}
int B12_9D87(){
A=NZ(Read(1456+X)); // 9D87 LDA
C=true; // 9D8A SEC
Add(4^255); // 9D8B SBC
Write(1456+X,A); // 9D8D STA
return C?40346:40338; // 9D90 BCS
}
int B12_9D92(){
Add(15^255); // 9D92 SBC
Write(1456+X,A); // 9D94 STA
Write(1440+X,NZ(Read(1440+X) -1)); // 9D97 DEC
return 40346;
}
int B12_9D9A(){
return 40401; // 9D9A JMP
}
int B12_9D9D(){
A=NZ(Read(28)); // 9D9D LDA
A=LSR(A); // 9D9F LSR
return !C?40401:40354; // 9DA0 BCC
}
int B12_9DA2(){
Compare(Y,14); // 9DA2 CPY
return C?40380:40358; // 9DA4 BCS
}
int B12_9DA6(){
A=NZ(Read(1456+X)); // 9DA6 LDA
C=true; // 9DA9 SEC
Add(2^255); // 9DAA SBC
Write(1456+X,A); // 9DAC STA
return C?40401:40369; // 9DAF BCS
}
int B12_9DB1(){
Add(15^255); // 9DB1 SBC
Write(1456+X,A); // 9DB3 STA
Write(1440+X,NZ(Read(1440+X) -1)); // 9DB6 DEC
return 40401; // 9DB9 JMP
}
int B12_9DBC(){
A=NZ(Read(1456+X)); // 9DBC LDA
C=false; // 9DBF CLC
Add(2); // 9DC0 ADC
Write(1456+X,A); // 9DC2 STA
Compare(A,240); // 9DC5 CMP
return !C?40401:40393; // 9DC7 BCC
}
int B12_9DC9(){
A=NZ(A&15); // 9DC9 AND
Write(1456+X,A); // 9DCB STA
Write(1440+X,NZ(Read(1440+X) +1)); // 9DCE INC
return 40401;
}
int B12_9DD1(){
A=NZ(4); // 9DD1 LDA
Compare(Y,4); // 9DD3 CPY
return !C?40425:40407; // 9DD5 BCC
}
int B12_9DD7(){
A=NZ(2); // 9DD7 LDA
return !Z?40425:40411; // 9DD9 BNE
}
int B12_9DDB(){
A=NZ(3); // 9DDB LDA
Compare(Y,4); // 9DDD CPY
return !C?40425:40417; // 9DDF BCC
}
int B12_9DE1(){
A=NZ(2); // 9DE1 LDA
Compare(Y,12); // 9DE3 CPY
return !C?40425:40423; // 9DE5 BCC
}
int B12_9DE7(){
A=NZ(4); // 9DE7 LDA
return 40425;
}
int B12_9DE9(){
Write(1392+X,A); // 9DE9 STA
Compare(A,4); // 9DEC CMP
return Z?40440:40432; // 9DEE BEQ
}
int B12_9DF0(){
A=NZ(Read(1360+X)); // 9DF0 LDA
A=NZ(A&127); // 9DF3 AND
Write(1360+X,A); // 9DF5 STA
return 40440;
}
int B12_9DF8(){
A=NZ(Read(211)); // 9DF8 LDA
C=true; // 9DFA SEC
Add(Read(1408+X)^255); // 9DFB SBC
Write(16,A); // 9DFE STA
A=NZ(Read(212)); // 9E00 LDA
C=true; // 9E02 SEC
Add(Read(1424+X)^255); // 9E03 SBC
return C?40458:40456; // 9E06 BCS
}
int B12_9E08(){
Write(16,NZ(Read(16) -1)); // 9E08 DEC
return 40458;
}
int B12_9E0A(){
Write(17,A); // 9E0A STA
A=NZ(Read(16)); // 9E0C LDA
return !N?40499:40464; // 9E0E BPL
}
int B12_9E10(){
A=NZ(Read(28)); // 9E10 LDA
return !N?40479:40468; // 9E12 BPL
}
int B12_9E14(){
A=NZ(A&32); // 9E14 AND
return Z?40485:40472; // 9E16 BEQ
}
int B12_9E18(){
A=NZ(Read(28)); // 9E18 LDA
A=NZ(A&192); // 9E1A AND
return 40483; // 9E1C JMP
}
int B12_9E1F(){
A=NZ(Read(28)); // 9E1F LDA
A=NZ(A|32); // 9E21 ORA
return 40483;
}
int B12_9E23(){
Write(28,A); // 9E23 STA
return 40485;
}
int B12_9E25(){
A=NZ(Read(17)); // 9E25 LDA
A=NZ(A^255); // 9E27 EOR
C=false; // 9E29 CLC
Add(1); // 9E2A ADC
Compare(A,5); // 9E2C CMP
return C?40538:40496; // 9E2E BCS
}
int B12_9E30(){
return 40528; // 9E30 JMP
}
int B12_9E33(){
A=NZ(Read(28)); // 9E33 LDA
return N?40516:40503; // 9E35 BMI
}
int B12_9E37(){
A=NZ(Read(28)); // 9E37 LDA
A=NZ(A&32); // 9E39 AND
return Z?40522:40509; // 9E3B BEQ
}
int B12_9E3D(){
A=NZ(Read(28)); // 9E3D LDA
A=NZ(A&192); // 9E3F AND
return 40520; // 9E41 JMP
}
int B12_9E44(){
A=NZ(32); // 9E44 LDA
A=NZ(A|Read(28)); // 9E46 ORA
return 40520;
}
int B12_9E48(){
Write(28,A); // 9E48 STA
return 40522;
}
int B12_9E4A(){
A=NZ(Read(17)); // 9E4A LDA
Compare(A,5); // 9E4C CMP
return C?40538:40528; // 9E4E BCS
}
int B12_9E50(){
Push(158);Push(82);return 40580; // 9E50 JSR
}
int B12_9E53(){
A=NZ(Read(18)); // 9E53 LDA
return N?40538:40535; // 9E55 BMI
}
int B12_9E57(){
return 40919; // 9E57 JMP
}
int B12_9E5A(){
X=NZ(Read(31)); // 9E5A LDX
A=NZ(Read(1408+X)); // 9E5C LDA
Write(1280+X,A); // 9E5F STA
A=NZ(Read(1424+X)); // 9E62 LDA
C=true; // 9E65 SEC
Add(4^255); // 9E66 SBC
Write(1296+X,A); // 9E68 STA
return C?40560:40557; // 9E6B BCS
}
int B12_9E6D(){
Write(1280+X,NZ(Read(1280+X) -1)); // 9E6D DEC
return 40560;
}
int B12_9E70(){
A=NZ(Read(1440+X)); // 9E70 LDA
Write(1312+X,A); // 9E73 STA
A=NZ(Read(1456+X)); // 9E76 LDA
Write(1328+X,A); // 9E79 STA
A=NZ(Read(28)); // 9E7C LDA
Write(1376+X,A); // 9E7E STA
return 33046; // 9E81 JMP
}
int B12_9E84(){
A=NZ(Read(208)); // 9E84 LDA
C=true; // 9E86 SEC
Add(Read(1440+X)^255); // 9E87 SBC
Write(17,A); // 9E8A STA
A=NZ(Read(209)); // 9E8C LDA
C=true; // 9E8E SEC
Add(Read(1456+X)^255); // 9E8F SBC
Write(16,A); // 9E92 STA
return C?40604:40598; // 9E94 BCS
}
int B12_9E96(){
Add(15^255); // 9E96 SBC
Write(16,A); // 9E98 STA
Write(17,NZ(Read(17) -1)); // 9E9A DEC
return 40604;
}
int B12_9E9C(){
A=NZ(Read(17)); // 9E9C LDA
return N?40620:40608; // 9E9E BMI
}
int B12_9EA0(){
A=NZ(Read(16)); // 9EA0 LDA
C=true; // 9EA2 SEC
Add(17^255); // 9EA3 SBC
A=NZ(A&128); // 9EA5 AND
A=NZ(A^192); // 9EA7 EOR
Write(18,A); // 9EA9 STA
return 1+PopWord(); // 9EAB RTS
}
int B12_9EAC(){
A=NZ(Read(16)); // 9EAC LDA
A=NZ(A^255); // 9EAE EOR
C=false; // 9EB0 CLC
Add(1); // 9EB1 ADC
C=true; // 9EB3 SEC
Add(17^255); // 9EB4 SBC
A=NZ(A&128); // 9EB6 AND
A=NZ(A^128); // 9EB8 EOR
Write(18,A); // 9EBA STA
return 1+PopWord(); // 9EBC RTS
}
int B12_9EE1(){
X=NZ(Read(31)); // 9EE1 LDX
A=NZ(Read(1376+X)); // 9EE3 LDA
return !N?40683:40680; // 9EE6 BPL
}
int B12_9EE8(){
return 40958; // 9EE8 JMP
}
int B12_9EEB(){
Y=NZ(A); // 9EEB TAY
Write(28,A); // 9EEC STA
Compare(A,20); // 9EEE CMP
return C?40704:40690; // 9EF0 BCS
}
int B12_9EF2(){
A=NZ(Read(41047+Y)); // 9EF2 LDA
Write(1392+X,A); // 9EF5 STA
A=NZ(Read(41027+Y)); // 9EF8 LDA
Write(27,A); // 9EFB STA
return 40719; // 9EFD JMP
}
int B12_9F00(){
Y=NZ(6); // 9F00 LDY
A=NZ(A&2); // 9F02 AND
return !Z?40711:40710; // 9F04 BNE
}
int B12_9F06(){
Y=NZ(Y +1); // 9F06 INY
return 40711;
}
int B12_9F07(){
A=NZ(Y); // 9F07 TYA
Write(1392+X,A); // 9F08 STA
A=NZ(4); // 9F0B LDA
Write(27,A); // 9F0D STA
return 40719;
}
int B12_9F0F(){
A=NZ(Read(1408+X)); // 9F0F LDA
Write(17,A); // 9F12 STA
A=NZ(Read(28)); // 9F14 LDA
C=false; // 9F16 CLC
Add(1); // 9F17 ADC
Write(1376+X,A); // 9F19 STA
A=NZ(Read(1360+X)); // 9F1C LDA
A=ASL(A); // 9F1F ASL
return N?40770:40738; // 9F20 BMI
}
int B12_9F22(){
A=NZ(Read(1424+X)); // 9F22 LDA
C=false; // 9F25 CLC
Add(Read(27)); // 9F26 ADC
Write(16,A); // 9F28 STA
Write(1424+X,A); // 9F2A STA
return !C?40756:40751; // 9F2D BCC
}
int B12_9F2F(){
Write(1408+X,NZ(Read(1408+X) +1)); // 9F2F INC
Write(17,NZ(Read(17) +1)); // 9F32 INC
return 40756;
}
int B12_9F34(){
A=NZ(Read(16)); // 9F34 LDA
C=false; // 9F36 CLC
Add(8); // 9F37 ADC
Write(16,A); // 9F39 STA
return !C?40799:40765; // 9F3B BCC
}
int B12_9F3D(){
Write(17,NZ(Read(17) +1)); // 9F3D INC
return 40799; // 9F3F JMP
}
int B12_9F42(){
A=NZ(Read(1424+X)); // 9F42 LDA
C=true; // 9F45 SEC
Add(Read(27)^255); // 9F46 SBC
Write(16,A); // 9F48 STA
Write(1424+X,A); // 9F4A STA
return C?40788:40783; // 9F4D BCS
}
int B12_9F4F(){
Write(1408+X,NZ(Read(1408+X) -1)); // 9F4F DEC
Write(17,NZ(Read(17) -1)); // 9F52 DEC
return 40788;
}
int B12_9F54(){
A=NZ(Read(16)); // 9F54 LDA
C=true; // 9F56 SEC
Add(8^255); // 9F57 SBC
Write(16,A); // 9F59 STA
return C?40799:40797; // 9F5B BCS
}
int B12_9F5D(){
Write(17,NZ(Read(17) -1)); // 9F5D DEC
return 40799;
}
int B12_9F5F(){
A=NZ(Read(1456+X)); // 9F5F LDA
Write(18,A); // 9F62 STA
A=NZ(Read(1440+X)); // 9F64 LDA
Write(19,A); // 9F67 STA
A=NZ(Read(28)); // 9F69 LDA
A=LSR(A); // 9F6B LSR
return !C?40824:40814; // 9F6C BCC
}
int B12_9F6E(){
Push(159);Push(112);return 57622; // 9F6E JSR
}
int B12_9F71(){
A=NZ(Read(15)); // 9F71 LDA
return !N?40824:40821; // 9F73 BPL
}
int B12_9F75(){
return 40951; // 9F75 JMP
}
int B12_9F78(){
X=NZ(Read(31)); // 9F78 LDX
A=NZ(Read(1424+X)); // 9F7A LDA
C=true; // 9F7D SEC
Add(Read(219)^255); // 9F7E SBC
A=NZ(Read(1408+X)); // 9F80 LDA
Add(Read(218)^255); // 9F83 SBC
Compare(A,1); // 9F85 CMP
return C?40919:40841; // 9F87 BCS
}
int B12_9F89(){
A=NZ(Read(1424+X)); // 9F89 LDA
C=true; // 9F8C SEC
Add(Read(219)^255); // 9F8D SBC
A=NZ(Read(1408+X)); // 9F8F LDA
Add(Read(218)^255); // 9F92 SBC
return N?40919:40854; // 9F94 BMI
}
int B12_9F96(){
A=NZ(Read(1408+X)); // 9F96 LDA
Write(1280+X,A); // 9F99 STA
A=NZ(Read(1424+X)); // 9F9C LDA
C=true; // 9F9F SEC
Add(8^255); // 9FA0 SBC
Write(1296+X,A); // 9FA2 STA
return C?40874:40871; // 9FA5 BCS
}
int B12_9FA7(){
Write(1280+X,NZ(Read(1280+X) -1)); // 9FA7 DEC
return 40874;
}
int B12_9FAA(){
Y=NZ(4); // 9FAA LDY
A=NZ(Read(1376+X)); // 9FAC LDA
Compare(A,20); // 9FAF CMP
return C?40889:40883; // 9FB1 BCS
}
int B12_9FB3(){
Y=NZ(Y +1); // 9FB3 INY
A=NZ(A&8); // 9FB4 AND
return !Z?40889:40888; // 9FB6 BNE
}
int B12_9FB8(){
Y=NZ(Y -1); // 9FB8 DEY
return 40889;
}
int B12_9FB9(){
Write(28,Y); // 9FB9 STY
A=NZ(Read(1440+X)); // 9FBB LDA
Write(1312+X,A); // 9FBE STA
A=NZ(Read(1456+X)); // 9FC1 LDA
C=true; // 9FC4 SEC
Add(Read(28)^255); // 9FC5 SBC
Write(1328+X,A); // 9FC7 STA
return C?40916:40908; // 9FCA BCS
}
int B12_9FCC(){
Add(15^255); // 9FCC SBC
Write(1328+X,A); // 9FCE STA
Write(1312+X,NZ(Read(1312+X) -1)); // 9FD1 DEC
return 40916;
}
int B12_9FD4(){
return 33046; // 9FD4 JMP
}
int B12_9FD7(){
A=NZ(Read(31)); // 9FD7 LDA
C=true; // 9FD9 SEC
Add(10^255); // 9FDA SBC
X=NZ(A); // 9FDC TAX
A=NZ(Read(41018+X)); // 9FDD LDA
A=NZ(A|Read(1264)); // 9FE0 ORA
Write(1264,A); // 9FE3 STA
A=NZ(Read(41021+X)); // 9FE6 LDA
A=NZ(A&Read(165)); // 9FE9 AND
Write(165,A); // 9FEB STA
A=NZ(Read(41024+X)); // 9FED LDA
A=NZ(A&Read(166)); // 9FF0 AND
Write(166,A); // 9FF2 STA
return 33046; // 9FF4 JMP
}
int B12_9FF7(){
X=NZ(Read(31)); // 9FF7 LDX
A=NZ(128); // 9FF9 LDA
Write(1376+X,A); // 9FFB STA
return 40958;
}
int B12_9FFE(){
A=NZ(A&127); // 9FFE AND
return 40960;
}
int B13_A000(){
Write(28,A); // A000 STA
return 40962;
}
int B13_A002(){
A=LSR(A); // A002 LSR
return 40963;
}
int B13_A003(){
Y=NZ(A); // A003 TAY
return 40964;
}
int B13_A004(){
A=NZ(Read(41006+Y)); // A004 LDA
return 40967;
}
int B13_A007(){
Write(1392+X,A); // A007 STA
return 40970;
}
int B13_A00A(){
Write(33,X); // A00A STX
return 40972;
}
int B13_A00C(){
A=NZ(Read(1424+X)); // A00C LDA
return 40975;
}
int B13_A00F(){
A=NZ(A&7); // A00F AND
return 40977;
}
int B13_A011(){
Write(34,A); // A011 STA
return 40979;
}
int B13_A013(){
A=NZ(Read(41012+Y)); // A013 LDA
return 40982;
}
int B13_A016(){
Write(35,A); // A016 STA
return 40984;
}
int B13_A018(){
Push(160);Push(26);return 48149; // A018 JSR
}
int B13_A01B(){
X=NZ(Read(31)); // A01B LDX
return 40989;
}
int B13_A01D(){
A=NZ(Read(28)); // A01D LDA
return 40991;
}
int B13_A01F(){
C=false; // A01F CLC
return 40992;
}
int B13_A020(){
Add(1); // A020 ADC
return 40994;
}
int B13_A022(){
Compare(A,12); // A022 CMP
return 40996;
}
int B13_A024(){
return Z?40919:40998; // A024 BEQ
}
int B13_A026(){
A=NZ(A|128); // A026 ORA
return 41000;
}
int B13_A028(){
Write(1376+X,A); // A028 STA
return 41003;
}
int B13_A02B(){
return 33046; // A02B JMP
}
int B13_A06B(){
X=NZ(Read(31)); // A06B LDX
Write(33,X); // A06D STX
A=NZ(Read(1360+X)); // A06F LDA
A=NZ(A&252); // A072 AND
Write(1360+X,A); // A074 STA
return 1+PopWord(); // A077 RTS
}
int B13_A078(){
A=NZ(Read(1360+X)); // A078 LDA
A=NZ(A^64); // A07B EOR
Write(1360+X,A); // A07D STA
return 1+PopWord(); // A080 RTS
}
int B13_A081(){
A=NZ(Read(1440+X)); // A081 LDA
Write(2,A); // A084 STA
A=NZ(Read(1456+X)); // A086 LDA
Write(3,A); // A089 STA
A=NZ(Read(1408+X)); // A08B LDA
Write(0,A); // A08E STA
A=NZ(Read(1424+X)); // A090 LDA
Write(1,A); // A093 STA
return 1+PopWord(); // A095 RTS
}
int B13_A096(){
Push(160);Push(152);return 47852; // A096 JSR
}
int B13_A099(){
A=NZ(Read(1472+X)); // A099 LDA
Write(26,A); // A09C STA
return 1+PopWord(); // A09E RTS
}
int B13_A0C1(){
Push(160);Push(195);return 41067; // A0C1 JSR
}
int B13_A0C4(){
Push(160);Push(198);return 41113; // A0C4 JSR
}
int B13_A0C7(){
A=NZ(A&96); // A0C7 AND
return Z?41218:41163; // A0C9 BEQ
}
int B13_A0CB(){
A=ASL(A); // A0CB ASL
return !N?41215:41166; // A0CC BPL
}
int B13_A0CE(){
A=NZ(X); // A0CE TXA
A=NZ(A&1); // A0CF AND
Y=NZ(A); // A0D1 TAY
A=NZ(Read(41339+Y)); // A0D2 LDA
A=NZ(A&Read(1523)); // A0D5 AND
Write(1523,A); // A0D8 STA
A=NZ(Read(1456+X)); // A0DB LDA
C=false; // A0DE CLC
Add(8); // A0DF ADC
Write(1456+X,A); // A0E1 STA
A=NZ(Read(1424+X)); // A0E4 LDA
C=false; // A0E7 CLC
Add(8); // A0E8 ADC
Write(1424+X,A); // A0EA STA
A=NZ(64); // A0ED LDA
Write(1472+X,A); // A0EF STA
A=NZ(5); // A0F2 LDA
Push(160);Push(246);return 51392; // A0F4 JSR
}
int B13_A0F7(){
A=NZ(11); // A0F7 LDA
Write(1344+X,A); // A0F9 STA
return 33046; // A0FC JMP
}
int B13_A0FF(){
Push(161);Push(1);return 47852; // A0FF JSR
}
int B13_A102(){
A=NZ(Read(180)); // A102 LDA
A=NZ(A&63); // A104 AND
return !Z?41312:41224; // A106 BNE
}
int B13_A108(){
Compare(X,5); // A108 CPX
return !Z?41234:41228; // A10A BNE
}
int B13_A10C(){
A=NZ(Read(180)); // A10C LDA
return !N?41312:41232; // A10E BPL
}
int B13_A110(){
return N?41238:41234; // A110 BMI
}
int B13_A112(){
A=NZ(Read(180)); // A112 LDA
return N?41312:41238; // A114 BMI
}
int B13_A116(){
A=NZ(0); // A116 LDA
Write(0,A); // A118 STA
A=NZ(4); // A11A LDA
Write(2,A); // A11C STA
A=NZ(X); // A11E TXA
A=NZ(A&1); // A11F AND
Y=NZ(A); // A121 TAY
A=NZ(Read(41337+Y)); // A122 LDA
Write(3,A); // A125 STA
A=NZ(168); // A127 LDA
Write(1,A); // A129 STA
A=NZ(5); // A12B LDA
Push(161);Push(47);return 38928; // A12D JSR
}
int B13_A130(){
A=NZ(Read(4)); // A130 LDA
return N?41312:41268; // A132 BMI
}
int B13_A134(){
C=false; // A134 CLC
Add(7); // A135 ADC
Write(33,A); // A137 STA
Y=NZ(A); // A139 TAY
A=NZ(0); // A13A LDA
Write(1296+Y,A); // A13C STA
Write(1328+Y,A); // A13F STA
A=NZ(64); // A142 LDA
Write(1360+Y,A); // A144 STA
A=NZ(7); // A147 LDA
Push(161);Push(75);return 51392; // A149 JSR
}
int B13_A14C(){
A=NZ(4); // A14C LDA
Write(34,A); // A14E STA
Write(35,A); // A150 STA
Push(161);Push(84);return 48149; // A152 JSR
}
int B13_A155(){
X=NZ(Read(31)); // A155 LDX
Write(33,X); // A157 STX
A=NZ(18); // A159 LDA
Write(1392+X,A); // A15B STA
return !Z?41325:41312; // A15E BNE
}
int B13_A160(){
X=NZ(Read(31)); // A160 LDX
A=NZ(Read(180)); // A162 LDA
A=NZ(A&3); // A164 AND
return !Z?41325:41320; // A166 BNE
}
int B13_A168(){
A=NZ(17); // A168 LDA
Write(1392+X,A); // A16A STA
return 41325;
}
int B13_A16D(){
A=NZ(0); // A16D LDA
Write(34,A); // A16F STA
Write(35,A); // A171 STA
Push(161);Push(117);return 48149; // A173 JSR
}
int B13_A176(){
return 33046; // A176 JMP
}
int B13_A17D(){
Push(161);Push(127);return 41067; // A17D JSR
}
int B13_A180(){
Push(161);Push(130);return 41113; // A180 JSR
}
int B13_A183(){
A=NZ(A&96); // A183 AND
return Z?41457:41351; // A185 BEQ
}
int B13_A187(){
A=ASL(A); // A187 ASL
return !N?41433:41354; // A188 BPL
}
int B13_A18A(){
A=NZ(Read(1440)); // A18A LDA
A=NZ(0); // A18D LDA
Write(1408,A); // A18F STA
A=NZ(220); // A192 LDA
Write(1424,A); // A194 STA
A=NZ(4); // A197 LDA
Write(1440,A); // A199 STA
A=NZ(96); // A19C LDA
Write(1456,A); // A19E STA
A=NZ(33); // A1A1 LDA
Write(37,A); // A1A3 STA
A=NZ(92); // A1A5 LDA
Write(38,A); // A1A7 STA
A=NZ(101); // A1A9 LDA
Write(36,A); // A1AB STA
return 41389;
}
int B13_A1AD(){
Write(1120,A); // A1AD STA
A=NZ(Read(37)); // A1B0 LDA
X=NZ(Read(38)); // A1B2 LDX
Y=NZ(1); // A1B4 LDY
Push(161);Push(184);return 50419; // A1B6 JSR
}
int B13_A1B9(){
return 1+PopWord(); // A1B9 RTS
}
int B13_A1BB(){
A=NZ(Read(38)); // A1BB LDA
C=false; // A1BD CLC
Add(32); // A1BE ADC
Write(38,A); // A1C0 STA
return !C?41414:41412; // A1C2 BCC
}
int B13_A1C4(){
Write(37,NZ(Read(37) +1)); // A1C4 INC
return 41414;
}
int B13_A1C6(){
Write(36,NZ(Read(36) +1)); // A1C6 INC
A=NZ(Read(36)); // A1C8 LDA
Compare(A,105); // A1CA CMP
return !Z?41389:41422; // A1CC BNE
}
int B13_A1CE(){
A=NZ(3); // A1CE LDA
Push(161);Push(210);return 41756; // A1D0 JSR
}
int B13_A1D3(){
Push(161);Push(213);return 43598; // A1D3 JSR
}
int B13_A1D6(){
return 33046; // A1D6 JMP
}
int B13_A1D9(){
Push(161);Push(219);return 47852; // A1D9 JSR
}
int B13_A1DC(){
A=NZ(Read(180)); // A1DC LDA
A=NZ(A&4); // A1DE AND
return !Z?41457:41442; // A1E0 BNE
}
int B13_A1E2(){
A=NZ(0); // A1E2 LDA
Push(161);Push(230);return 41756; // A1E4 JSR
}
int B13_A1E7(){
X=NZ(Read(31)); // A1E7 LDX
A=NZ(Read(1472+X)); // A1E9 LDA
A=NZ(A|16); // A1EC ORA
Write(1472+X,A); // A1EE STA
return 41457;
}
int B13_A1F1(){
A=NZ(Read(180)); // A1F1 LDA
A=NZ(A&4); // A1F3 AND
return Z?41477:41463; // A1F5 BEQ
}
int B13_A1F7(){
A=NZ(Read(1472+X)); // A1F7 LDA
A=NZ(A&16); // A1FA AND
return Z?41477:41470; // A1FC BEQ
}
int B13_A1FE(){
A=NZ(3); // A1FE LDA
Push(162);Push(2);return 41756; // A200 JSR
}
int B13_A203(){
X=NZ(Read(31)); // A203 LDX
return 41477;
}
int B13_A205(){
A=NZ(Read(1520+X)); // A205 LDA
A=NZ(A&224); // A208 AND
return Z?41497:41484; // A20A BEQ
}
int B13_A20C(){
A=NZ(A|1); // A20C ORA
Write(1520+X,A); // A20E STA
A=NZ(1); // A211 LDA
Write(1472+X,A); // A213 STA
return 41712; // A216 JMP
}
int B13_A219(){
A=NZ(Read(26)); // A219 LDA
A=NZ(A&3); // A21B AND
Push(162);Push(31);return 50568; // A21D JSR
}
int B13_A2F0(){
A=NZ(0); // A2F0 LDA
Write(34,A); // A2F2 STA
Write(35,A); // A2F4 STA
Push(162);Push(248);return 48149; // A2F6 JSR
}
int B13_A2F9(){
A=NZ(0); // A2F9 LDA
Write(1280+X,A); // A2FB STA
A=NZ(Read(1472+X)); // A2FE LDA
A=NZ(A&3); // A301 AND
Write(1408+X,A); // A303 STA
A=NZ(Read(180)); // A306 LDA
A=NZ(A&3); // A308 AND
return !Z?41753:41740; // A30A BNE
}
int B13_A30C(){
X=NZ(2); // A30C LDX
return 41742;
}
int B13_A30E(){
A=NZ(Read(1399+X)); // A30E LDA
A=NZ(A^1); // A311 EOR
Write(1399+X,A); // A313 STA
X=NZ(X -1); // A316 DEX
return !N?41742:41753; // A317 BPL
}
int B13_A319(){
return 33046; // A319 JMP
}
int B13_A31C(){
Write(39,A); // A31C STA
X=NZ(0); // A31E LDX
Write(36,X); // A320 STX
A=NZ(35); // A322 LDA
Write(37,A); // A324 STA
A=NZ(207); // A326 LDA
Write(38,A); // A328 STA
return 41770;
}
int B13_A32A(){
A=NZ(Read(41892+X)); // A32A LDA
Y=NZ(Read(39)); // A32D LDY
A=NZ(A|Read(41889+Y)); // A32F ORA
Write(1120,A); // A332 STA
A=NZ(Read(37)); // A335 LDA
X=NZ(Read(38)); // A337 LDX
Y=NZ(1); // A339 LDY
Push(163);Push(61);return 50419; // A33B JSR
}
int B13_A33E(){
return 1+PopWord(); // A33E RTS
}
int B13_A340(){
A=NZ(Read(38)); // A340 LDA
C=false; // A342 CLC
Add(8); // A343 ADC
Write(38,A); // A345 STA
return !C?41803:41801; // A347 BCC
}
int B13_A349(){
Write(37,NZ(Read(37) +1)); // A349 INC
return 41803;
}
int B13_A34B(){
Write(39,NZ(Read(39) +1)); // A34B INC
Write(36,NZ(Read(36) +1)); // A34D INC
X=NZ(Read(36)); // A34F LDX
Compare(X,3); // A351 CPX
return !Z?41770:41813; // A353 BNE
}
int B13_A355(){
return 1+PopWord(); // A355 RTS
}
int B13_A3AA(){
X=NZ(Read(31)); // A3AA LDX
Write(33,X); // A3AC STX
A=NZ(Read(1472+X)); // A3AE LDA
A=NZ(A&31); // A3B1 AND
Write(1472+X,A); // A3B3 STA
A=NZ(A&16); // A3B6 AND
return Z?41986:41914; // A3B8 BEQ
}
int B13_A3BA(){
A=NZ(Read(180)); // A3BA LDA
A=LSR(A); // A3BC LSR
return !C?41948:41919; // A3BD BCC
}
int B13_A3BF(){
Write(1520+X,NZ(Read(1520+X) +1)); // A3BF INC
A=NZ(Read(1520+X)); // A3C2 LDA
Compare(A,20); // A3C5 CMP
return !C?41948:41929; // A3C7 BCC
}
int B13_A3C9(){
Write(1456+X,A); // A3C9 STA
A=NZ(Read(1472+X)); // A3CC LDA
Add(15); // A3CF ADC
Write(1472+X,A); // A3D1 STA
A=NZ(32); // A3D4 LDA
Write(1392+X,A); // A3D6 STA
return 41986; // A3D9 JMP
}
int B13_A3DC(){
A=NZ(Read(1520+X)); // A3DC LDA
Y=NZ(A); // A3DF TAY
A=NZ(Read(42093+Y)); // A3E0 LDA
Write(1392+X,A); // A3E3 STA
A=NZ(16); // A3E6 LDA
Write(32,A); // A3E8 STA
A=NZ(Read(42072+Y)); // A3EA LDA
Write(35,A); // A3ED STA
A=NZ(0); // A3EF LDA
Write(34,A); // A3F1 STA
Push(163);Push(245);return 47973; // A3F3 JSR
}
int B13_A3F6(){
A=NZ(0); // A3F6 LDA
Write(34,A); // A3F8 STA
Write(35,A); // A3FA STA
Push(163);Push(254);return 48149; // A3FC JSR
}
int B13_A3FF(){
return 33046; // A3FF JMP
}
int B13_A402(){
Write(1268+X,NZ(Read(1268+X) +1)); // A402 INC
A=NZ(Read(1268+X)); // A405 LDA
A=ASL(A); // A408 ASL
return !N?42049:41995; // A409 BPL
}
int B13_A40B(){
Write(1472+X,NZ(Read(1472+X) +1)); // A40B INC
A=NZ(20); // A40E LDA
Push(164);Push(18);return 51392; // A410 JSR
}
int B13_A413(){
A=NZ(Read(1472+X)); // A413 LDA
A=NZ(A|16); // A416 ORA
A=NZ(A&31); // A418 AND
Write(1472+X,A); // A41A STA
A=NZ(A&15); // A41D AND
Y=NZ(A); // A41F TAY
A=NZ(Read(42052+Y)); // A420 LDA
Y=NZ(A); // A423 TAY
A=NZ(Read(42068+Y)); // A424 LDA
Write(1424+X,A); // A427 STA
A=NZ(56); // A42A LDA
Write(1504+X,A); // A42C STA
Write(1456+X,A); // A42F STA
A=NZ(0); // A432 LDA
Write(1520+X,A); // A434 STA
Write(1268+X,A); // A437 STA
Write(34,A); // A43A STA
Write(35,A); // A43C STA
Push(164);Push(64);return 48149; // A43E JSR
}
int B13_A441(){
return 33046; // A441 JMP
}
int B13_A482(){
Push(164);Push(132);return 41067; // A482 JSR
}
int B13_A485(){
Push(164);Push(135);return 41113; // A485 JSR
}
int B13_A488(){
A=NZ(A&96); // A488 AND
return !Z?42127:42124; // A48A BNE
}
int B13_A48C(){
return 42254; // A48C JMP
}
int B13_A48F(){
A=ASL(A); // A48F ASL
return !N?42229:42130; // A490 BPL
}
int B13_A492(){
A=NZ(80); // A492 LDA
Write(1456+X,A); // A494 STA
A=NZ(0); // A497 LDA
Write(1295,A); // A499 STA
A=NZ(Read(1523)); // A49C LDA
A=NZ(A&127); // A49F AND
Write(1523,A); // A4A1 STA
A=NZ(64); // A4A4 LDA
Write(1472+X,A); // A4A6 STA
A=NZ(11); // A4A9 LDA
Write(1344+X,A); // A4AB STA
A=NZ(33); // A4AE LDA
X=NZ(37); // A4B0 LDX
Y=NZ(3); // A4B2 LDY
Push(164);Push(182);return 50419; // A4B4 JSR
}
int B13_A4B7(){
throw -1; // A4B7 ???
}
int B13_A4B9(){
A=NZ(33); // A4B9 LDA
X=NZ(70); // A4BB LDX
Y=NZ(2); // A4BD LDY
Push(164);Push(193);return 50419; // A4BF JSR
}
int B13_A4C2(){
A=NZ(X); // A4C2 TXA
A=NZ(Read(169)); // A4C3 LDA
Push(164);Push(199);return 4229; // A4C5 JSR
}
int B13_A4C4(){
A=NZ(32); // A4C4 LDA
Write(16,A); // A4C6 STA
return 42184;
}
int B13_A4C8(){
A=NZ(247); // A4C8 LDA
Write(17,A); // A4CA STA
A=NZ(9); // A4CC LDA
Write(18,A); // A4CE STA
Push(164);Push(210);return 42348; // A4D0 JSR
}
int B13_A4D3(){
A=NZ(4); // A4D3 LDA
Push(164);Push(215);return 51392; // A4D5 JSR
}
int B13_A4D8(){
A=NZ(Read(16)); // A4D8 LDA
X=NZ(Read(17)); // A4DA LDX
Y=NZ(3); // A4DC LDY
Push(164);Push(224);return 50419; // A4DE JSR
}
int B13_A4E1(){
Write(42405,Y); // A4E1 STY
A=NZ(A|Read(Word(24)+Y)); // A4E4 ORA
Add(32); // A4E6 ADC
Write(17,A); // A4E8 STA
return !C?42222:42220; // A4EA BCC
}
int B13_A4E3(){
A=NZ(Read(17)); // A4E3 LDA
C=false; // A4E5 CLC
Add(32); // A4E6 ADC
Write(17,A); // A4E8 STA
return !C?42222:42220; // A4EA BCC
}
int B13_A4EC(){
Write(16,NZ(Read(16) +1)); // A4EC INC
return 42222;
}
int B13_A4EE(){
Write(18,NZ(Read(18) -1)); // A4EE DEC
return !Z?42200:42226; // A4F0 BNE
}
int B13_A4F2(){
return 33046; // A4F2 JMP
}
int B13_A4F5(){
Push(164);Push(247);return 47852; // A4F5 JSR
}
int B13_A4F8(){
A=NZ(Read(180)); // A4F8 LDA
A=NZ(A&4); // A4FA AND
return Z?42254:42238; // A4FC BEQ
}
int B13_A4FE(){
Push(165);Push(0);return 42325; // A4FE JSR
}
int B13_A501(){
X=NZ(Read(31)); // A501 LDX
A=NZ(Read(1472+X)); // A503 LDA
A=NZ(A|2); // A506 ORA
Write(1472+X,A); // A508 STA
return 42282; // A50B JMP
}
int B13_A50E(){
A=NZ(Read(180)); // A50E LDA
return 42256;
}
int B13_A510(){
A=NZ(A&4); // A510 AND
return !Z?42282:42260; // A512 BNE
}
int B13_A514(){
X=NZ(Read(31)); // A514 LDX
A=NZ(Read(1472+X)); // A516 LDA
A=NZ(A&2); // A519 AND
return Z?42282:42269; // A51B BEQ
}
int B13_A51D(){
Push(165);Push(31);return 42348; // A51D JSR
}
int B13_A520(){
X=NZ(Read(31)); // A520 LDX
A=NZ(Read(1472+X)); // A522 LDA
A=NZ(A&253); // A525 AND
Write(1472+X,A); // A527 STA
return 42282;
}
int B13_A52A(){
A=NZ(Read(180)); // A52A LDA
A=NZ(A&7); // A52C AND
return !Z?42303:42288; // A52E BNE
}
int B13_A530(){
Write(1520+X,NZ(Read(1520+X) +1)); // A530 INC
A=NZ(Read(1520+X)); // A533 LDA
Compare(A,4); // A536 CMP
return !C?42303:42298; // A538 BCC
}
int B13_A53A(){
A=NZ(0); // A53A LDA
Write(1520+X,A); // A53C STA
return 42303;
}
int B13_A53F(){
A=NZ(Read(1520+X)); // A53F LDA
Y=NZ(A); // A542 TAY
A=NZ(Read(42371+Y)); // A543 LDA
Write(1392+X,A); // A546 STA
A=NZ(0); // A549 LDA
Write(34,A); // A54B STA
Write(35,A); // A54D STA
Push(165);Push(81);return 48149; // A54F JSR
}
int B13_A552(){
return 33046; // A552 JMP
}
int B13_A555(){
A=NZ(35); // A555 LDA
X=NZ(201); // A557 LDX
Y=NZ(1); // A559 LDY
Push(165);Push(93);return 50419; // A55B JSR
}
int B13_A55E(){
throw -1; // A55E ???
}
int B13_A560(){
A=NZ(35); // A560 LDA
X=NZ(209); // A562 LDX
Y=NZ(1); // A564 LDY
Push(165);Push(104);return 50419; // A566 JSR
}
int B13_A569(){
return !C?42256:42347; // A569 BCC
}
int B13_A56B(){
return 1+PopWord(); // A56B RTS
}
int B13_A56C(){
A=NZ(35); // A56C LDA
X=NZ(201); // A56E LDX
Y=NZ(1); // A570 LDY
Push(165);Push(116);return 50419; // A572 JSR
}
int B13_A575(){
Write(Word(165)+Y,A); // A575 STA
return 42359;
}
int B13_A577(){
A=NZ(35); // A577 LDA
X=NZ(209); // A579 LDX
Y=NZ(1); // A57B LDY
Push(165);Push(127);return 50419; // A57D JSR
}
int B13_A580(){
throw -1; // A580 ???
}
int B13_A582(){
return 1+PopWord(); // A582 RTS
}
int B13_A593(){
X=NZ(Read(31)); // A593 LDX
Write(33,X); // A595 STX
A=NZ(66); // A597 LDA
Write(197,A); // A599 STA
Push(165);Push(157);return 41113; // A59B JSR
}
int B13_A59E(){
A=NZ(A&96); // A59E AND
return Z?42447:42402; // A5A0 BEQ
}
int B13_A5A2(){
A=ASL(A); // A5A2 ASL
return !N?42411:42405; // A5A3 BPL
}
int B13_A5A5(){
Push(165);Push(167);return 43598; // A5A5 JSR
}
int B13_A5A8(){
return 33046; // A5A8 JMP
}
int B13_A5AB(){
A=NZ(Read(26)); // A5AB LDA
A=NZ(A&2); // A5AD AND
return !Z?42447:42417; // A5AF BNE
}
int B13_A5B1(){
A=NZ(Read(26)); // A5B1 LDA
A=NZ(A&96); // A5B3 AND
A=NZ(A|2); // A5B5 ORA
Write(26,A); // A5B7 STA
A=NZ(Read(1360+X)); // A5B9 LDA
Y=NZ(Read(221)); // A5BC LDY
return N?42437:42432; // A5BE BMI
}
int B13_A5C0(){
A=NZ(A&191); // A5C0 AND
return 42439; // A5C2 JMP
}
int B13_A5C5(){
A=NZ(A|64); // A5C5 ORA
return 42439;
}
int B13_A5C7(){
Write(1360+X,A); // A5C7 STA
A=NZ(16); // A5CA LDA
Write(1268+X,A); // A5CC STA
return 42447;
}
int B13_A5CF(){
Write(1376+X,NZ(Read(1376+X) +1)); // A5CF INC
Write(1376+X,NZ(Read(1376+X) +1)); // A5D2 INC
Write(1376+X,NZ(Read(1376+X) +1)); // A5D5 INC
A=NZ(Read(26)); // A5D8 LDA
A=NZ(A&3); // A5DA AND
Push(165);Push(222);return 50568; // A5DC JSR
}
int B13_A5E5(){
X=NZ(Read(31)); // A5E5 LDX
A=NZ(Read(26)); // A5E7 LDA
A=NZ(A&12); // A5E9 AND
return Z?42480:42477; // A5EB BEQ
}
int B13_A5ED(){
return 42656; // A5ED JMP
}
int B13_A5F0(){
A=NZ(Read(180)); // A5F0 LDA
A=LSR(A); // A5F2 LSR
return !C?42514:42485; // A5F3 BCC
}
int B13_A5F5(){
A=NZ(A&7); // A5F5 AND
Y=NZ(A); // A5F7 TAY
A=NZ(Read(43420+Y)); // A5F8 LDA
Write(35,A); // A5FB STA
A=NZ(Read(43428+Y)); // A5FD LDA
Write(32,A); // A600 STA
A=NZ(Read(1456+X)); // A602 LDA
Compare(A,71); // A605 CMP
return C?42511:42505; // A607 BCS
}
int B13_A609(){
A=NZ(Read(32)); // A609 LDA
A=NZ(A&191); // A60B AND
Write(32,A); // A60D STA
return 42511;
}
int B13_A60F(){
Push(166);Push(17);return 47973; // A60F JSR
}
int B13_A612(){
A=NZ(Read(180)); // A612 LDA
A=NZ(A&3); // A614 AND
Y=NZ(A); // A616 TAY
A=NZ(Read(43436+Y)); // A617 LDA
Write(1392+X,A); // A61A STA
A=NZ(Read(1376+X)); // A61D LDA
Compare(A,64); // A620 CMP
return !C?42581:42532; // A622 BCC
}
int B13_A624(){
A=NZ(Read(1360+X)); // A624 LDA
A=ASL(A); // A627 ASL
return !N?42555:42538; // A628 BPL
}
int B13_A62A(){
A=NZ(Read(1424+X)); // A62A LDA
Compare(A,212); // A62D CMP
return !C?42570:42545; // A62F BCC
}
int B13_A631(){
A=NZ(Read(212)); // A631 LDA
return !N?42584:42549; // A633 BPL
}
int B13_A635(){
A=NZ(Read(180)); // A635 LDA
return N?42570:42553; // A637 BMI
}
int B13_A639(){
return !N?42584:42555; // A639 BPL
}
int B13_A63B(){
A=NZ(Read(1424+X)); // A63B LDA
Compare(A,36); // A63E CMP
return C?42570:42562; // A640 BCS
}
int B13_A642(){
A=NZ(Read(212)); // A642 LDA
return N?42584:42566; // A644 BMI
}
int B13_A646(){
A=NZ(Read(180)); // A646 LDA
return !N?42584:42570; // A648 BPL
}
int B13_A64A(){
A=NZ(17); // A64A LDA
Push(166);Push(78);return 51392; // A64C JSR
}
int B13_A64F(){
A=NZ(Read(26)); // A64F LDA
A=NZ(A|4); // A651 ORA
Write(26,A); // A653 STA
return 42581;
}
int B13_A655(){
return 43225; // A655 JMP
}
int B13_A658(){
A=NZ(Read(212)); // A658 LDA
Compare(A,99); // A65A CMP
return !C?42594:42590; // A65C BCC
}
int B13_A65E(){
Compare(A,147); // A65E CMP
return !C?42620:42594; // A660 BCC
}
int B13_A662(){
A=NZ(Read(180)); // A662 LDA
A=NZ(A&7); // A664 AND
return Z?42570:42600; // A666 BEQ
}
int B13_A668(){
Compare(A,5); // A668 CMP
return !C?42630:42604; // A66A BCC
}
int B13_A66C(){
A=NZ(Read(26)); // A66C LDA
A=NZ(A&96); // A66E AND
A=NZ(A|8); // A670 ORA
Write(26,A); // A672 STA
A=NZ(0); // A674 LDA
Write(1520+X,A); // A676 STA
return 43225; // A679 JMP
}
int B13_A67C(){
A=NZ(Read(180)); // A67C LDA
A=NZ(A&7); // A67E AND
return Z?42570:42626; // A680 BEQ
}
int B13_A682(){
Compare(A,3); // A682 CMP
return !C?42604:42630; // A684 BCC
}
int B13_A686(){
A=NZ(Read(26)); // A686 LDA
A=NZ(A&96); // A688 AND
A=NZ(A|1); // A68A ORA
Write(26,A); // A68C STA
A=NZ(17); // A68E LDA
Push(166);Push(146);return 51392; // A690 JSR
}
int B13_A693(){
A=NZ(0); // A693 LDA
Write(1520+X,A); // A695 STA
A=NZ(32); // A698 LDA
Write(1268+X,A); // A69A STA
return 43225; // A69D JMP
}
int B13_A6A0(){
Compare(A,4); // A6A0 CMP
return Z?42722:42660; // A6A2 BEQ
}
int B13_A6A4(){
A=NZ(Read(180)); // A6A4 LDA
A=NZ(A&3); // A6A6 AND
return !Z?42707:42666; // A6A8 BNE
}
int B13_A6AA(){
Write(1520+X,NZ(Read(1520+X) +1)); // A6AA INC
A=NZ(Read(1520+X)); // A6AD LDA
Compare(A,16); // A6B0 CMP
return !Z?42689:42676; // A6B2 BNE
}
int B13_A6B4(){
Push(166);Push(182);return 43238; // A6B4 JSR
}
int B13_A6B7(){
A=NZ(4); // A6B7 LDA
Push(166);Push(187);return 51392; // A6B9 JSR
}
int B13_A6BC(){
X=NZ(Read(31)); // A6BC LDX
A=NZ(Read(1520+X)); // A6BE LDA
return 42689;
}
int B13_A6C1(){
Compare(A,18); // A6C1 CMP
return !Z?42707:42693; // A6C3 BNE
}
int B13_A6C5(){
A=NZ(Read(26)); // A6C5 LDA
A=NZ(A&96); // A6C7 AND
Write(26,A); // A6C9 STA
A=NZ(0); // A6CB LDA
Write(1520+X,A); // A6CD STA
return 43225; // A6D0 JMP
}
int B13_A6D3(){
A=NZ(Read(1520+X)); // A6D3 LDA
A=NZ(A&31); // A6D6 AND
Y=NZ(A); // A6D8 TAY
A=NZ(Read(43440+Y)); // A6D9 LDA
Write(1392+X,A); // A6DC STA
return 43225; // A6DF JMP
}
int B13_A6E2(){
A=NZ(Read(180)); // A6E2 LDA
A=NZ(A&3); // A6E4 AND
Y=NZ(A); // A6E6 TAY
A=NZ(Read(43459+Y)); // A6E7 LDA
Write(1392+X,A); // A6EA STA
A=NZ(Read(1360+X)); // A6ED LDA
A=NZ(A&64); // A6F0 AND
A=ASL(A); // A6F2 ASL
A=NZ(A|32); // A6F3 ORA
Write(32,A); // A6F5 STA
A=NZ(Read(1268+X)); // A6F7 LDA
A=LSR(A); // A6FA LSR
A=LSR(A); // A6FB LSR
Write(34,A); // A6FC STA
A=NZ(0); // A6FE LDA
Write(35,A); // A700 STA
Push(167);Push(4);return 47973; // A702 JSR
}
int B13_A705(){
A=NZ(Read(32)); // A705 LDA
return N?42818:42761; // A707 BMI
}
int B13_A709(){
A=NZ(Read(1424+X)); // A709 LDA
Compare(A,212); // A70C CMP
return !C?42831:42768; // A70E BCC
}
int B13_A710(){
Compare(A,216); // A710 CMP
return C?42793:42772; // A712 BCS
}
int B13_A714(){
A=NZ(9); // A714 LDA
Write(1392+X,A); // A716 STA
A=NZ(Read(1268+X)); // A719 LDA
C=true; // A71C SEC
Add(8^255); // A71D SBC
return C?42787:42785; // A71F BCS
}
int B13_A721(){
A=NZ(4); // A721 LDA
return 42787;
}
int B13_A723(){
Write(1268+X,A); // A723 STA
return 43225; // A726 JMP
}
int B13_A729(){
A=NZ(Read(26)); // A729 LDA
A=NZ(A&96); // A72B AND
Write(26,A); // A72D STA
A=NZ(0); // A72F LDA
Write(1392+X,A); // A731 STA
A=NZ(0); // A734 LDA
Write(1520+X,A); // A736 STA
Write(1268+X,A); // A739 STA
Push(167);Push(62);return 41080; // A73C JSR
}
int B13_A73F(){
return 43225; // A73F JMP
}
int B13_A742(){
A=NZ(Read(1424+X)); // A742 LDA
Compare(A,40); // A745 CMP
return C?42831:42825; // A747 BCS
}
int B13_A749(){
Compare(A,36); // A749 CMP
return !C?42793:42829; // A74B BCC
}
int B13_A74D(){
return C?42772:42831; // A74D BCS
}
int B13_A74F(){
A=NZ(Read(1268+X)); // A74F LDA
C=false; // A752 CLC
Add(2); // A753 ADC
Write(1268+X,A); // A755 STA
Compare(A,12); // A758 CMP
return !C?42849:42844; // A75A BCC
}
int B13_A75C(){
A=NZ(12); // A75C LDA
Write(1268+X,A); // A75E STA
return 42849;
}
int B13_A761(){
return 43225; // A761 JMP
}
int B13_A764(){
X=NZ(Read(31)); // A764 LDX
A=NZ(Read(1360+X)); // A766 LDA
A=NZ(A&64); // A769 AND
A=ASL(A); // A76B ASL
A=NZ(A|48); // A76C ORA
Write(32,A); // A76E STA
A=NZ(Read(26)); // A770 LDA
A=NZ(A&128); // A772 AND
A=LSR(A); // A774 LSR
A=NZ(A|Read(32)); // A775 ORA
Write(32,A); // A777 STA
A=ASL(A); // A779 ASL
return !N?42890:42876; // A77A BPL
}
int B13_A77C(){
A=NZ(Read(1268+X)); // A77C LDA
C=false; // A77F CLC
Add(1); // A780 ADC
Compare(A,24); // A782 CMP
return !C?42904:42886; // A784 BCC
}
int B13_A786(){
A=NZ(24); // A786 LDA
return !Z?42904:42890; // A788 BNE
}
int B13_A78A(){
A=NZ(Read(1268+X)); // A78A LDA
C=true; // A78D SEC
Add(1^255); // A78E SBC
return !C?42902:42898; // A790 BCC
}
int B13_A792(){
Compare(A,4); // A792 CMP
return C?42904:42902; // A794 BCS
}
int B13_A796(){
A=NZ(4); // A796 LDA
return 42904;
}
int B13_A798(){
Write(1268+X,A); // A798 STA
A=LSR(A); // A79B LSR
A=LSR(A); // A79C LSR
Write(35,A); // A79D STA
A=NZ(4); // A79F LDA
Write(34,A); // A7A1 STA
A=NZ(Read(26)); // A7A3 LDA
return N?42945:42919; // A7A5 BMI
}
int B13_A7A7(){
A=NZ(Read(1456+X)); // A7A7 LDA
Compare(A,184); // A7AA CMP
return !C?42945:42926; // A7AC BCC
}
int B13_A7AE(){
A=NZ(17); // A7AE LDA
Push(167);Push(178);return 51392; // A7B0 JSR
}
int B13_A7B3(){
A=NZ(Read(26)); // A7B3 LDA
A=NZ(A|128); // A7B5 ORA
Write(26,A); // A7B7 STA
A=NZ(0); // A7B9 LDA
Write(35,A); // A7BB STA
A=NZ(5); // A7BD LDA
Write(34,A); // A7BF STA
return 42945;
}
int B13_A7C1(){
A=NZ(Read(1424+X)); // A7C1 LDA
Y=NZ(A); // A7C4 TAY
A=NZ(Read(1360+X)); // A7C5 LDA
A=ASL(A); // A7C8 ASL
return N?42961:42955; // A7C9 BMI
}
int B13_A7CB(){
Compare(Y,180); // A7CB CPY
return C?42965:42959; // A7CD BCS
}
int B13_A7CF(){
return !C?42977:42961; // A7CF BCC
}
int B13_A7D1(){
Compare(Y,36); // A7D1 CPY
return C?42977:42965; // A7D3 BCS
}
int B13_A7D5(){
A=NZ(Read(26)); // A7D5 LDA
A=NZ(A^128); // A7D7 EOR
return !N?42973:42971; // A7D9 BPL
}
int B13_A7DB(){
Write(26,A); // A7DB STA
return 42973;
}
int B13_A7DD(){
A=NZ(0); // A7DD LDA
Write(34,A); // A7DF STA
return 42977;
}
int B13_A7E1(){
Push(167);Push(227);return 47973; // A7E1 JSR
}
int B13_A7E4(){
A=NZ(Read(26)); // A7E4 LDA
return !N?43030:42984; // A7E6 BPL
}
int B13_A7E8(){
A=NZ(Read(1456+X)); // A7E8 LDA
Compare(A,72); // A7EB CMP
return C?43030:42991; // A7ED BCS
}
int B13_A7EF(){
A=NZ(Read(26)); // A7EF LDA
A=NZ(A&96); // A7F1 AND
A=NZ(A|4); // A7F3 ORA
Write(26,A); // A7F5 STA
A=NZ(Read(1424+X)); // A7F7 LDA
return !N?43014:43004; // A7FA BPL
}
int B13_A7FC(){
A=NZ(Read(1360+X)); // A7FC LDA
A=NZ(A|64); // A7FF ORA
Write(1360+X,A); // A801 STA
return !Z?43022:43014; // A804 BNE
}
int B13_A806(){
A=NZ(Read(1360+X)); // A806 LDA
A=NZ(A&191); // A809 AND
Write(1360+X,A); // A80B STA
return 43022;
}
int B13_A80E(){
A=NZ(0); // A80E LDA
Write(1520+X,A); // A810 STA
Write(1268+X,A); // A813 STA
return 43030;
}
int B13_A816(){
A=NZ(Read(26)); // A816 LDA
return N?43066:43034; // A818 BMI
}
int B13_A81A(){
A=NZ(Read(180)); // A81A LDA
A=LSR(A); // A81C LSR
return !C?43113:43039; // A81D BCC
}
int B13_A81F(){
A=NZ(Read(1520+X)); // A81F LDA
Compare(A,3); // A822 CMP
return C?43052:43046; // A824 BCS
}
int B13_A826(){
Write(1520+X,NZ(Read(1520+X) +1)); // A826 INC
return 43113; // A829 JMP
}
int B13_A82C(){
A=NZ(Read(1456+X)); // A82C LDA
Compare(A,168); // A82F CMP
return !C?43113:43059; // A831 BCC
}
int B13_A833(){
A=NZ(4); // A833 LDA
Write(1520+X,A); // A835 STA
return !Z?43113:43066; // A838 BNE
}
int B13_A83A(){
A=NZ(Read(180)); // A83A LDA
A=NZ(A&3); // A83C AND
return !Z?43101:43072; // A83E BNE
}
int B13_A840(){
A=NZ(Read(1520+X)); // A840 LDA
Compare(A,4); // A843 CMP
return !Z?43086:43079; // A845 BNE
}
int B13_A847(){
A=NZ(5); // A847 LDA
Write(1520+X,A); // A849 STA
return !Z?43113:43086; // A84C BNE
}
int B13_A84E(){
Write(1520+X,NZ(Read(1520+X) +1)); // A84E INC
A=NZ(Read(1520+X)); // A851 LDA
Compare(A,9); // A854 CMP
return !C?43101:43096; // A856 BCC
}
int B13_A858(){
A=NZ(6); // A858 LDA
Write(1520+X,A); // A85A STA
return 43101;
}
int B13_A85D(){
A=NZ(Read(1456+X)); // A85D LDA
Compare(A,80); // A860 CMP
return C?43113:43108; // A862 BCS
}
int B13_A864(){
A=NZ(9); // A864 LDA
Write(1520+X,A); // A866 STA
return 43113;
}
int B13_A869(){
A=NZ(Read(1520+X)); // A869 LDA
Y=NZ(A); // A86C TAY
A=NZ(Read(43463+Y)); // A86D LDA
Write(1392+X,A); // A870 STA
return 43225; // A873 JMP
}
int B13_A876(){
X=NZ(Read(31)); // A876 LDX
A=NZ(9); // A878 LDA
Write(1392+X,A); // A87A STA
A=NZ(Read(1360+X)); // A87D LDA
A=NZ(A&64); // A880 AND
A=ASL(A); // A882 ASL
A=NZ(A|32); // A883 ORA
Write(32,A); // A885 STA
A=NZ(0); // A887 LDA
Write(35,A); // A889 STA
A=NZ(Read(1268+X)); // A88B LDA
C=true; // A88E SEC
Add(1^255); // A88F SBC
return !C?43203:43155; // A891 BCC
}
int B13_A893(){
Write(1268+X,A); // A893 STA
A=LSR(A); // A896 LSR
A=LSR(A); // A897 LSR
Write(34,A); // A898 STA
Push(168);Push(156);return 47973; // A89A JSR
}
int B13_A89D(){
A=NZ(Read(1424+X)); // A89D LDA
Bit(Read(32)); // A8A0 BIT
return N?43180:43172; // A8A2 BMI
}
int B13_A8A4(){
Compare(A,248); // A8A4 CMP
return !C?43189:43176; // A8A6 BCC
}
int B13_A8A8(){
A=NZ(248); // A8A8 LDA
return !Z?43186:43180; // A8AA BNE
}
int B13_A8AC(){
Compare(A,8); // A8AC CMP
return C?43189:43184; // A8AE BCS
}
int B13_A8B0(){
A=NZ(8); // A8B0 LDA
return 43186;
}
int B13_A8B2(){
Write(1424+X,A); // A8B2 STA
return 43189;
}
int B13_A8B5(){
A=NZ(Read(180)); // A8B5 LDA
A=NZ(A&2); // A8B7 AND
return Z?43217:43195; // A8B9 BEQ
}
int B13_A8BB(){
A=NZ(Read(1360+X)); // A8BB LDA
A=NZ(A|3); // A8BE ORA
return 43222; // A8C0 JMP
}
int B13_A8C3(){
A=NZ(129); // A8C3 LDA
Write(26,A); // A8C5 STA
A=NZ(5); // A8C7 LDA
Write(1520+X,A); // A8C9 STA
A=NZ(0); // A8CC LDA
Write(1268+X,A); // A8CE STA
return 43217;
}
int B13_A8D1(){
A=NZ(Read(1360+X)); // A8D1 LDA
A=NZ(A&252); // A8D4 AND
return 43222;
}
int B13_A8D6(){
Write(1360+X,A); // A8D6 STA
return 43225;
}
int B13_A8D9(){
X=NZ(Read(31)); // A8D9 LDX
A=NZ(Read(26)); // A8DB LDA
Write(1472+X,A); // A8DD STA
Push(168);Push(226);return 43352; // A8E0 JSR
}
int B13_A8E3(){
return 33046; // A8E3 JMP
}
int B13_A8E6(){
A=NZ(Read(164)); // A8E6 LDA
A=NZ(A|192); // A8E8 ORA
Write(164,A); // A8EA STA
A=NZ(Read(165)); // A8EC LDA
A=NZ(A|3); // A8EE ORA
Write(165,A); // A8F0 STA
A=NZ(Read(1360+X)); // A8F2 LDA
A=NZ(A&64); // A8F5 AND
A=NZ(A|2); // A8F7 ORA
Write(36,A); // A8F9 STA
Y=NZ(0); // A8FB LDY
Write(39,Y); // A8FD STY
return 43263;
}
int B13_A8FF(){
A=NZ(0); // A8FF LDA
Write(1414+Y,A); // A901 STA
Write(1526+Y,A); // A904 STA
A=NZ(4); // A907 LDA
Write(1446+Y,A); // A909 STA
A=NZ(21); // A90C LDA
Write(1350+Y,A); // A90E STA
A=NZ(Y); // A911 TYA
Write(1478+Y,A); // A912 STA
A=NZ(Read(36)); // A915 LDA
Write(1366+Y,A); // A917 STA
A=ASL(A); // A91A ASL
return N?43303:43293; // A91B BMI
}
int B13_A91D(){
A=NZ(Read(1424+X)); // A91D LDA
C=false; // A920 CLC
Add(Read(43473+Y)); // A921 ADC
return 43310; // A924 JMP
}
int B13_A927(){
A=NZ(Read(1424+X)); // A927 LDA
C=true; // A92A SEC
Add(Read(43473+Y)^255); // A92B SBC
return 43310;
}
int B13_A92E(){
Write(1430+Y,A); // A92E STA
A=NZ(Read(1456+X)); // A931 LDA
C=false; // A934 CLC
Add(Read(43477+Y)); // A935 ADC
Write(1462+Y,A); // A938 STA
A=NZ(Read(43481+Y)); // A93B LDA
Write(1398+Y,A); // A93E STA
A=NZ(Y); // A941 TYA
C=false; // A942 CLC
Add(6); // A943 ADC
X=NZ(A); // A945 TAX
Write(33,X); // A946 STX
Push(169);Push(74);return 43352; // A948 JSR
}
int B13_A94B(){
X=NZ(Read(31)); // A94B LDX
Write(33,X); // A94D STX
Write(39,NZ(Read(39) +1)); // A94F INC
Y=NZ(Read(39)); // A951 LDY
Compare(Y,4); // A953 CPY
return !Z?43263:43351; // A955 BNE
}
int B13_A957(){
return 1+PopWord(); // A957 RTS
}
int B13_A958(){
A=NZ(Read(1392+X)); // A958 LDA
Y=NZ(A); // A95B TAY
A=NZ(Read(43381+Y)); // A95C LDA
Write(35,A); // A95F STA
A=NZ(Read(1360+X)); // A961 LDA
A=ASL(A); // A964 ASL
return N?43372:43367; // A965 BMI
}
int B13_A967(){
A=NZ(Read(43394+Y)); // A967 LDA
return !Z?43375:43372; // A96A BNE
}
int B13_A96C(){
A=NZ(Read(43407+Y)); // A96C LDA
return 43375;
}
int B13_A96F(){
Write(34,A); // A96F STA
Push(169);Push(115);return 48149; // A971 JSR
}
int B13_A974(){
return 1+PopWord(); // A974 RTS
}
int B13_A9DD(){
X=NZ(Read(31)); // A9DD LDX
Write(33,X); // A9DF STX
A=NZ(159); // A9E1 LDA
Write(1504+X,A); // A9E3 STA
A=NZ(A&Read(1472+X)); // A9E6 AND
Write(26,A); // A9E9 STA
A=NZ(A&3); // A9EB AND
Y=NZ(A); // A9ED TAY
A=NZ(Read(1520+X)); // A9EE LDA
A=NZ(A&15); // A9F1 AND
C=false; // A9F3 CLC
Add(Read(43586+Y)); // A9F4 ADC
Write(1520+X,A); // A9F7 STA
A=LSR(A); // A9FA LSR
A=LSR(A); // A9FB LSR
A=LSR(A); // A9FC LSR
A=LSR(A); // A9FD LSR
Write(34,A); // A9FE STA
A=NZ(Read(1360+X)); // AA00 LDA
A=NZ(A&64); // AA03 AND
A=ASL(A); // AA05 ASL
A=NZ(A|48); // AA06 ORA
Write(32,A); // AA08 STA
A=NZ(3); // AA0A LDA
Write(35,A); // AA0C STA
Push(170);Push(16);return 47973; // AA0E JSR
}
int B13_AA11(){
A=NZ(Read(26)); // AA11 LDA
Write(1472+X,A); // AA13 STA
A=NZ(A&3); // AA16 AND
Y=NZ(A); // AA18 TAY
A=NZ(Read(1360+X)); // AA19 LDA
A=ASL(A); // AA1C ASL
return N?43559:43551; // AA1D BMI
}
int B13_AA1F(){
A=NZ(Read(43590+Y)); // AA1F LDA
Write(34,A); // AA22 STA
return 43563; // AA24 JMP
}
int B13_AA27(){
A=NZ(4); // AA27 LDA
Write(34,A); // AA29 STA
return 43563;
}
int B13_AA2B(){
A=NZ(Read(43594+Y)); // AA2B LDA
Write(35,A); // AA2E STA
Push(170);Push(50);return 48149; // AA30 JSR
}
int B13_AA33(){
A=NZ(Read(1456+X)); // AA33 LDA
Compare(A,208); // AA36 CMP
return !C?43583:43578; // AA38 BCC
}
int B13_AA3A(){
Write(16,X); // AA3A STX
Push(170);Push(62);return 51413; // AA3C JSR
}
int B13_AA3F(){
return 33046; // AA3F JMP
}
int B13_AA4E(){
Y=NZ(0); // AA4E LDY
Write(1520,Y); // AA50 STY
Write(165,Y); // AA53 STY
Y=NZ(Y +1); // AA55 INY
Write(164,Y); // AA56 STY
A=NZ(32); // AA58 LDA
Write(1472,A); // AA5A STA
Write(1392,A); // AA5D STA
A=NZ(29); // AA60 LDA
Write(1344,A); // AA62 STA
A=NZ(128); // AA65 LDA
Write(206,A); // AA67 STA
Write(1311,A); // AA69 STA
return 1+PopWord(); // AA6C RTS
}
int B13_AAF0(){
A=NZ(68); // AAF0 LDA
Write(197,A); // AAF2 STA
Push(170);Push(246);return 41067; // AAF4 JSR
}
int B13_AAF7(){
A=NZ(A&64); // AAF7 AND
A=ASL(A); // AAF9 ASL
Write(32,A); // AAFA STA
Push(170);Push(254);return 41113; // AAFC JSR
}
int B13_AAFF(){
A=NZ(A&96); // AAFF AND
return Z?43810:43779; // AB01 BEQ
}
int B13_AB03(){
A=ASL(A); // AB03 ASL
return !N?43788:43782; // AB04 BPL
}
int B13_AB06(){
Push(171);Push(8);return 43598; // AB06 JSR
}
int B13_AB09(){
return 33046; // AB09 JMP
}
int B13_AB0C(){
Push(171);Push(14);return 41110; // AB0C JSR
}
int B13_AB0F(){
A=LSR(A); // AB0F LSR
return C?43810:43794; // AB10 BCS
}
int B13_AB12(){
A=NZ(Read(26)); // AB12 LDA
A=NZ(A&96); // AB14 AND
A=NZ(A|9); // AB16 ORA
Write(26,A); // AB18 STA
Push(171);Push(28);return 44370; // AB1A JSR
}
int B13_AB1D(){
A=NZ(4); // AB1D LDA
Write(1268+X,A); // AB1F STA
return 43810;
}
int B13_AB22(){
A=NZ(Read(26)); // AB22 LDA
A=NZ(A&3); // AB24 AND
Push(171);Push(40);return 50568; // AB26 JSR
}
int B13_AB31(){
X=NZ(Read(31)); // AB31 LDX
A=NZ(Read(180)); // AB33 LDA
A=NZ(A&7); // AB35 AND
return !Z?43849:43833; // AB37 BNE
}
int B13_AB39(){
Write(1520+X,NZ(Read(1520+X) +1)); // AB39 INC
A=NZ(Read(1520+X)); // AB3C LDA
Compare(A,22); // AB3F CMP
return !C?43849:43843; // AB41 BCC
}
int B13_AB43(){
Push(171);Push(69);return 44357; // AB43 JSR
}
int B13_AB46(){
return 44016; // AB46 JMP
}
int B13_AB49(){
A=NZ(Read(1520+X)); // AB49 LDA
Y=NZ(A); // AB4C TAY
A=NZ(Read(44389+Y)); // AB4D LDA
Write(1392+X,A); // AB50 STA
return 44316; // AB53 JMP
}
int B13_AB56(){
X=NZ(Read(31)); // AB56 LDX
A=NZ(Read(26)); // AB58 LDA
A=NZ(A&8); // AB5A AND
return Z?43892:43870; // AB5C BEQ
}
int B13_AB5E(){
Write(1268+X,NZ(Read(1268+X) -1)); // AB5E DEC
return !Z?43889:43875; // AB61 BNE
}
int B13_AB63(){
A=NZ(64); // AB63 LDA
Write(1268+X,A); // AB65 STA
A=NZ(Read(26)); // AB68 LDA
A=NZ(A&99); // AB6A AND
Write(26,A); // AB6C STA
Write(1520+X,NZ(Read(1520+X) +1)); // AB6E INC
return 43889;
}
int B13_AB71(){
return 44003; // AB71 JMP
}
int B13_AB74(){
A=NZ(Read(26)); // AB74 LDA
A=NZ(A&16); // AB76 AND
return !Z?43930:43898; // AB78 BNE
}
int B13_AB7A(){
A=NZ(Read(1268+X)); // AB7A LDA
C=true; // AB7D SEC
Add(3^255); // AB7E SBC
Write(1268+X,A); // AB80 STA
A=LSR(A); // AB83 LSR
A=LSR(A); // AB84 LSR
A=LSR(A); // AB85 LSR
Y=NZ(A); // AB86 TAY
return !C?43914:43913; // AB87 BCC
}
int B13_AB89(){
Y=NZ(Y +1); // AB89 INY
return 43914;
}
int B13_AB8A(){
Write(35,Y); // AB8A STY
return !Z?43924:43918; // AB8C BNE
}
int B13_AB8E(){
A=NZ(Read(26)); // AB8E LDA
A=NZ(A|16); // AB90 ORA
Write(26,A); // AB92 STA
return 43924;
}
int B13_AB94(){
A=NZ(Read(32)); // AB94 LDA
A=NZ(A|112); // AB96 ORA
return !Z?43952:43930; // AB98 BNE
}
int B13_AB9A(){
A=NZ(Read(1268+X)); // AB9A LDA
C=false; // AB9D CLC
Add(3); // AB9E ADC
Write(1268+X,A); // ABA0 STA
A=LSR(A); // ABA3 LSR
A=LSR(A); // ABA4 LSR
A=LSR(A); // ABA5 LSR
Y=NZ(A); // ABA6 TAY
return !C?43946:43945; // ABA7 BCC
}
int B13_ABA9(){
Y=NZ(Y +1); // ABA9 INY
return 43946;
}
int B13_ABAA(){
Write(35,Y); // ABAA STY
A=NZ(Read(32)); // ABAC LDA
A=NZ(A|48); // ABAE ORA
return 43952;
}
int B13_ABB0(){
Write(32,A); // ABB0 STA
return N?43967:43956; // ABB2 BMI
}
int B13_ABB4(){
A=NZ(Read(1424+X)); // ABB4 LDA
Compare(A,187); // ABB7 CMP
return !C?43978:43963; // ABB9 BCC
}
int B13_ABBB(){
A=NZ(0); // ABBB LDA
return Z?43980:43967; // ABBD BEQ
}
int B13_ABBF(){
A=NZ(Read(1424+X)); // ABBF LDA
Compare(A,60); // ABC2 CMP
return C?43978:43974; // ABC4 BCS
}
int B13_ABC6(){
A=NZ(0); // ABC6 LDA
return Z?43980:43978; // ABC8 BEQ
}
int B13_ABCA(){
A=NZ(3); // ABCA LDA
return 43980;
}
int B13_ABCC(){
Write(34,A); // ABCC STA
Push(171);Push(208);return 47973; // ABCE JSR
}
int B13_ABD1(){
A=NZ(Read(1456+X)); // ABD1 LDA
Compare(A,192); // ABD4 CMP
return !C?44003:43992; // ABD6 BCC
}
int B13_ABD8(){
A=NZ(191); // ABD8 LDA
Write(1456+X,A); // ABDA STA
Push(171);Push(223);return 41080; // ABDD JSR
}
int B13_ABE0(){
return 44105; // ABE0 JMP
}
int B13_ABE3(){
A=NZ(Read(1520+X)); // ABE3 LDA
Y=NZ(A); // ABE6 TAY
A=NZ(Read(44464+Y)); // ABE7 LDA
Write(1392+X,A); // ABEA STA
return 44316; // ABED JMP
}
int B13_ABF0(){
X=NZ(Read(31)); // ABF0 LDX
A=NZ(Read(32)); // ABF2 LDA
A=NZ(A|32); // ABF4 ORA
Write(32,A); // ABF6 STA
A=NZ(Read(26)); // ABF8 LDA
A=NZ(A&8); // ABFA AND
return Z?44073:44030; // ABFC BEQ
}
int B13_ABFE(){
A=NZ(Read(180)); // ABFE LDA
A=NZ(A&7); // AC00 AND
return !Z?44070:44036; // AC02 BNE
}
int B13_AC04(){
Write(1268+X,NZ(Read(1268+X) +1)); // AC04 INC
A=NZ(Read(1268+X)); // AC07 LDA
Compare(A,8); // AC0A CMP
return !C?44062:44046; // AC0C BCC
}
int B13_AC0E(){
A=NZ(Read(26)); // AC0E LDA
A=NZ(A&99); // AC10 AND
Write(26,A); // AC12 STA
Push(172);Push(22);return 44370; // AC14 JSR
}
int B13_AC17(){
A=NZ(2); // AC17 LDA
Write(1520+X,A); // AC19 STA
return !Z?44073:44062; // AC1C BNE
}
int B13_AC1E(){
A=NZ(Read(1392+X)); // AC1E LDA
A=NZ(A^7); // AC21 EOR
Write(1392+X,A); // AC23 STA
return 44070;
}
int B13_AC26(){
return 44316; // AC26 JMP
}
int B13_AC29(){
A=NZ(96); // AC29 LDA
Compare(A,Read(209)); // AC2B CMP
return !C?44096:44079; // AC2D BCC
}
int B13_AC2F(){
A=NZ(A&Read(26)); // AC2F AND
A=NZ(A|9); // AC31 ORA
Write(26,A); // AC33 STA
Push(172);Push(55);return 44370; // AC35 JSR
}
int B13_AC38(){
A=NZ(4); // AC38 LDA
Write(1268+X,A); // AC3A STA
return 43862; // AC3D JMP
}
int B13_AC40(){
Push(172);Push(66);return 48237; // AC40 JSR
}
int B13_AC43(){
A=NZ(Read(38)); // AC43 LDA
Compare(A,48); // AC45 CMP
return C?44123:44105; // AC47 BCS
}
int B13_AC49(){
Push(172);Push(75);return 44379; // AC49 JSR
}
int B13_AC4C(){
A=NZ(Read(212)); // AC4C LDA
C=true; // AC4E SEC
Add(Read(1424+X)^255); // AC4F SBC
A=NZ(A&128); // AC52 AND
A=LSR(A); // AC54 LSR
Write(1360+X,A); // AC55 STA
return 43825; // AC58 JMP
}
int B13_AC5B(){
A=NZ(Read(180)); // AC5B LDA
A=NZ(A&7); // AC5D AND
return !Z?44142:44129; // AC5F BNE
}
int B13_AC61(){
C=true; // AC61 SEC
Add(Read(1520+X)); // AC62 ADC
Compare(A,6); // AC65 CMP
return !C?44139:44137; // AC67 BCC
}
int B13_AC69(){
A=NZ(2); // AC69 LDA
return 44139;
}
int B13_AC6B(){
Write(1520+X,A); // AC6B STA
return 44142;
}
int B13_AC6E(){
A=NZ(2); // AC6E LDA
Write(34,A); // AC70 STA
A=NZ(0); // AC72 LDA
Write(35,A); // AC74 STA
Push(172);Push(120);return 47973; // AC76 JSR
}
int B13_AC79(){
A=NZ(Read(1424+X)); // AC79 LDA
Y=NZ(Read(32)); // AC7C LDY
return N?44166:44160; // AC7E BMI
}
int B13_AC80(){
Compare(A,187); // AC80 CMP
return !C?44190:44164; // AC82 BCC
}
int B13_AC84(){
return C?44170:44166; // AC84 BCS
}
int B13_AC86(){
Compare(A,60); // AC86 CMP
return C?44190:44170; // AC88 BCS
}
int B13_AC8A(){
Push(172);Push(140);return 41080; // AC8A JSR
}
int B13_AC8D(){
A=NZ(Read(212)); // AC8D LDA
A=LSR(A); // AC8F LSR
return !C?44184:44178; // AC90 BCC
}
int B13_AC92(){
Push(172);Push(148);return 44379; // AC92 JSR
}
int B13_AC95(){
return 44203; // AC95 JMP
}
int B13_AC98(){
Push(172);Push(154);return 44357; // AC98 JSR
}
int B13_AC9B(){
return 44316; // AC9B JMP
}
int B13_AC9E(){
A=NZ(Read(1520+X)); // AC9E LDA
Y=NZ(A); // ACA1 TAY
A=NZ(Read(44464+Y)); // ACA2 LDA
Write(1392+X,A); // ACA5 STA
return 44316; // ACA8 JMP
}
int B13_ACAB(){
X=NZ(Read(31)); // ACAB LDX
A=NZ(Read(180)); // ACAD LDA
A=LSR(A); // ACAF LSR
return !C?44296:44210; // ACB0 BCC
}
int B13_ACB2(){
Write(1520+X,NZ(Read(1520+X) +1)); // ACB2 INC
A=NZ(Read(1520+X)); // ACB5 LDA
Compare(A,18); // ACB8 CMP
return !Z?44296:44220; // ACBA BNE
}
int B13_ACBC(){
A=NZ(Read(1360+X)); // ACBC LDA
A=ASL(A); // ACBF ASL
return N?44234:44226; // ACC0 BMI
}
int B13_ACC2(){
A=NZ(Read(1424+X)); // ACC2 LDA
Add(4); // ACC5 ADC
return 44239; // ACC7 JMP
}
int B13_ACCA(){
A=NZ(Read(1424+X)); // ACCA LDA
Add(36^255); // ACCD SBC
return 44239;
}
int B13_ACCF(){
Write(1,A); // ACCF STA
A=NZ(Read(1456+X)); // ACD1 LDA
C=true; // ACD4 SEC
Add(48^255); // ACD5 SBC
Write(3,A); // ACD7 STA
A=NZ(0); // ACD9 LDA
Write(0,A); // ACDB STA
A=NZ(3); // ACDD LDA
Write(2,A); // ACDF STA
A=NZ(7); // ACE1 LDA
Push(172);Push(229);return 38928; // ACE3 JSR
}
int B13_ACE6(){
A=NZ(Read(4)); // ACE6 LDA
C=false; // ACE8 CLC
Add(7); // ACE9 ADC
X=NZ(A); // ACEB TAX
Write(33,X); // ACEC STX
A=NZ(Read(1360)); // ACEE LDA
A=NZ(A&64); // ACF1 AND
Write(1360+X,A); // ACF3 STA
A=NZ(4); // ACF6 LDA
Write(34,A); // ACF8 STA
A=NZ(0); // ACFA LDA
Write(35,A); // ACFC STA
Push(173);Push(0);return 48149; // ACFE JSR
}
int B13_AD01(){
X=NZ(Read(31)); // AD01 LDX
Write(33,X); // AD03 STX
A=NZ(Read(1520+X)); // AD05 LDA
return 44296;
}
int B13_AD08(){
A=NZ(Read(1520+X)); // AD08 LDA
Compare(A,30); // AD0B CMP
return !C?44309:44303; // AD0D BCC
}
int B13_AD0F(){
Push(173);Push(17);return 44357; // AD0F JSR
}
int B13_AD12(){
return 44016; // AD12 JMP
}
int B13_AD15(){
Y=NZ(A); // AD15 TAY
A=NZ(Read(44470+Y)); // AD16 LDA
Write(1392+X,A); // AD19 STA
return 44316;
}
int B13_AD1C(){
X=NZ(Read(31)); // AD1C LDX
A=NZ(Read(26)); // AD1E LDA
Write(1472+X,A); // AD20 STA
A=NZ(Read(1392+X)); // AD23 LDA
C=true; // AD26 SEC
Add(51^255); // AD27 SBC
Y=NZ(A); // AD29 TAY
A=NZ(Read(1360+X)); // AD2A LDA
A=ASL(A); // AD2D ASL
return N?44341:44336; // AD2E BMI
}
int B13_AD30(){
A=NZ(Read(44413+Y)); // AD30 LDA
return !Z?44344:44341; // AD33 BNE
}
int B13_AD35(){
A=NZ(Read(44430+Y)); // AD35 LDA
return 44344;
}
int B13_AD38(){
Write(34,A); // AD38 STA
A=NZ(Read(44447+Y)); // AD3A LDA
Write(35,A); // AD3D STA
Push(173);Push(65);return 48149; // AD3F JSR
}
int B13_AD42(){
return 33046; // AD42 JMP
}
int B13_AD45(){
A=NZ(59); // AD45 LDA
Write(1392+X,A); // AD47 STA
A=NZ(Read(26)); // AD4A LDA
A=NZ(A&96); // AD4C AND
A=NZ(A|10); // AD4E ORA
Write(26,A); // AD50 STA
return 44370;
}
int B13_AD52(){
A=NZ(0); // AD52 LDA
Write(1520+X,A); // AD54 STA
Write(1268+X,A); // AD57 STA
return 1+PopWord(); // AD5A RTS
}
int B13_AD5B(){
A=NZ(Read(26)); // AD5B LDA
A=NZ(A&96); // AD5D AND
A=NZ(A|11); // AD5F ORA
Write(26,A); // AD61 STA
return !Z?44370:44389; // AD63 BNE
}
int B13_AD65(){
throw -1; // AD65 ???
}
int B13_ADD4(){
Push(173);Push(214);return 41067; // ADD4 JSR
}
int B13_ADD7(){
A=NZ(159); // ADD7 LDA
Write(1504+X,A); // ADD9 STA
A=NZ(A&Read(1472+X)); // ADDC AND
Write(1472+X,A); // ADDF STA
A=NZ(Read(1472)); // ADE2 LDA
A=ASL(A); // ADE5 ASL
return !N?44523:44520; // ADE6 BPL
}
int B13_ADE8(){
return 44873; // ADE8 JMP
}
int B13_ADEB(){
A=NZ(Read(1392)); // ADEB LDA
Compare(A,55); // ADEE CMP
return !C?44553:44530; // ADF0 BCC
}
int B13_ADF2(){
Compare(A,64); // ADF2 CMP
return Z?44542:44534; // ADF4 BEQ
}
int B13_ADF6(){
Compare(A,65); // ADF6 CMP
return Z?44542:44538; // ADF8 BEQ
}
int B13_ADFA(){
Compare(A,58); // ADFA CMP
return C?44553:44542; // ADFC BCS
}
int B13_ADFE(){
A=NZ(3); // ADFE LDA
Write(1408+X,A); // AE00 STA
Push(174);Push(5);return 44370; // AE03 JSR
}
int B13_AE06(){
return 44678; // AE06 JMP
}
int B13_AE09(){
C=true; // AE09 SEC
Add(51^255); // AE0A SBC
Y=NZ(A); // AE0C TAY
A=NZ(0); // AE0D LDA
Write(1408+X,A); // AE0F STA
A=NZ(Read(44722+Y)); // AE12 LDA
Write(36,A); // AE15 STA
A=NZ(Read(1360)); // AE17 LDA
A=NZ(A&64); // AE1A AND
Compare(Y,10); // AE1C CPY
return !Z?44578:44576; // AE1E BNE
}
int B13_AE20(){
A=NZ(A^64); // AE20 EOR
return 44578;
}
int B13_AE22(){
Write(1360+X,A); // AE22 STA
A=ASL(A); // AE25 ASL
return !N?44593:44584; // AE26 BPL
}
int B13_AE28(){
A=NZ(Read(1424)); // AE28 LDA
C=true; // AE2B SEC
Add(Read(36)^255); // AE2C SBC
return 44599; // AE2E JMP
}
int B13_AE31(){
A=NZ(Read(1424)); // AE31 LDA
C=false; // AE34 CLC
Add(Read(36)); // AE35 ADC
return 44599;
}
int B13_AE37(){
Write(1424+X,A); // AE37 STA
A=NZ(Read(44739+Y)); // AE3A LDA
A=LSR(A); // AE3D LSR
Write(36,A); // AE3E STA
return !C?44618:44610; // AE40 BCC
}
int B13_AE42(){
A=NZ(Read(1456)); // AE42 LDA
Add(Read(36)^255); // AE45 SBC
return 44623; // AE47 JMP
}
int B13_AE4A(){
A=NZ(Read(1456)); // AE4A LDA
Add(Read(36)); // AE4D ADC
return 44623;
}
int B13_AE4F(){
Write(1456+X,A); // AE4F STA
A=NZ(Read(44756+Y)); // AE52 LDA
Compare(A,4); // AE55 CMP
return !C?44639:44633; // AE57 BCC
}
int B13_AE59(){
Write(1392+X,A); // AE59 STA
return 44678; // AE5C JMP
}
int B13_AE5F(){
Y=NZ(A); // AE5F TAY
A=NZ(Read(44813+Y)); // AE60 LDA
Write(38,A); // AE63 STA
A=NZ(Read(1520+X)); // AE65 LDA
Y=NZ(A); // AE68 TAY
A=NZ(Read(44773+Y)); // AE69 LDA
C=false; // AE6C CLC
Add(Read(38)); // AE6D ADC
Write(1392+X,A); // AE6F STA
A=NZ(Read(180)); // AE72 LDA
A=LSR(A); // AE74 LSR
return !C?44678:44663; // AE75 BCC
}
int B13_AE77(){
Write(1520+X,NZ(Read(1520+X) +1)); // AE77 INC
A=NZ(Read(1520+X)); // AE7A LDA
Compare(A,36); // AE7D CMP
return !C?44678:44673; // AE7F BCC
}
int B13_AE81(){
A=NZ(0); // AE81 LDA
Write(1520+X,A); // AE83 STA
return 44678;
}
int B13_AE86(){
A=NZ(Read(1392+X)); // AE86 LDA
C=true; // AE89 SEC
Add(68^255); // AE8A SBC
Y=NZ(A); // AE8C TAY
Compare(Y,3); // AE8D CPY
return !C?44700:44689; // AE8F BCC
}
int B13_AE91(){
A=NZ(8); // AE91 LDA
Write(34,A); // AE93 STA
A=NZ(0); // AE95 LDA
Write(35,A); // AE97 STA
return 44716; // AE99 JMP
}
int B13_AE9C(){
A=NZ(Read(1360+X)); // AE9C LDA
A=NZ(A&64); // AE9F AND
return Z?44709:44707; // AEA1 BEQ
}
int B13_AEA3(){
A=NZ(40); // AEA3 LDA
return 44709;
}
int B13_AEA5(){
Write(34,A); // AEA5 STA
A=NZ(Read(44817+Y)); // AEA7 LDA
Write(35,A); // AEAA STA
return 44716;
}
int B13_AEAC(){
Push(174);Push(174);return 48149; // AEAC JSR
}
int B13_AEAF(){
return 33046; // AEAF JMP
}
int B13_AF13(){
X=NZ(Read(31)); // AF13 LDX
Write(33,X); // AF15 STX
Y=NZ(0); // AF17 LDY
Write(35,Y); // AF19 STY
A=NZ(Read(1520+X)); // AF1B LDA
C=false; // AF1E CLC
Add(8); // AF1F ADC
Compare(A,32); // AF21 CMP
return !C?44839:44837; // AF23 BCC
}
int B13_AF25(){
A=NZ(32); // AF25 LDA
return 44839;
}
int B13_AF27(){
Write(1520+X,A); // AF27 STA
A=LSR(A); // AF2A LSR
A=LSR(A); // AF2B LSR
Y=NZ(A); // AF2C TAY
return !C?44848:44847; // AF2D BCC
}
int B13_AF2F(){
Y=NZ(Y +1); // AF2F INY
return 44848;
}
int B13_AF30(){
Write(34,Y); // AF30 STY
A=NZ(Read(1360+X)); // AF32 LDA
A=NZ(A&64); // AF35 AND
A=ASL(A); // AF37 ASL
A=NZ(A|32); // AF38 ORA
Write(32,A); // AF3A STA
Write(1504+X,A); // AF3C STA
Push(175);Push(65);return 47973; // AF3F JSR
}
int B13_AF42(){
Push(175);Push(68);return 48194; // AF42 JSR
}
int B13_AF45(){
A=NZ(Read(34)); // AF45 LDA
return Z?44881:44873; // AF47 BEQ
}
int B13_AF49(){
Write(16,X); // AF49 STX
Push(175);Push(77);return 51413; // AF4B JSR
}
int B13_AF4E(){
return 33046; // AF4E JMP
}
int B13_AF51(){
A=NZ(4); // AF51 LDA
Write(34,A); // AF53 STA
A=NZ(0); // AF55 LDA
Write(35,A); // AF57 STA
Push(175);Push(91);return 48149; // AF59 JSR
}
int B13_AF5C(){
return 33046; // AF5C JMP
}
int B13_AF5F(){
Push(175);Push(97);return 41067; // AF5F JSR
}
int B13_AF62(){
Push(175);Push(100);return 41113; // AF62 JSR
}
int B13_AF65(){
A=NZ(A&96); // AF65 AND
return Z?44917:44905; // AF67 BEQ
}
int B13_AF69(){
A=ASL(A); // AF69 ASL
return !N?44914:44908; // AF6A BPL
}
int B13_AF6C(){
Push(175);Push(110);return 47690; // AF6C JSR
}
int B13_AF6F(){
return 33046; // AF6F JMP
}
int B13_AF72(){
Push(175);Push(116);return 41110; // AF72 JSR
}
int B13_AF75(){
A=NZ(Read(26)); // AF75 LDA
A=NZ(A&3); // AF77 AND
return !Z?45013:44923; // AF79 BNE
}
int B13_AF7B(){
A=NZ(Read(180)); // AF7B LDA
A=NZ(A&31); // AF7D AND
return !Z?44975:44929; // AF7F BNE
}
int B13_AF81(){
Push(175);Push(131);return 48237; // AF81 JSR
}
int B13_AF84(){
A=NZ(Read(36)); // AF84 LDA
A=NZ(A|Read(37)); // AF86 ORA
return !Z?44964:44938; // AF88 BNE
}
int B13_AF8A(){
A=NZ(Read(38)); // AF8A LDA
return N?44964:44942; // AF8C BMI
}
int B13_AF8E(){
A=LSR(A); // AF8E LSR
A=LSR(A); // AF8F LSR
A=LSR(A); // AF90 LSR
A=LSR(A); // AF91 LSR
A=NZ(A&3); // AF92 AND
Write(38,A); // AF94 STA
A=NZ(Read(1520+X)); // AF96 LDA
A=NZ(A&252); // AF99 AND
A=NZ(A|Read(38)); // AF9B ORA
Write(1520+X,A); // AF9D STA
A=NZ(2); // AFA0 LDA
return !Z?44966:44964; // AFA2 BNE
}
int B13_AFA4(){
A=NZ(1); // AFA4 LDA
return 44966;
}
int B13_AFA6(){
A=NZ(A|Read(26)); // AFA6 ORA
Write(26,A); // AFA8 STA
A=NZ(32); // AFAA LDA
Write(1268+X,A); // AFAC STA
return 44975;
}
int B13_AFAF(){
A=NZ(Read(180)); // AFAF LDA
A=NZ(A&7); // AFB1 AND
return !Z?44998:44981; // AFB3 BNE
}
int B13_AFB5(){
Push(175);Push(183);return 47892; // AFB5 JSR
}
int B13_AFB8(){
A=NZ(Read(32)); // AFB8 LDA
A=LSR(A); // AFBA LSR
A=NZ(A&64); // AFBB AND
Write(1360+X,A); // AFBD STA
A=NZ(Read(26)); // AFC0 LDA
A=NZ(A^8); // AFC2 EOR
Write(26,A); // AFC4 STA
return 44998;
}
int B13_AFC6(){
A=NZ(Read(26)); // AFC6 LDA
A=LSR(A); // AFC8 LSR
A=LSR(A); // AFC9 LSR
A=LSR(A); // AFCA LSR
A=NZ(A&1); // AFCB AND
A=NZ(A^178); // AFCD EOR
Write(1392+X,A); // AFCF STA
return 45205; // AFD2 JMP
}
int B13_AFD5(){
A=NZ(Read(1360+X)); // AFD5 LDA
A=ASL(A); // AFD8 ASL
A=NZ(A&128); // AFD9 AND
Write(32,A); // AFDB STA
A=NZ(Read(26)); // AFDD LDA
A=NZ(A&4); // AFDF AND
return !Z?45062:45027; // AFE1 BNE
}
int B13_AFE3(){
A=NZ(64); // AFE3 LDA
A=NZ(A|Read(32)); // AFE5 ORA
Write(32,A); // AFE7 STA
A=NZ(Read(1268+X)); // AFE9 LDA
C=true; // AFEC SEC
Add(2^255); // AFED SBC
Write(1268+X,A); // AFEF STA
A=LSR(A); // AFF2 LSR
A=LSR(A); // AFF3 LSR
Y=NZ(A); // AFF4 TAY
return !C?45048:45047; // AFF5 BCC
}
int B13_AFF7(){
Y=NZ(Y +1); // AFF7 INY
return 45048;
}
int B13_AFF8(){
Write(35,Y); // AFF8 STY
A=NZ(Y); // AFFA TYA
return !Z?45059:45053; // AFFB BNE
}
int B13_AFFD(){
A=NZ(Read(26)); // AFFD LDA
A=NZ(A^4); // AFFF EOR
Write(26,A); // B001 STA
return 45059;
}
int B13_B003(){
return 45089; // B003 JMP
}
int B13_B006(){
A=NZ(Read(1268+X)); // B006 LDA
C=false; // B009 CLC
Add(2); // B00A ADC
Write(1268+X,A); // B00C STA
A=LSR(A); // B00F LSR
A=LSR(A); // B010 LSR
Y=NZ(A); // B011 TAY
return !C?45077:45076; // B012 BCC
}
int B13_B014(){
Y=NZ(Y +1); // B014 INY
return 45077;
}
int B13_B015(){
Compare(Y,5); // B015 CPY
return !C?45087:45081; // B017 BCC
}
int B13_B019(){
A=NZ(4); // B019 LDA
Write(1268+X,A); // B01B STA
Y=NZ(A); // B01E TAY
return 45087;
}
int B13_B01F(){
Write(35,Y); // B01F STY
return 45089;
}
int B13_B021(){
A=NZ(Read(1520+X)); // B021 LDA
A=NZ(A&3); // B024 AND
Write(34,A); // B026 STA
A=NZ(48); // B028 LDA
A=NZ(A|Read(32)); // B02A ORA
Write(32,A); // B02C STA
Push(176);Push(48);return 47973; // B02E JSR
}
int B13_B031(){
Bit(Read(32)); // B031 BIT
return V?45200:45109; // B033 BVS
}
int B13_B035(){
A=NZ(Read(136)); // B035 LDA
A=LSR(A); // B037 LSR
C=true; // B038 SEC
Add(7^255); // B039 SBC
Y=NZ(A); // B03B TAY
A=NZ(Read(1456+X)); // B03C LDA
Compare(A,Read(45249+Y)); // B03F CMP
return !C?45200:45124; // B042 BCC
}
int B13_B044(){
A=NZ(32); // B044 LDA
Write(35,A); // B046 STA
A=NZ(16); // B048 LDA
Write(34,A); // B04A STA
Push(176);Push(78);return 48067; // B04C JSR
}
int B13_B04F(){
X=NZ(Read(31)); // B04F LDX
A=NZ(Read(15)); // B051 LDA
return N?45156:45141; // B053 BMI
}
int B13_B055(){
A=NZ(Read(32)); // B055 LDA
A=NZ(A^128); // B057 EOR
Write(32,A); // B059 STA
Push(176);Push(93);return 48067; // B05B JSR
}
int B13_B05E(){
X=NZ(Read(31)); // B05E LDX
A=NZ(Read(15)); // B060 LDA
return !N?45200:45156; // B062 BPL
}
int B13_B064(){
A=NZ(Read(1456+X)); // B064 LDA
A=NZ(A&15); // B067 AND
Compare(A,5); // B069 CMP
return !C?45173:45165; // B06B BCC
}
int B13_B06D(){
A=NZ(Read(1456+X)); // B06D LDA
Add(5^255); // B070 SBC
return 45176; // B072 JMP
}
int B13_B075(){
A=NZ(Read(1456+X)); // B075 LDA
return 45176;
}
int B13_B078(){
A=NZ(A|15); // B078 ORA
Compare(A,240); // B07A CMP
return !C?45187:45182; // B07C BCC
}
int B13_B07E(){
Write(1440+X,NZ(Read(1440+X) -1)); // B07E DEC
Add(15^255); // B081 SBC
return 45187;
}
int B13_B083(){
Write(1456+X,A); // B083 STA
A=NZ(Read(26)); // B086 LDA
A=NZ(A&248); // B088 AND
Write(26,A); // B08A STA
A=NZ(178); // B08C LDA
return !Z?45202:45200; // B08E BNE
}
int B13_B090(){
A=NZ(180); // B090 LDA
return 45202;
}
int B13_B092(){
Write(1392+X,A); // B092 STA
return 45205;
}
int B13_B095(){
A=NZ(Read(26)); // B095 LDA
Write(1472+X,A); // B097 STA
A=NZ(Read(1392+X)); // B09A LDA
C=true; // B09D SEC
Add(178^255); // B09E SBC
Y=NZ(A); // B0A0 TAY
A=NZ(Read(1360+X)); // B0A1 LDA
A=ASL(A); // B0A4 ASL
return N?45227:45223; // B0A5 BMI
}
int B13_B0A7(){
A=NZ(16); // B0A7 LDA
return !Z?45230:45227; // B0A9 BNE
}
int B13_B0AB(){
A=NZ(Read(45243+Y)); // B0AB LDA
return 45230;
}
int B13_B0AE(){
Write(34,A); // B0AE STA
A=NZ(Read(45246+Y)); // B0B0 LDA
Write(35,A); // B0B3 STA
Push(176);Push(183);return 48149; // B0B5 JSR
}
int B13_B0B8(){
return 33046; // B0B8 JMP
}
int B13_B0C6(){
Push(176);Push(200);return 41067; // B0C6 JSR
}
int B13_B0C9(){
Push(176);Push(203);return 41113; // B0C9 JSR
}
int B13_B0CC(){
A=NZ(A&96); // B0CC AND
return Z?45276:45264; // B0CE BEQ
}
int B13_B0D0(){
A=ASL(A); // B0D0 ASL
return !N?45273:45267; // B0D1 BPL
}
int B13_B0D3(){
Push(176);Push(213);return 47690; // B0D3 JSR
}
int B13_B0D6(){
return 33046; // B0D6 JMP
}
int B13_B0D9(){
Push(176);Push(219);return 41110; // B0D9 JSR
}
int B13_B0DC(){
A=NZ(Read(26)); // B0DC LDA
A=LSR(A); // B0DE LSR
A=NZ(A&1); // B0DF AND
return !Z?45393:45283; // B0E1 BNE
}
int B13_B0E3(){
Write(35,A); // B0E3 STA
A=ROR(A); // B0E5 ROR
Write(32,A); // B0E6 STA
A=NZ(Read(1360+X)); // B0E8 LDA
A=NZ(A&64); // B0EB AND
A=ASL(A); // B0ED ASL
A=NZ(A^Read(32)); // B0EE EOR
A=NZ(A|32); // B0F0 ORA
Write(32,A); // B0F2 STA
A=NZ(Read(180)); // B0F4 LDA
A=LSR(A); // B0F6 LSR
A=NZ(0); // B0F7 LDA
A=ROL(A); // B0F9 ROL
Write(34,A); // B0FA STA
Push(176);Push(254);return 47973; // B0FC JSR
}
int B13_B0FF(){
A=NZ(Read(180)); // B0FF LDA
A=NZ(A&7); // B101 AND
return !Z?45325:45317; // B103 BNE
}
int B13_B105(){
A=NZ(Read(1392+X)); // B105 LDA
A=NZ(A^3); // B108 EOR
Write(1392+X,A); // B10A STA
return 45325;
}
int B13_B10D(){
A=NZ(Read(1360+X)); // B10D LDA
A=ASL(A); // B110 ASL
return N?45341:45331; // B111 BMI
}
int B13_B113(){
A=NZ(26); // B113 LDA
Y=NZ(Read(32)); // B115 LDY
return N?45349:45337; // B117 BMI
}
int B13_B119(){
A=NZ(12); // B119 LDA
return !Z?45349:45341; // B11B BNE
}
int B13_B11D(){
A=NZ(15); // B11D LDA
Y=NZ(Read(32)); // B11F LDY
return N?45349:45347; // B121 BMI
}
int B13_B123(){
A=NZ(23); // B123 LDA
return 45349;
}
int B13_B125(){
Write(34,A); // B125 STA
A=NZ(31); // B127 LDA
Write(35,A); // B129 STA
Push(177);Push(45);return 48067; // B12B JSR
}
int B13_B12E(){
A=NZ(Read(15)); // B12E LDA
return !N?45377:45362; // B130 BPL
}
int B13_B132(){
A=NZ(28); // B132 LDA
Write(34,A); // B134 STA
A=NZ(0); // B136 LDA
Write(35,A); // B138 STA
Push(177);Push(60);return 48067; // B13A JSR
}
int B13_B13D(){
A=NZ(Read(15)); // B13D LDA
return !N?45390:45377; // B13F BPL
}
int B13_B141(){
A=NZ(Read(26)); // B141 LDA
A=NZ(A^3); // B143 EOR
Write(26,A); // B145 STA
X=NZ(Read(31)); // B147 LDX
A=NZ(0); // B149 LDA
Write(1520+X,A); // B14B STA
return 45390;
}
int B13_B14E(){
return 45545; // B14E JMP
}
int B13_B151(){
A=NZ(Read(1520+X)); // B151 LDA
return !Z?45407:45398; // B154 BNE
}
int B13_B156(){
A=NZ(Read(180)); // B156 LDA
A=NZ(A&31); // B158 AND
return Z?45407:45404; // B15A BEQ
}
int B13_B15C(){
return 45535; // B15C JMP
}
int B13_B15F(){
Write(1520+X,NZ(Read(1520+X) +1)); // B15F INC
A=NZ(Read(1520+X)); // B162 LDA
Compare(A,3); // B165 CMP
return !Z?45514:45417; // B167 BNE
}
int B13_B169(){
Push(177);Push(107);return 41089; // B169 JSR
}
int B13_B16C(){
A=NZ(Read(1360+X)); // B16C LDA
A=ASL(A); // B16F ASL
return !N?45438:45426; // B170 BPL
}
int B13_B172(){
A=NZ(Read(1)); // B172 LDA
C=true; // B174 SEC
Add(28^255); // B175 SBC
return C?45447:45433; // B177 BCS
}
int B13_B179(){
Write(0,NZ(Read(0) -1)); // B179 DEC
return 45447; // B17B JMP
}
int B13_B17E(){
A=NZ(Read(1)); // B17E LDA
C=false; // B180 CLC
Add(28); // B181 ADC
return !C?45447:45445; // B183 BCC
}
int B13_B185(){
Write(0,NZ(Read(0) +1)); // B185 INC
return 45447;
}
int B13_B187(){
Write(1,A); // B187 STA
A=NZ(8); // B189 LDA
Push(177);Push(141);return 38928; // B18B JSR
}
int B13_B18E(){
A=NZ(Read(4)); // B18E LDA
return N?45510:45458; // B190 BMI
}
int B13_B192(){
C=false; // B192 CLC
Add(7); // B193 ADC
Y=NZ(A); // B195 TAY
Write(33,Y); // B196 STY
Push(177);Push(154);return 48194; // B198 JSR
}
int B13_B19B(){
A=NZ(Read(34)); // B19B LDA
return !Z?45476:45471; // B19D BNE
}
int B13_B19F(){
A=NZ(5); // B19F LDA
Push(177);Push(163);return 51392; // B1A1 JSR
}
int B13_B1A4(){
X=NZ(Read(31)); // B1A4 LDX
Y=NZ(Read(33)); // B1A6 LDY
A=NZ(Read(1360+X)); // B1A8 LDA
A=NZ(A&252); // B1AB AND
Write(1360+Y,A); // B1AD STA
A=ASL(A); // B1B0 ASL
A=ASL(A); // B1B1 ASL
A=NZ(5); // B1B2 LDA
return !C?45496:45494; // B1B4 BCC
}
int B13_B1B6(){
A=NZ(11); // B1B6 LDA
return 45496;
}
int B13_B1B8(){
Write(1520+Y,A); // B1B8 STA
A=NZ(0); // B1BB LDA
Write(35,A); // B1BD STA
A=NZ(8); // B1BF LDA
Write(34,A); // B1C1 STA
Push(177);Push(197);return 48149; // B1C3 JSR
}
int B13_B1C6(){
X=NZ(Read(31)); // B1C6 LDX
Write(33,X); // B1C8 STX
return 45514;
}
int B13_B1CA(){
A=NZ(Read(1520+X)); // B1CA LDA
Y=NZ(A); // B1CD TAY
Compare(Y,5); // B1CE CPY
return !C?45535:45522; // B1D0 BCC
}
int B13_B1D2(){
A=NZ(Read(26)); // B1D2 LDA
A=NZ(A^2); // B1D4 EOR
Write(26,A); // B1D6 STA
A=NZ(173); // B1D8 LDA
Write(1392+X,A); // B1DA STA
return !Z?45545:45535; // B1DD BNE
}
int B13_B1DF(){
A=NZ(Read(1520+X)); // B1DF LDA
Y=NZ(A); // B1E2 TAY
A=NZ(Read(45584+Y)); // B1E3 LDA
Write(1392+X,A); // B1E6 STA
return 45545;
}
int B13_B1E9(){
X=NZ(Read(31)); // B1E9 LDX
A=NZ(Read(26)); // B1EB LDA
Write(1472+X,A); // B1ED STA
A=NZ(Read(1392+X)); // B1F0 LDA
C=true; // B1F3 SEC
Add(173^255); // B1F4 SBC
Y=NZ(A); // B1F6 TAY
A=NZ(Read(1360+X)); // B1F7 LDA
A=ASL(A); // B1FA ASL
return N?45569:45565; // B1FB BMI
}
int B13_B1FD(){
A=NZ(28); // B1FD LDA
return !Z?45572:45569; // B1FF BNE
}
int B13_B201(){
A=NZ(Read(45594+Y)); // B201 LDA
return 45572;
}
int B13_B204(){
Write(34,A); // B204 STA
A=NZ(21); // B206 LDA
Write(35,A); // B208 STA
Push(178);Push(12);return 48149; // B20A JSR
}
int B13_B20D(){
return 33046; // B20D JMP
}
int B13_B21E(){
Push(178);Push(32);return 41067; // B21E JSR
}
int B13_B221(){
Push(178);Push(35);return 41113; // B221 JSR
}
int B13_B224(){
A=NZ(A&96); // B224 AND
return Z?45620:45608; // B226 BEQ
}
int B13_B228(){
A=ASL(A); // B228 ASL
return !N?45617:45611; // B229 BPL
}
int B13_B22B(){
Push(178);Push(45);return 47690; // B22B JSR
}
int B13_B22E(){
return 33046; // B22E JMP
}
int B13_B231(){
Push(178);Push(51);return 41110; // B231 JSR
}
int B13_B234(){
A=NZ(Read(26)); // B234 LDA
A=NZ(A&2); // B236 AND
return !Z?45670:45626; // B238 BNE
}
int B13_B23A(){
Push(178);Push(60);return 48237; // B23A JSR
}
int B13_B23D(){
A=NZ(Read(37)); // B23D LDA
return !Z?45645:45633; // B23F BNE
}
int B13_B241(){
A=NZ(Read(39)); // B241 LDA
Compare(A,16); // B243 CMP
return C?45645:45639; // B245 BCS
}
int B13_B247(){
A=NZ(Read(26)); // B247 LDA
A=NZ(A|2); // B249 ORA
Write(26,A); // B24B STA
return 45645;
}
int B13_B24D(){
A=NZ(Read(180)); // B24D LDA
A=NZ(A&3); // B24F AND
return !Z?45657:45651; // B251 BNE
}
int B13_B253(){
A=NZ(Read(26)); // B253 LDA
A=NZ(A^1); // B255 EOR
Write(26,A); // B257 STA
return 45657;
}
int B13_B259(){
A=NZ(Read(26)); // B259 LDA
A=NZ(A&1); // B25B AND
C=false; // B25D CLC
Add(181); // B25E ADC
Write(1392+X,A); // B260 STA
return 45738; // B263 JMP
}
int B13_B266(){
A=NZ(Read(26)); // B266 LDA
A=NZ(A&4); // B268 AND
return !Z?45680:45676; // B26A BNE
}
int B13_B26C(){
Y=NZ(32); // B26C LDY
return !Z?45682:45680; // B26E BNE
}
int B13_B270(){
Y=NZ(160); // B270 LDY
return 45682;
}
int B13_B272(){
Write(32,Y); // B272 STY
A=NZ(Read(180)); // B274 LDA
A=LSR(A); // B276 LSR
A=NZ(0); // B277 LDA
Write(35,A); // B279 STA
Add(1); // B27B ADC
Write(34,A); // B27D STA
Push(178);Push(129);return 47973; // B27F JSR
}
int B13_B282(){
A=NZ(17); // B282 LDA
Write(34,A); // B284 STA
Push(178);Push(136);return 48067; // B286 JSR
}
int B13_B289(){
X=NZ(Read(31)); // B289 LDX
A=NZ(Read(15)); // B28B LDA
return !N?45717:45711; // B28D BPL
}
int B13_B28F(){
A=NZ(Read(26)); // B28F LDA
A=NZ(A^4); // B291 EOR
Write(26,A); // B293 STA
return 45717;
}
int B13_B295(){
A=NZ(Read(180)); // B295 LDA
A=LSR(A); // B297 LSR
return !C?45728:45722; // B298 BCC
}
int B13_B29A(){
A=NZ(Read(26)); // B29A LDA
A=NZ(A^1); // B29C EOR
Write(26,A); // B29E STA
return 45728;
}
int B13_B2A0(){
A=NZ(Read(26)); // B2A0 LDA
A=NZ(A&1); // B2A2 AND
C=false; // B2A4 CLC
Add(183); // B2A5 ADC
Write(1392+X,A); // B2A7 STA
return 45738;
}
int B13_B2AA(){
A=NZ(Read(26)); // B2AA LDA
Write(1472+X,A); // B2AC STA
A=NZ(16); // B2AF LDA
Write(34,A); // B2B1 STA
Write(35,A); // B2B3 STA
Push(178);Push(183);return 48149; // B2B5 JSR
}
int B13_B2B8(){
return 33046; // B2B8 JMP
}
int B13_B2BB(){
Push(178);Push(189);return 41067; // B2BB JSR
}
int B13_B2BE(){
Push(178);Push(192);return 41113; // B2BE JSR
}
int B13_B2C1(){
Write(26,A); // B2C1 STA
A=NZ(A&16); // B2C3 AND
return !Z?45890:45767; // B2C5 BNE
}
int B13_B2C7(){
Write(1376+X,NZ(Read(1376+X) +1)); // B2C7 INC
A=NZ(Read(1376+X)); // B2CA LDA
A=NZ(A&63); // B2CD AND
return !Z?45868:45777; // B2CF BNE
}
int B13_B2D1(){
Write(1376+X,A); // B2D1 STA
Write(1520+X,A); // B2D4 STA
Write(26,NZ(Read(26) +1)); // B2D7 INC
A=NZ(Read(26)); // B2D9 LDA
A=NZ(A&7); // B2DB AND
Compare(A,7); // B2DD CMP
return !Z?45801:45793; // B2DF BNE
}
int B13_B2E1(){
A=NZ(Read(26)); // B2E1 LDA
A=NZ(A&248); // B2E3 AND
Write(26,A); // B2E5 STA
A=NZ(0); // B2E7 LDA
return 45801;
}
int B13_B2E9(){
Y=NZ(A); // B2E9 TAY
A=NZ(Read(45987+Y)); // B2EA LDA
return Z?45868:45807; // B2ED BEQ
}
int B13_B2EF(){
Push(178);Push(241);return 48194; // B2EF JSR
}
int B13_B2F2(){
A=NZ(Read(34)); // B2F2 LDA
return !Z?45819:45814; // B2F4 BNE
}
int B13_B2F6(){
A=NZ(28); // B2F6 LDA
Push(178);Push(250);return 51392; // B2F8 JSR
}
int B13_B2FB(){
A=NZ(Read(26)); // B2FB LDA
A=NZ(A|16); // B2FD ORA
A=NZ(A&159); // B2FF AND
Write(26,A); // B301 STA
A=NZ(A&8); // B303 AND
return Z?45854:45831; // B305 BEQ
}
int B13_B307(){
A=NZ(Read(1360+X)); // B307 LDA
A=ASL(A); // B30A ASL
return !N?45854:45837; // B30B BPL
}
int B13_B30D(){
A=NZ(Read(1424+X)); // B30D LDA
C=true; // B310 SEC
Add(40^255); // B311 SBC
Write(1424+X,A); // B313 STA
return C?45868:45848; // B316 BCS
}
int B13_B318(){
Write(1408+X,NZ(Read(1408+X) -1)); // B318 DEC
return 45868; // B31B JMP
}
int B13_B31E(){
A=NZ(Read(1424+X)); // B31E LDA
C=false; // B321 CLC
Add(40); // B322 ADC
Write(1424+X,A); // B324 STA
return !C?45868:45865; // B327 BCC
}
int B13_B329(){
Write(1408+X,NZ(Read(1408+X) +1)); // B329 INC
return 45868;
}
int B13_B32C(){
A=NZ(163); // B32C LDA
Write(1392+X,A); // B32E STA
A=NZ(1); // B331 LDA
Write(34,A); // B333 STA
Write(35,A); // B335 STA
Push(179);Push(57);return 48149; // B337 JSR
}
int B13_B33A(){
A=NZ(Read(26)); // B33A LDA
Write(1472+X,A); // B33C STA
return 33046; // B33F JMP
}
int B13_B342(){
A=NZ(Read(1520+X)); // B342 LDA
Y=NZ(A); // B345 TAY
A=NZ(Read(26)); // B346 LDA
A=NZ(A&159); // B348 AND
Write(26,A); // B34A STA
A=NZ(A&8); // B34C AND
return !Z?45909:45904; // B34E BNE
}
int B13_B350(){
A=NZ(Read(45993+Y)); // B350 LDA
return !Z?45912:45909; // B353 BNE
}
int B13_B355(){
A=NZ(Read(46011+Y)); // B355 LDA
return 45912;
}
int B13_B358(){
Write(1392+X,A); // B358 STA
A=NZ(0); // B35B LDA
Write(34,A); // B35D STA
Write(35,A); // B35F STA
Push(179);Push(99);return 48149; // B361 JSR
}
int B13_B364(){
Write(1520+X,NZ(Read(1520+X) +1)); // B364 INC
A=NZ(Read(1520+X)); // B367 LDA
Compare(A,18); // B36A CMP
return !Z?45979:45934; // B36C BNE
}
int B13_B36E(){
A=NZ(Read(26)); // B36E LDA
A=NZ(A&239); // B370 AND
A=NZ(A|32); // B372 ORA
Write(26,A); // B374 STA
A=NZ(Read(1360+X)); // B376 LDA
A=ASL(A); // B379 ASL
return N?45965:45948; // B37A BMI
}
int B13_B37C(){
A=NZ(Read(1424+X)); // B37C LDA
C=true; // B37F SEC
Add(40^255); // B380 SBC
Write(1424+X,A); // B382 STA
return C?45979:45959; // B385 BCS
}
int B13_B387(){
Write(1408+X,NZ(Read(1408+X) -1)); // B387 DEC
return 45979; // B38A JMP
}
int B13_B38D(){
A=NZ(Read(1424+X)); // B38D LDA
C=false; // B390 CLC
Add(40); // B391 ADC
Write(1424+X,A); // B393 STA
return !C?45979:45976; // B396 BCC
}
int B13_B398(){
Write(1408+X,NZ(Read(1408+X) +1)); // B398 INC
return 45979;
}
int B13_B39B(){
A=NZ(Read(26)); // B39B LDA
Write(1472+X,A); // B39D STA
return 33046; // B3A0 JMP
}
int B13_B3CD(){
A=NZ(80); // B3CD LDA
Write(197,A); // B3CF STA
Push(179);Push(211);return 41067; // B3D1 JSR
}
int B13_B3D4(){
Push(179);Push(214);return 41113; // B3D4 JSR
}
int B13_B3D7(){
A=NZ(A&96); // B3D7 AND
return Z?46079:46043; // B3D9 BEQ
}
int B13_B3DB(){
A=ASL(A); // B3DB ASL
return !N?46076:46046; // B3DC BPL
}
int B13_B3DE(){
X=NZ(Read(31)); // B3DE LDX
Write(16,X); // B3E0 STX
A=NZ(Read(1474+X)); // B3E2 LDA
A=NZ(A|64); // B3E5 ORA
Write(1474+X,A); // B3E7 STA
A=NZ(39); // B3EA LDA
Write(1344+X,A); // B3EC STA
A=NZ(0); // B3EF LDA
Write(1520+X,A); // B3F1 STA
A=NZ(4); // B3F4 LDA
Push(179);Push(248);return 51392; // B3F6 JSR
}
int B13_B3F9(){
return 33046; // B3F9 JMP
}
int B13_B3FC(){
Push(179);Push(254);return 41110; // B3FC JSR
}
int B13_B3FF(){
A=NZ(Read(1268+X)); // B3FF LDA
A=NZ(A&3); // B402 AND
Push(180);Push(6);return 50568; // B404 JSR
}
int B13_B40F(){
X=NZ(Read(31)); // B40F LDX
A=NZ(Read(164)); // B411 LDA
A=NZ(A&3); // B413 AND
Compare(A,3); // B415 CMP
return Z?46128:46105; // B417 BEQ
}
int B13_B419(){
A=NZ(32); // B419 LDA
Write(1504+X,A); // B41B STA
A=NZ(Read(1268+X)); // B41E LDA
A=NZ(A&236); // B421 AND
A=NZ(A|17); // B423 ORA
Write(1268+X,A); // B425 STA
A=NZ(96); // B428 LDA
Write(1520+X,A); // B42A STA
return 46449; // B42D JMP
}
int B13_B430(){
A=NZ(Read(26)); // B430 LDA
A=NZ(A&15); // B432 AND
Y=NZ(A); // B434 TAY
Write(36,Y); // B435 STY
A=NZ(Read(46888+Y)); // B437 LDA
Write(32,A); // B43A STA
A=NZ(Read(1268+X)); // B43C LDA
A=NZ(A&3); // B43F AND
return Z?46151:46147; // B441 BEQ
}
int B13_B443(){
A=NZ(4); // B443 LDA
return !Z?46153:46151; // B445 BNE
}
int B13_B447(){
A=NZ(1); // B447 LDA
return 46153;
}
int B13_B449(){
Write(34,A); // B449 STA
Write(35,A); // B44B STA
Push(180);Push(79);return 47973; // B44D JSR
}
int B13_B450(){
Y=NZ(Read(36)); // B450 LDY
A=NZ(Read(46898+Y)); // B452 LDA
return !Z?46275:46167; // B455 BNE
}
int B13_B457(){
A=NZ(Read(32)); // B457 LDA
A=NZ(A&16); // B459 AND
return !Z?46179:46173; // B45B BNE
}
int B13_B45D(){
Write(35,A); // B45D STA
A=NZ(17); // B45F LDA
return !Z?46185:46179; // B461 BNE
}
int B13_B463(){
A=NZ(17); // B463 LDA
Write(35,A); // B465 STA
A=NZ(0); // B467 LDA
return 46185;
}
int B13_B469(){
Write(34,A); // B469 STA
Push(180);Push(109);return 48067; // B46B JSR
}
int B13_B46E(){
X=NZ(Read(31)); // B46E LDX
A=NZ(Read(15)); // B470 LDA
return !N?46272:46196; // B472 BPL
}
int B13_B474(){
Write(26,NZ(Read(26) +1)); // B474 INC
A=NZ(Read(26)); // B476 LDA
A=NZ(A&239); // B478 AND
Write(26,A); // B47A STA
A=NZ(A&15); // B47C AND
Compare(A,10); // B47E CMP
return !C?46216:46210; // B480 BCC
}
int B13_B482(){
A=NZ(Read(26)); // B482 LDA
A=NZ(A&240); // B484 AND
Write(26,A); // B486 STA
return 46216;
}
int B13_B488(){
X=NZ(Read(31)); // B488 LDX
A=NZ(Read(1456+X)); // B48A LDA
A=NZ(A&15); // B48D AND
Compare(A,8); // B48F CMP
return !C?46237:46227; // B491 BCC
}
int B13_B493(){
A=NZ(Read(1456+X)); // B493 LDA
Add(15); // B496 ADC
A=NZ(A&240); // B498 AND
return 46242; // B49A JMP
}
int B13_B49D(){
A=NZ(Read(1456+X)); // B49D LDA
A=NZ(A&240); // B4A0 AND
return 46242;
}
int B13_B4A2(){
Write(1456+X,A); // B4A2 STA
A=NZ(Read(1424+X)); // B4A5 LDA
A=NZ(A&15); // B4A8 AND
Compare(A,8); // B4AA CMP
return !C?46264:46254; // B4AC BCC
}
int B13_B4AE(){
A=NZ(Read(1424+X)); // B4AE LDA
Add(15); // B4B1 ADC
A=NZ(A&240); // B4B3 AND
return 46269; // B4B5 JMP
}
int B13_B4B8(){
A=NZ(Read(1424+X)); // B4B8 LDA
A=NZ(A&248); // B4BB AND
return 46269;
}
int B13_B4BD(){
Write(1424+X,A); // B4BD STA
return 46272;
}
int B13_B4C0(){
return 46333; // B4C0 JMP
}
int B13_B4C3(){
Y=NZ(A); // B4C3 TAY
A=NZ(Read(46907+Y)); // B4C4 LDA
Write(32,A); // B4C7 STA
A=NZ(Read(46915+Y)); // B4C9 LDA
Write(34,A); // B4CC STA
A=NZ(Read(46919+Y)); // B4CE LDA
Write(35,A); // B4D1 STA
A=NZ(Read(26)); // B4D3 LDA
A=NZ(A&16); // B4D5 AND
return !Z?46302:46297; // B4D7 BNE
}
int B13_B4D9(){
A=NZ(Read(46911+Y)); // B4D9 LDA
Write(32,A); // B4DC STA
return 46302;
}
int B13_B4DE(){
Push(180);Push(224);return 48067; // B4DE JSR
}
int B13_B4E1(){
X=NZ(Read(31)); // B4E1 LDX
A=NZ(Read(26)); // B4E3 LDA
A=NZ(A&16); // B4E5 AND
return !Z?46326:46313; // B4E7 BNE
}
int B13_B4E9(){
A=NZ(Read(15)); // B4E9 LDA
return N?46333:46317; // B4EB BMI
}
int B13_B4ED(){
A=NZ(Read(26)); // B4ED LDA
A=NZ(A^16); // B4EF EOR
Write(26,A); // B4F1 STA
return 46333; // B4F3 JMP
}
int B13_B4F6(){
A=NZ(Read(15)); // B4F6 LDA
return N?46333:46330; // B4F8 BMI
}
int B13_B4FA(){
return 46196; // B4FA JMP
}
int B13_B4FD(){
A=NZ(Read(1268+X)); // B4FD LDA
A=NZ(A&3); // B500 AND
return !Z?46406:46340; // B502 BNE
}
int B13_B504(){
A=NZ(Read(1268+X)); // B504 LDA
A=NZ(A&16); // B507 AND
return Z?46406:46347; // B509 BEQ
}
int B13_B50B(){
A=NZ(Read(1520+X)); // B50B LDA
A=NZ(A&15); // B50E AND
Y=NZ(A); // B510 TAY
A=NZ(Read(46945+Y)); // B511 LDA
Write(1392+X,A); // B514 STA
A=NZ(Read(180)); // B517 LDA
A=NZ(A&3); // B519 AND
return !Z?46403:46365; // B51B BNE
}
int B13_B51D(){
Write(1520+X,NZ(Read(1520+X) +1)); // B51D INC
A=NZ(Read(1520+X)); // B520 LDA
Compare(A,7); // B523 CMP
return !C?46391:46375; // B525 BCC
}
int B13_B527(){
A=NZ(0); // B527 LDA
Write(1520+X,A); // B529 STA
A=NZ(Read(1268+X)); // B52C LDA
A=NZ(A&239); // B52F AND
Write(1268+X,A); // B531 STA
return 46406; // B534 JMP
}
int B13_B537(){
Compare(A,4); // B537 CMP
return !Z?46403:46395; // B539 BNE
}
int B13_B53B(){
A=NZ(20); // B53B LDA
Push(181);Push(63);return 51392; // B53D JSR
}
int B13_B540(){
Push(181);Push(66);return 46683; // B540 JSR
}
int B13_B543(){
return 46665; // B543 JMP
}
int B13_B546(){
A=NZ(Read(1268+X)); // B546 LDA
A=NZ(A&19); // B549 AND
return !Z?46441:46413; // B54B BNE
}
int B13_B54D(){
A=NZ(Read(180)); // B54D LDA
A=NZ(A&63); // B54F AND
return !Z?46441:46419; // B551 BNE
}
int B13_B553(){
Push(181);Push(85);return 48237; // B553 JSR
}
int B13_B556(){
A=NZ(Read(39)); // B556 LDA
Compare(A,32); // B558 CMP
return C?46441:46428; // B55A BCS
}
int B13_B55C(){
A=NZ(Read(1268+X)); // B55C LDA
A=NZ(A|16); // B55F ORA
Write(1268+X,A); // B561 STA
A=NZ(0); // B564 LDA
Write(1520+X,A); // B566 STA
return 46441;
}
int B13_B569(){
A=NZ(104); // B569 LDA
Write(1392+X,A); // B56B STA
return 46665; // B56E JMP
}
int B13_B571(){
X=NZ(Read(31)); // B571 LDX
A=NZ(Read(26)); // B573 LDA
A=NZ(A|32); // B575 ORA
Write(26,A); // B577 STA
A=NZ(Read(1360+X)); // B579 LDA
A=NZ(A&252); // B57C AND
Write(1360+X,A); // B57E STA
A=NZ(16); // B581 LDA
Write(1504+X,A); // B583 STA
A=NZ(Read(26)); // B586 LDA
A=NZ(A&15); // B588 AND
Compare(A,1); // B58A CMP
return !Z?46489:46478; // B58C BNE
}
int B13_B58E(){
A=NZ(Read(1268+X)); // B58E LDA
A=NZ(A&239); // B591 AND
Write(1268+X,A); // B593 STA
return 46441; // B596 JMP
}
int B13_B599(){
A=NZ(Read(1520+X)); // B599 LDA
A=NZ(A|96); // B59C ORA
Write(1520+X,A); // B59E STA
return 46128; // B5A1 JMP
}
int B13_B649(){
A=NZ(Read(26)); // B649 LDA
Write(1472+X,A); // B64B STA
X=NZ(15); // B64E LDX
Write(34,X); // B650 STX
X=NZ(X +1); // B652 INX
Write(35,X); // B653 STX
Push(182);Push(87);return 48149; // B655 JSR
}
int B13_B658(){
return 33046; // B658 JMP
}
int B13_B65B(){
A=NZ(Read(31)); // B65B LDA
X=NZ(A); // B65D TAX
A=ASL(A); // B65E ASL
C=false; // B65F CLC
Add(4); // B660 ADC
Write(37,A); // B662 STA
Y=NZ(A); // B664 TAY
A=NZ(Read(46952+X)); // B665 LDA
A=NZ(A|Read(164)); // B668 ORA
Write(164,A); // B66A STA
A=NZ(40); // B66C LDA
Write(1344+Y,A); // B66E STA
Write(1345+Y,A); // B671 STA
A=NZ(0); // B674 LDA
Write(1360+Y,A); // B676 STA
Write(1408+Y,A); // B679 STA
Write(1409+Y,A); // B67C STA
Write(1268+Y,A); // B67F STA
Write(1269+Y,A); // B682 STA
A=NZ(64); // B685 LDA
Write(1361+Y,A); // B687 STA
A=NZ(6); // B68A LDA
Write(1440+Y,A); // B68C STA
Write(1441+Y,A); // B68F STA
A=NZ(Read(1456+X)); // B692 LDA
Write(1456+Y,A); // B695 STA
Write(1457+Y,A); // B698 STA
A=NZ(Read(1424+X)); // B69B LDA
C=false; // B69E CLC
Add(21); // B69F ADC
Write(1424+Y,A); // B6A1 STA
A=NZ(Read(1424+X)); // B6A4 LDA
C=true; // B6A7 SEC
Add(21^255); // B6A8 SBC
Write(1425+Y,A); // B6AA STA
A=NZ(134); // B6AD LDA
Write(1392+Y,A); // B6AF STA
Write(1393+Y,A); // B6B2 STA
Write(33,Y); // B6B5 STY
A=NZ(4); // B6B7 LDA
Write(34,A); // B6B9 STA
Write(35,A); // B6BB STA
Push(182);Push(191);return 48149; // B6BD JSR
}
int B13_B6C0(){
Y=NZ(Read(37)); // B6C0 LDY
Y=NZ(Y +1); // B6C2 INY
Write(33,Y); // B6C3 STY
Push(182);Push(199);return 48149; // B6C5 JSR
}
int B13_B6C8(){
X=NZ(Read(31)); // B6C8 LDX
Write(33,X); // B6CA STX
return 1+PopWord(); // B6CC RTS
}
int B13_B770(){
Push(183);Push(114);return 41067; // B770 JSR
}
int B13_B773(){
Push(183);Push(117);return 41113; // B773 JSR
}
int B13_B776(){
A=NZ(A&96); // B776 AND
return Z?46989:46970; // B778 BEQ
}
int B13_B77A(){
A=ASL(A); // B77A ASL
return N?46981:46973; // B77B BMI
}
int B13_B77D(){
A=NZ(127); // B77D LDA
Write(1504+X,A); // B77F STA
return 46989; // B782 JMP
}
int B13_B785(){
Write(16,X); // B785 STX
Push(183);Push(137);return 51413; // B787 JSR
}
int B13_B78A(){
return 33046; // B78A JMP
}
int B13_B78D(){
A=NZ(Read(1406+X)); // B78D LDA
Write(1408+X,A); // B790 STA
A=NZ(Read(1422+X)); // B793 LDA
Write(1424+X,A); // B796 STA
A=NZ(Read(1438+X)); // B799 LDA
Write(1440+X,A); // B79C STA
A=NZ(Read(1454+X)); // B79F LDA
Write(1456+X,A); // B7A2 STA
A=NZ(Read(1266+X)); // B7A5 LDA
A=NZ(A&3); // B7A8 AND
Push(183);Push(172);return 50568; // B7AA JSR
}
int B13_B7B5(){
X=NZ(Read(31)); // B7B5 LDX
A=NZ(113); // B7B7 LDA
Write(1392+X,A); // B7B9 STA
return 47126; // B7BC JMP
}
int B13_B816(){
A=NZ(7); // B816 LDA
Write(34,A); // B818 STA
A=NZ(8); // B81A LDA
Write(35,A); // B81C STA
Push(184);Push(32);return 48149; // B81E JSR
}
int B13_B821(){
return 33046; // B821 JMP
}
int B13_B834(){
X=NZ(Read(31)); // B834 LDX
Write(33,X); // B836 STX
A=NZ(Read(1472+X)); // B838 LDA
A=NZ(A&159); // B83B AND
Write(26,A); // B83D STA
A=NZ(Read(1360+X)); // B83F LDA
A=NZ(A&252); // B842 AND
Write(1360+X,A); // B844 STA
A=NZ(A&64); // B847 AND
A=ASL(A); // B849 ASL
A=NZ(A|32); // B84A ORA
Write(32,A); // B84C STA
A=NZ(4); // B84E LDA
Write(34,A); // B850 STA
A=NZ(0); // B852 LDA
Write(35,A); // B854 STA
Push(184);Push(88);return 47973; // B856 JSR
}
int B13_B859(){
Push(184);Push(91);return 48194; // B859 JSR
}
int B13_B85C(){
A=NZ(Read(34)); // B85C LDA
return Z?47208:47200; // B85E BEQ
}
int B13_B860(){
Write(16,X); // B860 STX
Push(184);Push(100);return 51413; // B862 JSR
}
int B13_B865(){
return 33046; // B865 JMP
}
int B13_B868(){
A=NZ(Read(180)); // B868 LDA
A=LSR(A); // B86A LSR
return !C?47228:47213; // B86B BCC
}
int B13_B86D(){
A=NZ(Read(1360+X)); // B86D LDA
A=ASL(A); // B870 ASL
return N?47225:47219; // B871 BMI
}
int B13_B873(){
Write(1520+X,NZ(Read(1520+X) +1)); // B873 INC
return 47228; // B876 JMP
}
int B13_B879(){
Write(1520+X,NZ(Read(1520+X) -1)); // B879 DEC
return 47228;
}
int B13_B87C(){
A=NZ(Read(1520+X)); // B87C LDA
A=NZ(A&3); // B87F AND
C=false; // B881 CLC
Add(134); // B882 ADC
Write(1392+X,A); // B884 STA
A=NZ(4); // B887 LDA
Write(34,A); // B889 STA
Write(35,A); // B88B STA
Push(184);Push(143);return 48149; // B88D JSR
}
int B13_B890(){
return 33046; // B890 JMP
}
int B13_BA4A(){
Y=NZ(8); // BA4A LDY
A=NZ(Read(1376+X)); // BA4C LDA
return Z?47766:47697; // BA4F BEQ
}
int B13_BA51(){
C=false; // BA51 CLC
Add(1); // BA52 ADC
Write(1376+X,A); // BA54 STA
A=NZ(A&3); // BA57 AND
return !Z?47779:47707; // BA59 BNE
}
int B13_BA5B(){
Write(1392+X,NZ(Read(1392+X) +1)); // BA5B INC
A=NZ(Read(1392+X)); // BA5E LDA
Compare(A,23); // BA61 CMP
return !C?47779:47717; // BA63 BCC
}
int B13_BA65(){
Write(187,NZ(Read(187) +1)); // BA65 INC
return !Z?47723:47721; // BA67 BNE
}
int B13_BA69(){
Write(188,NZ(Read(188) +1)); // BA69 INC
return 47723;
}
int B13_BA6B(){
A=NZ(0); // BA6B LDA
Write(1376+X,A); // BA6D STA
A=NZ(Read(180)); // BA70 LDA
A=LSR(A); // BA72 LSR
A=LSR(A); // BA73 LSR
A=LSR(A); // BA74 LSR
A=LSR(A); // BA75 LSR
A=NZ(A&7); // BA76 AND
Y=NZ(A); // BA78 TAY
A=NZ(Read(47836+Y)); // BA79 LDA
Write(1520+X,A); // BA7C STA
Write(1472+X,A); // BA7F STA
A=NZ(Read(47844+Y)); // BA82 LDA
Write(1392+X,A); // BA85 STA
A=NZ(4); // BA88 LDA
Write(1344+X,A); // BA8A STA
Write(34,A); // BA8D STA
Write(35,A); // BA8F STA
Write(33,X); // BA91 STX
return 48149; // BA93 JMP
}
int B13_BA96(){
Write(1360+X,A); // BA96 STA
A=NZ(1); // BA99 LDA
Write(1376+X,A); // BA9B STA
A=NZ(18); // BA9E LDA
Write(1392+X,A); // BAA0 STA
return 47779;
}
int B13_BAA3(){
A=NZ(Read(1392+X)); // BAA3 LDA
Compare(A,20); // BAA6 CMP
return !Z?47788:47786; // BAA8 BNE
}
int B13_BAAA(){
Y=NZ(5); // BAAA LDY
return 47788;
}
int B13_BAAC(){
A=NZ(Read(1440+X)); // BAAC LDA
Write(1312+X,A); // BAAF STA
A=NZ(Read(1456+X)); // BAB2 LDA
C=true; // BAB5 SEC
Add(40^255); // BAB6 SBC
Write(1328+X,A); // BAB8 STA
return C?47813:47805; // BABB BCS
}
int B13_BABD(){
Add(15^255); // BABD SBC
Write(1328+X,A); // BABF STA
Write(1312+X,NZ(Read(1312+X) -1)); // BAC2 DEC
return 47813;
}
int B13_BAC5(){
A=NZ(Read(1408+X)); // BAC5 LDA
Write(1280+X,A); // BAC8 STA
Write(32,Y); // BACB STY
A=NZ(Read(1424+X)); // BACD LDA
C=true; // BAD0 SEC
Add(Read(32)^255); // BAD1 SBC
Write(1296+X,A); // BAD3 STA
return C?47835:47832; // BAD6 BCS
}
int B13_BAD8(){
Write(1280+X,NZ(Read(1280+X) -1)); // BAD8 DEC
return 47835;
}
int B13_BADB(){
return 1+PopWord(); // BADB RTS
}
int B13_BAEC(){
A=NZ(Read(180)); // BAEC LDA
A=NZ(A&2); // BAEE AND
return !Z?47859:47858; // BAF0 BNE
}
int B13_BAF2(){
return 1+PopWord(); // BAF2 RTS
}
int B13_BAF3(){
A=NZ(Read(1376+X)); // BAF3 LDA
C=false; // BAF6 CLC
Add(1); // BAF7 ADC
Write(1376+X,A); // BAF9 STA
A=NZ(A&31); // BAFC AND
A=NZ(A^16); // BAFE EOR
return !Z?47883:47874; // BB00 BNE
}
int B13_BB02(){
A=NZ(Read(1472+X)); // BB02 LDA
A=NZ(A&223); // BB05 AND
Write(1472+X,A); // BB07 STA
return 1+PopWord(); // BB0A RTS
}
int B13_BB0B(){
A=NZ(Read(1360+X)); // BB0B LDA
A=NZ(A|3); // BB0E ORA
Write(1360+X,A); // BB10 STA
return 1+PopWord(); // BB13 RTS
}
int B13_BB14(){
X=NZ(Read(33)); // BB14 LDX
A=NZ(Read(211)); // BB16 LDA
C=true; // BB18 SEC
Add(Read(1408+X)^255); // BB19 SBC
Y=NZ(A); // BB1C TAY
A=NZ(Read(212)); // BB1D LDA
C=true; // BB1F SEC
Add(Read(1424+X)^255); // BB20 SBC
return C?47928:47909; // BB23 BCS
}
int B13_BB25(){
Y=NZ(Y -1); // BB25 DEY
Compare(A,160); // BB26 CMP
return C?47921:47914; // BB28 BCS
}
int B13_BB2A(){
A=NZ(1); // BB2A LDA
Write(32,A); // BB2C STA
return 47941; // BB2E JMP
}
int B13_BB31(){
A=NZ(0); // BB31 LDA
Write(32,A); // BB33 STA
return 47941; // BB35 JMP
}
int B13_BB38(){
Compare(A,96); // BB38 CMP
return C?47937:47932; // BB3A BCS
}
int B13_BB3C(){
A=NZ(0); // BB3C LDA
return 47939; // BB3E JMP
}
int B13_BB41(){
A=NZ(1); // BB41 LDA
return 47939;
}
int B13_BB43(){
Write(32,A); // BB43 STA
return 47941;
}
int B13_BB45(){
A=NZ(Y); // BB45 TYA
A=NZ(A&128); // BB46 AND
A=NZ(A|Read(32)); // BB48 ORA
Write(32,A); // BB4A STA
A=NZ(Read(208)); // BB4C LDA
C=true; // BB4E SEC
Add(Read(1440+X)^255); // BB4F SBC
Y=NZ(A); // BB52 TAY
A=NZ(Read(209)); // BB53 LDA
C=true; // BB55 SEC
Add(Read(1456+X)^255); // BB56 SBC
return C?47964:47963; // BB59 BCS
}
int B13_BB5B(){
Y=NZ(Y -1); // BB5B DEY
return 47964;
}
int B13_BB5C(){
A=NZ(Y); // BB5C TYA
A=NZ(A&128); // BB5D AND
A=LSR(A); // BB5F LSR
A=NZ(A|Read(32)); // BB60 ORA
Write(32,A); // BB62 STA
return 1+PopWord(); // BB64 RTS
}
int B13_BB65(){
X=NZ(Read(33)); // BB65 LDX
A=NZ(Read(32)); // BB67 LDA
A=NZ(A&32); // BB69 AND
return Z?48013:47981; // BB6B BEQ
}
int B13_BB6D(){
A=NZ(Read(1424+X)); // BB6D LDA
Y=NZ(Read(32)); // BB70 LDY
return !N?48002:47988; // BB72 BPL
}
int B13_BB74(){
C=true; // BB74 SEC
Add(Read(34)^255); // BB75 SBC
Write(1424+X,A); // BB77 STA
return C?48013:47996; // BB7A BCS
}
int B13_BB7C(){
Write(1408+X,NZ(Read(1408+X) -1)); // BB7C DEC
return 48013; // BB7F JMP
}
int B13_BB82(){
C=false; // BB82 CLC
Add(Read(34)); // BB83 ADC
Write(1424+X,A); // BB85 STA
return !C?48013:48010; // BB88 BCC
}
int B13_BB8A(){
Write(1408+X,NZ(Read(1408+X) +1)); // BB8A INC
return 48013;
}
int B13_BB8D(){
A=NZ(Read(32)); // BB8D LDA
A=NZ(A&16); // BB8F AND
return Z?48066:48019; // BB91 BEQ
}
int B13_BB93(){
Bit(Read(32)); // BB93 BIT
return !V?48045:48023; // BB95 BVC
}
int B13_BB97(){
A=NZ(Read(1456+X)); // BB97 LDA
C=true; // BB9A SEC
Add(Read(35)^255); // BB9B SBC
Write(1456+X,A); // BB9D STA
return C?48066:48034; // BBA0 BCS
}
int B13_BBA2(){
Add(15^255); // BBA2 SBC
Write(1456+X,A); // BBA4 STA
Write(1440+X,NZ(Read(1440+X) -1)); // BBA7 DEC
return 48066; // BBAA JMP
}
int B13_BBAD(){
A=NZ(Read(1456+X)); // BBAD LDA
C=false; // BBB0 CLC
Add(Read(35)); // BBB1 ADC
Write(1456+X,A); // BBB3 STA
Compare(A,240); // BBB6 CMP
return !C?48066:48058; // BBB8 BCC
}
int B13_BBBA(){
A=NZ(A&15); // BBBA AND
Write(1456+X,A); // BBBC STA
Write(1440+X,NZ(Read(1440+X) +1)); // BBBF INC
return 48066;
}
int B13_BBC2(){
return 1+PopWord(); // BBC2 RTS
}
int B13_BBC3(){
X=NZ(Read(33)); // BBC3 LDX
A=NZ(Read(1408+X)); // BBC5 LDA
Write(17,A); // BBC8 STA
A=NZ(Read(1424+X)); // BBCA LDA
Y=NZ(Read(32)); // BBCD LDY
return N?48093:48081; // BBCF BMI
}
int B13_BBD1(){
C=false; // BBD1 CLC
Add(Read(34)); // BBD2 ADC
Write(16,A); // BBD4 STA
return !C?48102:48088; // BBD6 BCC
}
int B13_BBD8(){
Write(17,NZ(Read(17) +1)); // BBD8 INC
return 48102; // BBDA JMP
}
int B13_BBDD(){
C=true; // BBDD SEC
Add(Read(34)^255); // BBDE SBC
Write(16,A); // BBE0 STA
return C?48102:48100; // BBE2 BCS
}
int B13_BBE4(){
Write(17,NZ(Read(17) -1)); // BBE4 DEC
return 48102;
}
int B13_BBE6(){
A=NZ(Read(1440+X)); // BBE6 LDA
Write(19,A); // BBE9 STA
A=NZ(Read(1456+X)); // BBEB LDA
Bit(Read(32)); // BBEE BIT
return !V?48130:48114; // BBF0 BVC
}
int B13_BBF2(){
C=true; // BBF2 SEC
Add(Read(35)^255); // BBF3 SBC
Write(18,A); // BBF5 STA
return C?48145:48121; // BBF7 BCS
}
int B13_BBF9(){
Add(15^255); // BBF9 SBC
Write(18,A); // BBFB STA
Write(19,NZ(Read(19) -1)); // BBFD DEC
return 48145; // BBFF JMP
}
int B13_BC02(){
C=false; // BC02 CLC
Add(Read(35)); // BC03 ADC
Write(18,A); // BC05 STA
Compare(A,240); // BC07 CMP
return !C?48145:48139; // BC09 BCC
}
int B13_BC0B(){
A=NZ(A&15); // BC0B AND
Write(18,A); // BC0D STA
Write(19,NZ(Read(19) +1)); // BC0F INC
return 48145;
}
int B13_BC11(){bossProbe=arenaRoom()&&r[31]<10&&stage==14;
Push(188);Push(19);return 57622; // BC11 JSR
}
int B13_BC14(){bossProbe=false;
return 1+PopWord(); // BC14 RTS
}
int B13_BC15(){
X=NZ(Read(33)); // BC15 LDX
A=NZ(Read(1408+X)); // BC17 LDA
Write(1280+X,A); // BC1A STA
A=NZ(Read(1424+X)); // BC1D LDA
C=true; // BC20 SEC
Add(Read(34)^255); // BC21 SBC
Write(1296+X,A); // BC23 STA
return C?48171:48168; // BC26 BCS
}
int B13_BC28(){
Write(1280+X,NZ(Read(1280+X) -1)); // BC28 DEC
return 48171;
}
int B13_BC2B(){
A=NZ(Read(1440+X)); // BC2B LDA
Write(1312+X,A); // BC2E STA
A=NZ(Read(1456+X)); // BC31 LDA
C=true; // BC34 SEC
Add(Read(35)^255); // BC35 SBC
return C?48190:48185; // BC37 BCS
}
int B13_BC39(){
Add(15^255); // BC39 SBC
Write(1312+X,NZ(Read(1312+X) -1)); // BC3B DEC
return 48190;
}
int B13_BC3E(){
Write(1328+X,A); // BC3E STA
return 1+PopWord(); // BC41 RTS
}
int B13_BC42(){
X=NZ(Read(33)); // BC42 LDX
A=NZ(Read(1408+X)); // BC44 LDA
C=true; // BC47 SEC
Add(Read(218)^255); // BC48 SBC
Y=NZ(A); // BC4A TAY
A=NZ(Read(1424+X)); // BC4B LDA
C=true; // BC4E SEC
Add(Read(219)^255); // BC4F SBC
return C?48212:48211; // BC51 BCS
}
int B13_BC53(){
Y=NZ(Y -1); // BC53 DEY
return 48212;
}
int B13_BC54(){
 // Keep lower turret shots active while their sprite intersects the left wing.
 if(wide&&stage==6&&X>=7&&X<=9&&r[1344+X]==8&&Y){
  int sx=short(r[1408+X]*256+r[1424+X]);
  if(sx<0&&sx>=-96)Y=0;
 }
 // Keep the 2-3 runners alive until their last column exits the expanded view.
 // Continue through BC5A for vertical clipping, exactly as on the inner screen.
 if(wide&&stage==5&&X>=0&&X<7&&Y){
  int cam=r[218]*256+r[219],left=cam<88?0:cam>1704?1616:cam-88;
  int sx=short(r[1408+X]*256+r[1424+X]-left);
  if(sx>=-16&&sx<448)Y=0;
 }
Write(34,Y); // BC54 STY
A=NZ(Y); // BC56 TYA
return Z?48218:48217; // BC57 BEQ
}
int B13_BC59(){
return 1+PopWord(); // BC59 RTS
}
int B13_BC5A(){
A=NZ(Read(1440+X)); // BC5A LDA
C=true; // BC5D SEC
Add(Read(216)^255); // BC5E SBC
Y=NZ(A); // BC60 TAY
A=NZ(Read(1456+X)); // BC61 LDA
C=true; // BC64 SEC
Add(Read(217)^255); // BC65 SBC
return C?48234:48233; // BC67 BCS
}
int B13_BC69(){
Y=NZ(Y -1); // BC69 DEY
return 48234;
}
int B13_BC6A(){
Write(34,Y); // BC6A STY
return 1+PopWord(); // BC6C RTS
}
int B13_BC6D(){
X=NZ(Read(33)); // BC6D LDX
A=NZ(Read(1424+X)); // BC6F LDA
C=true; // BC72 SEC
Add(Read(212)^255); // BC73 SBC
Write(38,A); // BC75 STA
A=NZ(Read(1408+X)); // BC77 LDA
Add(Read(211)^255); // BC7A SBC
Write(36,A); // BC7C STA
return !N?48273:48256; // BC7E BPL
}
int B13_BC80(){
A=NZ(A^255); // BC80 EOR
Write(36,A); // BC82 STA
A=NZ(Read(38)); // BC84 LDA
A=NZ(A^255); // BC86 EOR
C=false; // BC88 CLC
Add(1); // BC89 ADC
Write(38,A); // BC8B STA
return !C?48273:48271; // BC8D BCC
}
int B13_BC8F(){
Write(36,NZ(Read(36) +1)); // BC8F INC
return 48273;
}
int B13_BC91(){
A=NZ(Read(1456+X)); // BC91 LDA
C=true; // BC94 SEC
Add(Read(209)^255); // BC95 SBC
Write(39,A); // BC97 STA
A=NZ(Read(1440+X)); // BC99 LDA
Add(Read(208)^255); // BC9C SBC
Write(37,A); // BC9E STA
return !N?48307:48290; // BCA0 BPL
}
int B13_BCA2(){
A=NZ(A^255); // BCA2 EOR
Write(37,A); // BCA4 STA
A=NZ(Read(39)); // BCA6 LDA
A=NZ(A^255); // BCA8 EOR
C=false; // BCAA CLC
Add(1); // BCAB ADC
Write(39,A); // BCAD STA
return !C?48307:48305; // BCAF BCC
}
int B13_BCB1(){
Write(37,NZ(Read(37) +1)); // BCB1 INC
return 48307;
}
int B13_BCB3(){
return 1+PopWord(); // BCB3 RTS
}
int B13_BEDA(){
A=NZ(Read(1392)); // BEDA LDA
A=NZ(A^86); // BEDD EOR
return Z?48881:48865; // BEDF BEQ
}
int B13_BEE1(){
A=NZ(0); // BEE1 LDA
Write(1425,A); // BEE3 STA
Write(1457,A); // BEE6 STA
A=NZ(32); // BEE9 LDA
Write(1393,A); // BEEB STA
return 33046; // BEEE JMP
}
int B13_BEF1(){
A=NZ(Read(1473)); // BEF1 LDA
A=NZ(A&3); // BEF4 AND
Write(1473,A); // BEF6 STA
X=NZ(A); // BEF9 TAX
A=NZ(1); // BEFA LDA
Write(33,A); // BEFC STA
A=NZ(24); // BEFE LDA
Write(35,A); // BF00 STA
A=NZ(Read(48850+X)); // BF02 LDA
Write(1393,A); // BF05 STA
Compare(A,88); // BF08 CMP
return !Z?48913:48908; // BF0A BNE
}
int B13_BF0C(){
A=NZ(15); // BF0C LDA
Push(191);Push(16);return 51392; // BF0E JSR
}
int B13_BF11(){
A=NZ(Read(1456)); // BF11 LDA
Write(1457,A); // BF14 STA
A=NZ(Read(1360)); // BF17 LDA
Write(1361,A); // BF1A STA
A=ASL(A); // BF1D ASL
return N?48950:48928; // BF1E BMI
}
int B13_BF20(){
A=NZ(12); // BF20 LDA
Write(34,A); // BF22 STA
A=NZ(28); // BF24 LDA
C=false; // BF26 CLC
Add(Read(1424)); // BF27 ADC
Write(1425,A); // BF2A STA
Compare(X,2); // BF2D CPX
return !Z?48964:48945; // BF2F BNE
}
int B13_BF31(){
Write(34,NZ(Read(34) +1)); // BF31 INC
return 48964; // BF33 JMP
}
int B13_BF36(){
A=NZ(Read(1424)); // BF36 LDA
C=true; // BF39 SEC
Add(28^255); // BF3A SBC
Write(1425,A); // BF3C STA
A=NZ(Read(48854+X)); // BF3F LDA
Write(34,A); // BF42 STA
return 48964;
}
int B13_BF44(){
Push(191);Push(70);return 48149; // BF44 JSR
}
int B13_BF47(){
Write(1473,NZ(Read(1473) +1)); // BF47 INC
return 33046; // BF4A JMP
}
int B14_C000(){
return 57622; // C000 JMP
}
int B14_C003(){
return 57783; // C003 JMP
}
int B14_C009(){
return 50240; // C009 JMP
}
int B14_C00C(){
return 50634; // C00C JMP
}
int B14_C012(){
return 50544; // C012 JMP
}
int B14_C015(){
return 50628; // C015 JMP
}
int B14_C018(){
return 51573; // C018 JMP
}
int B14_C01B(){
return 51460; // C01B JMP
}
int B14_C01E(){
return 50300; // C01E JMP
}
int B14_C440(){
Y=NZ(A); // C440 TAY
return 50241;
}
int B14_C441(){
A=NZ(Read(240)); // C441 LDA
A=NZ(A|64); // C443 ORA
Write(240,A); // C445 STA
return 50247;
}
int B14_C447(){
A=NZ(Read(200)); // C447 LDA
Push(A); // C449 PHA
A=NZ(Y); // C44A TYA
Y=NZ(9); // C44B LDY
Write(32768,Y); // C44D STY
Write(40960,A); // C450 STA
return 50259;
}
int B14_C453(){
Y=NZ(Y +1); // C453 INY
Write(32768,Y); // C454 STY
Write(40960,X); // C457 STX
return 50266;
}
int B14_C45A(){
Y=NZ(A); // C45A TAY
A=NZ(Pop()); // C45B PLA
Compare(A,Read(200)); // C45C CMP
return Z?50295:50272; // C45E BEQ
}
int B14_C460(){
A=NZ(4); // C460 LDA
Write(32768,A); // C462 STA
A=NZ(Read(201)); // C465 LDA
Write(40960,A); // C467 STA
return 50282;
}
int B14_C46A(){
A=NZ(5); // C46A LDA
Write(32768,A); // C46C STA
A=NZ(Read(202)); // C46F LDA
Write(40960,A); // C471 STA
return 50292;
}
int B14_C474(){
return 50247; // C474 JMP
}
int B14_C477(){
Bit(Read(240)); // C477 BIT
return !V?50241:50299; // C479 BVC
}
int B14_C47B(){
return 1+PopWord(); // C47B RTS
}
int B14_C47C(){
A=NZ(Read(240)); // C47C LDA
A=NZ(A|128); // C47E ORA
Write(240,A); // C480 STA
return 50306;
}
int B14_C482(){
A=NZ(Read(240)); // C482 LDA
return 50308;
}
int B14_C484(){
return N?50306:50310; // C484 BMI
}
int B14_C486(){
A=NZ(Read(255)); // C486 LDA
A=NZ(A&251); // C488 AND
Write(255,A); // C48A STA
return 1+PopWord(); // C48C RTS
}
int B14_C48D(){
X=NZ(S); // C48D TSX
A=NZ(Read(259+X)); // C48E LDA
Write(5,A); // C491 STA
A=NZ(Read(260+X)); // C493 LDA
Write(6,A); // C496 STA
Y=NZ(1); // C498 LDY
A=NZ(Read(Word(5)+Y)); // C49A LDA
Write(0,A); // C49C STA
Y=NZ(Y +1); // C49E INY
A=NZ(Read(Word(5)+Y)); // C49F LDA
Write(1,A); // C4A1 STA
C=false; // C4A3 CLC
A=NZ(2); // C4A4 LDA
Add(Read(5)); // C4A6 ADC
Write(259+X,A); // C4A8 STA
A=NZ(0); // C4AB LDA
Add(Read(6)); // C4AD ADC
Write(260+X,A); // C4AF STA
return 1+PopWord(); // C4B2 RTS
}
int B14_C4B3(){
X=NZ(Read(8194)); // C4B3 LDX
Y=NZ(0); // C4B6 LDY
return Z?50405:50362; // C4B8 BEQ
}
int B14_C4BA(){
Push(A); // C4BA PHA
Write(8198,A); // C4BB STA
Y=NZ(Y +1); // C4BE INY
A=NZ(Read(770+Y)); // C4BF LDA
Write(8198,A); // C4C2 STA
Y=NZ(Y +1); // C4C5 INY
X=NZ(Read(770+Y)); // C4C6 LDX
return 50377;
}
int B14_C4C9(){
Y=NZ(Y +1); // C4C9 INY
A=NZ(Read(770+Y)); // C4CA LDA
Write(8199,A); // C4CD STA
X=NZ(X -1); // C4D0 DEX
return !Z?50377:50387; // C4D1 BNE
}
int B14_C4D3(){
A=NZ(Pop()); // C4D3 PLA
Compare(A,63); // C4D4 CMP
return !Z?50404:50392; // C4D6 BNE
}
int B14_C4D8(){
Write(8198,A); // C4D8 STA
Write(8198,X); // C4DB STX
Write(8198,X); // C4DE STX
Write(8198,X); // C4E1 STX
return 50404;
}
int B14_C4E4(){
Y=NZ(Y +1); // C4E4 INY
return 50405;
}
int B14_C4E5(){
A=NZ(Read(770+Y)); // C4E5 LDA
return !N?50362:50410; // C4E8 BPL
}
int B14_C4EA(){
Write(770,A); // C4EA STA
A=NZ(0); // C4ED LDA
Write(769,A); // C4EF STA
return 1+PopWord(); // C4F2 RTS
}
int B14_C4F3(){
Write(3,A); // C4F3 STA
Write(2,X); // C4F5 STX
Write(4,Y); // C4F7 STY
Push(196);Push(251);return 50317; // C4F9 JSR
}
int B14_C4FC(){
Y=NZ(255); // C4FC LDY
A=NZ(1); // C4FE LDA
return !Z?50455:50434; // C500 BNE
}
int B14_C502(){
Write(3,A); // C502 STA
Write(2,X); // C504 STX
Push(197);Push(8);return 50317; // C506 JSR
}
int B14_C509(){
Y=NZ(0); // C509 LDY
A=NZ(Read(Word(0)+Y)); // C50B LDA
A=NZ(A&15); // C50D AND
Write(4,A); // C50F STA
A=NZ(Read(Word(0)+Y)); // C511 LDA
A=LSR(A); // C513 LSR
A=LSR(A); // C514 LSR
A=LSR(A); // C515 LSR
A=LSR(A); // C516 LSR
return 50455;
}
int B14_C517(){
Write(5,A); // C517 STA
X=NZ(Read(769)); // C519 LDX
return 50460;
}
int B14_C51C(){
A=NZ(Read(3)); // C51C LDA
Write(770+X,A); // C51E STA
Push(197);Push(35);return 50525; // C521 JSR
}
int B14_C524(){
A=NZ(Read(2)); // C524 LDA
Write(770+X,A); // C526 STA
Push(197);Push(43);return 50525; // C529 JSR
}
int B14_C52C(){
A=NZ(Read(4)); // C52C LDA
Write(6,A); // C52E STA
Write(770+X,A); // C530 STA
return 50483;
}
int B14_C533(){
Push(197);Push(53);return 50525; // C533 JSR
}
int B14_C536(){
Y=NZ(Y +1); // C536 INY
A=NZ(Read(Word(0)+Y)); // C537 LDA
Write(770+X,A); // C539 STA
Write(6,NZ(Read(6) -1)); // C53C DEC
return !Z?50483:50496; // C53E BNE
}
int B14_C540(){
Push(197);Push(66);return 50525; // C540 JSR
}
int B14_C543(){
Write(769,X); // C543 STX
C=false; // C546 CLC
A=NZ(32); // C547 LDA
Add(Read(2)); // C549 ADC
Write(2,A); // C54B STA
A=NZ(0); // C54D LDA
Add(Read(3)); // C54F ADC
Write(3,A); // C551 STA
Write(5,NZ(Read(5) -1)); // C553 DEC
return !Z?50460:50519; // C555 BNE
}
int B14_C557(){
A=NZ(255); // C557 LDA
Write(770+X,A); // C559 STA
return 1+PopWord(); // C55C RTS
}
int B14_C55D(){
X=NZ(X +1); // C55D INX
Compare(X,Read(768)); // C55E CPX
return !C?50543:50531; // C561 BCC
}
int B14_C563(){
X=NZ(Read(769)); // C563 LDX
A=NZ(255); // C566 LDA
Write(770+X,A); // C568 STA
A=NZ(Pop()); // C56B PLA
A=NZ(Pop()); // C56C PLA
A=NZ(1); // C56D LDA
return 50543;
}
int B14_C56F(){
return 1+PopWord(); // C56F RTS
}
int B14_C570(){
Push(A); // C570 PHA
A=NZ(X); // C571 TXA
Write(1,Y); // C572 STY
C=false; // C574 CLC
Add(Read(1)^255); // C575 SBC
X=NZ(A); // C577 TAX
A=NZ(Pop()); // C578 PLA
Y=NZ(0); // C579 LDY
Write(0,Y); // C57B STY
return 50557;
}
int B14_C57D(){
Write(Word(0)+Y,A); // C57D STA
Y=NZ(Y -1); // C57F DEY
return !Z?50557:50562; // C580 BNE
}
int B14_C582(){
Write(1,NZ(Read(1) -1)); // C582 DEC
X=NZ(X +1); // C584 INX
return !Z?50557:50567; // C585 BNE
}
int B14_C587(){
return 1+PopWord(); // C587 RTS
}
int B14_C588(){
A=ASL(A); // C588 ASL
Y=NZ(A); // C589 TAY
Y=NZ(Y +1); // C58A INY
A=NZ(Pop()); // C58B PLA
Write(0,A); // C58C STA
A=NZ(Pop()); // C58E PLA
Write(1,A); // C58F STA
A=NZ(Read(Word(0)+Y)); // C591 LDA
X=NZ(A); // C593 TAX
Y=NZ(Y +1); // C594 INY
A=NZ(Read(Word(0)+Y)); // C595 LDA
Write(1,A); // C597 STA
Write(0,X); // C599 STX
return Word(0); // C59B JMP
}
int B14_C5A0(){
X=NZ(Read(239)); // C5A0 LDX
Y=NZ(Read(228)); // C5A2 LDY
return Z?50614:50598; // C5A4 BEQ
}
int B14_C5A6(){
A=NZ(Read(174)); // C5A6 LDA
return N?50615:50602; // C5A8 BMI
}
int B14_C5AA(){
A=NZ(244); // C5AA LDA
return 50604;
}
int B14_C5AC(){
Write(512+X,A); // C5AC STA
X=NZ(X +1); // C5AF INX
X=NZ(X +1); // C5B0 INX
X=NZ(X +1); // C5B1 INX
X=NZ(X +1); // C5B2 INX
Y=NZ(Y -1); // C5B3 DEY
return !Z?50604:50614; // C5B4 BNE
}
int B14_C5B6(){
return 1+PopWord(); // C5B6 RTS
}
int B14_C5B7(){
A=NZ(244); // C5B7 LDA
return 50617;
}
int B14_C5B9(){
Write(512+X,A); // C5B9 STA
X=NZ(X -1); // C5BC DEX
X=NZ(X -1); // C5BD DEX
X=NZ(X -1); // C5BE DEX
X=NZ(X -1); // C5BF DEX
Y=NZ(Y -1); // C5C0 DEY
return !Z?50617:50627; // C5C1 BNE
}
int B14_C5C3(){
return 1+PopWord(); // C5C3 RTS
}
int B14_C5C4(){
X=NZ(0); // C5C4 LDX
Y=NZ(64); // C5C6 LDY
return !Z?50602:50634; // C5C8 BNE
}
int B14_C5CA(){
Write(0,A); // C5CA STA
X=NZ(0); // C5CC LDX
Write(34,X); // C5CE STX
Write(35,X); // C5D0 STX
X=NZ(8); // C5D2 LDX
return 50644;
}
int B14_C5D4(){
Write(0,LSR(Read(0))); // C5D4 LSR
return !C?50661:50648; // C5D6 BCC
}
int B14_C5D8(){
A=NZ(Read(32)); // C5D8 LDA
C=false; // C5DA CLC
Add(Read(34)); // C5DB ADC
Write(34,A); // C5DD STA
A=NZ(Read(33)); // C5DF LDA
Add(Read(35)); // C5E1 ADC
Write(35,A); // C5E3 STA
return 50661;
}
int B14_C5E5(){
Write(32,ASL(Read(32))); // C5E5 ASL
Write(33,ROL(Read(33))); // C5E7 ROL
X=NZ(X -1); // C5E9 DEX
return !Z?50644:50668; // C5EA BNE
}
int B14_C5EC(){
return 1+PopWord(); // C5EC RTS
}
int B14_C5ED(){
A=NZ(Read(255)); // C5ED LDA
A=NZ(A|4); // C5EF ORA
Write(8192,A); // C5F1 STA
X=NZ(Read(8194)); // C5F4 LDX
Y=NZ(0); // C5F7 LDY
return Z?50708:50683; // C5F9 BEQ
}
int B14_C5FB(){
Write(8198,A); // C5FB STA
Y=NZ(Y +1); // C5FE INY
A=NZ(Read(962+Y)); // C5FF LDA
Write(8198,A); // C602 STA
Y=NZ(Y +1); // C605 INY
X=NZ(Read(962+Y)); // C606 LDX
return 50697;
}
int B14_C609(){
Y=NZ(Y +1); // C609 INY
A=NZ(Read(962+Y)); // C60A LDA
Write(8199,A); // C60D STA
X=NZ(X -1); // C610 DEX
return !Z?50697:50707; // C611 BNE
}
int B14_C613(){
Y=NZ(Y +1); // C613 INY
return 50708;
}
int B14_C614(){
A=NZ(Read(962+Y)); // C614 LDA
return !N?50683:50713; // C617 BPL
}
int B14_C619(){
Write(962,A); // C619 STA
A=NZ(0); // C61C LDA
Write(961,A); // C61E STA
return 1+PopWord(); // C621 RTS
}
int B14_C622(){
A=NZ(Read(183)); // C622 LDA
return !Z?50742:50726; // C624 BNE
}
int B14_C626(){
A=NZ(24); // C626 LDA
Write(198,A); // C628 STA
X=NZ(Read(178)); // C62A LDX
Write(199,X); // C62C STX
Push(198);Push(48);return 50240; // C62E JSR
}
int B14_C631(){
Push(198);Push(51);return 32780; // C631 JSR
}
int B14_C634(){
if(!unlimited)Write(190,NZ(Read(190) -1)); // C634 DEC
return 50742;
}
int B14_C636(){
X=NZ(3); // C636 LDX
A=NZ(infiniteAmmo?99:Read(184)); // C638 LDA
return !Z?50750:50748; // C63A BNE
}
int B14_C63C(){
X=NZ(0); // C63C LDX
return 50750;
}
int B14_C63E(){
Write(15,X); // C63E STX
X=NZ(99); // C640 LDX
Bit(Read(166)); // C642 BIT
return !V?50826:50758; // C644 BVC
}
int B14_C646(){
return N?50768:50760; // C646 BMI
}
int B14_C648(){
X=NZ(X +1); // C648 INX
A=NZ(Read(166)); // C649 LDA
A=NZ(A&16); // C64B AND
return !Z?50768:50767; // C64D BNE
}
int B14_C64F(){
X=NZ(X +1); // C64F INX
return 50768;
}
int B14_C650(){
A=NZ(infiniteAmmo?99:Read(184)); // C650 LDA
return !Z?50775:50772; // C652 BNE
}
int B14_C654(){
X=NZ(X -1); // C654 DEX
X=NZ(X -1); // C655 DEX
X=NZ(X -1); // C656 DEX
return 50775;
}
int B14_C657(){
A=NZ(X); // C657 TXA
Y=NZ(2); // C658 LDY
C=true; // C65A SEC
return 50779;
}
int B14_C65B(){
Write(144+Y,A); // C65B STA
Add(16^255); // C65E SBC
Y=NZ(Y -1); // C660 DEY
return !N?50779:50787; // C661 BPL
}
int B14_C663(){
Y=NZ(Y +1); // C663 INY
Write(9,Y); // C664 STY
A=NZ(infiniteAmmo?99:Read(184)); // C666 LDA
Write(8,A); // C668 STA
Push(198);Push(108);return 51240; // C66A JSR
}
int B14_C66D(){
X=NZ(1); // C66D LDX
return 50799;
}
int B14_C66F(){
A=NZ(Read((14+X)&255)); // C66F LDA
C=true; // C671 SEC
Add(48^255); // C672 SBC
Y=NZ(A); // C674 TAY
A=NZ(Read(51050+Y)); // C675 LDA
Write((147+X)&255,A); // C678 STA
X=NZ(X -1); // C67A DEX
return !N?50799:50813; // C67B BPL
}
int B14_C67D(){
A=NZ(3); // C67D LDA
Write(15,A); // C67F STA
A=NZ(infiniteAmmo?99:Read(184)); // C681 LDA
return !Z?50823:50821; // C683 BNE
}
int B14_C685(){
Write(15,A); // C685 STA
return 50823;
}
int B14_C687(){
return 50848; // C687 JMP
}
int B14_C68A(){
X=NZ(0); // C68A LDX
A=NZ(infiniteAmmo?99:Read(184)); // C68C LDA
return !Z?50834:50832; // C68E BNE
}
int B14_C690(){
X=NZ(5); // C690 LDX
return 50834;
}
int B14_C692(){
Y=NZ(0); // C692 LDY
return 50836;
}
int B14_C694(){
A=NZ(Read(51060+X)); // C694 LDA
Write(144+Y,A); // C697 STA
X=NZ(X +1); // C69A INX
Y=NZ(Y +1); // C69B INY
Compare(Y,5); // C69C CPY
return !Z?50836:50848; // C69E BNE
}
int B14_C6A0(){
A=NZ(112); // C6A0 LDA
Write(149,A); // C6A2 STA
A=NZ(Read(183)); // C6A4 LDA
A=ASL(A); // C6A6 ASL
A=ASL(A); // C6A7 ASL
Y=NZ(A); // C6A8 TAY
X=NZ(4); // C6A9 LDX
return 50859;
}
int B14_C6AB(){
A=NZ(Read(51070+Y)); // C6AB LDA
Write((149+X)&255,A); // C6AE STA
Y=NZ(Y +1); // C6B0 INY
X=NZ(X -1); // C6B1 DEX
return !Z?50859:50868; // C6B2 BNE
}
int B14_C6B4(){
A=NZ(Read(183)); // C6B4 LDA
Compare(A,1); // C6B6 CMP
return !Z?50886:50874; // C6B8 BNE
}
int B14_C6BA(){
A=NZ(Read(180)); // C6BA LDA
A=NZ(A&16); // C6BC AND
return !Z?50892:50880; // C6BE BNE
}
int B14_C6C0(){
A=NZ(115); // C6C0 LDA
Write(150,A); // C6C2 STA
return !Z?50892:50886; // C6C4 BNE
}
int B14_C6C6(){
return C?50892:50888; // C6C6 BCS
}
int B14_C6C8(){
A=NZ(8); // C6C8 LDA
Write(183,A); // C6CA STA
return 50892;
}
int B14_C6CC(){
A=NZ(24); // C6CC LDA
Write(16,A); // C6CE STA
X=NZ(Read(239)); // C6D0 LDX
Y=NZ(0); // C6D2 LDY
A=NZ(Read(174)); // C6D4 LDA
return N?50977:50904; // C6D6 BMI
}
int B14_C6D8(){
A=NZ(24); // C6D8 LDA
Write(512+X,A); // C6DA STA
A=NZ(Read(144+Y)); // C6DD LDA
return Z?50933:50914; // C6E0 BEQ
}
int B14_C6E2(){
Write(513+X,A); // C6E2 STA
A=NZ(Read(15)); // C6E5 LDA
Write(514+X,A); // C6E7 STA
A=NZ(Read(16)); // C6EA LDA
Write(515+X,A); // C6EC STA
Write(228,NZ(Read(228) -1)); // C6EF DEC
X=NZ(X +1); // C6F1 INX
X=NZ(X +1); // C6F2 INX
X=NZ(X +1); // C6F3 INX
X=NZ(X +1); // C6F4 INX
return 50933;
}
int B14_C6F5(){
A=NZ(32); // C6F5 LDA
Write(512+X,A); // C6F7 STA
A=NZ(Read(149+Y)); // C6FA LDA
return Z?50962:50943; // C6FD BEQ
}
int B14_C6FF(){
Write(513+X,A); // C6FF STA
A=NZ(0); // C702 LDA
Write(514+X,A); // C704 STA
A=NZ(Read(16)); // C707 LDA
Write(515+X,A); // C709 STA
Write(228,NZ(Read(228) -1)); // C70C DEC
X=NZ(X +1); // C70E INX
X=NZ(X +1); // C70F INX
X=NZ(X +1); // C710 INX
X=NZ(X +1); // C711 INX
return 50962;
}
int B14_C712(){
A=NZ(Read(16)); // C712 LDA
C=false; // C714 CLC
Add(8); // C715 ADC
Write(16,A); // C717 STA
Y=NZ(Y +1); // C719 INY
Compare(Y,5); // C71A CPY
return !Z?50904:50974; // C71C BNE
}
int B14_C71E(){
Write(239,X); // C71E STX
return 1+PopWord(); // C720 RTS
}
int B14_C721(){
A=NZ(24); // C721 LDA
Write(512+X,A); // C723 STA
A=NZ(Read(144+Y)); // C726 LDA
return Z?51006:50987; // C729 BEQ
}
int B14_C72B(){
Write(513+X,A); // C72B STA
A=NZ(Read(15)); // C72E LDA
Write(514+X,A); // C730 STA
A=NZ(Read(16)); // C733 LDA
Write(515+X,A); // C735 STA
Write(228,NZ(Read(228) -1)); // C738 DEC
X=NZ(X -1); // C73A DEX
X=NZ(X -1); // C73B DEX
X=NZ(X -1); // C73C DEX
X=NZ(X -1); // C73D DEX
return 51006;
}
int B14_C73E(){
A=NZ(32); // C73E LDA
Write(512+X,A); // C740 STA
A=NZ(Read(149+Y)); // C743 LDA
return Z?51035:51016; // C746 BEQ
}
int B14_C748(){
Write(513+X,A); // C748 STA
A=NZ(0); // C74B LDA
Write(514+X,A); // C74D STA
A=NZ(Read(16)); // C750 LDA
Write(515+X,A); // C752 STA
Write(228,NZ(Read(228) -1)); // C755 DEC
X=NZ(X -1); // C757 DEX
X=NZ(X -1); // C758 DEX
X=NZ(X -1); // C759 DEX
X=NZ(X -1); // C75A DEX
return 51035;
}
int B14_C75B(){
A=NZ(Read(16)); // C75B LDA
C=false; // C75D CLC
Add(8); // C75E ADC
Write(16,A); // C760 STA
Y=NZ(Y +1); // C762 INY
Compare(Y,5); // C763 CPY
return !Z?50977:51047; // C765 BNE
}
int B14_C767(){
Write(239,X); // C767 STX
return 1+PopWord(); // C769 RTS
}
int B14_C7A2(){
A=NZ(Read(245)); // C7A2 LDA
A=NZ(A&32); // C7A4 AND
return !Z?51113:51112; // C7A6 BNE
}
int B14_C7A8(){
return 1+PopWord(); // C7A8 RTS
}
int B14_C7A9(){
Push(199);Push(171);return 50628; // C7A9 JSR
}
int B14_C7AC(){
X=NZ(95); // C7AC LDX
Write(197,X); // C7AE STX
A=NZ(16); // C7B0 LDA
Push(199);Push(180);return 51392; // C7B2 JSR
}
int B14_C7B5(){
A=NZ(3); // C7B5 LDA
Write(33,A); // C7B7 STA
X=NZ(88); // C7B9 LDX
Y=NZ(112); // C7BB LDY
A=NZ(17); // C7BD LDA
Push(199);Push(193);return 51573; // C7BF JSR
}
int B14_C7C2(){
X=NZ(24); // C7C2 LDX
Y=NZ(24); // C7C4 LDY
A=NZ(16); // C7C6 LDA
Push(199);Push(202);return 51573; // C7C8 JSR
}
int B14_C7CB(){
A=NZ(Read(187)); // C7CB LDA
Write(8,A); // C7CD STA
A=NZ(Read(188)); // C7CF LDA
Write(9,A); // C7D1 STA
Push(199);Push(213);return 51240; // C7D3 JSR
}
int B14_C7D6(){
X=NZ(0); // C7D6 LDX
Write(144,X); // C7D8 STX
A=NZ(24); // C7DA LDA
Write(145,A); // C7DC STA
return 51166;
}
int B14_C7DE(){
A=NZ(Read((11+X)&255)); // C7DE LDA
C=true; // C7E0 SEC
Add(42^255); // C7E1 SBC
X=NZ(Read(145)); // C7E3 LDX
Y=NZ(32); // C7E5 LDY
Push(199);Push(233);return 51573; // C7E7 JSR
}
int B14_C7EA(){
A=NZ(Read(145)); // C7EA LDA
C=false; // C7EC CLC
Add(8); // C7ED ADC
Write(145,A); // C7EF STA
Write(144,NZ(Read(144) +1)); // C7F1 INC
X=NZ(Read(144)); // C7F3 LDX
Compare(X,5); // C7F5 CPX
return !C?51166:51193; // C7F7 BCC
}
int B14_C7F9(){
X=NZ(Read(145)); // C7F9 LDX
Y=NZ(32); // C7FB LDY
A=NZ(18); // C7FD LDA
Push(200);Push(1);return 51573; // C7FF JSR
}
int B14_C802(){
X=NZ(24); // C802 LDX
Y=NZ(44); // C804 LDY
A=NZ(57); // C806 LDA
Push(200);Push(10);return 51573; // C808 JSR
}
int B14_C80B(){
A=NZ(Read(190)); // C80B LDA
C=false; // C80D CLC
Add(6); // C80E ADC
X=NZ(64); // C810 LDX
Y=NZ(44); // C812 LDY
Push(200);Push(22);return 51573; // C814 JSR
}
int B14_C817(){
Push(200);Push(25);return 50300; // C817 JSR
}
int B14_C81A(){
A=NZ(Read(245)); // C81A LDA
A=NZ(A&32); // C81C AND
return Z?51223:51232; // C81E BEQ
}
int B14_C820(){
A=NZ(16); // C820 LDA
Push(200);Push(36);return 51392; // C822 JSR
}
int B14_C825(){
return 50300; // C825 JMP
}
int B14_C828(){
Y=NZ(0); // C828 LDY
Write(10,Y); // C82A STY
return 51244;
}
int B14_C82C(){
X=NZ(0); // C82C LDX
return 51246;
}
int B14_C82E(){
C=true; // C82E SEC
A=NZ(Read(8)); // C82F LDA
Add(Read(51300+Y)^255); // C831 SBC
Write(8,A); // C834 STA
Y=NZ(Y +1); // C836 INY
A=NZ(Read(9)); // C837 LDA
Add(Read(51300+Y)^255); // C839 SBC
Write(9,A); // C83C STA
Y=NZ(Y -1); // C83E DEY
return !C?51268:51265; // C83F BCC
}
int B14_C841(){
X=NZ(X +1); // C841 INX
return !Z?51246:51268; // C842 BNE
}
int B14_C844(){
C=false; // C844 CLC
A=NZ(X); // C845 TXA
Add(48); // C846 ADC
X=NZ(Read(10)); // C848 LDX
Write((11+X)&255,A); // C84A STA
Write(10,NZ(Read(10) +1)); // C84C INC
C=false; // C84E CLC
A=NZ(Read(8)); // C84F LDA
Add(Read(51300+Y)); // C851 ADC
Write(8,A); // C854 STA
Y=NZ(Y +1); // C856 INY
A=NZ(Read(9)); // C857 LDA
Add(Read(51300+Y)); // C859 ADC
Write(9,A); // C85C STA
Y=NZ(Y +1); // C85E INY
Compare(Y,10); // C85F CPY
return !Z?51244:51299; // C861 BNE
}
int B14_C863(){
return 1+PopWord(); // C863 RTS
}
int B14_C86E(){
X=NZ(1); // C86E LDX
Write(16406,X); // C870 STX
X=NZ(X -1); // C873 DEX
Write(16406,X); // C874 STX
X=NZ(8); // C877 LDX
return 51321;
}
int B14_C879(){
A=NZ(Read(16406)); // C879 LDA
A=LSR(A); // C87C LSR
Write(245,ROL(Read(245))); // C87D ROL
A=LSR(A); // C87F LSR
Write(0,ROL(Read(0))); // C880 ROL
A=NZ(Read(16407)); // C882 LDA
A=LSR(A); // C885 LSR
Write(246,ROL(Read(246))); // C886 ROL
A=LSR(A); // C888 LSR
Write(1,ROL(Read(1))); // C889 ROL
X=NZ(X -1); // C88B DEX
return !Z?51321:51342; // C88C BNE
}
int B14_C88E(){
A=NZ(Read(0)); // C88E LDA
A=NZ(A|Read(245)); // C890 ORA
Write(245,A); // C892 STA
A=NZ(Read(1)); // C894 LDA
A=NZ(A|Read(246)); // C896 ORA
Write(246,A); // C898 STA
return 1+PopWord(); // C89A RTS
}
int B14_C89B(){
Push(200);Push(157);return 51310; // C89B JSR
}
int B14_C89E(){
Y=NZ(Read(245)); // C89E LDY
A=NZ(Read(246)); // C8A0 LDA
Push(A); // C8A2 PHA
Push(200);Push(165);return 51310; // C8A3 JSR
}
int B14_C8A6(){
A=NZ(Pop()); // C8A6 PLA
Compare(A,Read(246)); // C8A7 CMP
return !Z?51358:51371; // C8A9 BNE
}
int B14_C8AB(){
Compare(Y,Read(245)); // C8AB CPY
return !Z?51358:51375; // C8AD BNE
}
int B14_C8AF(){
X=NZ(1); // C8AF LDX
return 51377;
}
int B14_C8B1(){
A=NZ(Read((245+X)&255)); // C8B1 LDA
Y=NZ(A); // C8B3 TAY
A=NZ(A^Read((247+X)&255)); // C8B4 EOR
A=NZ(A&Read((245+X)&255)); // C8B6 AND
Write((245+X)&255,A); // C8B8 STA
Write((247+X)&255,Y); // C8BA STY
X=NZ(X -1); // C8BC DEX
return !N?51377:51391; // C8BD BPL
}
int B14_C8BF(){
return 1+PopWord(); // C8BF RTS
}
int B14_C8C0(){
Write(133,A); // C8C0 STA
A=NZ(64); // C8C2 LDA
A=NZ(A|Read(132)); // C8C4 ORA
Write(132,A); // C8C6 STA
return 1+PopWord(); // C8C8 RTS
}
int B14_C8C9(){
A=NZ(22); // C8C9 LDA
Write(198,A); // C8CB STA
X=NZ(Read(199)); // C8CD LDX
Push(200);Push(209);return 50240; // C8CF JSR
}
int B14_C8D2(){
return 39856; // C8D2 JMP
}
int B14_C8D5(){
X=NZ(Read(16)); // C8D5 LDX
Write(175,NZ(Read(175) -1)); // C8D7 DEC
A=NZ(255); // C8D9 LDA
Write(1488+X,A); // C8DB STA
A=NZ(0); // C8DE LDA
Write(1472+X,A); // C8E0 STA
A=NZ(Read(51444+X)); // C8E3 LDA
Compare(X,8); // C8E6 CPX
return C?51439:51434; // C8E8 BCS
}
int B14_C8EA(){
A=NZ(A&Read(164)); // C8EA AND
Write(164,A); // C8EC STA
return 1+PopWord(); // C8EE RTS
}
int B14_C8EF(){
A=NZ(A&Read(165)); // C8EF AND
Write(165,A); // C8F1 STA
return 1+PopWord(); // C8F3 RTS
}
int B14_C904(){
A=ASL(A); // C904 ASL
Write(0,A); // C905 STA
A=NZ(20); // C907 LDA
X=NZ(Read(199)); // C909 LDX
Push(201);Push(13);return 50240; // C90B JSR
}
int B14_C90E(){
X=NZ(Read(0)); // C90E LDX
A=NZ(Read(40542+X)); // C910 LDA
Write(0,A); // C913 STA
X=NZ(X +1); // C915 INX
A=NZ(Read(40542+X)); // C916 LDA
Write(1,A); // C919 STA
X=NZ(0); // C91B LDX
Y=NZ(0); // C91D LDY
return 51487;
}
int B14_C91F(){
A=NZ(X); // C91F TXA
A=NZ(A&3); // C920 AND
return !Z?51496:51492; // C922 BNE
}
int B14_C924(){
A=NZ(15); // C924 LDA
return !Z?51499:51496; // C926 BNE
}
int B14_C928(){
A=NZ(Read(Word(0)+Y)); // C928 LDA
Y=NZ(Y +1); // C92A INY
return 51499;
}
int B14_C92B(){
Write(1536+X,A); // C92B STA
X=NZ(X +1); // C92E INX
Compare(X,16); // C92F CPX
return !Z?51487:51507; // C931 BNE
}
int B14_C933(){
A=NZ(Read(Word(0)+Y)); // C933 LDA
A=ASL(A); // C935 ASL
A=ASL(A); // C936 ASL
A=ASL(A); // C937 ASL
Add(Read(51563)); // C938 ADC
Write(0,A); // C93B STA
A=NZ(Read(51564)); // C93D LDA
Add(0); // C940 ADC
Write(1,A); // C942 STA
X=NZ(0); // C944 LDX
return 51526;
}
int B14_C946(){
A=NZ(Read(51565+X)); // C946 LDA
Write(1552+X,A); // C949 STA
A=NZ(Read(51569+X)); // C94C LDA
Write(1564+X,A); // C94F STA
X=NZ(X +1); // C952 INX
Compare(X,4); // C953 CPX
return !Z?51526:51543; // C955 BNE
}
int B14_C957(){
Y=NZ(0); // C957 LDY
return 51545;
}
int B14_C959(){
A=NZ(Read(Word(0)+Y)); // C959 LDA
Write(1556+Y,A); // C95B STA
Y=NZ(Y +1); // C95E INY
Compare(Y,8); // C95F CPY
return !Z?51545:51555; // C961 BNE
}
int B14_C963(){
A=NZ(Read(198)); // C963 LDA
X=NZ(Read(199)); // C965 LDX
Push(201);Push(105);return 50240; // C967 JSR
}
int B14_C96A(){
return 1+PopWord(); // C96A RTS
}
int B14_C975(){
Write(0,X); // C975 STX
Write(6,Y); // C977 STY
Write(7,Y); // C979 STY
Write(2,A); // C97B STA
A=NZ(27); // C97D LDA
X=NZ(Read(199)); // C97F LDX
Push(201);Push(131);return 50240; // C981 JSR
}
int B14_C984(){
X=NZ(Read(2)); // C984 LDX
A=NZ(Read(39292+X)); // C986 LDA
A=NZ(A|Read(33)); // C989 ORA
Write(3,A); // C98B STA
A=NZ(Read(39216+X)); // C98D LDA
A=NZ(A&15); // C990 AND
Write(9,A); // C992 STA
A=NZ(Read(39216+X)); // C994 LDA
A=LSR(A); // C997 LSR
A=LSR(A); // C998 LSR
A=LSR(A); // C999 LSR
A=LSR(A); // C99A LSR
Write(8,A); // C99B STA
Y=NZ(A); // C99D TAY
Bit(Read(3)); // C99E BIT
return V?51635:51618; // C9A0 BVS
}
int B14_C9A2(){
X=NZ(0); // C9A2 LDX
A=NZ(Read(0)); // C9A4 LDA
return 51622;
}
int B14_C9A6(){
Write(1248+X,A); // C9A6 STA
C=false; // C9A9 CLC
Add(8); // C9AA ADC
X=NZ(X +1); // C9AC INX
Y=NZ(Y -1); // C9AD DEY
return !Z?51622:51632; // C9AE BNE
}
int B14_C9B0(){
return 51649; // C9B0 JMP
}
int B14_C9B3(){
X=NZ(A); // C9B3 TAX
X=NZ(X -1); // C9B4 DEX
A=NZ(Read(0)); // C9B5 LDA
return 51639;
}
int B14_C9B7(){
Write(1248+X,A); // C9B7 STA
C=false; // C9BA CLC
Add(8); // C9BB ADC
X=NZ(X -1); // C9BD DEX
Y=NZ(Y -1); // C9BE DEY
return !Z?51639:51649; // C9BF BNE
}
int B14_C9C1(){
A=NZ(Read(2)); // C9C1 LDA
A=ASL(A); // C9C3 ASL
X=NZ(A); // C9C4 TAX
A=NZ(Read(39064+X)); // C9C5 LDA
Write(0,A); // C9C8 STA
A=NZ(Read(39065+X)); // C9CA LDA
Write(1,A); // C9CD STA
Write(32,Y); // C9CF STY
Write(4,Y); // C9D1 STY
Write(5,Y); // C9D3 STY
X=NZ(Read(239)); // C9D5 LDX
return 51671;
}
int B14_C9D7(){
Y=NZ(Read(5)); // C9D7 LDY
A=NZ(Read(Word(0)+Y)); // C9D9 LDA
return Z?51703:51677; // C9DB BEQ
}
int B14_C9DD(){
Write(513+X,A); // C9DD STA
A=NZ(Read(7)); // C9E0 LDA
Write(512+X,A); // C9E2 STA
A=NZ(Read(3)); // C9E5 LDA
Write(514+X,A); // C9E7 STA
Y=NZ(Read(4)); // C9EA LDY
A=NZ(Read(1248+Y)); // C9EC LDA
Write(515+X,A); // C9EF STA
A=NZ(X); // C9F2 TXA
C=false; // C9F3 CLC
Add(4); // C9F4 ADC
X=NZ(A); // C9F6 TAX
return 51703;
}
int B14_C9F7(){
Write(5,NZ(Read(5) +1)); // C9F7 INC
Write(32,NZ(Read(32) +1)); // C9F9 INC
A=NZ(Read(7)); // C9FB LDA
C=false; // C9FD CLC
Add(8); // C9FE ADC
Write(7,A); // CA00 STA
A=NZ(Read(32)); // CA02 LDA
A=NZ(A^Read(9)); // CA04 EOR
return !Z?51671:51720; // CA06 BNE
}
int B14_CA08(){
Write(32,A); // CA08 STA
A=NZ(Read(6)); // CA0A LDA
Write(7,A); // CA0C STA
Write(4,NZ(Read(4) +1)); // CA0E INC
A=NZ(Read(4)); // CA10 LDA
Compare(A,Read(8)); // CA12 CMP
return !Z?51671:51734; // CA14 BNE
}
int B14_CA16(){
Write(239,X); // CA16 STX
A=NZ(Read(198)); // CA18 LDA
X=NZ(Read(199)); // CA1A LDX
Push(202);Push(30);return 50240; // CA1C JSR
}
int B14_CA1F(){
return 1+PopWord(); // CA1F RTS
}
int B14_CA20(){
A=NZ(21); // CA20 LDA
X=NZ(Read(199)); // CA22 LDX
Push(202);Push(38);return 50240; // CA24 JSR
}
int B14_CA27(){
A=NZ(Read(236)); // CA27 LDA
Compare(A,64); // CA29 CMP
return !C?51773:51757; // CA2B BCC
}
int B14_CA2D(){
Write(236,LSR(Read(236))); // CA2D LSR
return !C?51765:51761; // CA2F BCC
}
int B14_CA31(){
A=NZ(Read(237)); // CA31 LDA
Write(196,A); // CA33 STA
return 51765;
}
int B14_CA35(){
Write(236,LSR(Read(236))); // CA35 LSR
return !C?51773:51769; // CA37 BCC
}
int B14_CA39(){
A=NZ(Read(238)); // CA39 LDA
Write(197,A); // CA3B STA
return 51773;
}
int B14_CA3D(){
X=NZ(12); // CA3D LDX
Write(1,X); // CA3F STX
A=NZ(Read(165)); // CA41 LDA
Write(33,A); // CA43 STA
A=NZ(Read(164)); // CA45 LDA
A=ASL(A); // CA47 ASL
Write(33,ROL(Read(33))); // CA48 ROL
A=ASL(A); // CA4A ASL
Write(33,ROL(Read(33))); // CA4B ROL
A=ASL(A); // CA4D ASL
Write(33,ROL(Read(33))); // CA4E ROL
Write(32,A); // CA50 STA
return 51794;
}
int B14_CA52(){
Write(32,ASL(Read(32))); // CA52 ASL
Write(33,ROL(Read(33))); // CA54 ROL
return C?51824:51800; // CA56 BCS
}
int B14_CA58(){
Write(1,NZ(Read(1) -1)); // CA58 DEC
return !N?51794:51804; // CA5A BPL
}
int B14_CA5C(){
A=NZ(Read(236)); // CA5C LDA
A=NZ(A&128); // CA5E AND
return Z?51815:51810; // CA60 BEQ
}
int B14_CA62(){
A=LSR(A); // CA62 LSR
A=NZ(A|Read(236)); // CA63 ORA
A=NZ(A&127); // CA65 AND
return 51815;
}
int B14_CA67(){
Write(236,A); // CA67 STA
A=NZ(Read(198)); // CA69 LDA
X=NZ(Read(199)); // CA6B LDX
return 50240; // CA6D JMP
}
// Temporarily place off-page tiles inside the 8-bit OAM range.
 // The per-tile display offset restores their real X without changing physics.
static int turretBias(int slot){
 if(!wide||stage!=6||slot<7||slot>9||r[1344+slot]!=8)return 0;
 int x=short(r[1280+slot]*256+r[1296+slot]);
 return x>=-112&&x<16?128:0;
}
int B14_CA70(){
X=NZ(Read(1)); // CA70 LDX
A=NZ(Read(1296+X)); // CA72 LDA
Add(Read(219)^255); // CA75 SBC
Write(2,A); // CA77 STA
A=NZ(Read(1280+X)); // CA79 LDA
Add(Read(218)^255); // CA7C SBC
Write(14,A); // CA7E STA
 if(turretBias(X)){Write(2,(r[2]+128)&255);Write(14,0);}
A=NZ(Read(1312+X)); // CA80 LDA
C=true; // CA83 SEC
Add(Read(216)^255); // CA84 SBC
Y=NZ(A); // CA86 TAY
A=NZ(Read(1328+X)); // CA87 LDA
C=true; // CA8A SEC
Add(Read(217)^255); // CA8B SBC
return C?51858:51855; // CA8D BCS
}
int B14_CA8F(){
Add(240); // CA8F ADC
Y=NZ(Y -1); // CA91 DEY
return 51858;
}
int B14_CA92(){
Write(11,A); // CA92 STA
Write(13,Y); // CA94 STY
A=NZ(Read(13)); // CA96 LDA
return !N?51881:51866; // CA98 BPL
}
int B14_CA9A(){
A=NZ(Y); // CA9A TYA
A=NZ(A^255); // CA9B EOR
Write(13,A); // CA9D STA
A=NZ(Read(13)); // CA9F LDA
return !Z?51800:51875; // CAA1 BNE
}
int B14_CAA3(){
A=NZ(1); // CAA3 LDA
Write(13,A); // CAA5 STA
return !Z?51885:51881; // CAA7 BNE
}
int B14_CAA9(){
Compare(Y,1); // CAA9 CPY
return C?51800:51885; // CAAB BCS
}
int B14_CAAD(){
A=NZ(Read(1360+X)); // CAAD LDA
Write(7,A); // CAB0 STA
A=NZ(Read(1392+X)); // CAB2 LDA
Compare(X,10); // CAB5 CPX
return C?51904:51897; // CAB7 BCS
}
int B14_CAB9(){
X=NZ(Read(137)); // CAB9 LDX
return !N?51904:51901; // CABB BPL
}
int B14_CABD(){
return 55681; // CABD JMP
}
int B14_CAC0(){
X=NZ(A); // CAC0 TAX
A=NZ(Read(53146+X)); // CAC1 LDA
A=NZ(A&15); // CAC4 AND
Write(9,A); // CAC6 STA
Write(12,A); // CAC8 STA
A=NZ(Read(53146+X)); // CACA LDA
A=LSR(A); // CACD LSR
A=LSR(A); // CACE LSR
A=LSR(A); // CACF LSR
A=LSR(A); // CAD0 LSR
Write(8,A); // CAD1 STA
Compare(X,38); // CAD3 CPX
return !C?51978:51927; // CAD5 BCC
}
int B14_CAD7(){
Compare(X,162); // CAD7 CPX
return Z?51978:51931; // CAD9 BEQ
}
int B14_CADB(){
Compare(X,163); // CADB CPX
return Z?51978:51935; // CADD BEQ
}
int B14_CADF(){
A=NZ(Read(55485+X)); // CADF LDA
A=LSR(A); // CAE2 LSR
return C?51961:51941; // CAE3 BCS
}
int B14_CAE5(){
Compare(A,Read(196)); // CAE5 CMP
return Z?51956:51945; // CAE7 BEQ
}
int B14_CAE9(){
Write(237,A); // CAE9 STA
A=NZ(Read(236)); // CAEB LDA
A=NZ(A|129); // CAED ORA
Write(236,A); // CAEF STA
captureConflict(X);return 51800; // CAF1 JMP
}
int B14_CAF4(){
Write(196,A); // CAF4 STA
return 51978; // CAF6 JMP
}
int B14_CAF9(){
Compare(A,Read(197)); // CAF9 CMP
return Z?51976:51965; // CAFB BEQ
}
int B14_CAFD(){
Write(238,A); // CAFD STA
A=NZ(Read(236)); // CAFF LDA
A=NZ(A|130); // CB01 ORA
Write(236,A); // CB03 STA
captureConflict(X);return 51800; // CB05 JMP
}
int B14_CB08(){
Write(197,A); // CB08 STA
return 51978;
}
int B14_CB0A(){
Y=NZ(0); // CB0A LDY
Write(39,Y); // CB0C STY
A=NZ(X); // CB0E TXA
A=ASL(A); // CB0F ASL
Write(39,ROL(Read(39))); // CB10 ROL
Add(Read(52360)); // CB12 ADC
Write(16,A); // CB15 STA
A=NZ(Read(52361)); // CB17 LDA
Add(Read(39)); // CB1A ADC
Write(17,A); // CB1C STA
A=NZ(Read(Word(16)+Y)); // CB1E LDA
Write(5,A); // CB20 STA
Y=NZ(Y +1); // CB22 INY
A=NZ(Read(Word(16)+Y)); // CB23 LDA
Write(6,A); // CB25 STA
A=NZ(X); // CB27 TXA
A=ASL(A); // CB28 ASL
C=false; // CB29 CLC
Add(Read(52362)); // CB2A ADC
Write(16,A); // CB2D STA
A=NZ(Read(52363)); // CB2F LDA
Add(Read(39)); // CB32 ADC
Write(17,A); // CB34 STA
A=NZ(Read(Word(16)+Y)); // CB36 LDA
Write(39,A); // CB38 STA
Y=NZ(Y -1); // CB3A DEY
A=NZ(Read(Word(16)+Y)); // CB3B LDA
Write(38,A); // CB3D STA
Bit(Read(7)); // CB3F BIT
return !V?52059:52035; // CB41 BVC
}
int B14_CB43(){
A=NZ(Read(53341+X)); // CB43 LDA
C=false; // CB46 CLC
Add(Read(5)); // CB47 ADC
Write(5,A); // CB49 STA
return !C?52048:52045; // CB4B BCC
}
int B14_CB4D(){
Write(6,NZ(Read(6) +1)); // CB4D INC
C=false; // CB4F CLC
return 52048;
}
int B14_CB50(){
A=NZ(Read(53341+X)); // CB50 LDA
Add(Read(38)); // CB53 ADC
Write(38,A); // CB55 STA
return !C?52059:52057; // CB57 BCC
}
int B14_CB59(){
Write(39,NZ(Read(39) +1)); // CB59 INC
return 52059;
}
int B14_CB5B(){recordActor();
Write(35,Y); // CB5B STY
A=NZ(Read(11)); // CB5D LDA
return 52063;
}
int B14_CB5F(){
X=NZ(Read(13)); // CB5F LDX
return !Z?52074:52067; // CB61 BNE
}
int B14_CB63(){
Write(144+Y,A); // CB63 STA
Y=NZ(Y +1); // CB66 INY
return 52084; // CB67 JMP
}
int B14_CB6A(){
Y=NZ(Y +1); // CB6A INY
Compare(Y,Read(9)); // CB6B CPY
return !Z?52082:52079; // CB6D BNE
}
int B14_CB6F(){
return 52231; // CB6F JMP
}
int B14_CB72(){
Write(35,NZ(Read(35) +1)); // CB72 INC
return 52084;
}
int B14_CB74(){
C=false; // CB74 CLC
Add(8); // CB75 ADC
Compare(A,240); // CB77 CMP
return !C?52103:52091; // CB79 BCC
}
int B14_CB7B(){
A=NZ(A&15); // CB7B AND
X=NZ(Read(13)); // CB7D LDX
return !Z?52099:52097; // CB7F BNE
}
int B14_CB81(){
Write(12,Y); // CB81 STY
return 52099;
}
int B14_CB83(){
X=NZ(0); // CB83 LDX
Write(13,X); // CB85 STX
return 52103;
}
int B14_CB87(){
Compare(Y,Read(9)); // CB87 CPY
return !Z?52063:52107; // CB89 BNE
}
int B14_CB8B(){
X=NZ(Read(239)); // CB8B LDX
A=NZ(Read(174)); // CB8D LDA
return !N?52116:52113; // CB8F BPL
}
int B14_CB91(){
return 52238; // CB91 JMP
}
int B14_CB94(){
A=NZ(Read(14)); // CB94 LDA
return !Z?52160:52120; // CB96 BNE
}
int B14_CB98(){
Y=NZ(Read(35)); // CB98 LDY
return 52122;
}
int B14_CB9A(){
A=NZ(Read(Word(5)+Y)); // CB9A LDA
return Z?52155:52126; // CB9C BEQ
}
int B14_CB9E(){
Write(513+X,A); // CB9E STA
A=NZ(Read(7)); // CBA1 LDA
A=NZ(A|Read(Word(38)+Y)); // CBA3 ORA
Write(514+X,A); // CBA5 STA
A=NZ(Read(2)); // CBA8 LDA
pendingShot[X/4]=r[1]>=10&&r[1]<=12;pendingDX[X/4]=arenaDelta(r[1])-turretBias(r[1]);Write(515+X,A); // CBAA STA
A=NZ(Read(144+Y)); // CBAD LDA
Write(512+X,A); // CBB0 STA
X=NZ(X +1); // CBB3 INX
X=NZ(X +1); // CBB4 INX
X=NZ(X +1); // CBB5 INX
X=NZ(X +1); // CBB6 INX
Write(228,NZ(Read(228) -1)); // CBB7 DEC
if(Z)captureRest();return Z?52189:52155; // CBB9 BEQ
}
int B14_CBBB(){
Y=NZ(Y +1); // CBBB INY
Compare(Y,Read(12)); // CBBC CPY
return !Z?52122:52160; // CBBE BNE
}
int B14_CBC0(){
Bit(Read(7)); // CBC0 BIT
return !V?52190:52164; // CBC2 BVC
}
int B14_CBC4(){
A=NZ(Read(38)); // CBC4 LDA
C=true; // CBC6 SEC
Add(Read(9)^255); // CBC7 SBC
Write(38,A); // CBC9 STA
return C?52175:52173; // CBCB BCS
}
int B14_CBCD(){
Write(39,NZ(Read(39) -1)); // CBCD DEC
return 52175;
}
int B14_CBCF(){
A=NZ(Read(5)); // CBCF LDA
C=true; // CBD1 SEC
Add(Read(9)^255); // CBD2 SBC
Write(5,A); // CBD4 STA
return C?52212:52184; // CBD6 BCS
}
int B14_CBD8(){
Write(6,NZ(Read(6) -1)); // CBD8 DEC
return 52212; // CBDA JMP
}
int B14_CBDD(){
return 1+PopWord(); // CBDD RTS
}
int B14_CBDE(){
A=NZ(Read(38)); // CBDE LDA
C=false; // CBE0 CLC
Add(Read(9)); // CBE1 ADC
Write(38,A); // CBE3 STA
return !C?52201:52199; // CBE5 BCC
}
int B14_CBE7(){
Write(39,NZ(Read(39) +1)); // CBE7 INC
return 52201;
}
int B14_CBE9(){
A=NZ(Read(5)); // CBE9 LDA
C=false; // CBEB CLC
Add(Read(9)); // CBEC ADC
Write(5,A); // CBEE STA
return !C?52212:52210; // CBF0 BCC
}
int B14_CBF2(){
Write(6,NZ(Read(6) +1)); // CBF2 INC
return 52212;
}
int B14_CBF4(){
A=NZ(Read(2)); // CBF4 LDA
C=false; // CBF6 CLC
Add(8); // CBF7 ADC
Write(2,A); // CBF9 STA
return !C?52225:52221; // CBFB BCC
}
int B14_CBFD(){
Write(14,NZ(Read(14) +1)); // CBFD INC
return !Z?52229:52225; // CBFF BNE
}
int B14_CC01(){
Write(8,NZ(Read(8) -1)); // CC01 DEC
return !Z?52116:52229; // CC03 BNE
}
int B14_CC05(){
Write(239,X); // CC05 STX
return 52231;
}
int B14_CC07(){
Write(1,NZ(Read(1) -1)); // CC07 DEC
return N?52189:52235; // CC09 BMI
}
int B14_CC0B(){
return 51794; // CC0B JMP
}
int B14_CC0E(){
A=NZ(Read(14)); // CC0E LDA
return !Z?52282:52242; // CC10 BNE
}
int B14_CC12(){
Y=NZ(Read(35)); // CC12 LDY
return 52244;
}
int B14_CC14(){
A=NZ(Read(Word(5)+Y)); // CC14 LDA
return Z?52277:52248; // CC16 BEQ
}
int B14_CC18(){
Write(513+X,A); // CC18 STA
A=NZ(Read(7)); // CC1B LDA
A=NZ(A|Read(Word(38)+Y)); // CC1D ORA
Write(514+X,A); // CC1F STA
A=NZ(Read(2)); // CC22 LDA
pendingShot[X/4]=r[1]>=10&&r[1]<=12;pendingDX[X/4]=arenaDelta(r[1])-turretBias(r[1]);Write(515+X,A); // CC24 STA
A=NZ(Read(144+Y)); // CC27 LDA
Write(512+X,A); // CC2A STA
X=NZ(X -1); // CC2D DEX
X=NZ(X -1); // CC2E DEX
X=NZ(X -1); // CC2F DEX
X=NZ(X -1); // CC30 DEX
Write(228,NZ(Read(228) -1)); // CC31 DEC
if(Z)captureRest();return Z?52311:52277; // CC33 BEQ
}
int B14_CC35(){
Y=NZ(Y +1); // CC35 INY
Compare(Y,Read(12)); // CC36 CPY
return !Z?52244:52282; // CC38 BNE
}
int B14_CC3A(){
Bit(Read(7)); // CC3A BIT
return !V?52312:52286; // CC3C BVC
}
int B14_CC3E(){
A=NZ(Read(38)); // CC3E LDA
C=true; // CC40 SEC
Add(Read(9)^255); // CC41 SBC
Write(38,A); // CC43 STA
return C?52297:52295; // CC45 BCS
}
int B14_CC47(){
Write(39,NZ(Read(39) -1)); // CC47 DEC
return 52297;
}
int B14_CC49(){
A=NZ(Read(5)); // CC49 LDA
C=true; // CC4B SEC
Add(Read(9)^255); // CC4C SBC
Write(5,A); // CC4E STA
return C?52334:52306; // CC50 BCS
}
int B14_CC52(){
Write(6,NZ(Read(6) -1)); // CC52 DEC
return 52334; // CC54 JMP
}
int B14_CC57(){
return 1+PopWord(); // CC57 RTS
}
int B14_CC58(){
A=NZ(Read(38)); // CC58 LDA
C=false; // CC5A CLC
Add(Read(9)); // CC5B ADC
Write(38,A); // CC5D STA
return !C?52323:52321; // CC5F BCC
}
int B14_CC61(){
Write(39,NZ(Read(39) +1)); // CC61 INC
return 52323;
}
int B14_CC63(){
A=NZ(Read(5)); // CC63 LDA
C=false; // CC65 CLC
Add(Read(9)); // CC66 ADC
Write(5,A); // CC68 STA
return !C?52334:52332; // CC6A BCC
}
int B14_CC6C(){
Write(6,NZ(Read(6) +1)); // CC6C INC
return 52334;
}
int B14_CC6E(){
A=NZ(Read(2)); // CC6E LDA
C=false; // CC70 CLC
Add(8); // CC71 ADC
Write(2,A); // CC73 STA
return !C?52347:52343; // CC75 BCC
}
int B14_CC77(){
Write(14,NZ(Read(14) +1)); // CC77 INC
return !Z?52351:52347; // CC79 BNE
}
int B14_CC7B(){
Write(8,NZ(Read(8) -1)); // CC7B DEC
return !Z?52238:52351; // CC7D BNE
}
int B14_CC7F(){
Write(239,X); // CC7F STX
Write(1,NZ(Read(1) -1)); // CC81 DEC
return N?52311:52357; // CC83 BMI
}
int B14_CC85(){
return 51794; // CC85 JMP
}
int B14_D981(){
X=NZ(A); // D981 TAX
A=NZ(Read(56197+X)); // D982 LDA
A=NZ(A&15); // D985 AND
Write(9,A); // D987 STA
Write(12,A); // D989 STA
A=NZ(Read(56197+X)); // D98B LDA
A=LSR(A); // D98E LSR
A=LSR(A); // D98F LSR
A=LSR(A); // D990 LSR
A=LSR(A); // D991 LSR
Write(8,A); // D992 STA
A=NZ(Read(55819+X)); // D994 LDA
return Z?55707:55705; // D997 BEQ
}
int B14_D999(){
Write(196,A); // D999 STA
return 55707;
}
int B14_D99B(){
A=NZ(Read(37089)); // D99B LDA
Write(17,A); // D99E STA
A=NZ(X); // D9A0 TXA
A=ASL(A); // D9A1 ASL
return !C?55719:55716; // D9A2 BCC
}
int B14_D9A4(){
Write(17,NZ(Read(17) +1)); // D9A4 INC
C=false; // D9A6 CLC
return 55719;
}
int B14_D9A7(){
Add(Read(37088)); // D9A7 ADC
Write(16,A); // D9AA STA
return !C?55728:55726; // D9AC BCC
}
int B14_D9AE(){
Write(17,NZ(Read(17) +1)); // D9AE INC
return 55728;
}
int B14_D9B0(){
Y=NZ(0); // D9B0 LDY
A=NZ(Read(Word(16)+Y)); // D9B2 LDA
Write(5,A); // D9B4 STA
Y=NZ(Y +1); // D9B6 INY
A=NZ(Read(Word(16)+Y)); // D9B7 LDA
Write(6,A); // D9B9 STA
A=NZ(Read(37091)); // D9BB LDA
Write(17,A); // D9BE STA
A=NZ(X); // D9C0 TXA
A=ASL(A); // D9C1 ASL
return !C?55751:55748; // D9C2 BCC
}
int B14_D9C4(){
Write(17,NZ(Read(17) +1)); // D9C4 INC
C=false; // D9C6 CLC
return 55751;
}
int B14_D9C7(){
Add(Read(37090)); // D9C7 ADC
Write(16,A); // D9CA STA
return !C?55760:55758; // D9CC BCC
}
int B14_D9CE(){
Write(17,NZ(Read(17) +1)); // D9CE INC
return 55760;
}
int B14_D9D0(){
Y=NZ(0); // D9D0 LDY
A=NZ(Read(Word(16)+Y)); // D9D2 LDA
Write(38,A); // D9D4 STA
Y=NZ(Y +1); // D9D6 INY
A=NZ(Read(Word(16)+Y)); // D9D7 LDA
Write(39,A); // D9D9 STA
Bit(Read(7)); // D9DB BIT
return !V?55799:55775; // D9DD BVC
}
int B14_D9DF(){
A=NZ(Read(56008+X)); // D9DF LDA
C=false; // D9E2 CLC
Add(Read(5)); // D9E3 ADC
Write(5,A); // D9E5 STA
return !C?55788:55785; // D9E7 BCC
}
int B14_D9E9(){
Write(6,NZ(Read(6) +1)); // D9E9 INC
C=false; // D9EB CLC
return 55788;
}
int B14_D9EC(){
A=NZ(Read(56008+X)); // D9EC LDA
Add(Read(38)); // D9EF ADC
Write(38,A); // D9F1 STA
return !C?55799:55797; // D9F3 BCC
}
int B14_D9F5(){
Write(39,NZ(Read(39) +1)); // D9F5 INC
return 55799;
}
int B14_D9F7(){
Y=NZ(0); // D9F7 LDY
Write(35,Y); // D9F9 STY
A=NZ(Read(11)); // D9FB LDA
return 55805;
}
int B14_D9FD(){
Write(144+Y,A); // D9FD STA
C=false; // DA00 CLC
Add(8); // DA01 ADC
Y=NZ(Y +1); // DA03 INY
Compare(Y,Read(9)); // DA04 CPY
return !Z?55805:55816; // DA06 BNE
}
int B14_DA08(){
return 52107; // DA08 JMP
}
int B14_DC49(){
A=NZ(18); // DC49 LDA
Write(61,A); // DC4B STA
Write(198,A); // DC4D STA
X=NZ(19); // DC4F LDX
Write(199,X); // DC51 STX
Push(220);Push(85);return 50240; // DC53 JSR
}
int B14_DC56(){
A=NZ(Read(254)); // DC56 LDA
A=NZ(A|2); // DC58 ORA
A=NZ(A&231); // DC5A AND
Write(254,A); // DC5C STA
Write(8193,A); // DC5E STA
A=NZ(0); // DC61 LDA
Push(220);Push(101);return 33033; // DC63 JSR
}
int B14_DC66(){
A=NZ(Read(254)); // DC66 LDA
A=NZ(A|26); // DC68 ORA
Write(254,A); // DC6A STA
A=NZ(0); // DC6C LDA
Write(61,A); // DC6E STA
Write(240,A); // DC70 STA
Write(232,A); // DC72 STA
Write(136,A); // DC74 STA
Write(233,A); // DC76 STA
Write(117,A); // DC78 STA
Write(118,A); // DC7A STA
X=NZ(4); // DC7C LDX
Y=NZ(5); // DC7E LDY
Push(220);Push(130);return 50544; // DC80 JSR
}
int B14_DC83(){
A=NZ(26); // DC83 LDA
Write(254,A); // DC85 STA
Push(220);Push(137);return 50300; // DC87 JSR
}
int B14_DC8A(){
A=NZ(2); // DC8A LDA
Write(190,A); // DC8C STA
A=NZ(8); // DC8E LDA
Write(183,A); // DC90 STA
return 56466;
}
int B14_DC92(){
A=NZ(0); // DC92 LDA
Write(206,A); // DC94 STA
Bit(Read(181)); // DC96 BIT
return V?56524:56474; // DC98 BVS
}
int B14_DC9A(){
A=NZ(Read(136)); // DC9A LDA
A=LSR(A); // DC9C LSR
X=NZ(A); // DC9D TAX
A=NZ(Read(57603+X)); // DC9E LDA
return N?56524:56483; // DCA1 BMI
}
int B14_DCA3(){
Write(16,A); // DCA3 STA
A=NZ(Read(254)); // DCA5 LDA
A=NZ(A&231); // DCA7 AND
Write(254,A); // DCA9 STA
Push(220);Push(173);return 50300; // DCAB JSR
}
int B14_DCAE(){
A=NZ(18); // DCAE LDA
Write(61,A); // DCB0 STA
Write(198,A); // DCB2 STA
X=NZ(19); // DCB4 LDX
Write(199,X); // DCB6 STX
Push(220);Push(186);return 50240; // DCB8 JSR
}
int B14_DCBB(){
A=NZ(Read(16)); // DCBB LDA
Push(220);Push(191);return 33033; // DCBD JSR
}
int B14_DCC0(){
A=NZ(Read(254)); // DCC0 LDA
A=NZ(A|26); // DCC2 ORA
Write(254,A); // DCC4 STA
A=NZ(0); // DCC6 LDA
Write(61,A); // DCC8 STA
Write(117,A); // DCCA STA
return 56524;
}
int B14_DCCC(){
A=NZ(128); // DCCC LDA
Write(181,A); // DCCE STA
A=NZ(1); // DCD0 LDA
Write(182,A); // DCD2 STA
Push(220);Push(214);return 57138; // DCD4 JSR
}
int B14_DCD7(){
A=NZ(15); // DCD7 LDA
X=NZ(32); // DCD9 LDX
return 56539;
}
int B14_DCDB(){
Write(1535+X,A); // DCDB STA
X=NZ(X -1); // DCDE DEX
return !Z?56539:56545; // DCDF BNE
}
int B14_DCE1(){
A=NZ(63); // DCE1 LDA
Y=NZ(32); // DCE3 LDY
Push(220);Push(231);return 50419; // DCE5 JSR
}
int B14_DCE8(){
throw -1; // DCE8 BRK
}
int B14_DCEA(){
A=NZ(20); // DCEA LDA
Write(198,A); // DCEC STA
X=NZ(Read(178)); // DCEE LDX
Write(199,X); // DCF0 STX
Push(220);Push(244);return 50240; // DCF2 JSR
}
int B14_DCF5(){
Push(220);Push(247);return 32768; // DCF5 JSR
}
int B14_DCF8(){
A=NZ(Read(117)); // DCF8 LDA
return N?56587:56572; // DCFA BMI
}
int B14_DCFC(){
A=NZ(Read(132)); // DCFC LDA
A=NZ(A|192); // DCFE ORA
Write(132,A); // DD00 STA
A=NZ(Read(136)); // DD02 LDA
A=LSR(A); // DD04 LSR
X=NZ(A); // DD05 TAX
A=NZ(Read(57569+X)); // DD06 LDA
Write(133,A); // DD09 STA
return 56587;
}
int B14_DD0B(){
A=NZ(24); // DD0B LDA
Write(198,A); // DD0D STA
X=NZ(Read(178)); // DD0F LDX
Write(199,X); // DD11 STX
Push(221);Push(21);return 50240; // DD13 JSR
}
int B14_DD16(){
Push(221);Push(24);return 32768; // DD16 JSR
}
int B14_DD19(){
A=NZ(28); // DD19 LDA
Write(198,A); // DD1B STA
X=NZ(29); // DD1D LDX
Write(199,X); // DD1F STX
Push(221);Push(35);return 50240; // DD21 JSR
}
int B14_DD24(){
Push(221);Push(38);return 51106; // DD24 JSR
}
int B14_DD27(){
X=NZ(0); // DD27 LDX
Write(1727,X); // DD29 STX
A=NZ(12); // DD2C LDA
Write(32768,A); // DD2E STA
Write(40960,X); // DD31 STX
return 56628;
}
int B14_DD34(){
A=NZ(Read(174)); // DD34 LDA
A=NZ(A^128); // DD36 EOR
Write(174,A); // DD38 STA
A=NZ(Read(134)); // DD3A LDA
C=false; // DD3C CLC
Add(64); // DD3D ADC
Write(134,A); // DD3F STA
X=NZ(A); // DD41 TAX
A=NZ(Read(135)); // DD42 LDA
A=NZ(A^128); // DD44 EOR
Write(135,A); // DD46 STA
return !N?56654:56650; // DD48 BPL
}
int B14_DD4A(){
A=NZ(X); // DD4A TXA
A=NZ(A^240); // DD4B EOR
X=NZ(A); // DD4D TAX
return 56654;
}
int B14_DD4E(){
Write(239,X); // DD4E STX
A=NZ(64); // DD50 LDA
Write(228,A); // DD52 STA
Push(221);Push(86);return 50722; // DD54 JSR
}
int B14_DD57(){
A=NZ(20); // DD57 LDA
Write(198,A); // DD59 STA
X=NZ(Read(178)); // DD5B LDX
Write(199,X); // DD5D STX
Push(221);Push(97);return 50240; // DD5F JSR
}
int B14_DD62(){
Push(221);Push(100);return 32774; // DD62 JSR
}
int B14_DD65(){
A=NZ(20); // DD65 LDA
Write(198,A); // DD67 STA
X=NZ(Read(178)); // DD69 LDX
Write(199,X); // DD6B STX
Push(221);Push(111);return 50240; // DD6D JSR
}
int B14_DD70(){
Push(221);Push(114);return 32771; // DD70 JSR
}
int B14_DD73(){
A=NZ(23); // DD73 LDA
Write(198,A); // DD75 STA
X=NZ(29); // DD77 LDX
Write(199,X); // DD79 STX
Push(221);Push(125);return 50240; // DD7B JSR
}
int B14_DD7E(){
A=NZ(Read(136)); // DD7E LDA
A=LSR(A); // DD80 LSR
X=NZ(A); // DD81 TAX
A=NZ(Read(57587+X)); // DD82 LDA
return N?56714:56711; // DD85 BMI
}
int B14_DD87(){
Push(221);Push(137);return 32768; // DD87 JSR
}
int B14_DD8A(){
Push(221);Push(140);return 57097; // DD8A JSR
}
int B14_DD8D(){
Push(221);Push(143);return 32930; // DD8D JSR
}
int B14_DD90(){
A=NZ(23); // DD90 LDA
Write(198,A); // DD92 STA
X=NZ(24); // DD94 LDX
Write(199,X); // DD96 STX
Push(221);Push(154);return 50240; // DD98 JSR
}
int B14_DD9B(){
Push(221);Push(157);return 32771; // DD9B JSR
}
int B14_DD9E(){
Push(221);Push(160);return 57097; // DD9E JSR
}
int B14_DDA1(){
Push(221);Push(163);return 51744; // DDA1 JSR
}
int B14_DDA4(){
Push(221);Push(166);return 50592; // DDA4 JSR
}
int B14_DDA7(){
A=NZ(Read(185)); // DDA7 LDA
return !N?56763:56747; // DDA9 BPL
}
int B14_DDAB(){
A=NZ(Read(1264)); // DDAB LDA
A=NZ(A&224); // DDAE AND
A=NZ(A^224); // DDB0 EOR
return !Z?56763:56756; // DDB2 BNE
}
int B14_DDB4(){
Write(185,A); // DDB4 STA
Write(166,A); // DDB6 STA
return 56822; // DDB8 JMP
}
int B14_DDBB(){
A=NZ(infiniteAmmo?99:Read(184)); // DDBB LDA
return Z?56822:56767; // DDBD BEQ
}
int B14_DDBF(){
A=NZ(Read(245)); // DDBF LDA
A=NZ(A&16); // DDC1 AND
return Z?56822:56773; // DDC3 BEQ
}
int B14_DDC5(){
X=NZ(80); // DDC5 LDX
A=NZ(Read(166)); // DDC7 LDA
A=NZ(A&240); // DDC9 AND
return Z?56795:56781; // DDCB BEQ
}
int B14_DDCD(){
X=NZ(192); // DDCD LDX
Compare(A,80); // DDCF CMP
return Z?56795:56787; // DDD1 BEQ
}
int B14_DDD3(){
X=NZ(96); // DDD3 LDX
Compare(A,192); // DDD5 CMP
return Z?56795:56793; // DDD7 BEQ
}
int B14_DDD9(){
X=NZ(0); // DDD9 LDX
return 56795;
}
int B14_DDDB(){
if(previousWeapon){int t=r[166]&240;X=t==0?96:t==96?192:t==192?80:0;}
Write(166,X); // DDDB STX
A=NZ(Read(1264)); // DDDD LDA
A=NZ(A|224); // DDE0 ORA
Write(1264,A); // DDE2 STA
A=NZ(12); // DDE5 LDA
Push(221);Push(233);return 51392; // DDE7 JSR
}
int B14_DDEA(){
A=NZ(Read(165)); // DDEA LDA
A=NZ(A&3); // DDEC AND
Write(165,A); // DDEE STA
A=NZ(Read(167)); // DDF0 LDA
A=NZ(A&127); // DDF2 AND
Write(167,A); // DDF4 STA
return 56822;
}
int B14_DDF6(){
A=NZ(24); // DDF6 LDA
Write(198,A); // DDF8 STA
X=NZ(A); // DDFA TAX
Write(199,X); // DDFB STX
Push(221);Push(255);return 50240; // DDFD JSR
}
int B14_DE00(){
Push(222);Push(2);return 32777; // DE00 JSR
}
int B14_DE03(){
A=NZ(Read(190)); // DE03 LDA
return !N?56915:56839; // DE05 BPL
}
int B14_DE07(){gameOverScreen=true;
Push(222);Push(9);return 50628; // DE07 JSR
}
int B14_DE0A(){
Push(222);Push(12);return 50300; // DE0A JSR
}
int B14_DE0D(){
A=NZ(24); // DE0D LDA
Write(198,A); // DE0F STA
X=NZ(Read(178)); // DE11 LDX
Write(199,X); // DE13 STX
Push(222);Push(23);return 50240; // DE15 JSR
}
int B14_DE18(){
Push(222);Push(26);return 32771; // DE18 JSR
}
int B14_DE1B(){
Bit(Read(181)); // DE1B BIT
return V?56870:56863; // DE1D BVS
}
int B14_DE1F(){gameOverScreen=false;
A=NZ(0); // DE1F LDA
Write(181,A); // DE21 STA
return 56393; // DE23 JMP
}
int B14_DE26(){gameOverScreen=false;
A=NZ(0); // DE26 LDA
Write(187,A); // DE28 STA
Write(188,A); // DE2A STA
A=NZ(2); // DE2C LDA
Write(190,A); // DE2E STA
A=NZ(Read(136)); // DE30 LDA
A=LSR(A); // DE32 LSR
X=NZ(A); // DE33 TAX
A=NZ(Read(57587+X)); // DE34 LDA
return Z?56915:56889; // DE37 BEQ
}
int B14_DE39(){
Compare(X,17); // DE39 CPX
return !Z?56897:56893; // DE3B BNE
}
int B14_DE3D(){
A=NZ(30); // DE3D LDA
return !Z?56906:56897; // DE3F BNE
}
int B14_DE41(){
A=NZ(Read(136)); // DE41 LDA
C=true; // DE43 SEC
Add(2^255); // DE44 SBC
return C?56906:56904; // DE46 BCS
}
int B14_DE48(){
A=NZ(0); // DE48 LDA
return 56906;
}
int B14_DE4A(){
Write(136,A); // DE4A STA
A=LSR(A); // DE4C LSR
Y=NZ(A); // DE4D TAY
A=NZ(Read(57120+Y)); // DE4E LDA
Write(232,A); // DE51 STA
return 56915;
}
int B14_DE53(){
A=NZ(24); // DE53 LDA
Write(198,A); // DE55 STA
X=NZ(Read(178)); // DE57 LDX
Write(199,X); // DE59 STX
Push(222);Push(93);return 50240; // DE5B JSR
}
int B14_DE5E(){
Push(222);Push(96);return 32774; // DE5E JSR
}
int B14_DE61(){
A=NZ(Read(207)); // DE61 LDA
A=ASL(A); // DE63 ASL
return C?56948:56934; // DE64 BCS
}
int B14_DE66(){
return N?56961:56936; // DE66 BMI
}
int B14_DE68(){
return !Z?56944:56938; // DE68 BNE
}
int B14_DE6A(){
Push(222);Push(108);return 50300; // DE6A JSR
}
int B14_DE6D(){
return 56612; // DE6D JMP
}
int B14_DE70(){
A=NZ(2); // DE70 LDA
Write(190,A); // DE72 STA
return 56948;
}
int B14_DE74(){
A=NZ(0); // DE74 LDA
Write(117,A); // DE76 STA
Push(222);Push(122);return 50628; // DE78 JSR
}
int B14_DE7B(){
Push(222);Push(125);return 50300; // DE7B JSR
}
int B14_DE7E(){
return 56524; // DE7E JMP
}
int B14_DE81(){
Push(222);Push(131);return 50628; // DE81 JSR
}
int B14_DE84(){
Push(222);Push(134);return 50300; // DE84 JSR
}
int B14_DE87(){
A=NZ(Read(136)); // DE87 LDA
C=false; // DE89 CLC
Add(2); // DE8A ADC
Compare(A,32); // DE8C CMP
return !Z?56987:56976; // DE8E BNE
}
int B14_DE90(){
X=NZ(Read(118)); // DE90 LDX
return !N?56987:56980; // DE92 BPL
}
int B14_DE94(){
A=NZ(34); // DE94 LDA
Write(136,A); // DE96 STA
return 57074; // DE98 JMP
}
int B14_DE9B(){
Write(136,A); // DE9B STA
Compare(A,36); // DE9D CMP
return !Z?57046:56993; // DE9F BNE
}
int B14_DEA1(){
A=NZ(Read(187)); // DEA1 LDA
C=false; // DEA3 CLC
Add(232); // DEA4 ADC
Write(187,A); // DEA6 STA
A=NZ(Read(188)); // DEA8 LDA
Add(3); // DEAA ADC
Write(188,A); // DEAC STA
A=NZ(18); // DEAE LDA
Write(61,A); // DEB0 STA
Write(198,A); // DEB2 STA
X=NZ(19); // DEB4 LDX
Write(199,X); // DEB6 STX
Push(222);Push(186);return 50240; // DEB8 JSR
}
int B14_DEBB(){
A=NZ(Read(254)); // DEBB LDA
A=NZ(A&231); // DEBD AND
Write(254,A); // DEBF STA
Write(8193,A); // DEC1 STA
A=NZ(6); // DEC4 LDA
Push(222);Push(200);return 33033; // DEC6 JSR
}
int B14_DEC9(){
A=NZ(Read(254)); // DEC9 LDA
A=NZ(A|26); // DECB ORA
Write(254,A); // DECD STA
A=NZ(0); // DECF LDA
Write(61,A); // DED1 STA
return 56393; // DED3 JMP
}
int B14_DED6(){
A=LSR(A); // DED6 LSR
Y=NZ(A); // DED7 TAY
Y=NZ(Y -1); // DED8 DEY
A=NZ(Read(57587+Y)); // DED9 LDA
return Z?57070:57054; // DEDC BEQ
}
int B14_DEDE(){
Push(222);Push(224);return 57108; // DEDE JSR
}
int B14_DEE1(){
A=NZ(Read(183)); // DEE1 LDA
C=false; // DEE3 CLC
Add(4); // DEE4 ADC
Compare(A,8); // DEE6 CMP
return !C?57068:57066; // DEE8 BCC
}
int B14_DEEA(){
A=NZ(8); // DEEA LDA
return 57068;
}
int B14_DEEC(){
Write(183,A); // DEEC STA
return 57070;
}
int B14_DEEE(){
Y=NZ(Y +1); // DEEE INY
return 57076; // DEEF JMP
}
int B14_DEF2(){
A=LSR(A); // DEF2 LSR
Y=NZ(A); // DEF3 TAY
return 57076;
}
int B14_DEF4(){
A=NZ(Read(57120+Y)); // DEF4 LDA
Write(232,A); // DEF7 STA
A=NZ(128); // DEF9 LDA
Write(117,A); // DEFB STA
A=NZ(Read(57587+Y)); // DEFD LDA
return !N?57094:57090; // DF00 BPL
}
int B14_DF02(){
A=NZ(0); // DF02 LDA
Write(117,A); // DF04 STA
return 57094;
}
int B14_DF06(){
return 56466; // DF06 JMP
}
int B14_DF09(){
A=NZ(28); // DF09 LDA
Write(198,A); // DF0B STA
X=NZ(29); // DF0D LDX
Write(199,X); // DF0F STX
return 50240; // DF11 JMP
}
int B14_DF14(){
A=NZ(Read(187)); // DF14 LDA
C=false; // DF16 CLC
Add(100); // DF17 ADC
return !C?57117:57115; // DF19 BCC
}
int B14_DF1B(){
Write(188,NZ(Read(188) +1)); // DF1B INC
return 57117;
}
int B14_DF1D(){
Write(187,A); // DF1D STA
return 1+PopWord(); // DF1F RTS
}
int B14_DF32(){
A=NZ(Read(136)); // DF32 LDA
A=LSR(A); // DF34 LSR
Y=NZ(A); // DF35 TAY
A=NZ(Read(57551+Y)); // DF36 LDA
Write(178,A); // DF39 STA
A=NZ(26); // DF3B LDA
Write(179,A); // DF3D STA
A=NZ(Read(57587+Y)); // DF3F LDA
Write(137,A); // DF42 STA
X=NZ(Read(232)); // DF44 LDX
A=NZ(Read(49702+X)); // DF46 LDA
Write(176,A); // DF49 STA
A=NZ(Read(49703+X)); // DF4B LDA
Write(177,A); // DF4E STA
X=NZ(0); // DF50 LDX
A=NZ(255); // DF52 LDA
return 57172;
}
int B14_DF54(){
Write(1488+X,A); // DF54 STA
X=NZ(X +1); // DF57 INX
Compare(X,13); // DF58 CPX
return !Z?57172:57180; // DF5A BNE
}
int B14_DF5C(){
X=NZ(0); // DF5C LDX
Write(166,X); // DF5E STX
A=NZ(Read(1264)); // DF60 LDA
A=NZ(A|224); // DF63 ORA
Write(1264,A); // DF65 STA
Y=NZ(6); // DF68 LDY
Write(172,Y); // DF6A STY
Y=NZ(0); // DF6C LDY
Write(138,Y); // DF6E STY
Write(207,Y); // DF70 STY
Write(205,Y); // DF72 STY
Write(253,Y); // DF74 STY
Write(252,Y); // DF76 STY
Write(233,Y); // DF78 STY
Write(219,Y); // DF7A STY
Write(217,Y); // DF7C STY
Write(235,Y); // DF7E STY
Write(210,Y); // DF80 STY
Write(213,Y); // DF82 STY
Write(239,Y); // DF84 STY
Write(173,Y); // DF86 STY
Write(164,Y); // DF88 STY
Write(165,Y); // DF8A STY
Write(175,Y); // DF8C STY
Write(204,Y); // DF8E STY
Write(167,Y); // DF90 STY
Write(227,Y); // DF92 STY
X=NZ(2); // DF94 LDX
Write(221,X); // DF96 STX
X=NZ(X -1); // DF98 DEX
Write(223,X); // DF99 STX
A=NZ(255); // DF9B LDA
Write(220,A); // DF9D STA
A=NZ(224); // DF9F LDA
Write(1264,A); // DFA1 STA
A=NZ(64); // DFA4 LDA
Write(171,A); // DFA6 STA
X=NZ(Read(136)); // DFA8 LDX
A=NZ(Read(57328+X)); // DFAA LDA
Write(16,A); // DFAD STA
A=NZ(Read(57329+X)); // DFAF LDA
Write(17,A); // DFB2 STA
A=NZ(Read(Word(16)+Y)); // DFB4 LDA
Write(234,A); // DFB6 STA
Y=NZ(Y +1); // DFB8 INY
A=NZ(Read(Word(16)+Y)); // DFB9 LDA
Write(224,A); // DFBB STA
Y=NZ(Y +1); // DFBD INY
A=NZ(Read(Word(16)+Y)); // DFBE LDA
Write(225,A); // DFC0 STA
Y=NZ(Y +1); // DFC2 INY
A=NZ(Read(Word(16)+Y)); // DFC3 LDA
Write(226,A); // DFC5 STA
Y=NZ(Y +1); // DFC7 INY
A=NZ(Read(Word(16)+Y)); // DFC8 LDA
Write(230,A); // DFCA STA
Y=NZ(Y +1); // DFCC INY
A=NZ(Read(Word(16)+Y)); // DFCD LDA
Write(208,A); // DFCF STA
Write(216,A); // DFD1 STA
Y=NZ(Y +1); // DFD3 INY
A=NZ(Read(Word(16)+Y)); // DFD4 LDA
Write(209,A); // DFD6 STA
Y=NZ(Y +1); // DFD8 INY
A=NZ(Read(Word(16)+Y)); // DFD9 LDA
Write(211,A); // DFDB STA
Write(218,A); // DFDD STA
Y=NZ(Y +1); // DFDF INY
A=NZ(Read(Word(16)+Y)); // DFE0 LDA
Write(212,A); // DFE2 STA
Y=NZ(Y +1); // DFE4 INY
A=NZ(Read(Word(16)+Y)); // DFE5 LDA
Write(192,A); // DFE7 STA
Y=NZ(Y +1); // DFE9 INY
A=NZ(Read(Word(16)+Y)); // DFEA LDA
Write(193,A); // DFEC STA
Y=NZ(Y +1); // DFEE INY
return 1+PopWord(); // DFEF RTS
}
int B15_E116(){
A=NZ(Read(198)); // E116 LDA
X=NZ(Read(178)); // E118 LDX
Push(225);Push(28);return 50240; // E11A JSR
}
int B15_E11D(){
A=NZ(0); // E11D LDA
Write(15,A); // E11F STA
X=NZ(Read(232)); // E121 LDX
A=NZ(Read(19)); // E123 LDA
A=ASL(A); // E125 ASL
A=ASL(A); // E126 ASL
A=ASL(A); // E127 ASL
Add(wide&&!bossProbe&&arenaRoom()?arenaBase()>>8:Read(17)); // E128 ADC
Y=NZ(A); // E12A TAY
A=NZ(Read(Word(176)+Y)); // E12B LDA
Y=NZ(A); // E12D TAY
A=NZ(Read(57980+Y)); // E12E LDA
C=false; // E131 CLC
Add(Read(58044+X)); // E132 ADC
Write(0,A); // E135 STA
A=NZ(Read(58012+Y)); // E137 LDA
Add(Read(58045+X)); // E13A ADC
Write(1,A); // E13D STA
A=NZ(arenaTerrain()); // E13F LDA
A=LSR(A); // E141 LSR
A=LSR(A); // E142 LSR
A=LSR(A); // E143 LSR
A=LSR(A); // E144 LSR
Write(20,A); // E145 STA
A=NZ(Read(18)); // E147 LDA
A=NZ(A&240); // E149 AND
A=NZ(A|Read(20)); // E14B ORA
A=LSR(A); // E14D LSR
Y=NZ(A); // E14E TAY
A=NZ(Read(Word(0)+Y)); // E14F LDA
return !Z?57691:57683; // E151 BNE
}
int B15_E153(){
A=NZ(Read(198)); // E153 LDA
X=NZ(Read(199)); // E155 LDX
Push(225);Push(89);return 50240; // E157 JSR
}
int B15_E15A(){
return 1+PopWord(); // E15A RTS
}
int B15_E15B(){
Compare(A,Read(58134+X)); // E15B CMP
return C?57773:57696; // E15E BCS
}
int B15_E160(){
Y=NZ(A); // E160 TAY
Compare(A,Read(58104+X)); // E161 CMP
return !C?57726:57702; // E164 BCC
}
int B15_E166(){
A=NZ(arenaTerrain()); // E166 LDA
A=NZ(A&16); // E168 AND
return Z?57773:57708; // E16A BEQ
}
int B15_E16C(){
A=NZ(Y); // E16C TYA
Compare(A,Read(58135+X)); // E16D CMP
A=ROR(A); // E170 ROR
A=LSR(A); // E171 LSR
A=NZ(A^192); // E172 EOR
Write(15,A); // E174 STA
A=NZ(Read(198)); // E176 LDA
X=NZ(Read(199)); // E178 LDX
Push(225);Push(124);return 50240; // E17A JSR
}
int B15_E17D(){
return 1+PopWord(); // E17D RTS
}
int B15_E17E(){
Compare(A,Read(58074+X)); // E17E CMP
return !C?57749:57731; // E181 BCC
}
int B15_E183(){
A=NZ(Y); // E183 TYA
Compare(A,Read(58105+X)); // E184 CMP
A=ROR(A); // E187 ROR
A=LSR(A); // E188 LSR
A=NZ(A^192); // E189 EOR
Write(15,A); // E18B STA
A=NZ(Read(198)); // E18D LDA
X=NZ(Read(199)); // E18F LDX
Push(225);Push(147);return 50240; // E191 JSR
}
int B15_E194(){
return 1+PopWord(); // E194 RTS
}
int B15_E195(){
A=NZ(arenaTerrain()); // E195 LDA
A=NZ(A&16); // E197 AND
return !Z?57773:57755; // E199 BNE
}
int B15_E19B(){
A=NZ(Y); // E19B TYA
Compare(A,Read(58075+X)); // E19C CMP
A=ROR(A); // E19F ROR
A=LSR(A); // E1A0 LSR
A=NZ(A^192); // E1A1 EOR
Write(15,A); // E1A3 STA
A=NZ(Read(198)); // E1A5 LDA
X=NZ(Read(199)); // E1A7 LDX
Push(225);Push(171);return 50240; // E1A9 JSR
}
int B15_E1AC(){
return 1+PopWord(); // E1AC RTS
}
int B15_E1AD(){
A=NZ(Read(198)); // E1AD LDA
X=NZ(Read(199)); // E1AF LDX
Push(225);Push(179);return 50240; // E1B1 JSR
}
int B15_E1B4(){
A=NZ(0); // E1B4 LDA
return 1+PopWord(); // E1B6 RTS
}
int B15_E1B7(){
A=NZ(Read(198)); // E1B7 LDA
X=NZ(Read(178)); // E1B9 LDX
Push(225);Push(189);return 50240; // E1BB JSR
}
int B15_E1BE(){
A=NZ(0); // E1BE LDA
Write(15,A); // E1C0 STA
A=NZ(Read(211)); // E1C2 LDA
Write(17,A); // E1C4 STA
A=NZ(Read(212)); // E1C6 LDA
C=true; // E1C8 SEC
Add(6^255); // E1C9 SBC
Write(16,A); // E1CB STA
return C?57809:57807; // E1CD BCS
}
int B15_E1CF(){
Write(17,NZ(Read(17) -1)); // E1CF DEC
return 57809;
}
int B15_E1D1(){
A=NZ(Read(208)); // E1D1 LDA
Write(19,A); // E1D3 STA
A=NZ(Read(209)); // E1D5 LDA
Write(18,A); // E1D7 STA
A=NZ(3); // E1D9 LDA
Write(149,A); // E1DB STA
X=NZ(Read(232)); // E1DD LDX
return 57823;
}
int B15_E1DF(){
A=NZ(Read(19)); // E1DF LDA
A=ASL(A); // E1E1 ASL
A=ASL(A); // E1E2 ASL
A=ASL(A); // E1E3 ASL
Add(Read(17)); // E1E4 ADC
Y=NZ(A); // E1E6 TAY
A=NZ(Read(Word(176)+Y)); // E1E7 LDA
Y=NZ(A); // E1E9 TAY
A=NZ(Read(57980+Y)); // E1EA LDA
C=false; // E1ED CLC
Add(Read(58044+X)); // E1EE ADC
Write(0,A); // E1F1 STA
A=NZ(Read(58012+Y)); // E1F3 LDA
Add(Read(58045+X)); // E1F6 ADC
Write(1,A); // E1F9 STA
A=NZ(Read(16)); // E1FB LDA
A=LSR(A); // E1FD LSR
A=LSR(A); // E1FE LSR
A=LSR(A); // E1FF LSR
A=LSR(A); // E200 LSR
Write(20,A); // E201 STA
A=NZ(Read(18)); // E203 LDA
A=NZ(A&240); // E205 AND
A=NZ(A|Read(20)); // E207 ORA
A=LSR(A); // E209 LSR
Y=NZ(A); // E20A TAY
A=NZ(Read(Word(0)+Y)); // E20B LDA
Y=NZ(Read(149)); // E20D LDY
Write(144+Y,A); // E20F STA
Compare(Y,2); // E212 CPY
return Z?57906:57878; // E214 BEQ
}
int B15_E216(){
return !C?57893:57880; // E216 BCC
}
int B15_E218(){
A=NZ(Read(16)); // E218 LDA
Add(11); // E21A ADC
Write(16,A); // E21C STA
return !C?57922:57888; // E21E BCC
}
int B15_E220(){
Write(17,NZ(Read(17) +1)); // E220 INC
return 57922; // E222 JMP
}
int B15_E225(){
A=NZ(Read(16)); // E225 LDA
Add(11^255); // E227 SBC
Write(16,A); // E229 STA
return C?57922:57901; // E22B BCS
}
int B15_E22D(){
Write(17,NZ(Read(17) -1)); // E22D DEC
return 57922; // E22F JMP
}
int B15_E232(){
A=NZ(Read(18)); // E232 LDA
Add(6); // E234 ADC
Write(18,A); // E236 STA
Compare(A,240); // E238 CMP
return !C?57922:57916; // E23A BCC
}
int B15_E23C(){
A=NZ(A&15); // E23C AND
Write(18,A); // E23E STA
Write(19,NZ(Read(19) +1)); // E240 INC
return 57922;
}
int B15_E242(){
Write(149,NZ(Read(149) -1)); // E242 DEC
return !N?57823:57926; // E244 BPL
}
int B15_E246(){
Y=NZ(3); // E246 LDY
return 57928;
}
int B15_E248(){
A=NZ(Read(144+Y)); // E248 LDA
Compare(A,Read(58164+X)); // E24B CMP
return C?57948:57936; // E24E BCS
}
int B15_E250(){
Compare(A,Read(58134+X)); // E250 CMP
return !C?57948:57941; // E253 BCC
}
int B15_E255(){
A=NZ(Read(57976+Y)); // E255 LDA
A=NZ(A|Read(15)); // E258 ORA
Write(15,A); // E25A STA
return 57948;
}
int B15_E25C(){
Y=NZ(Y -1); // E25C DEY
return !N?57928:57951; // E25D BPL
}
int B15_E25F(){
A=NZ(Read(15)); // E25F LDA
A=NZ(A&32); // E261 AND
Write(130,A); // E263 STA
Write(131,A); // E265 STA
A=NZ(Read(15)); // E267 LDA
A=ASL(A); // E269 ASL
A=NZ(A&32); // E26A AND
Write(128,A); // E26C STA
Write(129,A); // E26E STA
A=NZ(Read(198)); // E270 LDA
X=NZ(Read(199)); // E272 LDX
Push(226);Push(118);return 50240; // E274 JSR
}
int B15_E277(){
return 1+PopWord(); // E277 RTS
}
int B15_E352(){
A=NZ(79); // E352 LDA
Write(197,A); // E354 STA
Push(227);Push(88);return 41067; // E356 JSR
}
int B15_E359(){
Push(227);Push(91);return 41113; // E359 JSR
}
int B15_E35C(){
A=NZ(A&96); // E35C AND
return Z?58224:58208; // E35E BEQ
}
int B15_E360(){
A=ASL(A); // E360 ASL
return !N?58221:58211; // E361 BPL
}
int B15_E363(){
A=NZ(128); // E363 LDA
Write(118,A); // E365 STA
Push(227);Push(105);return 43598; // E367 JSR
}
int B15_E36A(){
return 33046; // E36A JMP
}
int B15_E36D(){
Push(227);Push(111);return 41110; // E36D JSR
}
int B15_E370(){
A=NZ(Read(26)); // E370 LDA
A=NZ(A&7); // E372 AND
Push(227);Push(118);return 50568; // E374 JSR
}
int B15_E381(){
X=NZ(Read(31)); // E381 LDX
A=NZ(Read(180)); // E383 LDA
A=NZ(A&31); // E385 AND
return !Z?58303:58249; // E387 BNE
}
int B15_E389(){
Push(227);Push(139);return 48237; // E389 JSR
}
int B15_E38C(){
Push(227);Push(142);return 47892; // E38C JSR
}
int B15_E38F(){
A=NZ(Read(32)); // E38F LDA
A=NZ(A&128); // E391 AND
A=LSR(A); // E393 LSR
if(wide&&stage>=16&&X==0)A=NZ(towerFacing(A));Write(1360,A); // E394 STA
A=NZ(Read(114)); // E397 LDA
A=LSR(A); // E399 LSR
return !C?58277:58268; // E39A BCC
}
int B15_E39C(){
A=NZ(Read(38)); // E39C LDA
Compare(A,64); // E39E CMP
return !C?58337:58274; // E3A0 BCC
}
int B15_E3A2(){
return 58364; // E3A2 JMP
}
int B15_E3A5(){
A=NZ(Read(38)); // E3A5 LDA
Compare(A,56); // E3A7 CMP
return !C?58337:58283; // E3A9 BCC
}
int B15_E3AB(){
A=NZ(Read(26)); // E3AB LDA
A=NZ(A&248); // E3AD AND
A=NZ(A|1); // E3AF ORA
Write(26,A); // E3B1 STA
A=NZ(192); // E3B3 LDA
Write(114,A); // E3B5 STA
A=NZ(0); // E3B7 LDA
Write(112,A); // E3B9 STA
Write(113,A); // E3BB STA
Write(115,A); // E3BD STA
return 58303;
}
int B15_E3BF(){
A=NZ(90); // E3BF LDA
return 58804; // E3C1 JMP
}
int B15_E3C4(){
X=NZ(Read(31)); // E3C4 LDX
A=NZ(Read(1360+X)); // E3C6 LDA
A=ASL(A); // E3C9 ASL
A=NZ(A&128); // E3CA AND
A=NZ(A|32); // E3CC ORA
Write(32,A); // E3CE STA
A=NZ(Read(114)); // E3D0 LDA
return !N?58327:58324; // E3D2 BPL
}
int B15_E3D4(){
return 58545; // E3D4 JMP
}
int B15_E3D7(){
A=NZ(Read(112)); // E3D7 LDA
C=true; // E3D9 SEC
Add(11^255); // E3DA SBC
return !C?58337:58334; // E3DC BCC
}
int B15_E3DE(){
return 58517; // E3DE JMP
}
int B15_E3E1(){
A=NZ(Read(209)); // E3E1 LDA
Compare(A,126); // E3E3 CMP
return C?58449:58343; // E3E5 BCS
}
int B15_E3E7(){
Push(227);Push(233);return 47892; // E3E7 JSR
}
int B15_E3EA(){
Y=NZ(192); // E3EA LDY
A=NZ(Read(1360+X)); // E3EC LDA
A=ASL(A); // E3EF ASL
return N?58355:58354; // E3F0 BMI
}
int B15_E3F2(){
Y=NZ(Y +1); // E3F2 INY
return 58355;
}
int B15_E3F3(){
Write(36,A); // E3F3 STA
A=NZ(A^Read(32)); // E3F5 EOR
return !N?58384:58361; // E3F7 BPL
}
int B15_E3F9(){
Push(227);Push(251);return 41080; // E3F9 JSR
}
int B15_E3FC(){
A=NZ(Read(26)); // E3FC LDA
A=NZ(A&248); // E3FE AND
A=NZ(A|3); // E400 ORA
Write(26,A); // E402 STA
A=NZ(0); // E404 LDA
Write(114,A); // E406 STA
Write(115,A); // E408 STA
Push(228);Push(12);return 58943; // E40A JSR
}
int B15_E40D(){
return 58810; // E40D JMP
}
int B15_E410(){
A=NZ(Read(36)); // E410 LDA
A=NZ(A^Read(1424+X)); // E412 EOR
return N?58406:58391; // E415 BMI
}
int B15_E417(){
A=NZ(Read(1424+X)); // E417 LDA
return !N?58398:58396; // E41A BPL
}
int B15_E41C(){
A=NZ(A^255); // E41C EOR
return 58398;
}
int B15_E41E(){
Compare(A,72); // E41E CMP
return C?58406:58402; // E420 BCS
}
int B15_E422(){
A=NZ(Y); // E422 TYA
A=NZ(A^3); // E423 EOR
Y=NZ(A); // E425 TAY
return 58406;
}
int B15_E426(){
A=NZ(Read(221)); // E426 LDA
A=NZ(A&3); // E428 AND
return !Z?58418:58412; // E42A BNE
}
int B15_E42C(){
Write(114,A); // E42C STA
A=NZ(32); // E42E LDA
return !Z?58424:58418; // E430 BNE
}
int B15_E432(){
A=NZ(1); // E432 LDA
Write(114,A); // E434 STA
A=NZ(64); // E436 LDA
return 58424;
}
int B15_E438(){
Write(113,A); // E438 STA
A=NZ(Read(26)); // E43A LDA
A=NZ(A&248); // E43C AND
A=NZ(A|2); // E43E ORA
Write(26,A); // E440 STA
A=NZ(Y); // E442 TYA
A=NZ(A&191); // E443 AND
Write(114,A); // E445 STA
A=NZ(0); // E447 LDA
Write(1520+X,A); // E449 STA
Write(115,A); // E44C STA
return 58652; // E44E JMP
}
int B15_E451(){
A=NZ(Read(167)); // E451 LDA
return !N?58460:58453; // E453 BPL
}
int B15_E455(){
A=NZ(A&3); // E455 AND
return Z?58460:58457; // E457 BEQ
}
int B15_E459(){
return 58343; // E459 JMP
}
int B15_E45C(){
Push(228);Push(94);return 48237; // E45C JSR
}
int B15_E45F(){
A=NZ(Read(38)); // E45F LDA
Compare(A,48); // E461 CMP
return !C?58472:58469; // E463 BCC
}
int B15_E465(){
return 58343; // E465 JMP
}
int B15_E468(){
Push(228);Push(106);return 48237; // E468 JSR
}
int B15_E46B(){
A=NZ(Read(38)); // E46B LDA
Compare(A,48); // E46D CMP
return C?58469:58481; // E46F BCS
}
int B15_E471(){
Push(228);Push(115);return 47892; // E471 JSR
}
int B15_E474(){
A=NZ(Read(32)); // E474 LDA
A=NZ(A&128); // E476 AND
A=LSR(A); // E478 LSR
if(wide&&stage>=16&&X==0)A=NZ(towerFacing(A));Write(1360,A); // E479 STA
A=NZ(Read(26)); // E47C LDA
A=NZ(A&248); // E47E AND
A=NZ(A|4); // E480 ORA
Write(26,A); // E482 STA
A=NZ(4); // E484 LDA
Write(115,A); // E486 STA
Write(1520+X,A); // E488 STA
A=NZ(0); // E48B LDA
Write(1473,A); // E48D STA
Write(114,A); // E490 STA
return 58847; // E492 JMP
}
int B15_E495(){
Write(112,A); // E495 STA
A=LSR(A); // E497 LSR
A=LSR(A); // E498 LSR
A=LSR(A); // E499 LSR
Y=NZ(A); // E49A TAY
return !C?58526:58525; // E49B BCC
}
int B15_E49D(){
Y=NZ(Y +1); // E49D INY
return 58526;
}
int B15_E49E(){
Write(34,Y); // E49E STY
Push(228);Push(162);return 47973; // E4A0 JSR
}
int B15_E4A3(){
Y=NZ(94); // E4A3 LDY
A=NZ(Read(34)); // E4A5 LDA
Compare(A,16); // E4A7 CMP
return !C?58541:58539; // E4A9 BCC
}
int B15_E4AB(){
Y=NZ(90); // E4AB LDY
return 58541;
}
int B15_E4AD(){
A=NZ(Y); // E4AD TYA
return 58804; // E4AE JMP
}
int B15_E4B1(){
A=NZ(Read(114)); // E4B1 LDA
A=NZ(A&32); // E4B3 AND
return !Z?58577:58551; // E4B5 BNE
}
int B15_E4B7(){
Write(115,NZ(Read(115) +1)); // E4B7 INC
A=NZ(Read(115)); // E4B9 LDA
Compare(A,5); // E4BB CMP
return !C?58569:58559; // E4BD BCC
}
int B15_E4BF(){
A=NZ(0); // E4BF LDA
Write(115,A); // E4C1 STA
A=NZ(Read(114)); // E4C3 LDA
A=NZ(A|32); // E4C5 ORA
Write(114,A); // E4C7 STA
return 58569;
}
int B15_E4C9(){
A=NZ(92); // E4C9 LDA
Write(1392,A); // E4CB STA
return 58877; // E4CE JMP
}
int B15_E4D1(){
A=NZ(Read(112)); // E4D1 LDA
C=false; // E4D3 CLC
Add(7); // E4D4 ADC
Compare(A,64); // E4D6 CMP
return !C?58588:58586; // E4D8 BCC
}
int B15_E4DA(){
A=NZ(56); // E4DA LDA
return 58588;
}
int B15_E4DC(){
Write(112,A); // E4DC STA
A=LSR(A); // E4DE LSR
A=LSR(A); // E4DF LSR
A=LSR(A); // E4E0 LSR
Y=NZ(A); // E4E1 TAY
return !C?58597:58596; // E4E2 BCC
}
int B15_E4E4(){
Y=NZ(Y +1); // E4E4 INY
return 58597;
}
int B15_E4E5(){
Write(34,Y); // E4E5 STY
Push(228);Push(233);return 47973; // E4E7 JSR
}
int B15_E4EA(){
A=NZ(Read(221)); // E4EA LDA
A=NZ(A&3); // E4EC AND
Compare(A,1); // E4EE CMP
return !Z?58627:58610; // E4F0 BNE
}
int B15_E4F2(){
A=NZ(Read(221)); // E4F2 LDA
A=ASL(A); // E4F4 ASL
A=ASL(A); // E4F5 ASL
A=NZ(A^Read(32)); // E4F6 EOR
return !N?58627:58618; // E4F8 BPL
}
int B15_E4FA(){
A=NZ(Read(114)); // E4FA LDA
A=NZ(A&127); // E4FC AND
Write(114,A); // E4FE STA
return 58647; // E500 JMP
}
int B15_E503(){
A=NZ(Read(1424+X)); // E503 LDA
return !N?58634:58632; // E506 BPL
}
int B15_E508(){
A=NZ(A^255); // E508 EOR
return 58634;
}
int B15_E50A(){
Compare(A,48); // E50A CMP
return !C?58618:58638; // E50C BCC
}
int B15_E50E(){
Push(229);Push(16);return 48237; // E50E JSR
}
int B15_E511(){
A=NZ(Read(38)); // E511 LDA
Compare(A,48); // E513 CMP
return !C?58618:58647; // E515 BCC
}
int B15_E517(){
A=NZ(94); // E517 LDA
return 58804; // E519 JMP
}
int B15_E51C(){
X=NZ(Read(31)); // E51C LDX
Bit(Read(114)); // E51E BIT
return V?58661:58658; // E520 BVS
}
int B15_E522(){
return 58755; // E522 JMP
}
int B15_E525(){
A=NZ(Read(114)); // E525 LDA
A=NZ(A&4); // E527 AND
return Z?58690:58667; // E529 BEQ
}
int B15_E52B(){
Write(115,NZ(Read(115) -1)); // E52B DEC
return !N?58685:58671; // E52D BPL
}
int B15_E52F(){
A=NZ(Read(26)); // E52F LDA
A=NZ(A&248); // E531 AND
Write(26,A); // E533 STA
A=NZ(1); // E535 LDA
Write(114,A); // E537 STA
A=NZ(90); // E539 LDA
return !Z?58687:58685; // E53B BNE
}
int B15_E53D(){
A=NZ(91); // E53D LDA
return 58687;
}
int B15_E53F(){
return 58804; // E53F JMP
}
int B15_E542(){
A=NZ(Read(113)); // E542 LDA
C=false; // E544 CLC
Add(4); // E545 ADC
Write(113,A); // E547 STA
A=LSR(A); // E549 LSR
A=LSR(A); // E54A LSR
A=LSR(A); // E54B LSR
Y=NZ(A); // E54C TAY
return !C?58704:58703; // E54D BCC
}
int B15_E54F(){
Y=NZ(Y +1); // E54F INY
return 58704;
}
int B15_E550(){
Write(35,Y); // E550 STY
A=NZ(4); // E552 LDA
Write(34,A); // E554 STA
Y=NZ(48); // E556 LDY
A=NZ(Read(114)); // E558 LDA
A=LSR(A); // E55A LSR
return !C?58719:58717; // E55B BCC
}
int B15_E55D(){
Y=NZ(176); // E55D LDY
return 58719;
}
int B15_E55F(){
Write(32,Y); // E55F STY
Push(229);Push(99);return 47973; // E561 JSR
}
int B15_E564(){
Push(229);Push(102);return 58918; // E564 JSR
}
int B15_E567(){
A=NZ(Read(1456)); // E567 LDA
Compare(A,175); // E56A CMP
return !C?58752:58734; // E56C BCC
}
int B15_E56E(){
A=NZ(175); // E56E LDA
Write(1456,A); // E570 STA
A=NZ(4); // E573 LDA
Write(115,A); // E575 STA
A=NZ(A|Read(114)); // E577 ORA
Write(114,A); // E579 STA
A=NZ(91); // E57B LDA
Write(1392,A); // E57D STA
return 58752;
}
int B15_E580(){
return 58877; // E580 JMP
}
int B15_E583(){
A=NZ(Read(113)); // E583 LDA
C=true; // E585 SEC
Add(4^255); // E586 SBC
Write(113,A); // E588 STA
A=LSR(A); // E58A LSR
A=LSR(A); // E58B LSR
A=LSR(A); // E58C LSR
Y=NZ(A); // E58D TAY
return !C?58769:58768; // E58E BCC
}
int B15_E590(){
Y=NZ(Y +1); // E590 INY
return 58769;
}
int B15_E591(){
Write(35,Y); // E591 STY
return !Z?58781:58773; // E593 BNE
}
int B15_E595(){
A=NZ(Read(114)); // E595 LDA
A=NZ(A&187); // E597 AND
A=NZ(A|64); // E599 ORA
Write(114,A); // E59B STA
return 58781;
}
int B15_E59D(){
A=NZ(4); // E59D LDA
Write(34,A); // E59F STA
Y=NZ(112); // E5A1 LDY
A=NZ(Read(114)); // E5A3 LDA
A=LSR(A); // E5A5 LSR
return !C?58794:58792; // E5A6 BCC
}
int B15_E5A8(){
Y=NZ(240); // E5A8 LDY
return 58794;
}
int B15_E5AA(){
Write(32,Y); // E5AA STY
Push(229);Push(174);return 47973; // E5AC JSR
}
int B15_E5AF(){
Push(229);Push(177);return 58918; // E5AF JSR
}
int B15_E5B2(){
A=NZ(93); // E5B2 LDA
return 58804;
}
int B15_E5B4(){
Write(1392,A); // E5B4 STA
return 58877; // E5B7 JMP
}
int B15_E5BA(){
X=NZ(Read(31)); // E5BA LDX
A=NZ(Read(114)); // E5BC LDA
Y=NZ(A); // E5BE TAY
A=NZ(Read(48832+Y)); // E5BF LDA
Write(1392,A); // E5C2 STA
A=NZ(Read(180)); // E5C5 LDA
A=LSR(A); // E5C7 LSR
return !C?58842:58826; // E5C8 BCC
}
int B15_E5CA(){
Y=NZ(Y +1); // E5CA INY
Compare(Y,11); // E5CB CPY
return !C?58842:58831; // E5CD BCC
}
int B15_E5CF(){
A=NZ(Read(26)); // E5CF LDA
A=NZ(A&248); // E5D1 AND
Write(26,A); // E5D3 STA
Y=NZ(0); // E5D5 LDY
Write(1520,Y); // E5D7 STY
return 58842;
}
int B15_E5DA(){
Write(114,Y); // E5DA STY
return 58877; // E5DC JMP
}
int B15_E5DF(){
X=NZ(Read(31)); // E5DF LDX
A=NZ(Read(114)); // E5E1 LDA
Y=NZ(A); // E5E3 TAY
A=NZ(Read(48826+Y)); // E5E4 LDA
Write(1392,A); // E5E7 STA
Y=NZ(Y +1); // E5EA INY
Compare(Y,6); // E5EB CPY
return !C?58875:58863; // E5ED BCC
}
int B15_E5EF(){
Write(115,NZ(Read(115) -1)); // E5EF DEC
return !N?58870:58867; // E5F1 BPL
}
int B15_E5F3(){
return 58337; // E5F3 JMP
}
int B15_E5F6(){
Y=NZ(0); // E5F6 LDY
Write(1521,Y); // E5F8 STY
return 58875;
}
int B15_E5FB(){
Write(114,Y); // E5FB STY
return 58877;
}
int B15_E5FD(){
X=NZ(Read(31)); // E5FD LDX
A=NZ(Read(26)); // E5FF LDA
Write(1472+X,A); // E601 STA
A=NZ(Read(1392+X)); // E604 LDA
C=true; // E607 SEC
Add(84^255); // E608 SBC
Y=NZ(A); // E60A TAY
A=NZ(Read(1360+X)); // E60B LDA
A=ASL(A); // E60E ASL
return N?58902:58897; // E60F BMI
}
int B15_E611(){
A=NZ(Read(48758+Y)); // E611 LDA
return !Z?58905:58902; // E614 BNE
}
int B15_E616(){
A=NZ(Read(48777+Y)); // E616 LDA
return 58905;
}
int B15_E619(){
Write(34,A); // E619 STA
A=NZ(Read(48796+Y)); // E61B LDA
Write(35,A); // E61E STA
Push(230);Push(34);return 48149; // E620 JSR
}
int B15_E623(){
return 33046; // E623 JMP
}
int B15_E626(){
A=NZ(Read(1424)); // E626 LDA
Y=NZ(Read(32)); // E629 LDY
return N?58933:58925; // E62B BMI
}
int B15_E62D(){
Compare(A,208); // E62D CMP
return !C?58942:58929; // E62F BCC
}
int B15_E631(){
A=NZ(208); // E631 LDA
return C?58939:58933; // E633 BCS
}
int B15_E635(){
Compare(A,48); // E635 CMP
return C?58942:58937; // E637 BCS
}
int B15_E639(){
A=NZ(48); // E639 LDA
return 58939;
}
int B15_E63B(){
Write(1424,A); // E63B STA
return 58942;
}
int B15_E63E(){
return 1+PopWord(); // E63E RTS
}
int B15_E63F(){
A=NZ(1); // E63F LDA
Write(0,A); // E641 STA
A=NZ(6); // E643 LDA
Write(2,A); // E645 STA
A=NZ(Read(1456)); // E647 LDA
C=true; // E64A SEC
Add(32^255); // E64B SBC
Write(3,A); // E64D STA
A=NZ(Read(1360)); // E64F LDA
A=ASL(A); // E652 ASL
return N?58974:58965; // E653 BMI
}
int B15_E655(){
A=NZ(Read(1424)); // E655 LDA
C=true; // E658 SEC
Add(6^255); // E659 SBC
return 58980; // E65B JMP
}
int B15_E65E(){
A=NZ(Read(1424)); // E65E LDA
C=false; // E661 CLC
Add(6); // E662 ADC
return 58980;
}
int B15_E664(){
Write(1,A); // E664 STA
A=NZ(9); // E666 LDA
Push(230);Push(106);return 38928; // E668 JSR
}
int B15_E66B(){
A=NZ(Read(4)); // E66B LDA
C=false; // E66D CLC
Add(7); // E66E ADC
Y=NZ(A); // E670 TAY
A=NZ(Read(1360)); // E671 LDA
A=NZ(A&64); // E674 AND
Write(1520+Y,A); // E676 STA
A=NZ(128); // E679 LDA
Write(1520+Y,A); // E67B STA
A=ASL(A); // E67E ASL
Write(1268+Y,A); // E67F STA
Write(33,Y); // E682 STY
A=NZ(8); // E684 LDA
Write(34,A); // E686 STA
Write(35,A); // E688 STA
Push(230);Push(140);return 48149; // E68A JSR
}
int B15_E68D(){
X=NZ(Read(31)); // E68D LDX
Write(33,X); // E68F STX
return 1+PopWord(); // E691 RTS
}
int B15_E692(){
Push(230);Push(148);return 41067; // E692 JSR
}
int B15_E695(){
Push(230);Push(151);return 41113; // E695 JSR
}
int B15_E698(){
A=NZ(A&159); // E698 AND
Write(1472+X,A); // E69A STA
Write(26,A); // E69D STA
Push(230);Push(161);return 48194; // E69F JSR
}
int B15_E6A2(){
A=NZ(Read(34)); // E6A2 LDA
return Z?59054:59046; // E6A4 BEQ
}
int B15_E6A6(){
Write(16,X); // E6A6 STX
Push(230);Push(170);return 51413; // E6A8 JSR
}
int B15_E6AB(){
return 33046; // E6AB JMP
}
int B15_E6AE(){
A=NZ(Read(1520+X)); // E6AE LDA
return !N?59162:59059; // E6B1 BPL
}
int B15_E6B3(){
A=NZ(Read(180)); // E6B3 LDA
A=LSR(A); // E6B5 LSR
return !C?59067:59064; // E6B6 BCC
}
int B15_E6B8(){
return 33046; // E6B8 JMP
}
int B15_E6BB(){
A=NZ(Read(114)); // E6BB LDA
Compare(A,9); // E6BD CMP
return C?59106:59073; // E6BF BCS
}
int B15_E6C1(){
A=LSR(A); // E6C1 LSR
return !C?59098:59076; // E6C2 BCC
}
int B15_E6C4(){
A=NZ(A&1); // E6C4 AND
Y=NZ(A); // E6C6 TAY
A=NZ(Read(48843+Y)); // E6C7 LDA
Write(1392+X,A); // E6CA STA
A=NZ(Read(48845+Y)); // E6CD LDA
Write(34,A); // E6D0 STA
Write(35,A); // E6D2 STA
Push(230);Push(214);return 48149; // E6D4 JSR
}
int B15_E6D7(){
return 33046; // E6D7 JMP
}
int B15_E6DA(){
A=NZ(32); // E6DA LDA
Write(1392+X,A); // E6DC STA
return 33046; // E6DF JMP
}
int B15_E6E2(){
A=NZ(17); // E6E2 LDA
Push(230);Push(230);return 51392; // E6E4 JSR
}
int B15_E6E7(){
A=NZ(Read(1456)); // E6E7 LDA
C=true; // E6EA SEC
Add(8^255); // E6EB SBC
Write(1456+X,A); // E6ED STA
A=NZ(103); // E6F0 LDA
Write(1392+X,A); // E6F2 STA
A=NZ(Read(1360)); // E6F5 LDA
A=NZ(A&64); // E6F8 AND
Write(1520+X,A); // E6FA STA
return !Z?59146:59135; // E6FD BNE
}
int B15_E6FF(){
A=NZ(Read(1424)); // E6FF LDA
C=false; // E702 CLC
Add(48); // E703 ADC
return !C?59154:59143; // E705 BCC
}
int B15_E707(){
return 59255; // E707 JMP
}
int B15_E70A(){
A=NZ(Read(1424)); // E70A LDA
C=true; // E70D SEC
Add(48^255); // E70E SBC
return !C?59255:59154; // E710 BCC
}
int B15_E712(){
Write(1424+X,A); // E712 STA
A=NZ(0); // E715 LDA
Write(1268+X,A); // E717 STA
return 59162;
}
int B15_E71A(){
A=NZ(2); // E71A LDA
C=false; // E71C CLC
Add(Read(1268+X)); // E71D ADC
Write(1268+X,A); // E720 STA
A=LSR(A); // E723 LSR
A=LSR(A); // E724 LSR
Y=NZ(A); // E725 TAY
return !C?59177:59176; // E726 BCC
}
int B15_E728(){
Y=NZ(Y +1); // E728 INY
return 59177;
}
int B15_E729(){
Compare(Y,5); // E729 CPY
return !C?59183:59181; // E72B BCC
}
int B15_E72D(){
Y=NZ(4); // E72D LDY
return 59183;
}
int B15_E72F(){
Write(34,Y); // E72F STY
A=NZ(0); // E731 LDA
Write(35,A); // E733 STA
A=NZ(Read(1520+X)); // E735 LDA
A=ASL(A); // E738 ASL
A=NZ(A&128); // E739 AND
A=NZ(A|32); // E73B ORA
Write(32,A); // E73D STA
Push(231);Push(65);return 47973; // E73F JSR
}
int B15_E742(){
A=NZ(Read(1520+X)); // E742 LDA
A=NZ(A&3); // E745 AND
Y=NZ(A); // E747 TAY
A=NZ(Read(48847+Y)); // E748 LDA
Write(1392+X,A); // E74B STA
A=NZ(Read(180)); // E74E LDA
A=LSR(A); // E750 LSR
return !C?59239:59219; // E751 BCC
}
int B15_E753(){
Write(1520+X,NZ(Read(1520+X) +1)); // E753 INC
A=NZ(Read(1520+X)); // E756 LDA
A=NZ(A&7); // E759 AND
Compare(A,3); // E75B CMP
return !C?59239:59231; // E75D BCC
}
int B15_E75F(){
A=NZ(Read(1520+X)); // E75F LDA
A=NZ(A&64); // E762 AND
Write(1520+X,A); // E764 STA
return 59239;
}
int B15_E767(){
A=NZ(18); // E767 LDA
Write(34,A); // E769 STA
Write(35,A); // E76B STA
Push(231);Push(111);return 48149; // E76D JSR
}
int B15_E770(){
Push(231);Push(114);return 48194; // E770 JSR
}
int B15_E773(){
A=NZ(Read(34)); // E773 LDA
return Z?59262:59255; // E775 BEQ
}
int B15_E777(){
A=NZ(Read(31)); // E777 LDA
Write(16,A); // E779 STA
Push(231);Push(125);return 51413; // E77B JSR
}
int B15_E77E(){
return 33046; // E77E JMP
}
int B15_E781(){
A=NZ(67); // E781 LDA
Write(197,A); // E783 STA
Push(231);Push(135);return 41067; // E785 JSR
}
int B15_E788(){
Push(231);Push(138);return 41113; // E788 JSR
}
int B15_E78B(){
A=NZ(A&96); // E78B AND
return Z?59328:59279; // E78D BEQ
}
int B15_E78F(){
A=ASL(A); // E78F ASL
return !N?59325:59282; // E790 BPL
}
int B15_E792(){
A=NZ(Read(26)); // E792 LDA
A=NZ(A&16); // E794 AND
return !Z?59322:59288; // E796 BNE
}
int B15_E798(){
Write(1268+X,A); // E798 STA
Write(1520+X,A); // E79B STA
A=NZ(Read(118)); // E79E LDA
A=NZ(A|64); // E7A0 ORA
Write(118,A); // E7A2 STA
A=NZ(Read(221)); // E7A4 LDA
A=NZ(A&128); // E7A6 AND
A=NZ(A^128); // E7A8 EOR
A=LSR(A); // E7AA LSR
Write(1360+X,A); // E7AB STA
A=NZ(3); // E7AE LDA
Write(164,A); // E7B0 STA
A=NZ(Read(26)); // E7B2 LDA
A=NZ(A&96); // E7B4 AND
A=NZ(A|16); // E7B6 ORA
Write(26,A); // E7B8 STA
return 59322;
}
int B15_E7BA(){
return 48308; // E7BA JMP
}
int B15_E7BD(){
Push(231);Push(191);return 41110; // E7BD JSR
}
int B15_E7C0(){
A=NZ(Read(26)); // E7C0 LDA
A=NZ(A&7); // E7C2 AND
Push(231);Push(198);return 50568; // E7C4 JSR
}
int B15_E7CF(){
X=NZ(Read(31)); // E7CF LDX
Push(231);Push(211);return 47892; // E7D1 JSR
}
int B15_E7D4(){
A=NZ(Read(32)); // E7D4 LDA
A=NZ(A&128); // E7D6 AND
A=LSR(A); // E7D8 LSR
Write(38,A); // E7D9 STA
A=NZ(Read(1360+X)); // E7DB LDA
A=NZ(A&3); // E7DE AND
A=NZ(A|Read(38)); // E7E0 ORA
if(wide&&stage>=16&&X==0)A=NZ(towerFacing(A));Write(1360+X,A); // E7E2 STA
Push(231);Push(231);return 48237; // E7E5 JSR
}
int B15_E7E8(){
A=NZ(Read(38)); // E7E8 LDA
Compare(A,64); // E7EA CMP
return C?59464:59374; // E7EC BCS
}
int B15_E7EE(){
A=NZ(128); // E7EE LDA
Write(1520+X,A); // E7F0 STA
return 59379;
}
int B15_E7F3(){
A=NZ(Read(164)); // E7F3 LDA
return !N?59408:59383; // E7F5 BPL
}
int B15_E7F7(){
A=NZ(Read(26)); // E7F7 LDA
A=NZ(A&248); // E7F9 AND
A=NZ(A|2); // E7FB ORA
Write(26,A); // E7FD STA
A=NZ(Read(1424+X)); // E7FF LDA
A=NZ(A&128); // E802 AND
A=LSR(A); // E804 LSR
Write(1360+X,A); // E805 STA
A=NZ(0); // E808 LDA
Write(1520+X,A); // E80A STA
return 59721; // E80D JMP
}
int B15_E810(){
Write(1311,NZ(Read(1311) +1)); // E810 INC
A=NZ(Read(1311)); // E813 LDA
A=NZ(A&15); // E816 AND
Y=NZ(A); // E818 TAY
A=NZ(Read(48613+Y)); // E819 LDA
return !Z?59439:59422; // E81C BNE
}
int B15_E81E(){
Write(1268+X,A); // E81E STA
Write(1520+X,A); // E821 STA
A=NZ(Read(26)); // E824 LDA
A=NZ(A&248); // E826 AND
A=NZ(A|3); // E828 ORA
Write(26,A); // E82A STA
return 59814; // E82C JMP
}
int B15_E82F(){
Write(1520+X,A); // E82F STA
A=NZ(Read(26)); // E832 LDA
A=NZ(A&248); // E834 AND
A=NZ(A|1); // E836 ORA
Write(26,A); // E838 STA
Push(232);Push(60);return 47892; // E83A JSR
}
int B15_E83D(){
A=NZ(Read(32)); // E83D LDA
A=NZ(A&128); // E83F AND
A=LSR(A); // E841 LSR
if(wide&&stage>=16&&X==0)A=NZ(towerFacing(A));Write(1360+X,A); // E842 STA
return 59488; // E845 JMP
}
int B15_E848(){
A=NZ(Read(1520+X)); // E848 LDA
A=LSR(A); // E84B LSR
return C?59480:59470; // E84C BCS
}
int B15_E84E(){
Write(1295,NZ(Read(1295) +1)); // E84E INC
A=NZ(Read(1295)); // E851 LDA
A=NZ(A&31); // E854 AND
return Z?59379:59480; // E856 BEQ
}
int B15_E858(){
A=NZ(156); // E858 LDA
Write(1392+X,A); // E85A STA
return 59932; // E85D JMP
}
int B15_E860(){
X=NZ(Read(31)); // E860 LDX
A=NZ(Read(1520+X)); // E862 LDA
A=ASL(A); // E865 ASL
return !N?59605:59496; // E866 BPL
}
int B15_E868(){if(wide&&stage==17)r[1360]=towerFacing(r[1360]);
A=NZ(Read(1520+X)); // E868 LDA
A=NZ(A&191); // E86B AND
Write(1520+X,A); // E86D STA
A=NZ(Read(164)); // E870 LDA
A=NZ(A|128); // E872 ORA
Write(164,A); // E874 STA
A=NZ(Read(1360)); // E876 LDA
A=NZ(A&64); // E879 AND
Write(1367,A); // E87B STA
A=ASL(A); // E87E ASL
return N?59537:59521; // E87F BMI
}
int B15_E881(){
A=NZ(Read(1424)); // E881 LDA
C=false; // E884 CLC
Add(40); // E885 ADC
return !C?59545:59529; // E887 BCC
}
int B15_E889(){
A=NZ(Read(164)); // E889 LDA
A=NZ(A&127); // E88B AND
Write(164,A); // E88D STA
return !N?59605:59537; // E88F BPL
}
int B15_E891(){
A=NZ(Read(1424)); // E891 LDA
C=true; // E894 SEC
Add(40^255); // E895 SBC
return !C?59529:59545; // E897 BCC
}
int B15_E899(){
Write(1431,A); // E899 STA
A=NZ(6); // E89C LDA
Push(232);Push(160);return 51392; // E89E JSR
}
int B15_E8A1(){
A=NZ(Read(1456)); // E8A1 LDA
C=true; // E8A4 SEC
Add(14^255); // E8A5 SBC
Write(1463,A); // E8A7 STA
A=NZ(43); // E8AA LDA
Write(1351,A); // E8AC STA
A=NZ(163); // E8AF LDA
Write(1399,A); // E8B1 STA
A=NZ(0); // E8B4 LDA
Write(1527,A); // E8B6 STA
Write(1275,A); // E8B9 STA
A=NZ(1); // E8BC LDA
Write(1415,A); // E8BE STA
Y=NZ(6); // E8C1 LDY
Write(1447,Y); // E8C3 STY
Y=NZ(Y +1); // E8C6 INY
Write(33,Y); // E8C7 STY
Y=NZ(Y +1); // E8C9 INY
Write(34,Y); // E8CA STY
Write(35,Y); // E8CC STY
Push(232);Push(208);return 48149; // E8CE JSR
}
int B15_E8D1(){
X=NZ(Read(31)); // E8D1 LDX
Write(33,X); // E8D3 STX
return 59605;
}
int B15_E8D5(){
A=NZ(Read(180)); // E8D5 LDA
A=NZ(A&3); // E8D7 AND
return !Z?59706:59611; // E8D9 BNE
}
int B15_E8DB(){
Write(1520+X,NZ(Read(1520+X) +1)); // E8DB INC
A=NZ(Read(1520+X)); // E8DE LDA
A=NZ(A&15); // E8E1 AND
Compare(A,9); // E8E3 CMP
return !C?59658:59623; // E8E5 BCC
}
int B15_E8E7(){
A=NZ(Read(1520+X)); // E8E7 LDA
return N?59637:59628; // E8EA BMI
}
int B15_E8EC(){
A=NZ(Read(1424)); // E8EC LDA
return N?59640:59633; // E8EF BMI
}
int B15_E8F1(){
Compare(A,60); // E8F1 CMP
return C?59644:59637; // E8F3 BCS
}
int B15_E8F5(){
return 59383; // E8F5 JMP
}
int B15_E8F8(){
Compare(A,212); // E8F8 CMP
return C?59637:59644; // E8FA BCS
}
int B15_E8FC(){
A=NZ(Read(26)); // E8FC LDA
A=NZ(A&248); // E8FE AND
Write(26,A); // E900 STA
A=NZ(0); // E902 LDA
Write(1520+X,A); // E904 STA
return 59343; // E907 JMP
}
int B15_E90A(){
Y=NZ(A); // E90A TAY
A=NZ(Read(1360+X)); // E90B LDA
A=NZ(A&64); // E90E AND
A=ASL(A); // E910 ASL
A=NZ(A^160); // E911 EOR
Write(32,A); // E913 STA
A=NZ(Read(48536+Y)); // E915 LDA
Write(34,A); // E918 STA
A=NZ(0); // E91A LDA
Write(35,A); // E91C STA
Push(233);Push(32);return 47973; // E91E JSR
}
int B15_E921(){
A=NZ(Read(1424+X)); // E921 LDA
return !N?59697:59686; // E924 BPL
}
int B15_E926(){
Compare(A,216); // E926 CMP
return !C?59706:59690; // E928 BCC
}
int B15_E92A(){
A=NZ(216); // E92A LDA
Write(1424+X,A); // E92C STA
return !Z?59706:59697; // E92F BNE
}
int B15_E931(){
Compare(A,56); // E931 CMP
return C?59706:59701; // E933 BCS
}
int B15_E935(){
A=NZ(56); // E935 LDA
Write(1424+X,A); // E937 STA
return 59706;
}
int B15_E93A(){
A=NZ(Read(1520+X)); // E93A LDA
A=NZ(A&15); // E93D AND
Y=NZ(A); // E93F TAY
A=NZ(Read(48527+Y)); // E940 LDA
Write(1392+X,A); // E943 STA
return 59932; // E946 JMP
}
int B15_E949(){
X=NZ(Read(31)); // E949 LDX
A=NZ(Read(1360+X)); // E94B LDA
A=NZ(A&64); // E94E AND
A=ASL(A); // E950 ASL
A=NZ(A|32); // E951 ORA
Write(32,A); // E953 STA
A=NZ(2); // E955 LDA
Write(34,A); // E957 STA
A=NZ(0); // E959 LDA
Write(35,A); // E95B STA
Push(233);Push(95);return 47973; // E95D JSR
}
int B15_E960(){
A=NZ(Read(32)); // E960 LDA
return N?59769:59748; // E962 BMI
}
int B15_E964(){
A=NZ(Read(1424+X)); // E964 LDA
Compare(A,192); // E967 CMP
return !C?59776:59755; // E969 BCC
}
int B15_E96B(){
A=NZ(Read(26)); // E96B LDA
A=NZ(A&248); // E96D AND
Write(26,A); // E96F STA
A=NZ(0); // E971 LDA
Write(1520+X,A); // E973 STA
return 59343; // E976 JMP
}
int B15_E979(){
A=NZ(Read(1424+X)); // E979 LDA
Compare(A,64); // E97C CMP
return !C?59755:59776; // E97E BCC
}
int B15_E980(){
A=NZ(Read(180)); // E980 LDA
A=NZ(A&3); // E982 AND
return !Z?59799:59782; // E984 BNE
}
int B15_E986(){
Write(1520+X,NZ(Read(1520+X) +1)); // E986 INC
A=NZ(Read(1520+X)); // E989 LDA
A=NZ(A&7); // E98C AND
Compare(A,6); // E98E CMP
return !C?59799:59794; // E990 BCC
}
int B15_E992(){
A=NZ(0); // E992 LDA
Write(1520+X,A); // E994 STA
return 59799;
}
int B15_E997(){
A=NZ(Read(1520+X)); // E997 LDA
A=NZ(A&7); // E99A AND
Y=NZ(A); // E99C TAY
A=NZ(Read(48487+Y)); // E99D LDA
Write(1392+X,A); // E9A0 STA
return 59932; // E9A3 JMP
}
int B15_E9A6(){
X=NZ(Read(31)); // E9A6 LDX
Push(233);Push(170);return 47892; // E9A8 JSR
}
int B15_E9AB(){
A=NZ(Read(32)); // E9AB LDA
A=NZ(A&128); // E9AD AND
A=LSR(A); // E9AF LSR
Write(36,A); // E9B0 STA
A=NZ(Read(1360+X)); // E9B2 LDA
A=NZ(A&3); // E9B5 AND
A=NZ(A|Read(36)); // E9B7 ORA
if(wide&&stage>=16&&X==0)A=NZ(towerFacing(A));Write(1360+X,A); // E9B9 STA
A=NZ(Read(1520+X)); // E9BC LDA
A=ASL(A); // E9BF ASL
return !N?59845:59842; // E9C0 BPL
}
int B15_E9C2(){
return 59644; // E9C2 JMP
}
int B15_E9C5(){
return N?59921:59847; // E9C5 BMI
}
int B15_E9C7(){
Write(1268+X,NZ(Read(1268+X) +1)); // E9C7 INC
A=NZ(Read(1268+X)); // E9CA LDA
Compare(A,32); // E9CD CMP
return !C?59921:59857; // E9CF BCC
}
int B15_E9D1(){
A=NZ(0); // E9D1 LDA
Write(1268+X,A); // E9D3 STA
Write(1520+X,NZ(Read(1520+X) +1)); // E9D6 INC
A=NZ(Read(1520+X)); // E9D9 LDA
A=LSR(A); // E9DC LSR
return C?59921:59871; // E9DD BCS
}
int B15_E9DF(){
A=NZ(Read(1360+X)); // E9DF LDA
A=NZ(A&64); // E9E2 AND
A=ASL(A); // E9E4 ASL
Write(1271,A); // E9E5 STA
return N?59892:59882; // E9E8 BMI
}
int B15_E9EA(){
A=NZ(Read(1424)); // E9EA LDA
C=false; // E9ED CLC
Add(16); // E9EE ADC
return C?59900:59890; // E9F0 BCS
}
int B15_E9F2(){
return !C?59903:59892; // E9F2 BCC
}
int B15_E9F4(){
A=NZ(Read(1424)); // E9F4 LDA
C=true; // E9F7 SEC
Add(16^255); // E9F8 SBC
return C?59903:59900; // E9FA BCS
}
int B15_E9FC(){
return 59644; // E9FC JMP
}
int B15_E9FF(){
Write(1427,A); // E9FF STA
X=NZ(2); // EA02 LDX
Write(33,X); // EA04 STX
Push(234);Push(8);return 60539; // EA06 JSR
}
int B15_EA09(){
A=NZ(Read(1520+X)); // EA09 LDA
A=NZ(A|129); // EA0C ORA
Write(1520+X,A); // EA0E STA
return 59921;
}
int B15_EA11(){
A=NZ(Read(1520+X)); // EA11 LDA
A=LSR(A); // EA14 LSR
A=NZ(0); // EA15 LDA
Add(172); // EA17 ADC
Write(1392+X,A); // EA19 STA
return 59932;
}
int B15_EA1C(){
X=NZ(Read(31)); // EA1C LDX
A=NZ(Read(26)); // EA1E LDA
Write(1472+X,A); // EA20 STA
A=NZ(Read(1392+X)); // EA23 LDA
C=true; // EA26 SEC
Add(150^255); // EA27 SBC
Y=NZ(A); // EA29 TAY
A=NZ(Read(1360+X)); // EA2A LDA
A=ASL(A); // EA2D ASL
return N?59957:59952; // EA2E BMI
}
int B15_EA30(){
A=NZ(Read(48545+Y)); // EA30 LDA
return !Z?59960:59957; // EA33 BNE
}
int B15_EA35(){
A=NZ(Read(48579+Y)); // EA35 LDA
return 59960;
}
int B15_EA38(){
Write(34,A); // EA38 STA
A=NZ(Read(48493+Y)); // EA3A LDA
Write(35,A); // EA3D STA
Push(234);Push(65);return 48149; // EA3F JSR
}
int B15_EA42(){
return 33046; // EA42 JMP
}
int B15_EA45(){
X=NZ(Read(31)); // EA45 LDX
Write(33,X); // EA47 STX
A=NZ(32); // EA49 LDA
Write(1472+X,A); // EA4B STA
A=ASL(A); // EA4E ASL
A=NZ(A&Read(1472)); // EA4F AND
return Z?60039:59988; // EA52 BEQ
}
int B15_EA54(){
A=NZ(Read(1392)); // EA54 LDA
C=true; // EA57 SEC
Add(178^255); // EA58 SBC
Y=NZ(A); // EA5A TAY
A=NZ(Read(48677+Y)); // EA5B LDA
Write(1392+X,A); // EA5E STA
Push(234);Push(99);return 60127; // EA61 JSR
}
int B15_EA64(){
return N?60016:60006; // EA64 BMI
}
int B15_EA66(){
A=NZ(Read(1424)); // EA66 LDA
C=false; // EA69 CLC
Add(Read(48683+Y)); // EA6A ADC
return 60023; // EA6D JMP
}
int B15_EA70(){
A=NZ(Read(1424)); // EA70 LDA
C=true; // EA73 SEC
Add(Read(48683+Y)^255); // EA74 SBC
return 60023;
}
int B15_EA77(){
Write(1424+X,A); // EA77 STA
A=NZ(Read(1456)); // EA7A LDA
C=true; // EA7D SEC
Add(Read(48689+Y)^255); // EA7E SBC
Write(1456+X,A); // EA81 STA
return 60115; // EA84 JMP
}
int B15_EA87(){
A=NZ(157); // EA87 LDA
Write(1392+X,A); // EA89 STA
A=NZ(Read(1392)); // EA8C LDA
C=true; // EA8F SEC
Add(150^255); // EA90 SBC
Y=NZ(A); // EA92 TAY
Compare(Y,22); // EA93 CPY
return !C?60080:60055; // EA95 BCC
}
int B15_EA97(){
Push(234);Push(153);return 60127; // EA97 JSR
}
int B15_EA9A(){
return N?60070:60060; // EA9A BMI
}
int B15_EA9C(){
A=NZ(Read(1424)); // EA9C LDA
C=true; // EA9F SEC
Add(Read(48653+Y)^255); // EAA0 SBC
return 60102; // EAA3 JMP
}
int B15_EAA6(){
A=NZ(Read(1424)); // EAA6 LDA
C=false; // EAA9 CLC
Add(Read(48653+Y)); // EAAA ADC
return 60102; // EAAD JMP
}
int B15_EAB0(){
Push(234);Push(178);return 60127; // EAB0 JSR
}
int B15_EAB3(){
return N?60095:60085; // EAB3 BMI
}
int B15_EAB5(){
A=NZ(Read(48629+Y)); // EAB5 LDA
C=false; // EAB8 CLC
Add(Read(1424)); // EAB9 ADC
return 60102; // EABC JMP
}
int B15_EABF(){
A=NZ(Read(1424)); // EABF LDA
C=true; // EAC2 SEC
Add(Read(48629+Y)^255); // EAC3 SBC
return 60102;
}
int B15_EAC6(){
Write(1424+X,A); // EAC6 STA
A=NZ(Read(1456)); // EAC9 LDA
C=true; // EACC SEC
Add(Read(48651+Y)^255); // EACD SBC
Write(1456+X,A); // EAD0 STA
return 60115;
}
int B15_EAD3(){
A=NZ(4); // EAD3 LDA
Write(34,A); // EAD5 STA
Write(35,A); // EAD7 STA
Push(234);Push(219);return 48149; // EAD9 JSR
}
int B15_EADC(){
return 33046; // EADC JMP
}
int B15_EADF(){
A=NZ(Read(1360)); // EADF LDA
Write(1360+X,A); // EAE2 STA
A=ASL(A); // EAE5 ASL
return 1+PopWord(); // EAE6 RTS
}
int B15_EAE7(){
X=NZ(Read(31)); // EAE7 LDX
Write(33,X); // EAE9 STX
Bit(Read(1472)); // EAEB BIT
return V?60188:60144; // EAEE BVS
}
int B15_EAF0(){
A=NZ(Read(1360+X)); // EAF0 LDA
A=NZ(A&64); // EAF3 AND
A=ASL(A); // EAF5 ASL
A=NZ(A|32); // EAF6 ORA
Write(32,A); // EAF8 STA
A=NZ(Read(1472+X)); // EAFA LDA
A=NZ(A|32); // EAFD ORA
Write(1472+X,A); // EAFF STA
A=LSR(A); // EB02 LSR
return C?60247:60165; // EB03 BCS
}
int B15_EB05(){
A=NZ(Read(1520+X)); // EB05 LDA
A=NZ(A&7); // EB08 AND
Compare(A,4); // EB0A CMP
return !C?60222:60174; // EB0C BCC
}
int B15_EB0E(){
A=NZ(Read(1360+X)); // EB0E LDA
A=ASL(A); // EB11 ASL
return N?60196:60180; // EB12 BMI
}
int B15_EB14(){
A=NZ(Read(1424+X)); // EB14 LDA
C=false; // EB17 CLC
Add(24); // EB18 ADC
return !C?60204:60188; // EB1A BCC
}
int B15_EB1C(){
Write(16,X); // EB1C STX
Push(235);Push(32);return 51413; // EB1E JSR
}
int B15_EB21(){
return 33046; // EB21 JMP
}
int B15_EB24(){
A=NZ(Read(1424+X)); // EB24 LDA
C=true; // EB27 SEC
Add(24^255); // EB28 SBC
return !C?60188:60204; // EB2A BCC
}
int B15_EB2C(){
Write(1424+X,A); // EB2C STA
A=NZ(0); // EB2F LDA
Write(1520+X,A); // EB31 STA
A=NZ(Read(1472+X)); // EB34 LDA
A=NZ(A|1); // EB37 ORA
Write(1472+X,A); // EB39 STA
return !Z?60247:60222; // EB3C BNE
}
int B15_EB3E(){
Y=NZ(A); // EB3E TAY
A=NZ(Read(48713+Y)); // EB3F LDA
Write(1392+X,A); // EB42 STA
A=NZ(8); // EB45 LDA
Write(34,A); // EB47 STA
A=NZ(Read(48717+Y)); // EB49 LDA
Write(35,A); // EB4C STA
Push(235);Push(80);return 48149; // EB4E JSR
}
int B15_EB51(){
Write(1520+X,NZ(Read(1520+X) +1)); // EB51 INC
return 33046; // EB54 JMP
}
int B15_EB57(){
A=NZ(Read(204)); // EB57 LDA
return N?60301:60251; // EB59 BMI
}
int B15_EB5B(){if(arenaRoom()&&wide){int dx=short(arenaX(X)-r[211]*256-r[212]);return dx>15||dx< -16?60301:60265;}
A=NZ(Read(1424+X)); // EB5B LDA
C=true; // EB5E SEC
Add(Read(212)^255); // EB5F SBC
return C?60261:60259; // EB61 BCS
}
int B15_EB63(){
A=NZ(A^255); // EB63 EOR
return 60261;
}
int B15_EB65(){
Compare(A,16); // EB65 CMP
return C?60301:60265; // EB67 BCS
}
int B15_EB69(){
A=NZ(Read(1456+X)); // EB69 LDA
C=true; // EB6C SEC
Add(Read(209)^255); // EB6D SBC
return C?60275:60273; // EB6F BCS
}
int B15_EB71(){
A=NZ(A^255); // EB71 EOR
return 60275;
}
int B15_EB73(){
Compare(A,16); // EB73 CMP
return (invincible||C)?60301:60279; // EB75 BCS
}
int B15_EB77(){
A=NZ(8); // EB77 LDA
Push(235);Push(123);return 51392; // EB79 JSR
}
int B15_EB7C(){
A=NZ(Read(183)); // EB7C LDA
C=true; // EB7E SEC
Add(3^255); // EB7F SBC
Write(183,A); // EB81 STA
return C?60297:60293; // EB83 BCS
}
int B15_EB85(){
A=NZ(0); // EB85 LDA
Write(183,A); // EB87 STA
return 60297;
}
int B15_EB89(){
A=NZ(128); // EB89 LDA
Write(204,A); // EB8B STA
return 60301;
}
int B15_EB8D(){
A=NZ(Read(1268+X)); // EB8D LDA
C=false; // EB90 CLC
Add(2); // EB91 ADC
Write(1268+X,A); // EB93 STA
A=NZ(Read(1268+X)); // EB96 LDA
A=LSR(A); // EB99 LSR
A=LSR(A); // EB9A LSR
Y=NZ(A); // EB9B TAY
return !C?60319:60318; // EB9C BCC
}
int B15_EB9E(){
Y=NZ(Y +1); // EB9E INY
return 60319;
}
int B15_EB9F(){
Compare(Y,6); // EB9F CPY
return !C?60325:60323; // EBA1 BCC
}
int B15_EBA3(){
Y=NZ(6); // EBA3 LDY
return 60325;
}
int B15_EBA5(){
Write(34,Y); // EBA5 STY
A=NZ(0); // EBA7 LDA
Write(35,A); // EBA9 STA
Push(235);Push(173);return 47973; // EBAB JSR
}
int B15_EBAE(){
Push(235);Push(176);return 48194; // EBAE JSR
}
int B15_EBB1(){
A=NZ(Read(34)); // EBB1 LDA
return Z?60349:60341; // EBB3 BEQ
}
int B15_EBB5(){
Write(16,X); // EBB5 STX
Push(235);Push(185);return 51413; // EBB7 JSR
}
int B15_EBBA(){
return 33046; // EBBA JMP
}
int B15_EBBD(){
A=NZ(Read(1520+X)); // EBBD LDA
Y=NZ(A); // EBC0 TAY
A=NZ(Read(48695+Y)); // EBC1 LDA
Write(1392+X,A); // EBC4 STA
Y=NZ(Y +1); // EBC7 INY
Compare(Y,8); // EBC8 CPY
return !C?60366:60364; // EBCA BCC
}
int B15_EBCC(){
Y=NZ(0); // EBCC LDY
return 60366;
}
int B15_EBCE(){
A=NZ(Y); // EBCE TYA
Write(1520+X,A); // EBCF STA
A=NZ(Read(1392+X)); // EBD2 LDA
C=true; // EBD5 SEC
Add(158^255); // EBD6 SBC
Y=NZ(A); // EBD8 TAY
A=NZ(Read(1360+X)); // EBD9 LDA
A=ASL(A); // EBDC ASL
return N?60389:60383; // EBDD BMI
}
int B15_EBDF(){
A=NZ(Read(48703+Y)); // EBDF LDA
return 60392; // EBE2 JMP
}
int B15_EBE5(){
A=NZ(Read(48721+Y)); // EBE5 LDA
return 60392;
}
int B15_EBE8(){
Write(34,A); // EBE8 STA
A=NZ(Read(48708+Y)); // EBEA LDA
Write(35,A); // EBED STA
Push(235);Push(241);return 48149; // EBEF JSR
}
int B15_EBF2(){
return 33046; // EBF2 JMP
}
int B15_EBF5(){
X=NZ(Read(31)); // EBF5 LDX
Write(33,X); // EBF7 STX
A=NZ(Read(1520+X)); // EBF9 LDA
Y=NZ(A); // EBFC TAY
A=NZ(Read(48726+Y)); // EBFD LDA
Write(1456+X,A); // EC00 STA
A=NZ(Read(48739+Y)); // EC03 LDA
Write(1392+X,A); // EC06 STA
Compare(A,174); // EC09 CMP
return !Z?60437:60429; // EC0B BNE
}
int B15_EC0D(){
A=NZ(16); // EC0D LDA
Write(34,A); // EC0F STA
A=NZ(12); // EC11 LDA
return !Z?60453:60437; // EC13 BNE
}
int B15_EC15(){
Compare(A,177); // EC15 CMP
return !Z?60447:60441; // EC17 BNE
}
int B15_EC19(){
A=NZ(24); // EC19 LDA
Write(34,A); // EC1B STA
return !Z?60451:60447; // EC1D BNE
}
int B15_EC1F(){
A=NZ(8); // EC1F LDA
Write(34,A); // EC21 STA
return 60451;
}
int B15_EC23(){
A=NZ(0); // EC23 LDA
return 60453;
}
int B15_EC25(){
Write(35,A); // EC25 STA
Push(236);Push(41);return 48149; // EC27 JSR
}
int B15_EC2A(){
Write(1520+X,NZ(Read(1520+X) +1)); // EC2A INC
A=NZ(Read(1520+X)); // EC2D LDA
Compare(A,13); // EC30 CMP
return !Z?60493:60468; // EC32 BNE
}
int B15_EC34(){
Write(16,X); // EC34 STX
Push(236);Push(56);return 51413; // EC36 JSR
}
int B15_EC39(){
X=NZ(Read(31)); // EC39 LDX
A=NZ(Read(48752+X)); // EC3B LDA
A=NZ(A&Read(164)); // EC3E AND
return !Z?60490:60482; // EC40 BNE
}
int B15_EC42(){
A=NZ(Read(1520)); // EC42 LDA
A=NZ(A|64); // EC45 ORA
Write(1520,A); // EC47 STA
return 60490;
}
int B15_EC4A(){
return 33046; // EC4A JMP
}
int B15_EC4D(){
Compare(A,9); // EC4D CMP
return !Z?60510:60497; // EC4F BNE
}
int B15_EC51(){
Compare(X,5); // EC51 CPX
return Z?60510:60501; // EC53 BEQ
}
int B15_EC55(){
A=NZ(Read(1268+X)); // EC55 LDA
Write(1269+X,A); // EC58 STA
Push(236);Push(93);return 60513; // EC5B JSR
}
int B15_EC5E(){
return 33046; // EC5E JMP
}
int B15_EC61(){
A=NZ(Read(1269+X)); // EC61 LDA
return !N?60528:60518; // EC64 BPL
}
int B15_EC66(){
A=NZ(Read(1424+X)); // EC66 LDA
C=true; // EC69 SEC
Add(48^255); // EC6A SBC
return !C?60510:60526; // EC6C BCC
}
int B15_EC6E(){
return C?60536:60528; // EC6E BCS
}
int B15_EC70(){
A=NZ(Read(1424+X)); // EC70 LDA
C=false; // EC73 CLC
Add(48); // EC74 ADC
return C?60510:60536; // EC76 BCS
}
int B15_EC78(){
Write(1425+X,A); // EC78 STA
return 60539;
}
int B15_EC7B(){
A=NZ(6); // EC7B LDA
Push(236);Push(127);return 51392; // EC7D JSR
}
int B15_EC80(){
A=NZ(32); // EC80 LDA
Write(1457+X,A); // EC82 STA
A=NZ(1); // EC85 LDA
Write(1409+X,A); // EC87 STA
A=NZ(6); // EC8A LDA
Write(1441+X,A); // EC8C STA
A=NZ(0); // EC8F LDA
Write(1521+X,A); // EC91 STA
A=NZ(175); // EC94 LDA
Write(1393+X,A); // EC96 STA
A=NZ(45); // EC99 LDA
Write(1345+X,A); // EC9B STA
A=NZ(8); // EC9E LDA
Write(34,A); // ECA0 STA
A=NZ(0); // ECA2 LDA
Write(35,A); // ECA4 STA
X=NZ(X +1); // ECA6 INX
Write(33,X); // ECA7 STX
A=NZ(Read(48749+X)); // ECA9 LDA
A=NZ(A|Read(164)); // ECAC ORA
Write(164,A); // ECAE STA
Push(236);Push(178);return 48149; // ECB0 JSR
}
int B15_ECB3(){
X=NZ(Read(31)); // ECB3 LDX
Write(33,X); // ECB5 STX
return 1+PopWord(); // ECB7 RTS
}
int B15_ECB8(){
I=true; // ECB8 SEI
Push(A); // ECB9 PHA
A=NZ(X); // ECBA TXA
Push(A); // ECBB PHA
A=NZ(Y); // ECBC TYA
Push(A); // ECBD PHA
A=NZ(Read(61)); // ECBE LDA
return Z?60613:60610; // ECC0 BEQ
}
int B15_ECC2(){
return 60850; // ECC2 JMP
}
int B15_ECC5(){
A=NZ(Read(240)); // ECC5 LDA
return !N?60714:60617; // ECC7 BPL
}
int B15_ECC9(){
A=NZ(0); // ECC9 LDA
Write(8195,A); // ECCB STA
A=NZ(2); // ECCE LDA
Write(16404,A); // ECD0 STA
A=NZ(Read(255)); // ECD3 LDA
Write(8192,A); // ECD5 STA
A=NZ(Read(254)); // ECD8 LDA
Write(8193,A); // ECDA STA
Push(236);Push(223);return 50355; // ECDD JSR
}
int B15_ECE0(){
Push(236);Push(226);return 50669; // ECE0 JSR
}
int B15_ECE3(){
Write(180,NZ(Read(180) +1)); // ECE3 INC
A=NZ(Read(8194)); // ECE5 LDA
A=NZ(Read(253)); // ECE8 LDA
Write(8197,A); // ECEA STA
A=NZ(Read(252)); // ECED LDA
Write(8197,A); // ECEF STA
A=NZ(Read(255)); // ECF2 LDA
Write(8192,A); // ECF4 STA
X=NZ(0); // ECF7 LDX
Y=NZ(0); // ECF9 LDY
return 60667;
}
int B15_ECFB(){
Write(32768,X); // ECFB STX
A=NZ(Read(192+Y)); // ECFE LDA
Compare(X,1); // ED01 CPX
return Z?60690:60677; // ED03 BEQ
}
int B15_ED05(){
Compare(X,3); // ED05 CPX
return Z?60690:60681; // ED07 BEQ
}
int B15_ED09(){
Compare(X,8); // ED09 CPX
return !Z?60697:60685; // ED0B BNE
}
int B15_ED0D(){
Y=NZ(Y -1); // ED0D DEY
A=NZ(0); // ED0E LDA
return Z?60697:60690; // ED10 BEQ
}
int B15_ED12(){
Y=NZ(Y -1); // ED12 DEY
A=NZ(Read(192+Y)); // ED13 LDA
C=false; // ED16 CLC
Add(1); // ED17 ADC
return 60697;
}
int B15_ED19(){
Write(40960,A); // ED19 STA
return 60700;
}
int B15_ED1C(){
Y=NZ(Y +1); // ED1C INY
X=NZ(X +1); // ED1D INX
Compare(X,11); // ED1E CPX
return !C?60667:60706; // ED20 BCC
}
int B15_ED22(){
A=NZ(Read(194)); // ED22 LDA
Write(201,A); // ED24 STA
A=NZ(Read(195)); // ED26 LDA
Write(202,A); // ED28 STA
return 60714;
}
int B15_ED2A(){
A=NZ(Read(181)); // ED2A LDA
return !N?60737:60718; // ED2C BPL
}
int B15_ED2E(){
X=NZ(4); // ED2E LDX
Write(32768,X); // ED30 STX
A=NZ(Read(194)); // ED33 LDA
Write(40960,A); // ED35 STA
return 60728;
}
int B15_ED38(){
X=NZ(X +1); // ED38 INX
Write(32768,X); // ED39 STX
A=NZ(53); // ED3C LDA
Write(40960,A); // ED3E STA
return 60737;
}
int B15_ED41(){
X=NZ(13); // ED41 LDX
Write(32768,X); // ED43 STX
A=NZ(0); // ED46 LDA
Write(40960,A); // ED48 STA
return 60747;
}
int B15_ED4B(){
X=NZ(X +1); // ED4B INX
Write(32768,X); // ED4C STX
A=NZ(255); // ED4F LDA
Write(40960,A); // ED51 STA
return 60756;
}
int B15_ED54(){
X=NZ(X +1); // ED54 INX
Write(32768,X); // ED55 STX
A=NZ(22); // ED58 LDA
Write(40960,A); // ED5A STA
return 60765;
}
int B15_ED5D(){
X=NZ(Read(182)); // ED5D LDX
return Z?60780:60769; // ED5F BEQ
}
int B15_ED61(){
A=NZ(13); // ED61 LDA
Write(32768,A); // ED63 STA
A=NZ(129); // ED66 LDA
Write(40960,A); // ED68 STA
return 60779;
}
int B15_ED6B(){
I=false; // ED6B CLI
return 60780;
}
int B15_ED6C(){
A=NZ(Read(240)); // ED6C LDA
return !N?60834:60784; // ED6E BPL
}
int B15_ED70(){
Push(237);Push(114);return 51355; // ED70 JSR
}
int B15_ED73(){
A=NZ(1); // ED73 LDA
Write(200,A); // ED75 STA
A=NZ(16); // ED77 LDA
X=NZ(17); // ED79 LDX
Push(237);Push(125);return 50240; // ED7B JSR
}
int B15_ED7E(){
A=NZ(Read(132)); // ED7E LDA
return !N?60805:60802; // ED80 BPL
}
int B15_ED82(){
Push(237);Push(132);return 32774; // ED82 JSR
}
int B15_ED85(){
Bit(Read(132)); // ED85 BIT
return !V?60814:60809; // ED87 BVC
}
int B15_ED89(){
A=NZ(Read(133)); // ED89 LDA
Push(237);Push(141);return 32771; // ED8B JSR
}
int B15_ED8E(){
Push(237);Push(144);return 32768; // ED8E JSR
}
int B15_ED91(){
A=NZ(Read(198)); // ED91 LDA
X=NZ(Read(199)); // ED93 LDX
Push(237);Push(151);return 50240; // ED95 JSR
}
int B15_ED98(){
A=NZ(0); // ED98 LDA
Write(132,A); // ED9A STA
A=NZ(Read(240)); // ED9C LDA
A=NZ(A&127); // ED9E AND
Write(240,A); // EDA0 STA
return 60834;
}
int B15_EDA2(){
A=NZ(Read(240)); // EDA2 LDA
A=NZ(A&191); // EDA4 AND
Write(240,A); // EDA6 STA
A=NZ(1); // EDA8 LDA
Write(200,A); // EDAA STA
A=NZ(Pop()); // EDAC PLA
Y=NZ(A); // EDAD TAY
A=NZ(Pop()); // EDAE PLA
X=NZ(A); // EDAF TAX
A=NZ(Pop()); // EDB0 PLA
Restore(Pop());return PopWord(); // EDB1 RTI
}
int B15_EDB2(){
A=NZ(0); // EDB2 LDA
Write(8195,A); // EDB4 STA
A=NZ(2); // EDB7 LDA
Write(16404,A); // EDB9 STA
Push(237);Push(190);return 33024; // EDBC JSR
}
int B15_EDBF(){
Push(237);Push(193);return 33027; // EDBF JSR
}
int B15_EDC2(){
Y=NZ(Read(1277)); // EDC2 LDY
X=NZ(0); // EDC5 LDX
Write(32768,X); // EDC7 STX
Write(40960,Y); // EDCA STY
return 60877;
}
int B15_EDCD(){
Y=NZ(Y +1); // EDCD INY
X=NZ(X +1); // EDCE INX
Write(32768,X); // EDCF STX
Write(40960,Y); // EDD2 STY
return 60885;
}
int B15_EDD5(){
Y=NZ(Read(1240)); // EDD5 LDY
X=NZ(X +1); // EDD8 INX
Write(32768,X); // EDD9 STX
Write(40960,Y); // EDDC STY
return 60895;
}
int B15_EDDF(){
Y=NZ(Y +1); // EDDF INY
X=NZ(X +1); // EDE0 INX
Write(32768,X); // EDE1 STX
Write(40960,Y); // EDE4 STY
return 60903;
}
int B15_EDE7(){
Y=NZ(Read(1241)); // EDE7 LDY
X=NZ(X +1); // EDEA INX
Write(32768,X); // EDEB STX
Write(40960,Y); // EDEE STY
return 60913;
}
int B15_EDF1(){
Y=NZ(Read(1242)); // EDF1 LDY
X=NZ(X +1); // EDF4 INX
Write(32768,X); // EDF5 STX
Write(40960,Y); // EDF8 STY
return 60923;
}
int B15_EDFB(){
Y=NZ(Read(1243)); // EDFB LDY
X=NZ(X +1); // EDFE INX
Write(32768,X); // EDFF STX
Write(40960,Y); // EE02 STY
return 60933;
}
int B15_EE05(){
Y=NZ(Read(1244)); // EE05 LDY
X=NZ(X +1); // EE08 INX
Write(32768,X); // EE09 STX
Write(40960,Y); // EE0C STY
return 60943;
}
int B15_EE0F(){
A=NZ(Read(1278)); // EE0F LDA
return Z?61001:60948; // EE12 BEQ
}
int B15_EE14(){
A=NZ(Read(1115)); // EE14 LDA
return Z?60969:60953; // EE17 BEQ
}
int B15_EE19(){
A=NZ(13); // EE19 LDA
Write(32768,A); // EE1B STA
A=NZ(0); // EE1E LDA
Write(40960,A); // EE20 STA
return 60963;
}
int B15_EE23(){
X=NZ(208); // EE23 LDX
Y=NZ(74); // EE25 LDY
return !Z?60973:60969; // EE27 BNE
}
int B15_EE29(){
X=NZ(128); // EE29 LDX
Y=NZ(66); // EE2B LDY
return 60973;
}
int B15_EE2D(){
A=NZ(14); // EE2D LDA
Write(32768,A); // EE2F STA
Write(40960,X); // EE32 STX
return 60981;
}
int B15_EE35(){
A=NZ(15); // EE35 LDA
Write(32768,A); // EE37 STA
Write(40960,Y); // EE3A STY
return 60989;
}
int B15_EE3D(){
A=NZ(13); // EE3D LDA
Write(32768,A); // EE3F STA
A=NZ(129); // EE42 LDA
Write(40960,A); // EE44 STA
return 60999;
}
int B15_EE47(){
return !Z?61011:61001; // EE47 BNE
}
int B15_EE49(){
A=NZ(13); // EE49 LDA
Write(32768,A); // EE4B STA
A=NZ(0); // EE4E LDA
Write(40960,A); // EE50 STA
return 61011;
}
int B15_EE53(){
Push(238);Push(85);return 51355; // EE53 JSR
}
int B15_EE56(){
Y=NZ(16); // EE56 LDY
Push(238);Push(90);return 61181; // EE58 JSR
}
int B15_EE5B(){
A=NZ(Read(132)); // EE5B LDA
return !N?61026:61023; // EE5D BPL
}
int B15_EE5F(){
Push(238);Push(97);return 32774; // EE5F JSR
}
int B15_EE62(){
Bit(Read(132)); // EE62 BIT
return !V?61035:61030; // EE64 BVC
}
int B15_EE66(){
A=NZ(Read(133)); // EE66 LDA
Push(238);Push(106);return 32771; // EE68 JSR
}
int B15_EE6B(){
Push(238);Push(109);return 32768; // EE6B JSR
}
int B15_EE6E(){
A=NZ(0); // EE6E LDA
Write(132,A); // EE70 STA
Y=NZ(18); // EE72 LDY
X=NZ(Read(1119)); // EE74 LDX
Push(238);Push(121);return 61207; // EE77 JSR
}
int B15_EE7A(){
A=NZ(0); // EE7A LDA
Write(240,A); // EE7C STA
A=NZ(Pop()); // EE7E PLA
Y=NZ(A); // EE7F TAY
A=NZ(Pop()); // EE80 PLA
X=NZ(A); // EE81 TAX
A=NZ(Pop()); // EE82 PLA
I=false; // EE83 CLI
Restore(Pop());return PopWord(); // EE84 RTI
}
int B15_EEFD(){
X=NZ(9); // EEFD LDX
Write(32768,X); // EEFF STX
Write(40960,Y); // EF02 STY
return 61189;
}
int B15_EF05(){
Y=NZ(Y +1); // EF05 INY
X=NZ(X +1); // EF06 INX
Write(32768,X); // EF07 STX
Write(40960,Y); // EF0A STY
return 61197;
}
int B15_EF0D(){
X=NZ(X +1); // EF0D INX
Write(32768,X); // EF0E STX
Y=NZ(30); // EF11 LDY
Write(40960,Y); // EF13 STY
return 61206;
}
int B15_EF16(){
return 1+PopWord(); // EF16 RTS
}
int B15_EF17(){
A=NZ(9); // EF17 LDA
Write(32768,A); // EF19 STA
Write(40960,Y); // EF1C STY
return 61215;
}
int B15_EF1F(){
A=NZ(10); // EF1F LDA
Write(32768,A); // EF21 STA
Write(40960,X); // EF24 STX
return 61223;
}
int B15_EF27(){
return 1+PopWord(); // EF27 RTS
}
void Link(){
blocks[0]=B0_8000;
blocks[3]=B0_8003;
blocks[6]=B0_8006;
blocks[9]=B0_8009;
blocks[12]=B0_800C;
blocks[14]=B0_800E;
blocks[17]=B0_8011;
blocks[19]=B0_8013;
blocks[22]=B0_8016;
blocks[25]=B0_8019;
blocks[28]=B0_801C;
blocks[30]=B0_801E;
blocks[31]=B0_801F;
blocks[34]=B0_8022;
blocks[36]=B0_8024;
blocks[39]=B0_8027;
blocks[40]=B0_8028;
blocks[41]=B0_8029;
blocks[44]=B0_802C;
blocks[46]=B0_802E;
blocks[55]=B0_8037;
blocks[143]=B0_808F;
blocks[147]=B0_8093;
blocks[151]=B0_8097;
blocks[155]=B0_809B;
blocks[170]=B0_80AA;
blocks[191]=B0_80BF;
blocks[199]=B0_80C7;
blocks[200]=B0_80C8;
blocks[212]=B0_80D4;
blocks[215]=B0_80D7;
blocks[218]=B0_80DA;
blocks[225]=B0_80E1;
blocks[230]=B0_80E6;
blocks[243]=B0_80F3;
blocks[247]=B0_80F7;
blocks[251]=B0_80FB;
blocks[256]=B0_8100;
blocks[259]=B0_8103;
blocks[262]=B0_8106;
blocks[267]=B0_810B;
blocks[272]=B0_8110;
blocks[274]=B0_8112;
blocks[281]=B0_8119;
blocks[285]=B0_811D;
blocks[289]=B0_8121;
blocks[294]=B0_8126;
blocks[334]=B0_814E;
blocks[339]=B0_8153;
blocks[360]=B0_8168;
blocks[379]=B0_817B;
blocks[400]=B0_8190;
blocks[407]=B0_8197;
blocks[412]=B0_819C;
blocks[416]=B0_81A0;
blocks[419]=B0_81A3;
blocks[427]=B0_81AB;
blocks[432]=B0_81B0;
blocks[436]=B0_81B4;
blocks[449]=B0_81C1;
blocks[468]=B0_81D4;
blocks[472]=B0_81D8;
blocks[475]=B0_81DB;
blocks[499]=B0_81F3;
blocks[522]=B0_820A;
blocks[527]=B0_820F;
blocks[543]=B0_821F;
blocks[561]=B0_8231;
blocks[567]=B0_8237;
blocks[572]=B0_823C;
blocks[583]=B0_8247;
blocks[588]=B0_824C;
blocks[593]=B0_8251;
blocks[612]=B0_8264;
blocks[616]=B0_8268;
blocks[636]=B0_827C;
blocks[651]=B0_828B;
blocks[652]=B0_828C;
blocks[657]=B0_8291;
blocks[662]=B0_8296;
blocks[667]=B0_829B;
blocks[672]=B0_82A0;
blocks[679]=B0_82A7;
blocks[686]=B0_82AE;
blocks[701]=B0_82BD;
blocks[704]=B0_82C0;
blocks[714]=B0_82CA;
blocks[725]=B0_82D5;
blocks[732]=B0_82DC;
blocks[753]=B0_82F1;
blocks[756]=B0_82F4;
blocks[771]=B0_8303;
blocks[777]=B0_8309;
blocks[798]=B0_831E;
blocks[802]=B0_8322;
blocks[812]=B0_832C;
blocks[816]=B0_8330;
blocks[823]=B0_8337;
blocks[845]=B0_834D;
blocks[846]=B0_834E;
blocks[851]=B0_8353;
blocks[855]=B0_8357;
blocks[862]=B0_835E;
blocks[865]=B0_8361;
blocks[880]=B0_8370;
blocks[885]=B0_8375;
blocks[890]=B0_837A;
blocks[895]=B0_837F;
blocks[905]=B0_8389;
blocks[913]=B0_8391;
blocks[925]=B0_839D;
blocks[929]=B0_83A1;
blocks[955]=B0_83BB;
blocks[961]=B0_83C1;
blocks[962]=B0_83C2;
blocks[967]=B0_83C7;
blocks[976]=B0_83D0;
blocks[985]=B0_83D9;
blocks[990]=B0_83DE;
blocks[994]=B0_83E2;
blocks[1011]=B0_83F3;
blocks[1018]=B0_83FA;
blocks[1034]=B0_840A;
blocks[1043]=B0_8413;
blocks[1046]=B0_8416;
blocks[1060]=B0_8424;
blocks[1088]=B0_8440;
blocks[1166]=B0_848E;
blocks[1174]=B0_8496;
blocks[1181]=B0_849D;
blocks[1186]=B0_84A2;
blocks[1192]=B0_84A8;
blocks[1200]=B0_84B0;
blocks[1207]=B0_84B7;
blocks[1212]=B0_84BC;
blocks[1218]=B0_84C2;
blocks[1282]=B0_8502;
blocks[1289]=B0_8509;
blocks[1308]=B0_851C;
blocks[1326]=B0_852E;
blocks[1340]=B0_853C;
blocks[1346]=B0_8542;
blocks[1358]=B0_854E;
blocks[1363]=B0_8553;
blocks[1369]=B0_8559;
blocks[1376]=B0_8560;
blocks[1398]=B0_8576;
blocks[1410]=B0_8582;
blocks[1420]=B0_858C;
blocks[1422]=B0_858E;
blocks[1453]=B0_85AD;
blocks[1465]=B0_85B9;
blocks[1473]=B0_85C1;
blocks[1477]=B0_85C5;
blocks[1480]=B0_85C8;
blocks[1507]=B0_85E3;
blocks[1560]=B0_8618;
blocks[1994]=B0_87CA;
blocks[1999]=B0_87CF;
blocks[2004]=B0_87D4;
blocks[2025]=B0_87E9;
blocks[2033]=B0_87F1;
blocks[2035]=B0_87F3;
blocks[2069]=B0_8815;
blocks[2070]=B0_8816;
blocks[2085]=B0_8825;
blocks[2088]=B0_8828;
blocks[2093]=B0_882D;
blocks[2098]=B0_8832;
blocks[2103]=B0_8837;
blocks[2119]=B0_8847;
blocks[2126]=B0_884E;
blocks[2131]=B0_8853;
blocks[2136]=B0_8858;
blocks[2138]=B0_885A;
blocks[2145]=B0_8861;
blocks[2149]=B0_8865;
blocks[2165]=B0_8875;
blocks[2186]=B0_888A;
blocks[2193]=B0_8891;
blocks[2196]=B0_8894;
blocks[2218]=B0_88AA;
blocks[2223]=B0_88AF;
blocks[2228]=B0_88B4;
blocks[2232]=B0_88B8;
blocks[2235]=B0_88BB;
blocks[2238]=B0_88BE;
blocks[2257]=B0_88D1;
blocks[2259]=B0_88D3;
blocks[2265]=B0_88D9;
blocks[2280]=B0_88E8;
blocks[2282]=B0_88EA;
blocks[2296]=B0_88F8;
blocks[2301]=B0_88FD;
blocks[2306]=B0_8902;
blocks[2307]=B0_8903;
blocks[2315]=B0_890B;
blocks[2322]=B0_8912;
blocks[2327]=B0_8917;
blocks[2333]=B0_891D;
blocks[2341]=B0_8925;
blocks[2348]=B0_892C;
blocks[2353]=B0_8931;
blocks[2359]=B0_8937;
blocks[2376]=B0_8948;
blocks[2384]=B0_8950;
blocks[2388]=B0_8954;
blocks[2391]=B0_8957;
blocks[2397]=B0_895D;
blocks[2432]=B0_8980;
blocks[32768]=B4_8000;
blocks[32771]=B4_8003;
blocks[32774]=B4_8006;
blocks[32777]=B4_8009;
blocks[32779]=B4_800B;
blocks[32780]=B4_800C;
blocks[32782]=B4_800E;
blocks[32784]=B4_8010;
blocks[32786]=B4_8012;
blocks[32788]=B4_8014;
blocks[32790]=B4_8016;
blocks[32792]=B4_8018;
blocks[32794]=B4_801A;
blocks[32796]=B4_801C;
blocks[32798]=B4_801E;
blocks[32800]=B4_8020;
blocks[32802]=B4_8022;
blocks[32804]=B4_8024;
blocks[32806]=B4_8026;
blocks[32808]=B4_8028;
blocks[32810]=B4_802A;
blocks[32812]=B4_802C;
blocks[32814]=B4_802E;
blocks[32815]=B4_802F;
blocks[32816]=B4_8030;
blocks[32834]=B4_8042;
blocks[32844]=B4_804C;
blocks[32848]=B4_8050;
blocks[32855]=B4_8057;
blocks[32857]=B4_8059;
blocks[32867]=B4_8063;
blocks[32868]=B4_8064;
blocks[32891]=B4_807B;
blocks[32892]=B4_807C;
blocks[32907]=B4_808B;
blocks[32920]=B4_8098;
blocks[32934]=B4_80A6;
blocks[32945]=B4_80B1;
blocks[32958]=B4_80BE;
blocks[32972]=B4_80CC;
blocks[33018]=B4_80FA;
blocks[33025]=B4_8101;
blocks[33030]=B4_8106;
blocks[33051]=B4_811B;
blocks[33088]=B4_8140;
blocks[33094]=B4_8146;
blocks[33103]=B4_814F;
blocks[33120]=B4_8160;
blocks[33128]=B4_8168;
blocks[33157]=B4_8185;
blocks[33161]=B4_8189;
blocks[33162]=B4_818A;
blocks[33171]=B4_8193;
blocks[33189]=B4_81A5;
blocks[33190]=B4_81A6;
blocks[33203]=B4_81B3;
blocks[33204]=B4_81B4;
blocks[33248]=B4_81E0;
blocks[33253]=B4_81E5;
blocks[33257]=B4_81E9;
blocks[33260]=B4_81EC;
blocks[33263]=B4_81EF;
blocks[33275]=B4_81FB;
blocks[33321]=B4_8229;
blocks[33324]=B4_822C;
blocks[33327]=B4_822F;
blocks[33331]=B4_8233;
blocks[33339]=B4_823B;
blocks[33345]=B4_8241;
blocks[33347]=B4_8243;
blocks[33352]=B4_8248;
blocks[33396]=B4_8274;
blocks[33397]=B4_8275;
blocks[33400]=B4_8278;
blocks[33440]=B4_82A0;
blocks[33472]=B4_82C0;
blocks[33476]=B4_82C4;
blocks[33478]=B4_82C6;
blocks[33482]=B4_82CA;
blocks[33491]=B4_82D3;
blocks[33493]=B4_82D5;
blocks[33501]=B4_82DD;
blocks[33505]=B4_82E1;
blocks[33514]=B4_82EA;
blocks[33523]=B4_82F3;
blocks[33524]=B4_82F4;
blocks[33541]=B4_8305;
blocks[33546]=B4_830A;
blocks[33549]=B4_830D;
blocks[33553]=B4_8311;
blocks[33563]=B4_831B;
blocks[33566]=B4_831E;
blocks[33588]=B4_8334;
blocks[33600]=B4_8340;
blocks[33607]=B4_8347;
blocks[33609]=B4_8349;
blocks[33611]=B4_834B;
blocks[33623]=B4_8357;
blocks[33629]=B4_835D;
blocks[33631]=B4_835F;
blocks[33632]=B4_8360;
blocks[33639]=B4_8367;
blocks[33640]=B4_8368;
blocks[33650]=B4_8372;
blocks[33652]=B4_8374;
blocks[33691]=B4_839B;
blocks[33700]=B4_83A4;
blocks[33702]=B4_83A6;
blocks[33706]=B4_83AA;
blocks[33710]=B4_83AE;
blocks[33714]=B4_83B2;
blocks[33726]=B4_83BE;
blocks[33739]=B4_83CB;
blocks[33741]=B4_83CD;
blocks[33754]=B4_83DA;
blocks[33756]=B4_83DC;
blocks[33765]=B4_83E5;
blocks[33774]=B4_83EE;
blocks[33781]=B4_83F5;
blocks[33783]=B4_83F7;
blocks[33789]=B4_83FD;
blocks[33795]=B4_8403;
blocks[33801]=B4_8409;
blocks[33817]=B4_8419;
blocks[33826]=B4_8422;
blocks[33828]=B4_8424;
blocks[33829]=B4_8425;
blocks[33840]=B4_8430;
blocks[33850]=B4_843A;
blocks[33856]=B4_8440;
blocks[33860]=B4_8444;
blocks[33866]=B4_844A;
blocks[33868]=B4_844C;
blocks[33871]=B4_844F;
blocks[33875]=B4_8453;
blocks[33879]=B4_8457;
blocks[33880]=B4_8458;
blocks[33886]=B4_845E;
blocks[33892]=B4_8464;
blocks[33898]=B4_846A;
blocks[33900]=B4_846C;
blocks[33907]=B4_8473;
blocks[33911]=B4_8477;
blocks[33915]=B4_847B;
blocks[33916]=B4_847C;
blocks[33924]=B4_8484;
blocks[33928]=B4_8488;
blocks[33931]=B4_848B;
blocks[33937]=B4_8491;
blocks[33943]=B4_8497;
blocks[33951]=B4_849F;
blocks[33955]=B4_84A3;
blocks[33961]=B4_84A9;
blocks[33963]=B4_84AB;
blocks[33970]=B4_84B2;
blocks[33974]=B4_84B6;
blocks[33975]=B4_84B7;
blocks[33977]=B4_84B9;
blocks[33978]=B4_84BA;
blocks[33989]=B4_84C5;
blocks[33995]=B4_84CB;
blocks[34004]=B4_84D4;
blocks[34007]=B4_84D7;
blocks[34015]=B4_84DF;
blocks[34024]=B4_84E8;
blocks[34027]=B4_84EB;
blocks[34035]=B4_84F3;
blocks[34049]=B4_8501;
blocks[34058]=B4_850A;
blocks[34064]=B4_8510;
blocks[34068]=B4_8514;
blocks[34074]=B4_851A;
blocks[34083]=B4_8523;
blocks[34096]=B4_8530;
blocks[34098]=B4_8532;
blocks[34099]=B4_8533;
blocks[34108]=B4_853C;
blocks[34127]=B4_854F;
blocks[34130]=B4_8552;
blocks[34133]=B4_8555;
blocks[34136]=B4_8558;
blocks[34161]=B4_8571;
blocks[34164]=B4_8574;
blocks[34201]=B4_8599;
blocks[34215]=B4_85A7;
blocks[34221]=B4_85AD;
blocks[34226]=B4_85B2;
blocks[34239]=B4_85BF;
blocks[34246]=B4_85C6;
blocks[34254]=B4_85CE;
blocks[34256]=B4_85D0;
blocks[34269]=B4_85DD;
blocks[34273]=B4_85E1;
blocks[34314]=B4_860A;
blocks[34338]=B4_8622;
blocks[34342]=B4_8626;
blocks[34361]=B4_8639;
blocks[34377]=B4_8649;
blocks[34380]=B4_864C;
blocks[34386]=B4_8652;
blocks[34395]=B4_865B;
blocks[34411]=B4_866B;
blocks[34413]=B4_866D;
blocks[34419]=B4_8673;
blocks[34434]=B4_8682;
blocks[34438]=B4_8686;
blocks[34455]=B4_8697;
blocks[34474]=B4_86AA;
blocks[34486]=B4_86B6;
blocks[34490]=B4_86BA;
blocks[34501]=B4_86C5;
blocks[34509]=B4_86CD;
blocks[34517]=B4_86D5;
blocks[34519]=B4_86D7;
blocks[34543]=B4_86EF;
blocks[34588]=B4_871C;
blocks[34590]=B4_871E;
blocks[34594]=B4_8722;
blocks[34602]=B4_872A;
blocks[34609]=B4_8731;
blocks[34610]=B4_8732;
blocks[34638]=B4_874E;
blocks[34651]=B4_875B;
blocks[34664]=B4_8768;
blocks[34669]=B4_876D;
blocks[34695]=B4_8787;
blocks[34699]=B4_878B;
blocks[34712]=B4_8798;
blocks[34720]=B4_87A0;
blocks[34731]=B4_87AB;
blocks[34743]=B4_87B7;
blocks[34751]=B4_87BF;
blocks[34756]=B4_87C4;
blocks[34760]=B4_87C8;
blocks[34800]=B4_87F0;
blocks[34802]=B4_87F2;
blocks[34823]=B4_8807;
blocks[34848]=B4_8820;
blocks[34917]=B4_8865;
blocks[34924]=B4_886C;
blocks[34927]=B4_886F;
blocks[34930]=B4_8872;
blocks[34940]=B4_887C;
blocks[34956]=B4_888C;
blocks[34962]=B4_8892;
blocks[34965]=B4_8895;
blocks[34971]=B4_889B;
blocks[34975]=B4_889F;
blocks[34978]=B4_88A2;
blocks[34982]=B4_88A6;
blocks[34985]=B4_88A9;
blocks[34988]=B4_88AC;
blocks[34997]=B4_88B5;
blocks[35007]=B4_88BF;
blocks[35020]=B4_88CC;
blocks[35026]=B4_88D2;
blocks[35030]=B4_88D6;
blocks[35036]=B4_88DC;
blocks[35038]=B4_88DE;
blocks[35052]=B4_88EC;
blocks[35061]=B4_88F5;
blocks[35070]=B4_88FE;
blocks[35080]=B4_8908;
blocks[35083]=B4_890B;
blocks[35086]=B4_890E;
blocks[35092]=B4_8914;
blocks[35096]=B4_8918;
blocks[35102]=B4_891E;
blocks[35106]=B4_8922;
blocks[35117]=B4_892D;
blocks[35123]=B4_8933;
blocks[35129]=B4_8939;
blocks[35133]=B4_893D;
blocks[35140]=B4_8944;
blocks[35150]=B4_894E;
blocks[35154]=B4_8952;
blocks[35160]=B4_8958;
blocks[35164]=B4_895C;
blocks[35170]=B4_8962;
blocks[35178]=B4_896A;
blocks[35180]=B4_896C;
blocks[35185]=B4_8971;
blocks[35201]=B4_8981;
blocks[35212]=B4_898C;
blocks[35216]=B4_8990;
blocks[35222]=B4_8996;
blocks[35226]=B4_899A;
blocks[35233]=B4_89A1;
blocks[35243]=B4_89AB;
blocks[35247]=B4_89AF;
blocks[35253]=B4_89B5;
blocks[35255]=B4_89B7;
blocks[35259]=B4_89BB;
blocks[35265]=B4_89C1;
blocks[35273]=B4_89C9;
blocks[35275]=B4_89CB;
blocks[35280]=B4_89D0;
blocks[35296]=B4_89E0;
blocks[35298]=B4_89E2;
blocks[35308]=B4_89EC;
blocks[35311]=B4_89EF;
blocks[35317]=B4_89F5;
blocks[35329]=B4_8A01;
blocks[35334]=B4_8A06;
blocks[35351]=B4_8A17;
blocks[35353]=B4_8A19;
blocks[35359]=B4_8A1F;
blocks[35368]=B4_8A28;
blocks[35373]=B4_8A2D;
blocks[35388]=B4_8A3C;
blocks[35390]=B4_8A3E;
blocks[35401]=B4_8A49;
blocks[35407]=B4_8A4F;
blocks[35411]=B4_8A53;
blocks[35415]=B4_8A57;
blocks[35419]=B4_8A5B;
blocks[35436]=B4_8A6C;
blocks[35466]=B4_8A8A;
blocks[35467]=B4_8A8B;
blocks[35471]=B4_8A8F;
blocks[35479]=B4_8A97;
blocks[35481]=B4_8A99;
blocks[35496]=B4_8AA8;
blocks[35499]=B4_8AAB;
blocks[35505]=B4_8AB1;
blocks[35509]=B4_8AB5;
blocks[35517]=B4_8ABD;
blocks[35521]=B4_8AC1;
blocks[35526]=B4_8AC6;
blocks[35531]=B4_8ACB;
blocks[35536]=B4_8AD0;
blocks[35544]=B4_8AD8;
blocks[35546]=B4_8ADA;
blocks[35557]=B4_8AE5;
blocks[35558]=B4_8AE6;
blocks[35562]=B4_8AEA;
blocks[35570]=B4_8AF2;
blocks[35572]=B4_8AF4;
blocks[35580]=B4_8AFC;
blocks[35586]=B4_8B02;
blocks[35599]=B4_8B0F;
blocks[35604]=B4_8B14;
blocks[35629]=B4_8B2D;
blocks[35648]=B4_8B40;
blocks[35674]=B4_8B5A;
blocks[35682]=B4_8B62;
blocks[35690]=B4_8B6A;
blocks[35698]=B4_8B72;
blocks[35706]=B4_8B7A;
blocks[35710]=B4_8B7E;
blocks[35716]=B4_8B84;
blocks[35718]=B4_8B86;
blocks[35726]=B4_8B8E;
blocks[35734]=B4_8B96;
blocks[35742]=B4_8B9E;
blocks[35750]=B4_8BA6;
blocks[35763]=B4_8BB3;
blocks[35770]=B4_8BBA;
blocks[35797]=B4_8BD5;
blocks[35798]=B4_8BD6;
blocks[35800]=B4_8BD8;
blocks[35808]=B4_8BE0;
blocks[35814]=B4_8BE6;
blocks[35820]=B4_8BEC;
blocks[35823]=B4_8BEF;
blocks[35837]=B4_8BFD;
blocks[35843]=B4_8C03;
blocks[35849]=B4_8C09;
blocks[35852]=B4_8C0C;
blocks[35866]=B4_8C1A;
blocks[35867]=B4_8C1B;
blocks[35902]=B4_8C3E;
blocks[35905]=B4_8C41;
blocks[35911]=B4_8C47;
blocks[35935]=B4_8C5F;
blocks[35936]=B4_8C60;
blocks[35939]=B4_8C63;
blocks[35982]=B4_8C8E;
blocks[35984]=B4_8C90;
blocks[36006]=B4_8CA6;
blocks[36008]=B4_8CA8;
blocks[36019]=B4_8CB3;
blocks[36026]=B4_8CBA;
blocks[36039]=B4_8CC7;
blocks[36040]=B4_8CC8;
blocks[36053]=B4_8CD5;
blocks[36075]=B4_8CEB;
blocks[36082]=B4_8CF2;
blocks[36093]=B4_8CFD;
blocks[36094]=B4_8CFE;
blocks[36098]=B4_8D02;
blocks[36104]=B4_8D08;
blocks[36125]=B4_8D1D;
blocks[36128]=B4_8D20;
blocks[36137]=B4_8D29;
blocks[36143]=B4_8D2F;
blocks[36155]=B4_8D3B;
blocks[36166]=B4_8D46;
blocks[36168]=B4_8D48;
blocks[36170]=B4_8D4A;
blocks[36174]=B4_8D4E;
blocks[36177]=B4_8D51;
blocks[36183]=B4_8D57;
blocks[36190]=B4_8D5E;
blocks[36196]=B4_8D64;
blocks[36201]=B4_8D69;
blocks[36204]=B4_8D6C;
blocks[36205]=B4_8D6D;
blocks[36208]=B4_8D70;
blocks[36216]=B4_8D78;
blocks[36219]=B4_8D7B;
blocks[36241]=B4_8D91;
blocks[36245]=B4_8D95;
blocks[36259]=B4_8DA3;
blocks[36263]=B4_8DA7;
blocks[36270]=B4_8DAE;
blocks[36272]=B4_8DB0;
blocks[36286]=B4_8DBE;
blocks[36299]=B4_8DCB;
blocks[36317]=B4_8DDD;
blocks[36318]=B4_8DDE;
blocks[36322]=B4_8DE2;
blocks[36328]=B4_8DE8;
blocks[36334]=B4_8DEE;
blocks[36336]=B4_8DF0;
blocks[36345]=B4_8DF9;
blocks[36354]=B4_8E02;
blocks[36356]=B4_8E04;
blocks[36365]=B4_8E0D;
blocks[36367]=B4_8E0F;
blocks[36371]=B4_8E13;
blocks[36381]=B4_8E1D;
blocks[36389]=B4_8E25;
blocks[36390]=B4_8E26;
blocks[36433]=B4_8E51;
blocks[36448]=B4_8E60;
blocks[36468]=B4_8E74;
blocks[36477]=B4_8E7D;
blocks[36480]=B4_8E80;
blocks[36489]=B4_8E89;
blocks[36495]=B4_8E8F;
blocks[36498]=B4_8E92;
blocks[36506]=B4_8E9A;
blocks[36508]=B4_8E9C;
blocks[36518]=B4_8EA6;
blocks[36520]=B4_8EA8;
blocks[36523]=B4_8EAB;
blocks[36543]=B4_8EBF;
blocks[36551]=B4_8EC7;
blocks[36553]=B4_8EC9;
blocks[36561]=B4_8ED1;
blocks[36563]=B4_8ED3;
blocks[36566]=B4_8ED6;
blocks[36567]=B4_8ED7;
blocks[36578]=B4_8EE2;
blocks[36586]=B4_8EEA;
blocks[36588]=B4_8EEC;
blocks[36596]=B4_8EF4;
blocks[36598]=B4_8EF6;
blocks[36601]=B4_8EF9;
blocks[36604]=B4_8EFC;
blocks[36608]=B4_8F00;
blocks[36624]=B4_8F10;
blocks[36643]=B4_8F23;
blocks[36647]=B4_8F27;
blocks[36663]=B4_8F37;
blocks[36671]=B4_8F3F;
blocks[36673]=B4_8F41;
blocks[36681]=B4_8F49;
blocks[36683]=B4_8F4B;
blocks[36686]=B4_8F4E;
blocks[36687]=B4_8F4F;
blocks[36706]=B4_8F62;
blocks[36707]=B4_8F63;
blocks[36710]=B4_8F66;
blocks[36719]=B4_8F6F;
blocks[36732]=B4_8F7C;
blocks[36744]=B4_8F88;
blocks[36747]=B4_8F8B;
blocks[36761]=B4_8F99;
blocks[36772]=B4_8FA4;
blocks[36776]=B4_8FA8;
blocks[36779]=B4_8FAB;
blocks[36780]=B4_8FAC;
blocks[36795]=B4_8FBB;
blocks[36865]=B4_9001;
blocks[36867]=B4_9003;
blocks[36868]=B4_9004;
blocks[36872]=B4_9008;
blocks[36878]=B4_900E;
blocks[36889]=B4_9019;
blocks[36898]=B4_9022;
blocks[36899]=B4_9023;
blocks[36902]=B4_9026;
blocks[36906]=B4_902A;
blocks[36909]=B4_902D;
blocks[36917]=B4_9035;
blocks[36923]=B4_903B;
blocks[36931]=B4_9043;
blocks[36941]=B4_904D;
blocks[36943]=B4_904F;
blocks[36965]=B4_9065;
blocks[36977]=B4_9071;
blocks[36980]=B4_9074;
blocks[36983]=B4_9077;
blocks[36989]=B4_907D;
blocks[36993]=B4_9081;
blocks[36996]=B4_9084;
blocks[37004]=B4_908C;
blocks[37010]=B4_9092;
blocks[37013]=B4_9095;
blocks[37021]=B4_909D;
blocks[37024]=B4_90A0;
blocks[37030]=B4_90A6;
blocks[37036]=B4_90AC;
blocks[37044]=B4_90B4;
blocks[37050]=B4_90BA;
blocks[37054]=B4_90BE;
blocks[37056]=B4_90C0;
blocks[37060]=B4_90C4;
blocks[37077]=B4_90D5;
blocks[37085]=B4_90DD;
blocks[37098]=B4_90EA;
blocks[37102]=B4_90EE;
blocks[37112]=B4_90F8;
blocks[37116]=B4_90FC;
blocks[37122]=B4_9102;
blocks[37126]=B4_9106;
blocks[37130]=B4_910A;
blocks[37133]=B4_910D;
blocks[37136]=B4_9110;
blocks[37148]=B4_911C;
blocks[37151]=B4_911F;
blocks[37160]=B4_9128;
blocks[37166]=B4_912E;
blocks[37170]=B4_9132;
blocks[37174]=B4_9136;
blocks[37177]=B4_9139;
blocks[37180]=B4_913C;
blocks[37186]=B4_9142;
blocks[37190]=B4_9146;
blocks[37204]=B4_9154;
blocks[37210]=B4_915A;
blocks[37216]=B4_9160;
blocks[37220]=B4_9164;
blocks[37228]=B4_916C;
blocks[37233]=B4_9171;
blocks[37235]=B4_9173;
blocks[37249]=B4_9181;
blocks[37257]=B4_9189;
blocks[37262]=B4_918E;
blocks[37264]=B4_9190;
blocks[37277]=B4_919D;
blocks[37285]=B4_91A5;
blocks[37290]=B4_91AA;
blocks[37292]=B4_91AC;
blocks[37298]=B4_91B2;
blocks[37302]=B4_91B6;
blocks[37312]=B4_91C0;
blocks[37318]=B4_91C6;
blocks[37320]=B4_91C8;
blocks[37342]=B4_91DE;
blocks[37350]=B4_91E6;
blocks[37354]=B4_91EA;
blocks[37356]=B4_91EC;
blocks[37360]=B4_91F0;
blocks[37369]=B4_91F9;
blocks[37373]=B4_91FD;
blocks[37378]=B4_9202;
blocks[37382]=B4_9206;
blocks[37406]=B4_921E;
blocks[37409]=B4_9221;
blocks[37415]=B4_9227;
blocks[37428]=B4_9234;
blocks[37440]=B4_9240;
blocks[37444]=B4_9244;
blocks[37450]=B4_924A;
blocks[37456]=B4_9250;
blocks[37462]=B4_9256;
blocks[37466]=B4_925A;
blocks[37471]=B4_925F;
blocks[37480]=B4_9268;
blocks[37482]=B4_926A;
blocks[37488]=B4_9270;
blocks[37493]=B4_9275;
blocks[37496]=B4_9278;
blocks[37500]=B4_927C;
blocks[37511]=B4_9287;
blocks[37517]=B4_928D;
blocks[37526]=B4_9296;
blocks[37531]=B4_929B;
blocks[37546]=B4_92AA;
blocks[37551]=B4_92AF;
blocks[37555]=B4_92B3;
blocks[37566]=B4_92BE;
blocks[37572]=B4_92C4;
blocks[37581]=B4_92CD;
blocks[37586]=B4_92D2;
blocks[37594]=B4_92DA;
blocks[37598]=B4_92DE;
blocks[37600]=B4_92E0;
blocks[37606]=B4_92E6;
blocks[37612]=B4_92EC;
blocks[37614]=B4_92EE;
blocks[37619]=B4_92F3;
blocks[37622]=B4_92F6;
blocks[37625]=B4_92F9;
blocks[37631]=B4_92FF;
blocks[37636]=B4_9304;
blocks[37639]=B4_9307;
blocks[37645]=B4_930D;
blocks[37651]=B4_9313;
blocks[37663]=B4_931F;
blocks[37667]=B4_9323;
blocks[37670]=B4_9326;
blocks[37674]=B4_932A;
blocks[37677]=B4_932D;
blocks[37681]=B4_9331;
blocks[37685]=B4_9335;
blocks[37691]=B4_933B;
blocks[37700]=B4_9344;
blocks[37704]=B4_9348;
blocks[37709]=B4_934D;
blocks[37719]=B4_9357;
blocks[37725]=B4_935D;
blocks[37743]=B4_936F;
blocks[37747]=B4_9373;
blocks[37754]=B4_937A;
blocks[37758]=B4_937E;
blocks[37760]=B4_9380;
blocks[37763]=B4_9383;
blocks[37767]=B4_9387;
blocks[37771]=B4_938B;
blocks[37774]=B4_938E;
blocks[37777]=B4_9391;
blocks[37794]=B4_93A2;
blocks[37797]=B4_93A5;
blocks[37801]=B4_93A9;
blocks[37804]=B4_93AC;
blocks[37807]=B4_93AF;
blocks[37811]=B4_93B3;
blocks[37815]=B4_93B7;
blocks[37833]=B4_93C9;
blocks[37838]=B4_93CE;
blocks[37839]=B4_93CF;
blocks[37841]=B4_93D1;
blocks[37844]=B4_93D4;
blocks[37848]=B4_93D8;
blocks[37851]=B4_93DB;
blocks[37855]=B4_93DF;
blocks[37862]=B4_93E6;
blocks[37869]=B4_93ED;
blocks[37877]=B4_93F5;
blocks[37883]=B4_93FB;
blocks[37888]=B4_9400;
blocks[37894]=B4_9406;
blocks[37896]=B4_9408;
blocks[37909]=B4_9415;
blocks[37913]=B4_9419;
blocks[37918]=B4_941E;
blocks[37922]=B4_9422;
blocks[37926]=B4_9426;
blocks[37933]=B4_942D;
blocks[37937]=B4_9431;
blocks[37941]=B4_9435;
blocks[37950]=B4_943E;
blocks[37954]=B4_9442;
blocks[37959]=B4_9447;
blocks[37963]=B4_944B;
blocks[37967]=B4_944F;
blocks[37974]=B4_9456;
blocks[37978]=B4_945A;
blocks[37982]=B4_945E;
blocks[37985]=B4_9461;
blocks[38005]=B4_9475;
blocks[38009]=B4_9479;
blocks[38012]=B4_947C;
blocks[38024]=B4_9488;
blocks[38029]=B4_948D;
blocks[38039]=B4_9497;
blocks[38041]=B4_9499;
blocks[38068]=B4_94B4;
blocks[38072]=B4_94B8;
blocks[38076]=B4_94BC;
blocks[38080]=B4_94C0;
blocks[38084]=B4_94C4;
blocks[38088]=B4_94C8;
blocks[38091]=B4_94CB;
blocks[38095]=B4_94CF;
blocks[38099]=B4_94D3;
blocks[38110]=B4_94DE;
blocks[38113]=B4_94E1;
blocks[38117]=B4_94E5;
blocks[38120]=B4_94E8;
blocks[38125]=B4_94ED;
blocks[38140]=B4_94FC;
blocks[38146]=B4_9502;
blocks[38152]=B4_9508;
blocks[38156]=B4_950C;
blocks[38166]=B4_9516;
blocks[38168]=B4_9518;
blocks[38175]=B4_951F;
blocks[38181]=B4_9525;
blocks[38187]=B4_952B;
blocks[38205]=B4_953D;
blocks[38209]=B4_9541;
blocks[38216]=B4_9548;
blocks[38220]=B4_954C;
blocks[38235]=B4_955B;
blocks[38241]=B4_9561;
blocks[38245]=B4_9565;
blocks[38268]=B4_957C;
blocks[38274]=B4_9582;
blocks[38282]=B4_958A;
blocks[38289]=B4_9591;
blocks[38293]=B4_9595;
blocks[38296]=B4_9598;
blocks[38299]=B4_959B;
blocks[38315]=B4_95AB;
blocks[38317]=B4_95AD;
blocks[38336]=B4_95C0;
blocks[38340]=B4_95C4;
blocks[38370]=B4_95E2;
blocks[38372]=B4_95E4;
blocks[38376]=B4_95E8;
blocks[38381]=B4_95ED;
blocks[38382]=B4_95EE;
blocks[38387]=B4_95F3;
blocks[38389]=B4_95F5;
blocks[38400]=B4_9600;
blocks[38406]=B4_9606;
blocks[38409]=B4_9609;
blocks[38413]=B4_960D;
blocks[38427]=B4_961B;
blocks[38443]=B4_962B;
blocks[38459]=B4_963B;
blocks[38463]=B4_963F;
blocks[38470]=B4_9646;
blocks[38472]=B4_9648;
blocks[38484]=B4_9654;
blocks[38488]=B4_9658;
blocks[38494]=B4_965E;
blocks[38503]=B4_9667;
blocks[38507]=B4_966B;
blocks[38509]=B4_966D;
blocks[38515]=B4_9673;
blocks[38519]=B4_9677;
blocks[38532]=B4_9684;
blocks[38534]=B4_9686;
blocks[38540]=B4_968C;
blocks[38545]=B4_9691;
blocks[38548]=B4_9694;
blocks[38552]=B4_9698;
blocks[38554]=B4_969A;
blocks[38560]=B4_96A0;
blocks[38564]=B4_96A4;
blocks[38583]=B4_96B7;
blocks[38585]=B4_96B9;
blocks[38591]=B4_96BF;
blocks[38597]=B4_96C5;
blocks[38609]=B4_96D1;
blocks[38628]=B4_96E4;
blocks[38634]=B4_96EA;
blocks[38637]=B4_96ED;
blocks[38641]=B4_96F1;
blocks[38665]=B4_9709;
blocks[38668]=B4_970C;
blocks[38686]=B4_971E;
blocks[38688]=B4_9720;
blocks[38698]=B4_972A;
blocks[38700]=B4_972C;
blocks[38719]=B4_973F;
blocks[38738]=B4_9752;
blocks[38756]=B4_9764;
blocks[38762]=B4_976A;
blocks[38773]=B4_9775;
blocks[38786]=B4_9782;
blocks[38792]=B4_9788;
blocks[38794]=B4_978A;
blocks[38800]=B4_9790;
blocks[38804]=B4_9794;
blocks[38815]=B4_979F;
blocks[38819]=B4_97A3;
blocks[38828]=B4_97AC;
blocks[38832]=B4_97B0;
blocks[38838]=B4_97B6;
blocks[38840]=B4_97B8;
blocks[38862]=B4_97CE;
blocks[38870]=B4_97D6;
blocks[38874]=B4_97DA;
blocks[38876]=B4_97DC;
blocks[38879]=B4_97DF;
blocks[38883]=B4_97E3;
blocks[38907]=B4_97FB;
blocks[38924]=B4_980C;
blocks[38927]=B4_980F;
blocks[38930]=B4_9812;
blocks[38964]=B4_9834;
blocks[38968]=B4_9838;
blocks[38977]=B4_9841;
blocks[38978]=B4_9842;
blocks[38988]=B4_984C;
blocks[38990]=B4_984E;
blocks[38999]=B4_9857;
blocks[39001]=B4_9859;
blocks[39008]=B4_9860;
blocks[39010]=B4_9862;
blocks[39014]=B4_9866;
blocks[39020]=B4_986C;
blocks[39022]=B4_986E;
blocks[39031]=B4_9877;
blocks[39038]=B4_987E;
blocks[39039]=B4_987F;
blocks[39044]=B4_9884;
blocks[39064]=B4_9898;
blocks[39068]=B4_989C;
blocks[39081]=B4_98A9;
blocks[39085]=B4_98AD;
blocks[39086]=B4_98AE;
blocks[39100]=B4_98BC;
blocks[39107]=B4_98C3;
blocks[39109]=B4_98C5;
blocks[39113]=B4_98C9;
blocks[39122]=B4_98D2;
blocks[39142]=B4_98E6;
blocks[39147]=B4_98EB;
blocks[39151]=B4_98EF;
blocks[39164]=B4_98FC;
blocks[39183]=B4_990F;
blocks[39185]=B4_9911;
blocks[39187]=B4_9913;
blocks[39198]=B4_991E;
blocks[39202]=B4_9922;
blocks[39210]=B4_992A;
blocks[39217]=B4_9931;
blocks[39219]=B4_9933;
blocks[39220]=B4_9934;
blocks[39222]=B4_9936;
blocks[39228]=B4_993C;
blocks[39231]=B4_993F;
blocks[39234]=B4_9942;
blocks[39252]=B4_9954;
blocks[39258]=B4_995A;
blocks[39260]=B4_995C;
blocks[39264]=B4_9960;
blocks[39270]=B4_9966;
blocks[39276]=B4_996C;
blocks[39280]=B4_9970;
blocks[39282]=B4_9972;
blocks[39286]=B4_9976;
blocks[39323]=B4_999B;
blocks[39357]=B4_99BD;
blocks[39361]=B4_99C1;
blocks[39365]=B4_99C5;
blocks[39367]=B4_99C7;
blocks[39371]=B4_99CB;
blocks[39373]=B4_99CD;
blocks[39375]=B4_99CF;
blocks[39379]=B4_99D3;
blocks[39381]=B4_99D5;
blocks[39397]=B4_99E5;
blocks[39404]=B4_99EC;
blocks[39408]=B4_99F0;
blocks[39413]=B4_99F5;
blocks[39415]=B4_99F7;
blocks[39425]=B4_9A01;
blocks[39432]=B4_9A08;
blocks[39438]=B4_9A0E;
blocks[39442]=B4_9A12;
blocks[39444]=B4_9A14;
blocks[39454]=B4_9A1E;
blocks[39460]=B4_9A24;
blocks[39467]=B4_9A2B;
blocks[39479]=B4_9A37;
blocks[39490]=B4_9A42;
blocks[39499]=B4_9A4B;
blocks[39506]=B4_9A52;
blocks[39510]=B4_9A56;
blocks[39512]=B4_9A58;
blocks[39515]=B4_9A5B;
blocks[39527]=B4_9A67;
blocks[39538]=B4_9A72;
blocks[39547]=B4_9A7B;
blocks[39554]=B4_9A82;
blocks[39558]=B4_9A86;
blocks[39560]=B4_9A88;
blocks[39563]=B4_9A8B;
blocks[39593]=B4_9AA9;
blocks[39597]=B4_9AAD;
blocks[39608]=B4_9AB8;
blocks[39614]=B4_9ABE;
blocks[39617]=B4_9AC1;
blocks[39629]=B4_9ACD;
blocks[39633]=B4_9AD1;
blocks[39637]=B4_9AD5;
blocks[39643]=B4_9ADB;
blocks[39664]=B4_9AF0;
blocks[39671]=B4_9AF7;
blocks[39675]=B4_9AFB;
blocks[39677]=B4_9AFD;
blocks[39681]=B4_9B01;
blocks[39684]=B4_9B04;
blocks[39688]=B4_9B08;
blocks[39690]=B4_9B0A;
blocks[39697]=B4_9B11;
blocks[39701]=B4_9B15;
blocks[39705]=B4_9B19;
blocks[39706]=B4_9B1A;
blocks[39712]=B4_9B20;
blocks[39718]=B4_9B26;
blocks[39722]=B4_9B2A;
blocks[39728]=B4_9B30;
blocks[39734]=B4_9B36;
blocks[39736]=B4_9B38;
blocks[39742]=B4_9B3E;
blocks[39748]=B4_9B44;
blocks[39754]=B4_9B4A;
blocks[39758]=B4_9B4E;
blocks[39761]=B4_9B51;
blocks[39770]=B4_9B5A;
blocks[39773]=B4_9B5D;
blocks[39785]=B4_9B69;
blocks[39788]=B4_9B6C;
blocks[39794]=B4_9B72;
blocks[39800]=B4_9B78;
blocks[39812]=B4_9B84;
blocks[39813]=B4_9B85;
blocks[39819]=B4_9B8B;
blocks[39822]=B4_9B8E;
blocks[39828]=B4_9B94;
blocks[39832]=B4_9B98;
blocks[39835]=B4_9B9B;
blocks[39841]=B4_9BA1;
blocks[39867]=B4_9BBB;
blocks[39880]=B4_9BC8;
blocks[39893]=B4_9BD5;
blocks[39897]=B4_9BD9;
blocks[39901]=B4_9BDD;
blocks[39904]=B4_9BE0;
blocks[39911]=B4_9BE7;
blocks[39913]=B4_9BE9;
blocks[39914]=B4_9BEA;
blocks[39919]=B4_9BEF;
blocks[39925]=B4_9BF5;
blocks[39928]=B4_9BF8;
blocks[39943]=B4_9C07;
blocks[39944]=B4_9C08;
blocks[39951]=B4_9C0F;
blocks[39953]=B4_9C11;
blocks[39954]=B4_9C12;
blocks[39957]=B4_9C15;
blocks[39978]=B4_9C2A;
blocks[39989]=B4_9C35;
blocks[39995]=B4_9C3B;
blocks[40006]=B4_9C46;
blocks[40009]=B4_9C49;
blocks[40014]=B4_9C4E;
blocks[40015]=B4_9C4F;
blocks[40022]=B4_9C56;
blocks[40024]=B4_9C58;
blocks[40025]=B4_9C59;
blocks[40028]=B4_9C5C;
blocks[40033]=B4_9C61;
blocks[40055]=B4_9C77;
blocks[40056]=B4_9C78;
blocks[40065]=B4_9C81;
blocks[40074]=B4_9C8A;
blocks[40078]=B4_9C8E;
blocks[40081]=B4_9C91;
blocks[40086]=B4_9C96;
blocks[40093]=B4_9C9D;
blocks[40095]=B4_9C9F;
blocks[40099]=B4_9CA3;
blocks[40133]=B4_9CC5;
blocks[40148]=B4_9CD4;
blocks[40152]=B4_9CD8;
blocks[40167]=B4_9CE7;
blocks[40168]=B4_9CE8;
blocks[40180]=B4_9CF4;
blocks[40190]=B4_9CFE;
blocks[40196]=B4_9D04;
blocks[40203]=B4_9D0B;
blocks[40215]=B4_9D17;
blocks[40221]=B4_9D1D;
blocks[40225]=B4_9D21;
blocks[40242]=B4_9D32;
blocks[40245]=B4_9D35;
blocks[40262]=B4_9D46;
blocks[40270]=B4_9D4E;
blocks[56240]=B6_9BB0;
blocks[56260]=B6_9BC4;
blocks[56284]=B6_9BDC;
blocks[56308]=B6_9BF4;
blocks[56337]=B6_9C11;
blocks[56338]=B6_9C12;
blocks[56344]=B6_9C18;
blocks[56378]=B6_9C3A;
blocks[56392]=B6_9C48;
blocks[56408]=B6_9C58;
blocks[56410]=B6_9C5A;
blocks[56411]=B6_9C5B;
blocks[56412]=B6_9C5C;
blocks[56418]=B6_9C62;
blocks[56452]=B6_9C84;
blocks[56466]=B6_9C92;
blocks[56482]=B6_9CA2;
blocks[57344]=B7_8000;
blocks[57347]=B7_8003;
blocks[60080]=B7_8AB0;
blocks[60098]=B7_8AC2;
blocks[60103]=B7_8AC7;
blocks[60106]=B7_8ACA;
blocks[60128]=B7_8AE0;
blocks[60133]=B7_8AE5;
blocks[60138]=B7_8AEA;
blocks[60142]=B7_8AEE;
blocks[60166]=B7_8B06;
blocks[60179]=B7_8B13;
blocks[60185]=B7_8B19;
blocks[60208]=B7_8B30;
blocks[60219]=B7_8B3B;
blocks[60232]=B7_8B48;
blocks[60238]=B7_8B4E;
blocks[60266]=B7_8B6A;
blocks[60272]=B7_8B70;
blocks[60280]=B7_8B78;
blocks[60283]=B7_8B7B;
blocks[60330]=B7_8BAA;
blocks[60336]=B7_8BB0;
blocks[60338]=B7_8BB2;
blocks[60340]=B7_8BB4;
blocks[60346]=B7_8BBA;
blocks[60348]=B7_8BBC;
blocks[60350]=B7_8BBE;
blocks[60356]=B7_8BC4;
blocks[60359]=B7_8BC7;
blocks[60362]=B7_8BCA;
blocks[60368]=B7_8BD0;
blocks[60372]=B7_8BD4;
blocks[60374]=B7_8BD6;
blocks[60380]=B7_8BDC;
blocks[60383]=B7_8BDF;
blocks[60386]=B7_8BE2;
blocks[60392]=B7_8BE8;
blocks[60398]=B7_8BEE;
blocks[60401]=B7_8BF1;
blocks[60404]=B7_8BF4;
blocks[60412]=B7_8BFC;
blocks[60415]=B7_8BFF;
blocks[60423]=B7_8C07;
blocks[60439]=B7_8C17;
blocks[60441]=B7_8C19;
blocks[60448]=B7_8C20;
blocks[60449]=B7_8C21;
blocks[60470]=B7_8C36;
blocks[60476]=B7_8C3C;
blocks[60491]=B7_8C4B;
blocks[60499]=B7_8C53;
blocks[60501]=B7_8C55;
blocks[60503]=B7_8C57;
blocks[60509]=B7_8C5D;
blocks[60511]=B7_8C5F;
blocks[60513]=B7_8C61;
blocks[60519]=B7_8C67;
blocks[60526]=B7_8C6E;
blocks[60530]=B7_8C72;
blocks[60533]=B7_8C75;
blocks[60539]=B7_8C7B;
blocks[60543]=B7_8C7F;
blocks[60545]=B7_8C81;
blocks[60547]=B7_8C83;
blocks[60553]=B7_8C89;
blocks[60555]=B7_8C8B;
blocks[60557]=B7_8C8D;
blocks[60565]=B7_8C95;
blocks[60573]=B7_8C9D;
blocks[60577]=B7_8CA1;
blocks[60580]=B7_8CA4;
blocks[60585]=B7_8CA9;
blocks[60589]=B7_8CAD;
blocks[60594]=B7_8CB2;
blocks[60597]=B7_8CB5;
blocks[60606]=B7_8CBE;
blocks[60612]=B7_8CC4;
blocks[60617]=B7_8CC9;
blocks[60620]=B7_8CCC;
blocks[60629]=B7_8CD5;
blocks[60636]=B7_8CDC;
blocks[60640]=B7_8CE0;
blocks[63801]=B7_9939;
blocks[63807]=B7_993F;
blocks[63811]=B7_9943;
blocks[63815]=B7_9947;
blocks[63819]=B7_994B;
blocks[63821]=B7_994D;
blocks[63836]=B7_995C;
blocks[63842]=B7_9962;
blocks[63846]=B7_9966;
blocks[63850]=B7_996A;
blocks[63854]=B7_996E;
blocks[63856]=B7_9970;
blocks[63860]=B7_9974;
blocks[63862]=B7_9976;
blocks[63864]=B7_9978;
blocks[63872]=B7_9980;
blocks[63878]=B7_9986;
blocks[63886]=B7_998E;
blocks[63888]=B7_9990;
blocks[63892]=B7_9994;
blocks[63894]=B7_9996;
blocks[63896]=B7_9998;
blocks[63899]=B7_999B;
blocks[63902]=B7_999E;
blocks[63903]=B7_999F;
blocks[63911]=B7_99A7;
blocks[63917]=B7_99AD;
blocks[63920]=B7_99B0;
blocks[63930]=B7_99BA;
blocks[63933]=B7_99BD;
blocks[63940]=B7_99C4;
blocks[63967]=B7_99DF;
blocks[63969]=B7_99E1;
blocks[63976]=B7_99E8;
blocks[63981]=B7_99ED;
blocks[63989]=B7_99F5;
blocks[63999]=B7_99FF;
blocks[64005]=B7_9A05;
blocks[64009]=B7_9A09;
blocks[64014]=B7_9A0E;
blocks[64022]=B7_9A16;
blocks[64028]=B7_9A1C;
blocks[64035]=B7_9A23;
blocks[64039]=B7_9A27;
blocks[64043]=B7_9A2B;
blocks[64047]=B7_9A2F;
blocks[64051]=B7_9A33;
blocks[64054]=B7_9A36;
blocks[64060]=B7_9A3C;
blocks[64064]=B7_9A40;
blocks[64072]=B7_9A48;
blocks[64075]=B7_9A4B;
blocks[64106]=B7_9A6A;
blocks[64108]=B7_9A6C;
blocks[64115]=B7_9A73;
blocks[64119]=B7_9A77;
blocks[64128]=B7_9A80;
blocks[64133]=B7_9A85;
blocks[64138]=B7_9A8A;
blocks[64147]=B7_9A93;
blocks[64156]=B7_9A9C;
blocks[64163]=B7_9AA3;
blocks[64168]=B7_9AA8;
blocks[64177]=B7_9AB1;
blocks[64182]=B7_9AB6;
blocks[64183]=B7_9AB7;
blocks[64197]=B7_9AC5;
blocks[64202]=B7_9ACA;
blocks[64209]=B7_9AD1;
blocks[64220]=B7_9ADC;
blocks[64223]=B7_9ADF;
blocks[64227]=B7_9AE3;
blocks[64241]=B7_9AF1;
blocks[64252]=B7_9AFC;
blocks[64266]=B7_9B0A;
blocks[64277]=B7_9B15;
blocks[64285]=B7_9B1D;
blocks[64288]=B7_9B20;
blocks[64290]=B7_9B22;
blocks[64314]=B7_9B3A;
blocks[64327]=B7_9B47;
blocks[64330]=B7_9B4A;
blocks[64348]=B7_9B5C;
blocks[64374]=B7_9B76;
blocks[64392]=B7_9B88;
blocks[64402]=B7_9B92;
blocks[64403]=B7_9B93;
blocks[64408]=B7_9B98;
blocks[64411]=B7_9B9B;
blocks[64414]=B7_9B9E;
blocks[64422]=B7_9BA6;
blocks[64428]=B7_9BAC;
blocks[64431]=B7_9BAF;
blocks[64437]=B7_9BB5;
blocks[64438]=B7_9BB6;
blocks[64448]=B7_9BC0;
blocks[64466]=B7_9BD2;
blocks[64476]=B7_9BDC;
blocks[64477]=B7_9BDD;
blocks[64482]=B7_9BE2;
blocks[64485]=B7_9BE5;
blocks[64488]=B7_9BE8;
blocks[64495]=B7_9BEF;
blocks[64502]=B7_9BF6;
blocks[64508]=B7_9BFC;
blocks[64518]=B7_9C06;
blocks[64524]=B7_9C0C;
blocks[64528]=B7_9C10;
blocks[64531]=B7_9C13;
blocks[65103]=B7_9E4F;
blocks[65118]=B7_9E5E;
blocks[65121]=B7_9E61;
blocks[65132]=B7_9E6C;
blocks[65136]=B7_9E70;
blocks[65137]=B7_9E71;
blocks[65146]=B7_9E7A;
blocks[65149]=B7_9E7D;
blocks[65160]=B7_9E88;
blocks[65536]=B8_8000;
blocks[65539]=B8_8003;
blocks[65542]=B8_8006;
blocks[65545]=B8_8009;
blocks[65548]=B8_800C;
blocks[70487]=B8_9357;
blocks[70498]=B8_9362;
blocks[70502]=B8_9366;
blocks[70503]=B8_9367;
blocks[70510]=B8_936E;
blocks[70517]=B8_9375;
blocks[70521]=B8_9379;
blocks[70528]=B8_9380;
blocks[70530]=B8_9382;
blocks[70537]=B8_9389;
blocks[70544]=B8_9390;
blocks[70548]=B8_9394;
blocks[70549]=B8_9395;
blocks[70553]=B8_9399;
blocks[70554]=B8_939A;
blocks[70558]=B8_939E;
blocks[70564]=B8_93A4;
blocks[70570]=B8_93AA;
blocks[70573]=B8_93AD;
blocks[70584]=B8_93B8;
blocks[70597]=B8_93C5;
blocks[70600]=B8_93C8;
blocks[70610]=B8_93D2;
blocks[70613]=B8_93D5;
blocks[70617]=B8_93D9;
blocks[70618]=B8_93DA;
blocks[70623]=B8_93DF;
blocks[70628]=B8_93E4;
blocks[70636]=B8_93EC;
blocks[70660]=B8_9404;
blocks[70680]=B8_9418;
blocks[70805]=B8_9495;
blocks[70808]=B8_9498;
blocks[70836]=B8_94B4;
blocks[70840]=B8_94B8;
blocks[70843]=B8_94BB;
blocks[70847]=B8_94BF;
blocks[70860]=B8_94CC;
blocks[70872]=B8_94D8;
blocks[70875]=B8_94DB;
blocks[70890]=B8_94EA;
blocks[70896]=B8_94F0;
blocks[70899]=B8_94F3;
blocks[70902]=B8_94F6;
blocks[70906]=B8_94FA;
blocks[70909]=B8_94FD;
blocks[70920]=B8_9508;
blocks[70923]=B8_950B;
blocks[70929]=B8_9511;
blocks[70937]=B8_9519;
blocks[70947]=B8_9523;
blocks[70949]=B8_9525;
blocks[70954]=B8_952A;
blocks[70963]=B8_9533;
blocks[70966]=B8_9536;
blocks[70970]=B8_953A;
blocks[70974]=B8_953E;
blocks[70991]=B8_954F;
blocks[70994]=B8_9552;
blocks[70997]=B8_9555;
blocks[71001]=B8_9559;
blocks[71004]=B8_955C;
blocks[71008]=B8_9560;
blocks[71011]=B8_9563;
blocks[71014]=B8_9566;
blocks[71023]=B8_956F;
blocks[71024]=B8_9570;
blocks[71027]=B8_9573;
blocks[71033]=B8_9579;
blocks[71036]=B8_957C;
blocks[71039]=B8_957F;
blocks[71047]=B8_9587;
blocks[71051]=B8_958B;
blocks[71054]=B8_958E;
blocks[71061]=B8_9595;
blocks[71068]=B8_959C;
blocks[71075]=B8_95A3;
blocks[71081]=B8_95A9;
blocks[71127]=B8_95D7;
blocks[71144]=B8_95E8;
blocks[71148]=B8_95EC;
blocks[71155]=B8_95F3;
blocks[71159]=B8_95F7;
blocks[71179]=B8_960B;
blocks[71188]=B8_9614;
blocks[71192]=B8_9618;
blocks[71205]=B8_9625;
blocks[71208]=B8_9628;
blocks[71213]=B8_962D;
blocks[71221]=B8_9635;
blocks[71226]=B8_963A;
blocks[71234]=B8_9642;
blocks[71247]=B8_964F;
blocks[71256]=B8_9658;
blocks[71259]=B8_965B;
blocks[71262]=B8_965E;
blocks[71266]=B8_9662;
blocks[71280]=B8_9670;
blocks[71298]=B8_9682;
blocks[71302]=B8_9686;
blocks[71305]=B8_9689;
blocks[71315]=B8_9693;
blocks[71324]=B8_969C;
blocks[71335]=B8_96A7;
blocks[71343]=B8_96AF;
blocks[71424]=B8_9700;
blocks[71428]=B8_9704;
blocks[71431]=B8_9707;
blocks[71434]=B8_970A;
blocks[71444]=B8_9714;
blocks[71456]=B8_9720;
blocks[71462]=B8_9726;
blocks[71466]=B8_972A;
blocks[71471]=B8_972F;
blocks[71475]=B8_9733;
blocks[71480]=B8_9738;
blocks[71508]=B8_9754;
blocks[71510]=B8_9756;
blocks[71517]=B8_975D;
blocks[71530]=B8_976A;
blocks[71536]=B8_9770;
blocks[71539]=B8_9773;
blocks[71543]=B8_9777;
blocks[71546]=B8_977A;
blocks[71554]=B8_9782;
blocks[71558]=B8_9786;
blocks[71584]=B8_97A0;
blocks[72032]=B8_9960;
blocks[72034]=B8_9962;
blocks[72041]=B8_9969;
blocks[72042]=B8_996A;
blocks[72051]=B8_9973;
blocks[72054]=B8_9976;
blocks[72123]=B8_99BB;
blocks[72127]=B8_99BF;
blocks[72131]=B8_99C3;
blocks[72144]=B8_99D0;
blocks[72156]=B8_99DC;
blocks[72168]=B8_99E8;
blocks[72192]=B8_9A00;
blocks[72198]=B8_9A06;
blocks[72311]=B8_9A77;
blocks[72324]=B8_9A84;
blocks[72336]=B8_9A90;
blocks[72337]=B8_9A91;
blocks[72342]=B8_9A96;
blocks[72344]=B8_9A98;
blocks[72353]=B8_9AA1;
blocks[72357]=B8_9AA5;
blocks[72372]=B8_9AB4;
blocks[72383]=B8_9ABF;
blocks[72391]=B8_9AC7;
blocks[72395]=B8_9ACB;
blocks[72402]=B8_9AD2;
blocks[72412]=B8_9ADC;
blocks[72418]=B8_9AE2;
blocks[72421]=B8_9AE5;
blocks[72424]=B8_9AE8;
blocks[72428]=B8_9AEC;
blocks[72443]=B8_9AFB;
blocks[72480]=B8_9B20;
blocks[72488]=B8_9B28;
blocks[72492]=B8_9B2C;
blocks[72501]=B8_9B35;
blocks[72511]=B8_9B3F;
blocks[72515]=B8_9B43;
blocks[72518]=B8_9B46;
blocks[72521]=B8_9B49;
blocks[72525]=B8_9B4D;
blocks[72538]=B8_9B5A;
blocks[72542]=B8_9B5E;
blocks[72548]=B8_9B64;
blocks[72555]=B8_9B6B;
blocks[72557]=B8_9B6D;
blocks[72558]=B8_9B6E;
blocks[72561]=B8_9B71;
blocks[72574]=B8_9B7E;
blocks[72584]=B8_9B88;
blocks[72602]=B8_9B9A;
blocks[72611]=B8_9BA3;
blocks[72613]=B8_9BA5;
blocks[72622]=B8_9BAE;
blocks[72630]=B8_9BB6;
blocks[72633]=B8_9BB9;
blocks[72636]=B8_9BBC;
blocks[72639]=B8_9BBF;
blocks[72652]=B8_9BCC;
blocks[72654]=B8_9BCE;
blocks[72663]=B8_9BD7;
blocks[72665]=B8_9BD9;
blocks[72674]=B8_9BE2;
blocks[72676]=B8_9BE4;
blocks[72689]=B8_9BF1;
blocks[72697]=B8_9BF9;
blocks[72700]=B8_9BFC;
blocks[72713]=B8_9C09;
blocks[72716]=B8_9C0C;
blocks[72722]=B8_9C12;
blocks[72728]=B8_9C18;
blocks[72737]=B8_9C21;
blocks[72743]=B8_9C27;
blocks[72756]=B8_9C34;
blocks[72847]=B8_9C8F;
blocks[72856]=B8_9C98;
blocks[72858]=B8_9C9A;
blocks[72859]=B8_9C9B;
blocks[72865]=B8_9CA1;
blocks[72907]=B8_9CCB;
blocks[72912]=B8_9CD0;
blocks[72915]=B8_9CD3;
blocks[72923]=B8_9CDB;
blocks[72940]=B8_9CEC;
blocks[72950]=B8_9CF6;
blocks[72956]=B8_9CFC;
blocks[72962]=B8_9D02;
blocks[72968]=B8_9D08;
blocks[72971]=B8_9D0B;
blocks[72979]=B8_9D13;
blocks[72987]=B8_9D1B;
blocks[72993]=B8_9D21;
blocks[73001]=B8_9D29;
blocks[73010]=B8_9D32;
blocks[73012]=B8_9D34;
blocks[73014]=B8_9D36;
blocks[73015]=B8_9D37;
blocks[73018]=B8_9D3A;
blocks[73028]=B8_9D44;
blocks[73032]=B8_9D48;
blocks[73036]=B8_9D4C;
blocks[73040]=B8_9D50;
blocks[73044]=B8_9D54;
blocks[73048]=B8_9D58;
blocks[73051]=B8_9D5B;
blocks[73052]=B8_9D5C;
blocks[73058]=B8_9D62;
blocks[73059]=B8_9D63;
blocks[73065]=B8_9D69;
blocks[73067]=B8_9D6B;
blocks[73073]=B8_9D71;
blocks[73074]=B8_9D72;
blocks[73080]=B8_9D78;
blocks[73082]=B8_9D7A;
blocks[73088]=B8_9D80;
blocks[73089]=B8_9D81;
blocks[73093]=B8_9D85;
blocks[73099]=B8_9D8B;
blocks[73100]=B8_9D8C;
blocks[73104]=B8_9D90;
blocks[73108]=B8_9D94;
blocks[73114]=B8_9D9A;
blocks[73115]=B8_9D9B;
blocks[73121]=B8_9DA1;
blocks[73127]=B8_9DA7;
blocks[73128]=B8_9DA8;
blocks[73134]=B8_9DAE;
blocks[73138]=B8_9DB2;
blocks[73144]=B8_9DB8;
blocks[73145]=B8_9DB9;
blocks[73149]=B8_9DBD;
blocks[73155]=B8_9DC3;
blocks[73156]=B8_9DC4;
blocks[73162]=B8_9DCA;
blocks[73166]=B8_9DCE;
blocks[73167]=B8_9DCF;
blocks[73173]=B8_9DD5;
blocks[73179]=B8_9DDB;
blocks[73180]=B8_9DDC;
blocks[73186]=B8_9DE2;
blocks[73187]=B8_9DE3;
blocks[73192]=B8_9DE8;
blocks[73197]=B8_9DED;
blocks[73202]=B8_9DF2;
blocks[73211]=B8_9DFB;
blocks[73213]=B8_9DFD;
blocks[73215]=B8_9DFF;
blocks[73216]=B8_9E00;
blocks[73220]=B8_9E04;
blocks[73221]=B8_9E05;
blocks[73224]=B8_9E08;
blocks[73229]=B8_9E0D;
blocks[73235]=B8_9E13;
blocks[73241]=B8_9E19;
blocks[73255]=B8_9E27;
blocks[73259]=B8_9E2B;
blocks[73267]=B8_9E33;
blocks[73277]=B8_9E3D;
blocks[73281]=B8_9E41;
blocks[73287]=B8_9E47;
blocks[73288]=B8_9E48;
blocks[73292]=B8_9E4C;
blocks[73302]=B8_9E56;
blocks[73324]=B8_9E6C;
blocks[73326]=B8_9E6E;
blocks[73357]=B8_9E8D;
blocks[73360]=B8_9E90;
blocks[73379]=B8_9EA3;
blocks[73388]=B8_9EAC;
blocks[73394]=B8_9EB2;
blocks[73413]=B8_9EC5;
blocks[73417]=B8_9EC9;
blocks[73425]=B8_9ED1;
blocks[73433]=B8_9ED9;
blocks[73439]=B8_9EDF;
blocks[73441]=B8_9EE1;
blocks[73450]=B8_9EEA;
blocks[73453]=B8_9EED;
blocks[73456]=B8_9EF0;
blocks[73459]=B8_9EF3;
blocks[73462]=B8_9EF6;
blocks[73466]=B8_9EFA;
blocks[73469]=B8_9EFD;
blocks[73473]=B8_9F01;
blocks[73479]=B8_9F07;
blocks[73482]=B8_9F0A;
blocks[73485]=B8_9F0D;
blocks[73494]=B8_9F16;
blocks[73496]=B8_9F18;
blocks[98466]=B12_80A2;
blocks[98478]=B12_80AE;
blocks[98484]=B12_80B4;
blocks[98582]=B12_8116;
blocks[98590]=B12_811E;
blocks[98591]=B12_811F;
blocks[98598]=B12_8126;
blocks[98602]=B12_812A;
blocks[98608]=B12_8130;
blocks[98613]=B12_8135;
blocks[98644]=B12_8154;
blocks[98647]=B12_8157;
blocks[98650]=B12_815A;
blocks[98670]=B12_816E;
blocks[98677]=B12_8175;
blocks[98684]=B12_817C;
blocks[98703]=B12_818F;
blocks[98723]=B12_81A3;
blocks[98726]=B12_81A6;
blocks[98729]=B12_81A9;
blocks[98735]=B12_81AF;
blocks[98747]=B12_81BB;
blocks[98780]=B12_81DC;
blocks[98809]=B12_81F9;
blocks[98812]=B12_81FC;
blocks[98826]=B12_820A;
blocks[98838]=B12_8216;
blocks[98867]=B12_8233;
blocks[98875]=B12_823B;
blocks[98878]=B12_823E;
blocks[98903]=B12_8257;
blocks[98905]=B12_8259;
blocks[98910]=B12_825E;
blocks[98955]=B12_828B;
blocks[98958]=B12_828E;
blocks[98961]=B12_8291;
blocks[98966]=B12_8296;
blocks[98968]=B12_8298;
blocks[98971]=B12_829B;
blocks[98974]=B12_829E;
blocks[98977]=B12_82A1;
blocks[98980]=B12_82A4;
blocks[98986]=B12_82AA;
blocks[98996]=B12_82B4;
blocks[99041]=B12_82E1;
blocks[99046]=B12_82E6;
blocks[99052]=B12_82EC;
blocks[99064]=B12_82F8;
blocks[99083]=B12_830B;
blocks[99088]=B12_8310;
blocks[99106]=B12_8322;
blocks[99110]=B12_8326;
blocks[99113]=B12_8329;
blocks[99122]=B12_8332;
blocks[99213]=B12_838D;
blocks[99220]=B12_8394;
blocks[99225]=B12_8399;
blocks[99230]=B12_839E;
blocks[99239]=B12_83A7;
blocks[99242]=B12_83AA;
blocks[99245]=B12_83AD;
blocks[99250]=B12_83B2;
blocks[99260]=B12_83BC;
blocks[99265]=B12_83C1;
blocks[99268]=B12_83C4;
blocks[99271]=B12_83C7;
blocks[99275]=B12_83CB;
blocks[99285]=B12_83D5;
blocks[99293]=B12_83DD;
blocks[99298]=B12_83E2;
blocks[99308]=B12_83EC;
blocks[99323]=B12_83FB;
blocks[99327]=B12_83FF;
blocks[99329]=B12_8401;
blocks[99334]=B12_8406;
blocks[99337]=B12_8409;
blocks[99353]=B12_8419;
blocks[99360]=B12_8420;
blocks[99366]=B12_8426;
blocks[99372]=B12_842C;
blocks[99383]=B12_8437;
blocks[99389]=B12_843D;
blocks[99392]=B12_8440;
blocks[99398]=B12_8446;
blocks[99404]=B12_844C;
blocks[99410]=B12_8452;
blocks[99415]=B12_8457;
blocks[99425]=B12_8461;
blocks[99428]=B12_8464;
blocks[99432]=B12_8468;
blocks[99437]=B12_846D;
blocks[99442]=B12_8472;
blocks[99456]=B12_8480;
blocks[99459]=B12_8483;
blocks[99462]=B12_8486;
blocks[99466]=B12_848A;
blocks[99471]=B12_848F;
blocks[99484]=B12_849C;
blocks[99490]=B12_84A2;
blocks[99508]=B12_84B4;
blocks[99514]=B12_84BA;
blocks[99519]=B12_84BF;
blocks[99521]=B12_84C1;
blocks[99560]=B12_84E8;
blocks[99563]=B12_84EB;
blocks[99566]=B12_84EE;
blocks[99571]=B12_84F3;
blocks[99573]=B12_84F5;
blocks[99576]=B12_84F8;
blocks[99588]=B12_8504;
blocks[99594]=B12_850A;
blocks[99599]=B12_850F;
blocks[99605]=B12_8515;
blocks[99608]=B12_8518;
blocks[99611]=B12_851B;
blocks[99614]=B12_851E;
blocks[99620]=B12_8524;
blocks[99623]=B12_8527;
blocks[99629]=B12_852D;
blocks[99632]=B12_8530;
blocks[99636]=B12_8534;
blocks[99640]=B12_8538;
blocks[99646]=B12_853E;
blocks[99653]=B12_8545;
blocks[99656]=B12_8548;
blocks[99659]=B12_854B;
blocks[99665]=B12_8551;
blocks[99668]=B12_8554;
blocks[99675]=B12_855B;
blocks[99679]=B12_855F;
blocks[99686]=B12_8566;
blocks[99690]=B12_856A;
blocks[99693]=B12_856D;
blocks[99725]=B12_858D;
blocks[99742]=B12_859E;
blocks[99752]=B12_85A8;
blocks[99760]=B12_85B0;
blocks[99765]=B12_85B5;
blocks[99775]=B12_85BF;
blocks[99779]=B12_85C3;
blocks[99791]=B12_85CF;
blocks[99804]=B12_85DC;
blocks[99821]=B12_85ED;
blocks[99824]=B12_85F0;
blocks[99831]=B12_85F7;
blocks[99844]=B12_8604;
blocks[99849]=B12_8609;
blocks[99870]=B12_861E;
blocks[99873]=B12_8621;
blocks[102315]=B12_8FAB;
blocks[102329]=B12_8FB9;
blocks[102345]=B12_8FC9;
blocks[102351]=B12_8FCF;
blocks[102365]=B12_8FDD;
blocks[102374]=B12_8FE6;
blocks[102377]=B12_8FE9;
blocks[102405]=B12_9005;
blocks[102410]=B12_900A;
blocks[102423]=B12_9017;
blocks[102429]=B12_901D;
blocks[102439]=B12_9027;
blocks[102441]=B12_9029;
blocks[102444]=B12_902C;
blocks[102453]=B12_9035;
blocks[102456]=B12_9038;
blocks[102463]=B12_903F;
blocks[102468]=B12_9044;
blocks[102474]=B12_904A;
blocks[102480]=B12_9050;
blocks[102485]=B12_9055;
blocks[102498]=B12_9062;
blocks[102504]=B12_9068;
blocks[102507]=B12_906B;
blocks[102511]=B12_906F;
blocks[102521]=B12_9079;
blocks[102535]=B12_9087;
blocks[102540]=B12_908C;
blocks[102546]=B12_9092;
blocks[102556]=B12_909C;
blocks[102558]=B12_909E;
blocks[102561]=B12_90A1;
blocks[102568]=B12_90A8;
blocks[102571]=B12_90AB;
blocks[102574]=B12_90AE;
blocks[102587]=B12_90BB;
blocks[102591]=B12_90BF;
blocks[102593]=B12_90C1;
blocks[102602]=B12_90CA;
blocks[102613]=B12_90D5;
blocks[102619]=B12_90DB;
blocks[102622]=B12_90DE;
blocks[102629]=B12_90E5;
blocks[102635]=B12_90EB;
blocks[102638]=B12_90EE;
blocks[102641]=B12_90F1;
blocks[102644]=B12_90F4;
blocks[102649]=B12_90F9;
blocks[102651]=B12_90FB;
blocks[102654]=B12_90FE;
blocks[102657]=B12_9101;
blocks[102660]=B12_9104;
blocks[102663]=B12_9107;
blocks[102671]=B12_910F;
blocks[102677]=B12_9115;
blocks[102690]=B12_9122;
blocks[102698]=B12_912A;
blocks[102702]=B12_912E;
blocks[102712]=B12_9138;
blocks[102718]=B12_913E;
blocks[102750]=B12_915E;
blocks[102754]=B12_9162;
blocks[102765]=B12_916D;
blocks[102769]=B12_9171;
blocks[102774]=B12_9176;
blocks[102780]=B12_917C;
blocks[102787]=B12_9183;
blocks[102797]=B12_918D;
blocks[102806]=B12_9196;
blocks[102821]=B12_91A5;
blocks[102824]=B12_91A8;
blocks[102827]=B12_91AB;
blocks[102829]=B12_91AD;
blocks[102835]=B12_91B3;
blocks[102847]=B12_91BF;
blocks[102852]=B12_91C4;
blocks[102854]=B12_91C6;
blocks[102857]=B12_91C9;
blocks[102861]=B12_91CD;
blocks[102864]=B12_91D0;
blocks[102867]=B12_91D3;
blocks[102870]=B12_91D6;
blocks[102873]=B12_91D9;
blocks[102882]=B12_91E2;
blocks[102885]=B12_91E5;
blocks[102906]=B12_91FA;
blocks[102910]=B12_91FE;
blocks[102919]=B12_9207;
blocks[102923]=B12_920B;
blocks[102928]=B12_9210;
blocks[102945]=B12_9221;
blocks[102949]=B12_9225;
blocks[102968]=B12_9238;
blocks[102981]=B12_9245;
blocks[102983]=B12_9247;
blocks[102992]=B12_9250;
blocks[102996]=B12_9254;
blocks[103005]=B12_925D;
blocks[103027]=B12_9273;
blocks[103031]=B12_9277;
blocks[103033]=B12_9279;
blocks[103039]=B12_927F;
blocks[103053]=B12_928D;
blocks[103056]=B12_9290;
blocks[103063]=B12_9297;
blocks[103070]=B12_929E;
blocks[103073]=B12_92A1;
blocks[103080]=B12_92A8;
blocks[103086]=B12_92AE;
blocks[103095]=B12_92B7;
blocks[103112]=B12_92C8;
blocks[103115]=B12_92CB;
blocks[103125]=B12_92D5;
blocks[103130]=B12_92DA;
blocks[103133]=B12_92DD;
blocks[103147]=B12_92EB;
blocks[103152]=B12_92F0;
blocks[103155]=B12_92F3;
blocks[103160]=B12_92F8;
blocks[103168]=B12_9300;
blocks[103173]=B12_9305;
blocks[103181]=B12_930D;
blocks[103186]=B12_9312;
blocks[103204]=B12_9324;
blocks[103211]=B12_932B;
blocks[103215]=B12_932F;
blocks[103218]=B12_9332;
blocks[103222]=B12_9336;
blocks[103241]=B12_9349;
blocks[103254]=B12_9356;
blocks[103270]=B12_9366;
blocks[103276]=B12_936C;
blocks[103284]=B12_9374;
blocks[103289]=B12_9379;
blocks[103294]=B12_937E;
blocks[103304]=B12_9388;
blocks[103318]=B12_9396;
blocks[103324]=B12_939C;
blocks[103328]=B12_93A0;
blocks[103330]=B12_93A2;
blocks[103342]=B12_93AE;
blocks[103344]=B12_93B0;
blocks[103355]=B12_93BB;
blocks[103360]=B12_93C0;
blocks[103371]=B12_93CB;
blocks[103381]=B12_93D5;
blocks[103442]=B12_9412;
blocks[103445]=B12_9415;
blocks[103448]=B12_9418;
blocks[103453]=B12_941D;
blocks[103455]=B12_941F;
blocks[103458]=B12_9422;
blocks[103461]=B12_9425;
blocks[103464]=B12_9428;
blocks[103467]=B12_942B;
blocks[103469]=B12_942D;
blocks[103472]=B12_9430;
blocks[103488]=B12_9440;
blocks[103492]=B12_9444;
blocks[103495]=B12_9447;
blocks[103501]=B12_944D;
blocks[103504]=B12_9450;
blocks[103513]=B12_9459;
blocks[103531]=B12_946B;
blocks[103542]=B12_9476;
blocks[103551]=B12_947F;
blocks[103554]=B12_9482;
blocks[103558]=B12_9486;
blocks[103561]=B12_9489;
blocks[103570]=B12_9492;
blocks[103577]=B12_9499;
blocks[103582]=B12_949E;
blocks[103589]=B12_94A5;
blocks[103591]=B12_94A7;
blocks[103600]=B12_94B0;
blocks[103604]=B12_94B4;
blocks[103611]=B12_94BB;
blocks[103617]=B12_94C1;
blocks[103639]=B12_94D7;
blocks[103644]=B12_94DC;
blocks[103648]=B12_94E0;
blocks[103653]=B12_94E5;
blocks[103661]=B12_94ED;
blocks[103670]=B12_94F6;
blocks[103672]=B12_94F8;
blocks[103681]=B12_9501;
blocks[103700]=B12_9514;
blocks[103707]=B12_951B;
blocks[103713]=B12_9521;
blocks[103719]=B12_9527;
blocks[103724]=B12_952C;
blocks[103727]=B12_952F;
blocks[103733]=B12_9535;
blocks[103736]=B12_9538;
blocks[103741]=B12_953D;
blocks[103744]=B12_9540;
blocks[103758]=B12_954E;
blocks[103766]=B12_9556;
blocks[103769]=B12_9559;
blocks[103774]=B12_955E;
blocks[103782]=B12_9566;
blocks[103792]=B12_9570;
blocks[103799]=B12_9577;
blocks[103804]=B12_957C;
blocks[103811]=B12_9583;
blocks[103813]=B12_9585;
blocks[103832]=B12_9598;
blocks[103838]=B12_959E;
blocks[103854]=B12_95AE;
blocks[103865]=B12_95B9;
blocks[103881]=B12_95C9;
blocks[103890]=B12_95D2;
blocks[103897]=B12_95D9;
blocks[103900]=B12_95DC;
blocks[103904]=B12_95E0;
blocks[103907]=B12_95E3;
blocks[103912]=B12_95E8;
blocks[103915]=B12_95EB;
blocks[103920]=B12_95F0;
blocks[103939]=B12_9603;
blocks[103942]=B12_9606;
blocks[103952]=B12_9610;
blocks[103957]=B12_9615;
blocks[103960]=B12_9618;
blocks[103963]=B12_961B;
blocks[103980]=B12_962C;
blocks[103991]=B12_9637;
blocks[104004]=B12_9644;
blocks[104015]=B12_964F;
blocks[104017]=B12_9651;
blocks[104020]=B12_9654;
blocks[104023]=B12_9657;
blocks[104029]=B12_965D;
blocks[104040]=B12_9668;
blocks[104051]=B12_9673;
blocks[104076]=B12_968C;
blocks[104087]=B12_9697;
blocks[104091]=B12_969B;
blocks[104098]=B12_96A2;
blocks[104101]=B12_96A5;
blocks[104104]=B12_96A8;
blocks[104112]=B12_96B0;
blocks[104120]=B12_96B8;
blocks[104122]=B12_96BA;
blocks[104126]=B12_96BE;
blocks[104130]=B12_96C2;
blocks[104133]=B12_96C5;
blocks[104136]=B12_96C8;
blocks[104139]=B12_96CB;
blocks[104143]=B12_96CF;
blocks[104148]=B12_96D4;
blocks[104151]=B12_96D7;
blocks[104162]=B12_96E2;
blocks[104165]=B12_96E5;
blocks[104195]=B12_9703;
blocks[104206]=B12_970E;
blocks[104210]=B12_9712;
blocks[104217]=B12_9719;
blocks[104220]=B12_971C;
blocks[104223]=B12_971F;
blocks[104231]=B12_9727;
blocks[104239]=B12_972F;
blocks[104241]=B12_9731;
blocks[104245]=B12_9735;
blocks[104249]=B12_9739;
blocks[104252]=B12_973C;
blocks[104255]=B12_973F;
blocks[104258]=B12_9742;
blocks[104262]=B12_9746;
blocks[104265]=B12_9749;
blocks[104268]=B12_974C;
blocks[104279]=B12_9757;
blocks[104330]=B12_978A;
blocks[104360]=B12_97A8;
blocks[104362]=B12_97AA;
blocks[104367]=B12_97AF;
blocks[104381]=B12_97BD;
blocks[104393]=B12_97C9;
blocks[104409]=B12_97D9;
blocks[104426]=B12_97EA;
blocks[104431]=B12_97EF;
blocks[104464]=B12_9810;
blocks[104488]=B12_9828;
blocks[104490]=B12_982A;
blocks[104494]=B12_982E;
blocks[104562]=B12_9872;
blocks[104567]=B12_9877;
blocks[104573]=B12_987D;
blocks[104614]=B12_98A6;
blocks[104617]=B12_98A9;
blocks[104624]=B12_98B0;
blocks[104627]=B12_98B3;
blocks[104630]=B12_98B6;
blocks[104641]=B12_98C1;
blocks[104646]=B12_98C6;
blocks[104649]=B12_98C9;
blocks[104661]=B12_98D5;
blocks[104664]=B12_98D8;
blocks[104667]=B12_98DB;
blocks[104670]=B12_98DE;
blocks[104675]=B12_98E3;
blocks[104678]=B12_98E6;
blocks[104682]=B12_98EA;
blocks[104687]=B12_98EF;
blocks[104690]=B12_98F2;
blocks[104695]=B12_98F7;
blocks[104698]=B12_98FA;
blocks[104701]=B12_98FD;
blocks[104711]=B12_9907;
blocks[104719]=B12_990F;
blocks[104729]=B12_9919;
blocks[104740]=B12_9924;
blocks[104751]=B12_992F;
blocks[104757]=B12_9935;
blocks[104779]=B12_994B;
blocks[104783]=B12_994F;
blocks[104796]=B12_995C;
blocks[104800]=B12_9960;
blocks[104815]=B12_996F;
blocks[104824]=B12_9978;
blocks[104828]=B12_997C;
blocks[104829]=B12_997D;
blocks[104838]=B12_9986;
blocks[104841]=B12_9989;
blocks[104856]=B12_9998;
blocks[104859]=B12_999B;
blocks[104865]=B12_99A1;
blocks[104871]=B12_99A7;
blocks[104886]=B12_99B6;
blocks[104897]=B12_99C1;
blocks[104905]=B12_99C9;
blocks[104920]=B12_99D8;
blocks[104922]=B12_99DA;
blocks[104928]=B12_99E0;
blocks[104946]=B12_99F2;
blocks[104956]=B12_99FC;
blocks[104968]=B12_9A08;
blocks[104982]=B12_9A16;
blocks[104984]=B12_9A18;
blocks[104990]=B12_9A1E;
blocks[104996]=B12_9A24;
blocks[104999]=B12_9A27;
blocks[105013]=B12_9A35;
blocks[105051]=B12_9A5B;
blocks[105062]=B12_9A66;
blocks[105067]=B12_9A6B;
blocks[105070]=B12_9A6E;
blocks[105076]=B12_9A74;
blocks[105084]=B12_9A7C;
blocks[105098]=B12_9A8A;
blocks[105101]=B12_9A8D;
blocks[105120]=B12_9AA0;
blocks[105129]=B12_9AA9;
blocks[105134]=B12_9AAE;
blocks[105136]=B12_9AB0;
blocks[105142]=B12_9AB6;
blocks[105148]=B12_9ABC;
blocks[105150]=B12_9ABE;
blocks[105156]=B12_9AC4;
blocks[105158]=B12_9AC6;
blocks[105174]=B12_9AD6;
blocks[105177]=B12_9AD9;
blocks[105190]=B12_9AE6;
blocks[105194]=B12_9AEA;
blocks[105222]=B12_9B06;
blocks[105225]=B12_9B09;
blocks[105234]=B12_9B12;
blocks[105242]=B12_9B1A;
blocks[105252]=B12_9B24;
blocks[105257]=B12_9B29;
blocks[105266]=B12_9B32;
blocks[105270]=B12_9B36;
blocks[105277]=B12_9B3D;
blocks[105289]=B12_9B49;
blocks[105294]=B12_9B4E;
blocks[105307]=B12_9B5B;
blocks[105312]=B12_9B60;
blocks[105315]=B12_9B63;
blocks[105319]=B12_9B67;
blocks[105326]=B12_9B6E;
blocks[105338]=B12_9B7A;
blocks[105342]=B12_9B7E;
blocks[105344]=B12_9B80;
blocks[105385]=B12_9BA9;
blocks[105394]=B12_9BB2;
blocks[105414]=B12_9BC6;
blocks[105416]=B12_9BC8;
blocks[105423]=B12_9BCF;
blocks[105429]=B12_9BD5;
blocks[105432]=B12_9BD8;
blocks[105435]=B12_9BDB;
blocks[105439]=B12_9BDF;
blocks[105442]=B12_9BE2;
blocks[105454]=B12_9BEE;
blocks[105456]=B12_9BF0;
blocks[105459]=B12_9BF3;
blocks[105468]=B12_9BFC;
blocks[105471]=B12_9BFF;
blocks[105475]=B12_9C03;
blocks[105481]=B12_9C09;
blocks[105491]=B12_9C13;
blocks[105493]=B12_9C15;
blocks[105496]=B12_9C18;
blocks[105519]=B12_9C2F;
blocks[105523]=B12_9C33;
blocks[105529]=B12_9C39;
blocks[105531]=B12_9C3B;
blocks[105539]=B12_9C43;
blocks[105542]=B12_9C46;
blocks[105546]=B12_9C4A;
blocks[105549]=B12_9C4D;
blocks[105564]=B12_9C5C;
blocks[105572]=B12_9C64;
blocks[105584]=B12_9C70;
blocks[105600]=B12_9C80;
blocks[105664]=B12_9CC0;
blocks[105680]=B12_9CD0;
blocks[105686]=B12_9CD6;
blocks[105692]=B12_9CDC;
blocks[105698]=B12_9CE2;
blocks[105701]=B12_9CE5;
blocks[105705]=B12_9CE9;
blocks[105718]=B12_9CF6;
blocks[105724]=B12_9CFC;
blocks[105733]=B12_9D05;
blocks[105736]=B12_9D08;
blocks[105746]=B12_9D12;
blocks[105758]=B12_9D1E;
blocks[105766]=B12_9D26;
blocks[105777]=B12_9D31;
blocks[105780]=B12_9D34;
blocks[105783]=B12_9D37;
blocks[105786]=B12_9D3A;
blocks[105788]=B12_9D3C;
blocks[105797]=B12_9D45;
blocks[105800]=B12_9D48;
blocks[105811]=B12_9D53;
blocks[105815]=B12_9D57;
blocks[105817]=B12_9D59;
blocks[105824]=B12_9D60;
blocks[105832]=B12_9D68;
blocks[105845]=B12_9D75;
blocks[105856]=B12_9D80;
blocks[105863]=B12_9D87;
blocks[105874]=B12_9D92;
blocks[105882]=B12_9D9A;
blocks[105885]=B12_9D9D;
blocks[105890]=B12_9DA2;
blocks[105894]=B12_9DA6;
blocks[105905]=B12_9DB1;
blocks[105916]=B12_9DBC;
blocks[105929]=B12_9DC9;
blocks[105937]=B12_9DD1;
blocks[105943]=B12_9DD7;
blocks[105947]=B12_9DDB;
blocks[105953]=B12_9DE1;
blocks[105959]=B12_9DE7;
blocks[105961]=B12_9DE9;
blocks[105968]=B12_9DF0;
blocks[105976]=B12_9DF8;
blocks[105992]=B12_9E08;
blocks[105994]=B12_9E0A;
blocks[106000]=B12_9E10;
blocks[106004]=B12_9E14;
blocks[106008]=B12_9E18;
blocks[106015]=B12_9E1F;
blocks[106019]=B12_9E23;
blocks[106021]=B12_9E25;
blocks[106032]=B12_9E30;
blocks[106035]=B12_9E33;
blocks[106039]=B12_9E37;
blocks[106045]=B12_9E3D;
blocks[106052]=B12_9E44;
blocks[106056]=B12_9E48;
blocks[106058]=B12_9E4A;
blocks[106064]=B12_9E50;
blocks[106067]=B12_9E53;
blocks[106071]=B12_9E57;
blocks[106074]=B12_9E5A;
blocks[106093]=B12_9E6D;
blocks[106096]=B12_9E70;
blocks[106116]=B12_9E84;
blocks[106134]=B12_9E96;
blocks[106140]=B12_9E9C;
blocks[106144]=B12_9EA0;
blocks[106156]=B12_9EAC;
blocks[106209]=B12_9EE1;
blocks[106216]=B12_9EE8;
blocks[106219]=B12_9EEB;
blocks[106226]=B12_9EF2;
blocks[106240]=B12_9F00;
blocks[106246]=B12_9F06;
blocks[106247]=B12_9F07;
blocks[106255]=B12_9F0F;
blocks[106274]=B12_9F22;
blocks[106287]=B12_9F2F;
blocks[106292]=B12_9F34;
blocks[106301]=B12_9F3D;
blocks[106306]=B12_9F42;
blocks[106319]=B12_9F4F;
blocks[106324]=B12_9F54;
blocks[106333]=B12_9F5D;
blocks[106335]=B12_9F5F;
blocks[106350]=B12_9F6E;
blocks[106353]=B12_9F71;
blocks[106357]=B12_9F75;
blocks[106360]=B12_9F78;
blocks[106377]=B12_9F89;
blocks[106390]=B12_9F96;
blocks[106407]=B12_9FA7;
blocks[106410]=B12_9FAA;
blocks[106419]=B12_9FB3;
blocks[106424]=B12_9FB8;
blocks[106425]=B12_9FB9;
blocks[106444]=B12_9FCC;
blocks[106452]=B12_9FD4;
blocks[106455]=B12_9FD7;
blocks[106487]=B12_9FF7;
blocks[106494]=B12_9FFE;
blocks[106496]=B13_A000;
blocks[106498]=B13_A002;
blocks[106499]=B13_A003;
blocks[106500]=B13_A004;
blocks[106503]=B13_A007;
blocks[106506]=B13_A00A;
blocks[106508]=B13_A00C;
blocks[106511]=B13_A00F;
blocks[106513]=B13_A011;
blocks[106515]=B13_A013;
blocks[106518]=B13_A016;
blocks[106520]=B13_A018;
blocks[106523]=B13_A01B;
blocks[106525]=B13_A01D;
blocks[106527]=B13_A01F;
blocks[106528]=B13_A020;
blocks[106530]=B13_A022;
blocks[106532]=B13_A024;
blocks[106534]=B13_A026;
blocks[106536]=B13_A028;
blocks[106539]=B13_A02B;
blocks[106603]=B13_A06B;
blocks[106616]=B13_A078;
blocks[106625]=B13_A081;
blocks[106646]=B13_A096;
blocks[106649]=B13_A099;
blocks[106689]=B13_A0C1;
blocks[106692]=B13_A0C4;
blocks[106695]=B13_A0C7;
blocks[106699]=B13_A0CB;
blocks[106702]=B13_A0CE;
blocks[106743]=B13_A0F7;
blocks[106751]=B13_A0FF;
blocks[106754]=B13_A102;
blocks[106760]=B13_A108;
blocks[106764]=B13_A10C;
blocks[106768]=B13_A110;
blocks[106770]=B13_A112;
blocks[106774]=B13_A116;
blocks[106800]=B13_A130;
blocks[106804]=B13_A134;
blocks[106828]=B13_A14C;
blocks[106837]=B13_A155;
blocks[106848]=B13_A160;
blocks[106856]=B13_A168;
blocks[106861]=B13_A16D;
blocks[106870]=B13_A176;
blocks[106877]=B13_A17D;
blocks[106880]=B13_A180;
blocks[106883]=B13_A183;
blocks[106887]=B13_A187;
blocks[106890]=B13_A18A;
blocks[106925]=B13_A1AD;
blocks[106937]=B13_A1B9;
blocks[106939]=B13_A1BB;
blocks[106948]=B13_A1C4;
blocks[106950]=B13_A1C6;
blocks[106958]=B13_A1CE;
blocks[106963]=B13_A1D3;
blocks[106966]=B13_A1D6;
blocks[106969]=B13_A1D9;
blocks[106972]=B13_A1DC;
blocks[106978]=B13_A1E2;
blocks[106983]=B13_A1E7;
blocks[106993]=B13_A1F1;
blocks[106999]=B13_A1F7;
blocks[107006]=B13_A1FE;
blocks[107011]=B13_A203;
blocks[107013]=B13_A205;
blocks[107020]=B13_A20C;
blocks[107033]=B13_A219;
blocks[107248]=B13_A2F0;
blocks[107257]=B13_A2F9;
blocks[107276]=B13_A30C;
blocks[107278]=B13_A30E;
blocks[107289]=B13_A319;
blocks[107292]=B13_A31C;
blocks[107306]=B13_A32A;
blocks[107326]=B13_A33E;
blocks[107328]=B13_A340;
blocks[107337]=B13_A349;
blocks[107339]=B13_A34B;
blocks[107349]=B13_A355;
blocks[107434]=B13_A3AA;
blocks[107450]=B13_A3BA;
blocks[107455]=B13_A3BF;
blocks[107465]=B13_A3C9;
blocks[107484]=B13_A3DC;
blocks[107510]=B13_A3F6;
blocks[107519]=B13_A3FF;
blocks[107522]=B13_A402;
blocks[107531]=B13_A40B;
blocks[107539]=B13_A413;
blocks[107585]=B13_A441;
blocks[107650]=B13_A482;
blocks[107653]=B13_A485;
blocks[107656]=B13_A488;
blocks[107660]=B13_A48C;
blocks[107663]=B13_A48F;
blocks[107666]=B13_A492;
blocks[107703]=B13_A4B7;
blocks[107705]=B13_A4B9;
blocks[107714]=B13_A4C2;
blocks[107716]=B13_A4C4;
blocks[107720]=B13_A4C8;
blocks[107731]=B13_A4D3;
blocks[107736]=B13_A4D8;
blocks[107745]=B13_A4E1;
blocks[107747]=B13_A4E3;
blocks[107756]=B13_A4EC;
blocks[107758]=B13_A4EE;
blocks[107762]=B13_A4F2;
blocks[107765]=B13_A4F5;
blocks[107768]=B13_A4F8;
blocks[107774]=B13_A4FE;
blocks[107777]=B13_A501;
blocks[107790]=B13_A50E;
blocks[107792]=B13_A510;
blocks[107796]=B13_A514;
blocks[107805]=B13_A51D;
blocks[107808]=B13_A520;
blocks[107818]=B13_A52A;
blocks[107824]=B13_A530;
blocks[107834]=B13_A53A;
blocks[107839]=B13_A53F;
blocks[107858]=B13_A552;
blocks[107861]=B13_A555;
blocks[107870]=B13_A55E;
blocks[107872]=B13_A560;
blocks[107881]=B13_A569;
blocks[107883]=B13_A56B;
blocks[107884]=B13_A56C;
blocks[107893]=B13_A575;
blocks[107895]=B13_A577;
blocks[107904]=B13_A580;
blocks[107906]=B13_A582;
blocks[107923]=B13_A593;
blocks[107934]=B13_A59E;
blocks[107938]=B13_A5A2;
blocks[107941]=B13_A5A5;
blocks[107944]=B13_A5A8;
blocks[107947]=B13_A5AB;
blocks[107953]=B13_A5B1;
blocks[107968]=B13_A5C0;
blocks[107973]=B13_A5C5;
blocks[107975]=B13_A5C7;
blocks[107983]=B13_A5CF;
blocks[108005]=B13_A5E5;
blocks[108013]=B13_A5ED;
blocks[108016]=B13_A5F0;
blocks[108021]=B13_A5F5;
blocks[108041]=B13_A609;
blocks[108047]=B13_A60F;
blocks[108050]=B13_A612;
blocks[108068]=B13_A624;
blocks[108074]=B13_A62A;
blocks[108081]=B13_A631;
blocks[108085]=B13_A635;
blocks[108089]=B13_A639;
blocks[108091]=B13_A63B;
blocks[108098]=B13_A642;
blocks[108102]=B13_A646;
blocks[108106]=B13_A64A;
blocks[108111]=B13_A64F;
blocks[108117]=B13_A655;
blocks[108120]=B13_A658;
blocks[108126]=B13_A65E;
blocks[108130]=B13_A662;
blocks[108136]=B13_A668;
blocks[108140]=B13_A66C;
blocks[108156]=B13_A67C;
blocks[108162]=B13_A682;
blocks[108166]=B13_A686;
blocks[108179]=B13_A693;
blocks[108192]=B13_A6A0;
blocks[108196]=B13_A6A4;
blocks[108202]=B13_A6AA;
blocks[108212]=B13_A6B4;
blocks[108215]=B13_A6B7;
blocks[108220]=B13_A6BC;
blocks[108225]=B13_A6C1;
blocks[108229]=B13_A6C5;
blocks[108243]=B13_A6D3;
blocks[108258]=B13_A6E2;
blocks[108293]=B13_A705;
blocks[108297]=B13_A709;
blocks[108304]=B13_A710;
blocks[108308]=B13_A714;
blocks[108321]=B13_A721;
blocks[108323]=B13_A723;
blocks[108329]=B13_A729;
blocks[108351]=B13_A73F;
blocks[108354]=B13_A742;
blocks[108361]=B13_A749;
blocks[108365]=B13_A74D;
blocks[108367]=B13_A74F;
blocks[108380]=B13_A75C;
blocks[108385]=B13_A761;
blocks[108388]=B13_A764;
blocks[108412]=B13_A77C;
blocks[108422]=B13_A786;
blocks[108426]=B13_A78A;
blocks[108434]=B13_A792;
blocks[108438]=B13_A796;
blocks[108440]=B13_A798;
blocks[108455]=B13_A7A7;
blocks[108462]=B13_A7AE;
blocks[108467]=B13_A7B3;
blocks[108481]=B13_A7C1;
blocks[108491]=B13_A7CB;
blocks[108495]=B13_A7CF;
blocks[108497]=B13_A7D1;
blocks[108501]=B13_A7D5;
blocks[108507]=B13_A7DB;
blocks[108509]=B13_A7DD;
blocks[108513]=B13_A7E1;
blocks[108516]=B13_A7E4;
blocks[108520]=B13_A7E8;
blocks[108527]=B13_A7EF;
blocks[108540]=B13_A7FC;
blocks[108550]=B13_A806;
blocks[108558]=B13_A80E;
blocks[108566]=B13_A816;
blocks[108570]=B13_A81A;
blocks[108575]=B13_A81F;
blocks[108582]=B13_A826;
blocks[108588]=B13_A82C;
blocks[108595]=B13_A833;
blocks[108602]=B13_A83A;
blocks[108608]=B13_A840;
blocks[108615]=B13_A847;
blocks[108622]=B13_A84E;
blocks[108632]=B13_A858;
blocks[108637]=B13_A85D;
blocks[108644]=B13_A864;
blocks[108649]=B13_A869;
blocks[108662]=B13_A876;
blocks[108691]=B13_A893;
blocks[108701]=B13_A89D;
blocks[108708]=B13_A8A4;
blocks[108712]=B13_A8A8;
blocks[108716]=B13_A8AC;
blocks[108720]=B13_A8B0;
blocks[108722]=B13_A8B2;
blocks[108725]=B13_A8B5;
blocks[108731]=B13_A8BB;
blocks[108739]=B13_A8C3;
blocks[108753]=B13_A8D1;
blocks[108758]=B13_A8D6;
blocks[108761]=B13_A8D9;
blocks[108771]=B13_A8E3;
blocks[108774]=B13_A8E6;
blocks[108799]=B13_A8FF;
blocks[108829]=B13_A91D;
blocks[108839]=B13_A927;
blocks[108846]=B13_A92E;
blocks[108875]=B13_A94B;
blocks[108887]=B13_A957;
blocks[108888]=B13_A958;
blocks[108903]=B13_A967;
blocks[108908]=B13_A96C;
blocks[108911]=B13_A96F;
blocks[108916]=B13_A974;
blocks[109021]=B13_A9DD;
blocks[109073]=B13_AA11;
blocks[109087]=B13_AA1F;
blocks[109095]=B13_AA27;
blocks[109099]=B13_AA2B;
blocks[109107]=B13_AA33;
blocks[109114]=B13_AA3A;
blocks[109119]=B13_AA3F;
blocks[109134]=B13_AA4E;
blocks[109296]=B13_AAF0;
blocks[109303]=B13_AAF7;
blocks[109311]=B13_AAFF;
blocks[109315]=B13_AB03;
blocks[109318]=B13_AB06;
blocks[109321]=B13_AB09;
blocks[109324]=B13_AB0C;
blocks[109327]=B13_AB0F;
blocks[109330]=B13_AB12;
blocks[109341]=B13_AB1D;
blocks[109346]=B13_AB22;
blocks[109361]=B13_AB31;
blocks[109369]=B13_AB39;
blocks[109379]=B13_AB43;
blocks[109382]=B13_AB46;
blocks[109385]=B13_AB49;
blocks[109398]=B13_AB56;
blocks[109406]=B13_AB5E;
blocks[109411]=B13_AB63;
blocks[109425]=B13_AB71;
blocks[109428]=B13_AB74;
blocks[109434]=B13_AB7A;
blocks[109449]=B13_AB89;
blocks[109450]=B13_AB8A;
blocks[109454]=B13_AB8E;
blocks[109460]=B13_AB94;
blocks[109466]=B13_AB9A;
blocks[109481]=B13_ABA9;
blocks[109482]=B13_ABAA;
blocks[109488]=B13_ABB0;
blocks[109492]=B13_ABB4;
blocks[109499]=B13_ABBB;
blocks[109503]=B13_ABBF;
blocks[109510]=B13_ABC6;
blocks[109514]=B13_ABCA;
blocks[109516]=B13_ABCC;
blocks[109521]=B13_ABD1;
blocks[109528]=B13_ABD8;
blocks[109536]=B13_ABE0;
blocks[109539]=B13_ABE3;
blocks[109552]=B13_ABF0;
blocks[109566]=B13_ABFE;
blocks[109572]=B13_AC04;
blocks[109582]=B13_AC0E;
blocks[109591]=B13_AC17;
blocks[109598]=B13_AC1E;
blocks[109606]=B13_AC26;
blocks[109609]=B13_AC29;
blocks[109615]=B13_AC2F;
blocks[109624]=B13_AC38;
blocks[109632]=B13_AC40;
blocks[109635]=B13_AC43;
blocks[109641]=B13_AC49;
blocks[109644]=B13_AC4C;
blocks[109659]=B13_AC5B;
blocks[109665]=B13_AC61;
blocks[109673]=B13_AC69;
blocks[109675]=B13_AC6B;
blocks[109678]=B13_AC6E;
blocks[109689]=B13_AC79;
blocks[109696]=B13_AC80;
blocks[109700]=B13_AC84;
blocks[109702]=B13_AC86;
blocks[109706]=B13_AC8A;
blocks[109709]=B13_AC8D;
blocks[109714]=B13_AC92;
blocks[109717]=B13_AC95;
blocks[109720]=B13_AC98;
blocks[109723]=B13_AC9B;
blocks[109726]=B13_AC9E;
blocks[109739]=B13_ACAB;
blocks[109746]=B13_ACB2;
blocks[109756]=B13_ACBC;
blocks[109762]=B13_ACC2;
blocks[109770]=B13_ACCA;
blocks[109775]=B13_ACCF;
blocks[109798]=B13_ACE6;
blocks[109825]=B13_AD01;
blocks[109832]=B13_AD08;
blocks[109839]=B13_AD0F;
blocks[109842]=B13_AD12;
blocks[109845]=B13_AD15;
blocks[109852]=B13_AD1C;
blocks[109872]=B13_AD30;
blocks[109877]=B13_AD35;
blocks[109880]=B13_AD38;
blocks[109890]=B13_AD42;
blocks[109893]=B13_AD45;
blocks[109906]=B13_AD52;
blocks[109915]=B13_AD5B;
blocks[109925]=B13_AD65;
blocks[110036]=B13_ADD4;
blocks[110039]=B13_ADD7;
blocks[110056]=B13_ADE8;
blocks[110059]=B13_ADEB;
blocks[110066]=B13_ADF2;
blocks[110070]=B13_ADF6;
blocks[110074]=B13_ADFA;
blocks[110078]=B13_ADFE;
blocks[110086]=B13_AE06;
blocks[110089]=B13_AE09;
blocks[110112]=B13_AE20;
blocks[110114]=B13_AE22;
blocks[110120]=B13_AE28;
blocks[110129]=B13_AE31;
blocks[110135]=B13_AE37;
blocks[110146]=B13_AE42;
blocks[110154]=B13_AE4A;
blocks[110159]=B13_AE4F;
blocks[110169]=B13_AE59;
blocks[110175]=B13_AE5F;
blocks[110199]=B13_AE77;
blocks[110209]=B13_AE81;
blocks[110214]=B13_AE86;
blocks[110225]=B13_AE91;
blocks[110236]=B13_AE9C;
blocks[110243]=B13_AEA3;
blocks[110245]=B13_AEA5;
blocks[110252]=B13_AEAC;
blocks[110255]=B13_AEAF;
blocks[110355]=B13_AF13;
blocks[110373]=B13_AF25;
blocks[110375]=B13_AF27;
blocks[110383]=B13_AF2F;
blocks[110384]=B13_AF30;
blocks[110402]=B13_AF42;
blocks[110405]=B13_AF45;
blocks[110409]=B13_AF49;
blocks[110414]=B13_AF4E;
blocks[110417]=B13_AF51;
blocks[110428]=B13_AF5C;
blocks[110431]=B13_AF5F;
blocks[110434]=B13_AF62;
blocks[110437]=B13_AF65;
blocks[110441]=B13_AF69;
blocks[110444]=B13_AF6C;
blocks[110447]=B13_AF6F;
blocks[110450]=B13_AF72;
blocks[110453]=B13_AF75;
blocks[110459]=B13_AF7B;
blocks[110465]=B13_AF81;
blocks[110468]=B13_AF84;
blocks[110474]=B13_AF8A;
blocks[110478]=B13_AF8E;
blocks[110500]=B13_AFA4;
blocks[110502]=B13_AFA6;
blocks[110511]=B13_AFAF;
blocks[110517]=B13_AFB5;
blocks[110520]=B13_AFB8;
blocks[110534]=B13_AFC6;
blocks[110549]=B13_AFD5;
blocks[110563]=B13_AFE3;
blocks[110583]=B13_AFF7;
blocks[110584]=B13_AFF8;
blocks[110589]=B13_AFFD;
blocks[110595]=B13_B003;
blocks[110598]=B13_B006;
blocks[110612]=B13_B014;
blocks[110613]=B13_B015;
blocks[110617]=B13_B019;
blocks[110623]=B13_B01F;
blocks[110625]=B13_B021;
blocks[110641]=B13_B031;
blocks[110645]=B13_B035;
blocks[110660]=B13_B044;
blocks[110671]=B13_B04F;
blocks[110677]=B13_B055;
blocks[110686]=B13_B05E;
blocks[110692]=B13_B064;
blocks[110701]=B13_B06D;
blocks[110709]=B13_B075;
blocks[110712]=B13_B078;
blocks[110718]=B13_B07E;
blocks[110723]=B13_B083;
blocks[110736]=B13_B090;
blocks[110738]=B13_B092;
blocks[110741]=B13_B095;
blocks[110759]=B13_B0A7;
blocks[110763]=B13_B0AB;
blocks[110766]=B13_B0AE;
blocks[110776]=B13_B0B8;
blocks[110790]=B13_B0C6;
blocks[110793]=B13_B0C9;
blocks[110796]=B13_B0CC;
blocks[110800]=B13_B0D0;
blocks[110803]=B13_B0D3;
blocks[110806]=B13_B0D6;
blocks[110809]=B13_B0D9;
blocks[110812]=B13_B0DC;
blocks[110819]=B13_B0E3;
blocks[110847]=B13_B0FF;
blocks[110853]=B13_B105;
blocks[110861]=B13_B10D;
blocks[110867]=B13_B113;
blocks[110873]=B13_B119;
blocks[110877]=B13_B11D;
blocks[110883]=B13_B123;
blocks[110885]=B13_B125;
blocks[110894]=B13_B12E;
blocks[110898]=B13_B132;
blocks[110909]=B13_B13D;
blocks[110913]=B13_B141;
blocks[110926]=B13_B14E;
blocks[110929]=B13_B151;
blocks[110934]=B13_B156;
blocks[110940]=B13_B15C;
blocks[110943]=B13_B15F;
blocks[110953]=B13_B169;
blocks[110956]=B13_B16C;
blocks[110962]=B13_B172;
blocks[110969]=B13_B179;
blocks[110974]=B13_B17E;
blocks[110981]=B13_B185;
blocks[110983]=B13_B187;
blocks[110990]=B13_B18E;
blocks[110994]=B13_B192;
blocks[111003]=B13_B19B;
blocks[111007]=B13_B19F;
blocks[111012]=B13_B1A4;
blocks[111030]=B13_B1B6;
blocks[111032]=B13_B1B8;
blocks[111046]=B13_B1C6;
blocks[111050]=B13_B1CA;
blocks[111058]=B13_B1D2;
blocks[111071]=B13_B1DF;
blocks[111081]=B13_B1E9;
blocks[111101]=B13_B1FD;
blocks[111105]=B13_B201;
blocks[111108]=B13_B204;
blocks[111117]=B13_B20D;
blocks[111134]=B13_B21E;
blocks[111137]=B13_B221;
blocks[111140]=B13_B224;
blocks[111144]=B13_B228;
blocks[111147]=B13_B22B;
blocks[111150]=B13_B22E;
blocks[111153]=B13_B231;
blocks[111156]=B13_B234;
blocks[111162]=B13_B23A;
blocks[111165]=B13_B23D;
blocks[111169]=B13_B241;
blocks[111175]=B13_B247;
blocks[111181]=B13_B24D;
blocks[111187]=B13_B253;
blocks[111193]=B13_B259;
blocks[111206]=B13_B266;
blocks[111212]=B13_B26C;
blocks[111216]=B13_B270;
blocks[111218]=B13_B272;
blocks[111234]=B13_B282;
blocks[111241]=B13_B289;
blocks[111247]=B13_B28F;
blocks[111253]=B13_B295;
blocks[111258]=B13_B29A;
blocks[111264]=B13_B2A0;
blocks[111274]=B13_B2AA;
blocks[111288]=B13_B2B8;
blocks[111291]=B13_B2BB;
blocks[111294]=B13_B2BE;
blocks[111297]=B13_B2C1;
blocks[111303]=B13_B2C7;
blocks[111313]=B13_B2D1;
blocks[111329]=B13_B2E1;
blocks[111337]=B13_B2E9;
blocks[111343]=B13_B2EF;
blocks[111346]=B13_B2F2;
blocks[111350]=B13_B2F6;
blocks[111355]=B13_B2FB;
blocks[111367]=B13_B307;
blocks[111373]=B13_B30D;
blocks[111384]=B13_B318;
blocks[111390]=B13_B31E;
blocks[111401]=B13_B329;
blocks[111404]=B13_B32C;
blocks[111418]=B13_B33A;
blocks[111426]=B13_B342;
blocks[111440]=B13_B350;
blocks[111445]=B13_B355;
blocks[111448]=B13_B358;
blocks[111460]=B13_B364;
blocks[111470]=B13_B36E;
blocks[111484]=B13_B37C;
blocks[111495]=B13_B387;
blocks[111501]=B13_B38D;
blocks[111512]=B13_B398;
blocks[111515]=B13_B39B;
blocks[111565]=B13_B3CD;
blocks[111572]=B13_B3D4;
blocks[111575]=B13_B3D7;
blocks[111579]=B13_B3DB;
blocks[111582]=B13_B3DE;
blocks[111609]=B13_B3F9;
blocks[111612]=B13_B3FC;
blocks[111615]=B13_B3FF;
blocks[111631]=B13_B40F;
blocks[111641]=B13_B419;
blocks[111664]=B13_B430;
blocks[111683]=B13_B443;
blocks[111687]=B13_B447;
blocks[111689]=B13_B449;
blocks[111696]=B13_B450;
blocks[111703]=B13_B457;
blocks[111709]=B13_B45D;
blocks[111715]=B13_B463;
blocks[111721]=B13_B469;
blocks[111726]=B13_B46E;
blocks[111732]=B13_B474;
blocks[111746]=B13_B482;
blocks[111752]=B13_B488;
blocks[111763]=B13_B493;
blocks[111773]=B13_B49D;
blocks[111778]=B13_B4A2;
blocks[111790]=B13_B4AE;
blocks[111800]=B13_B4B8;
blocks[111805]=B13_B4BD;
blocks[111808]=B13_B4C0;
blocks[111811]=B13_B4C3;
blocks[111833]=B13_B4D9;
blocks[111838]=B13_B4DE;
blocks[111841]=B13_B4E1;
blocks[111849]=B13_B4E9;
blocks[111853]=B13_B4ED;
blocks[111862]=B13_B4F6;
blocks[111866]=B13_B4FA;
blocks[111869]=B13_B4FD;
blocks[111876]=B13_B504;
blocks[111883]=B13_B50B;
blocks[111901]=B13_B51D;
blocks[111911]=B13_B527;
blocks[111927]=B13_B537;
blocks[111931]=B13_B53B;
blocks[111936]=B13_B540;
blocks[111939]=B13_B543;
blocks[111942]=B13_B546;
blocks[111949]=B13_B54D;
blocks[111955]=B13_B553;
blocks[111958]=B13_B556;
blocks[111964]=B13_B55C;
blocks[111977]=B13_B569;
blocks[111985]=B13_B571;
blocks[112014]=B13_B58E;
blocks[112025]=B13_B599;
blocks[112201]=B13_B649;
blocks[112216]=B13_B658;
blocks[112219]=B13_B65B;
blocks[112320]=B13_B6C0;
blocks[112328]=B13_B6C8;
blocks[112496]=B13_B770;
blocks[112499]=B13_B773;
blocks[112502]=B13_B776;
blocks[112506]=B13_B77A;
blocks[112509]=B13_B77D;
blocks[112517]=B13_B785;
blocks[112522]=B13_B78A;
blocks[112525]=B13_B78D;
blocks[112565]=B13_B7B5;
blocks[112662]=B13_B816;
blocks[112673]=B13_B821;
blocks[112692]=B13_B834;
blocks[112729]=B13_B859;
blocks[112732]=B13_B85C;
blocks[112736]=B13_B860;
blocks[112741]=B13_B865;
blocks[112744]=B13_B868;
blocks[112749]=B13_B86D;
blocks[112755]=B13_B873;
blocks[112761]=B13_B879;
blocks[112764]=B13_B87C;
blocks[112784]=B13_B890;
blocks[113226]=B13_BA4A;
blocks[113233]=B13_BA51;
blocks[113243]=B13_BA5B;
blocks[113253]=B13_BA65;
blocks[113257]=B13_BA69;
blocks[113259]=B13_BA6B;
blocks[113302]=B13_BA96;
blocks[113315]=B13_BAA3;
blocks[113322]=B13_BAAA;
blocks[113324]=B13_BAAC;
blocks[113341]=B13_BABD;
blocks[113349]=B13_BAC5;
blocks[113368]=B13_BAD8;
blocks[113371]=B13_BADB;
blocks[113388]=B13_BAEC;
blocks[113394]=B13_BAF2;
blocks[113395]=B13_BAF3;
blocks[113410]=B13_BB02;
blocks[113419]=B13_BB0B;
blocks[113428]=B13_BB14;
blocks[113445]=B13_BB25;
blocks[113450]=B13_BB2A;
blocks[113457]=B13_BB31;
blocks[113464]=B13_BB38;
blocks[113468]=B13_BB3C;
blocks[113473]=B13_BB41;
blocks[113475]=B13_BB43;
blocks[113477]=B13_BB45;
blocks[113499]=B13_BB5B;
blocks[113500]=B13_BB5C;
blocks[113509]=B13_BB65;
blocks[113517]=B13_BB6D;
blocks[113524]=B13_BB74;
blocks[113532]=B13_BB7C;
blocks[113538]=B13_BB82;
blocks[113546]=B13_BB8A;
blocks[113549]=B13_BB8D;
blocks[113555]=B13_BB93;
blocks[113559]=B13_BB97;
blocks[113570]=B13_BBA2;
blocks[113581]=B13_BBAD;
blocks[113594]=B13_BBBA;
blocks[113602]=B13_BBC2;
blocks[113603]=B13_BBC3;
blocks[113617]=B13_BBD1;
blocks[113624]=B13_BBD8;
blocks[113629]=B13_BBDD;
blocks[113636]=B13_BBE4;
blocks[113638]=B13_BBE6;
blocks[113650]=B13_BBF2;
blocks[113657]=B13_BBF9;
blocks[113666]=B13_BC02;
blocks[113675]=B13_BC0B;
blocks[113681]=B13_BC11;
blocks[113684]=B13_BC14;
blocks[113685]=B13_BC15;
blocks[113704]=B13_BC28;
blocks[113707]=B13_BC2B;
blocks[113721]=B13_BC39;
blocks[113726]=B13_BC3E;
blocks[113730]=B13_BC42;
blocks[113747]=B13_BC53;
blocks[113748]=B13_BC54;
blocks[113753]=B13_BC59;
blocks[113754]=B13_BC5A;
blocks[113769]=B13_BC69;
blocks[113770]=B13_BC6A;
blocks[113773]=B13_BC6D;
blocks[113792]=B13_BC80;
blocks[113807]=B13_BC8F;
blocks[113809]=B13_BC91;
blocks[113826]=B13_BCA2;
blocks[113841]=B13_BCB1;
blocks[113843]=B13_BCB3;
blocks[114394]=B13_BEDA;
blocks[114401]=B13_BEE1;
blocks[114417]=B13_BEF1;
blocks[114444]=B13_BF0C;
blocks[114449]=B13_BF11;
blocks[114464]=B13_BF20;
blocks[114481]=B13_BF31;
blocks[114486]=B13_BF36;
blocks[114500]=B13_BF44;
blocks[114503]=B13_BF47;
blocks[114688]=B14_C000;
blocks[114691]=B14_C003;
blocks[114697]=B14_C009;
blocks[114700]=B14_C00C;
blocks[114706]=B14_C012;
blocks[114709]=B14_C015;
blocks[114712]=B14_C018;
blocks[114715]=B14_C01B;
blocks[114718]=B14_C01E;
blocks[115776]=B14_C440;
blocks[115777]=B14_C441;
blocks[115783]=B14_C447;
blocks[115795]=B14_C453;
blocks[115802]=B14_C45A;
blocks[115808]=B14_C460;
blocks[115818]=B14_C46A;
blocks[115828]=B14_C474;
blocks[115831]=B14_C477;
blocks[115835]=B14_C47B;
blocks[115836]=B14_C47C;
blocks[115842]=B14_C482;
blocks[115844]=B14_C484;
blocks[115846]=B14_C486;
blocks[115853]=B14_C48D;
blocks[115891]=B14_C4B3;
blocks[115898]=B14_C4BA;
blocks[115913]=B14_C4C9;
blocks[115923]=B14_C4D3;
blocks[115928]=B14_C4D8;
blocks[115940]=B14_C4E4;
blocks[115941]=B14_C4E5;
blocks[115946]=B14_C4EA;
blocks[115955]=B14_C4F3;
blocks[115964]=B14_C4FC;
blocks[115970]=B14_C502;
blocks[115977]=B14_C509;
blocks[115991]=B14_C517;
blocks[115996]=B14_C51C;
blocks[116004]=B14_C524;
blocks[116012]=B14_C52C;
blocks[116019]=B14_C533;
blocks[116022]=B14_C536;
blocks[116032]=B14_C540;
blocks[116035]=B14_C543;
blocks[116055]=B14_C557;
blocks[116061]=B14_C55D;
blocks[116067]=B14_C563;
blocks[116079]=B14_C56F;
blocks[116080]=B14_C570;
blocks[116093]=B14_C57D;
blocks[116098]=B14_C582;
blocks[116103]=B14_C587;
blocks[116104]=B14_C588;
blocks[116128]=B14_C5A0;
blocks[116134]=B14_C5A6;
blocks[116138]=B14_C5AA;
blocks[116140]=B14_C5AC;
blocks[116150]=B14_C5B6;
blocks[116151]=B14_C5B7;
blocks[116153]=B14_C5B9;
blocks[116163]=B14_C5C3;
blocks[116164]=B14_C5C4;
blocks[116170]=B14_C5CA;
blocks[116180]=B14_C5D4;
blocks[116184]=B14_C5D8;
blocks[116197]=B14_C5E5;
blocks[116204]=B14_C5EC;
blocks[116205]=B14_C5ED;
blocks[116219]=B14_C5FB;
blocks[116233]=B14_C609;
blocks[116243]=B14_C613;
blocks[116244]=B14_C614;
blocks[116249]=B14_C619;
blocks[116258]=B14_C622;
blocks[116262]=B14_C626;
blocks[116273]=B14_C631;
blocks[116276]=B14_C634;
blocks[116278]=B14_C636;
blocks[116284]=B14_C63C;
blocks[116286]=B14_C63E;
blocks[116294]=B14_C646;
blocks[116296]=B14_C648;
blocks[116303]=B14_C64F;
blocks[116304]=B14_C650;
blocks[116308]=B14_C654;
blocks[116311]=B14_C657;
blocks[116315]=B14_C65B;
blocks[116323]=B14_C663;
blocks[116333]=B14_C66D;
blocks[116335]=B14_C66F;
blocks[116349]=B14_C67D;
blocks[116357]=B14_C685;
blocks[116359]=B14_C687;
blocks[116362]=B14_C68A;
blocks[116368]=B14_C690;
blocks[116370]=B14_C692;
blocks[116372]=B14_C694;
blocks[116384]=B14_C6A0;
blocks[116395]=B14_C6AB;
blocks[116404]=B14_C6B4;
blocks[116410]=B14_C6BA;
blocks[116416]=B14_C6C0;
blocks[116422]=B14_C6C6;
blocks[116424]=B14_C6C8;
blocks[116428]=B14_C6CC;
blocks[116440]=B14_C6D8;
blocks[116450]=B14_C6E2;
blocks[116469]=B14_C6F5;
blocks[116479]=B14_C6FF;
blocks[116498]=B14_C712;
blocks[116510]=B14_C71E;
blocks[116513]=B14_C721;
blocks[116523]=B14_C72B;
blocks[116542]=B14_C73E;
blocks[116552]=B14_C748;
blocks[116571]=B14_C75B;
blocks[116583]=B14_C767;
blocks[116642]=B14_C7A2;
blocks[116648]=B14_C7A8;
blocks[116649]=B14_C7A9;
blocks[116652]=B14_C7AC;
blocks[116661]=B14_C7B5;
blocks[116674]=B14_C7C2;
blocks[116683]=B14_C7CB;
blocks[116694]=B14_C7D6;
blocks[116702]=B14_C7DE;
blocks[116714]=B14_C7EA;
blocks[116729]=B14_C7F9;
blocks[116738]=B14_C802;
blocks[116747]=B14_C80B;
blocks[116759]=B14_C817;
blocks[116762]=B14_C81A;
blocks[116768]=B14_C820;
blocks[116773]=B14_C825;
blocks[116776]=B14_C828;
blocks[116780]=B14_C82C;
blocks[116782]=B14_C82E;
blocks[116801]=B14_C841;
blocks[116804]=B14_C844;
blocks[116835]=B14_C863;
blocks[116846]=B14_C86E;
blocks[116857]=B14_C879;
blocks[116878]=B14_C88E;
blocks[116891]=B14_C89B;
blocks[116894]=B14_C89E;
blocks[116902]=B14_C8A6;
blocks[116907]=B14_C8AB;
blocks[116911]=B14_C8AF;
blocks[116913]=B14_C8B1;
blocks[116927]=B14_C8BF;
blocks[116928]=B14_C8C0;
blocks[116937]=B14_C8C9;
blocks[116946]=B14_C8D2;
blocks[116949]=B14_C8D5;
blocks[116970]=B14_C8EA;
blocks[116975]=B14_C8EF;
blocks[116996]=B14_C904;
blocks[117006]=B14_C90E;
blocks[117023]=B14_C91F;
blocks[117028]=B14_C924;
blocks[117032]=B14_C928;
blocks[117035]=B14_C92B;
blocks[117043]=B14_C933;
blocks[117062]=B14_C946;
blocks[117079]=B14_C957;
blocks[117081]=B14_C959;
blocks[117091]=B14_C963;
blocks[117098]=B14_C96A;
blocks[117109]=B14_C975;
blocks[117124]=B14_C984;
blocks[117154]=B14_C9A2;
blocks[117158]=B14_C9A6;
blocks[117168]=B14_C9B0;
blocks[117171]=B14_C9B3;
blocks[117175]=B14_C9B7;
blocks[117185]=B14_C9C1;
blocks[117207]=B14_C9D7;
blocks[117213]=B14_C9DD;
blocks[117239]=B14_C9F7;
blocks[117256]=B14_CA08;
blocks[117270]=B14_CA16;
blocks[117279]=B14_CA1F;
blocks[117280]=B14_CA20;
blocks[117287]=B14_CA27;
blocks[117293]=B14_CA2D;
blocks[117297]=B14_CA31;
blocks[117301]=B14_CA35;
blocks[117305]=B14_CA39;
blocks[117309]=B14_CA3D;
blocks[117330]=B14_CA52;
blocks[117336]=B14_CA58;
blocks[117340]=B14_CA5C;
blocks[117346]=B14_CA62;
blocks[117351]=B14_CA67;
blocks[117360]=B14_CA70;
blocks[117391]=B14_CA8F;
blocks[117394]=B14_CA92;
blocks[117402]=B14_CA9A;
blocks[117411]=B14_CAA3;
blocks[117417]=B14_CAA9;
blocks[117421]=B14_CAAD;
blocks[117433]=B14_CAB9;
blocks[117437]=B14_CABD;
blocks[117440]=B14_CAC0;
blocks[117463]=B14_CAD7;
blocks[117467]=B14_CADB;
blocks[117471]=B14_CADF;
blocks[117477]=B14_CAE5;
blocks[117481]=B14_CAE9;
blocks[117492]=B14_CAF4;
blocks[117497]=B14_CAF9;
blocks[117501]=B14_CAFD;
blocks[117512]=B14_CB08;
blocks[117514]=B14_CB0A;
blocks[117571]=B14_CB43;
blocks[117581]=B14_CB4D;
blocks[117584]=B14_CB50;
blocks[117593]=B14_CB59;
blocks[117595]=B14_CB5B;
blocks[117599]=B14_CB5F;
blocks[117603]=B14_CB63;
blocks[117610]=B14_CB6A;
blocks[117615]=B14_CB6F;
blocks[117618]=B14_CB72;
blocks[117620]=B14_CB74;
blocks[117627]=B14_CB7B;
blocks[117633]=B14_CB81;
blocks[117635]=B14_CB83;
blocks[117639]=B14_CB87;
blocks[117643]=B14_CB8B;
blocks[117649]=B14_CB91;
blocks[117652]=B14_CB94;
blocks[117656]=B14_CB98;
blocks[117658]=B14_CB9A;
blocks[117662]=B14_CB9E;
blocks[117691]=B14_CBBB;
blocks[117696]=B14_CBC0;
blocks[117700]=B14_CBC4;
blocks[117709]=B14_CBCD;
blocks[117711]=B14_CBCF;
blocks[117720]=B14_CBD8;
blocks[117725]=B14_CBDD;
blocks[117726]=B14_CBDE;
blocks[117735]=B14_CBE7;
blocks[117737]=B14_CBE9;
blocks[117746]=B14_CBF2;
blocks[117748]=B14_CBF4;
blocks[117757]=B14_CBFD;
blocks[117761]=B14_CC01;
blocks[117765]=B14_CC05;
blocks[117767]=B14_CC07;
blocks[117771]=B14_CC0B;
blocks[117774]=B14_CC0E;
blocks[117778]=B14_CC12;
blocks[117780]=B14_CC14;
blocks[117784]=B14_CC18;
blocks[117813]=B14_CC35;
blocks[117818]=B14_CC3A;
blocks[117822]=B14_CC3E;
blocks[117831]=B14_CC47;
blocks[117833]=B14_CC49;
blocks[117842]=B14_CC52;
blocks[117847]=B14_CC57;
blocks[117848]=B14_CC58;
blocks[117857]=B14_CC61;
blocks[117859]=B14_CC63;
blocks[117868]=B14_CC6C;
blocks[117870]=B14_CC6E;
blocks[117879]=B14_CC77;
blocks[117883]=B14_CC7B;
blocks[117887]=B14_CC7F;
blocks[117893]=B14_CC85;
blocks[121217]=B14_D981;
blocks[121241]=B14_D999;
blocks[121243]=B14_D99B;
blocks[121252]=B14_D9A4;
blocks[121255]=B14_D9A7;
blocks[121262]=B14_D9AE;
blocks[121264]=B14_D9B0;
blocks[121284]=B14_D9C4;
blocks[121287]=B14_D9C7;
blocks[121294]=B14_D9CE;
blocks[121296]=B14_D9D0;
blocks[121311]=B14_D9DF;
blocks[121321]=B14_D9E9;
blocks[121324]=B14_D9EC;
blocks[121333]=B14_D9F5;
blocks[121335]=B14_D9F7;
blocks[121341]=B14_D9FD;
blocks[121352]=B14_DA08;
blocks[121929]=B14_DC49;
blocks[121942]=B14_DC56;
blocks[121958]=B14_DC66;
blocks[121987]=B14_DC83;
blocks[121994]=B14_DC8A;
blocks[122002]=B14_DC92;
blocks[122010]=B14_DC9A;
blocks[122019]=B14_DCA3;
blocks[122030]=B14_DCAE;
blocks[122043]=B14_DCBB;
blocks[122048]=B14_DCC0;
blocks[122060]=B14_DCCC;
blocks[122071]=B14_DCD7;
blocks[122075]=B14_DCDB;
blocks[122081]=B14_DCE1;
blocks[122088]=B14_DCE8;
blocks[122090]=B14_DCEA;
blocks[122101]=B14_DCF5;
blocks[122104]=B14_DCF8;
blocks[122108]=B14_DCFC;
blocks[122123]=B14_DD0B;
blocks[122134]=B14_DD16;
blocks[122137]=B14_DD19;
blocks[122148]=B14_DD24;
blocks[122151]=B14_DD27;
blocks[122164]=B14_DD34;
blocks[122186]=B14_DD4A;
blocks[122190]=B14_DD4E;
blocks[122199]=B14_DD57;
blocks[122210]=B14_DD62;
blocks[122213]=B14_DD65;
blocks[122224]=B14_DD70;
blocks[122227]=B14_DD73;
blocks[122238]=B14_DD7E;
blocks[122247]=B14_DD87;
blocks[122250]=B14_DD8A;
blocks[122253]=B14_DD8D;
blocks[122256]=B14_DD90;
blocks[122267]=B14_DD9B;
blocks[122270]=B14_DD9E;
blocks[122273]=B14_DDA1;
blocks[122276]=B14_DDA4;
blocks[122279]=B14_DDA7;
blocks[122283]=B14_DDAB;
blocks[122292]=B14_DDB4;
blocks[122299]=B14_DDBB;
blocks[122303]=B14_DDBF;
blocks[122309]=B14_DDC5;
blocks[122317]=B14_DDCD;
blocks[122323]=B14_DDD3;
blocks[122329]=B14_DDD9;
blocks[122331]=B14_DDDB;
blocks[122346]=B14_DDEA;
blocks[122358]=B14_DDF6;
blocks[122368]=B14_DE00;
blocks[122371]=B14_DE03;
blocks[122375]=B14_DE07;
blocks[122378]=B14_DE0A;
blocks[122381]=B14_DE0D;
blocks[122392]=B14_DE18;
blocks[122395]=B14_DE1B;
blocks[122399]=B14_DE1F;
blocks[122406]=B14_DE26;
blocks[122425]=B14_DE39;
blocks[122429]=B14_DE3D;
blocks[122433]=B14_DE41;
blocks[122440]=B14_DE48;
blocks[122442]=B14_DE4A;
blocks[122451]=B14_DE53;
blocks[122462]=B14_DE5E;
blocks[122465]=B14_DE61;
blocks[122470]=B14_DE66;
blocks[122472]=B14_DE68;
blocks[122474]=B14_DE6A;
blocks[122477]=B14_DE6D;
blocks[122480]=B14_DE70;
blocks[122484]=B14_DE74;
blocks[122491]=B14_DE7B;
blocks[122494]=B14_DE7E;
blocks[122497]=B14_DE81;
blocks[122500]=B14_DE84;
blocks[122503]=B14_DE87;
blocks[122512]=B14_DE90;
blocks[122516]=B14_DE94;
blocks[122523]=B14_DE9B;
blocks[122529]=B14_DEA1;
blocks[122555]=B14_DEBB;
blocks[122569]=B14_DEC9;
blocks[122582]=B14_DED6;
blocks[122590]=B14_DEDE;
blocks[122593]=B14_DEE1;
blocks[122602]=B14_DEEA;
blocks[122604]=B14_DEEC;
blocks[122606]=B14_DEEE;
blocks[122610]=B14_DEF2;
blocks[122612]=B14_DEF4;
blocks[122626]=B14_DF02;
blocks[122630]=B14_DF06;
blocks[122633]=B14_DF09;
blocks[122644]=B14_DF14;
blocks[122651]=B14_DF1B;
blocks[122653]=B14_DF1D;
blocks[122674]=B14_DF32;
blocks[122708]=B14_DF54;
blocks[122716]=B14_DF5C;
blocks[123158]=B15_E116;
blocks[123165]=B15_E11D;
blocks[123219]=B15_E153;
blocks[123226]=B15_E15A;
blocks[123227]=B15_E15B;
blocks[123232]=B15_E160;
blocks[123238]=B15_E166;
blocks[123244]=B15_E16C;
blocks[123261]=B15_E17D;
blocks[123262]=B15_E17E;
blocks[123267]=B15_E183;
blocks[123284]=B15_E194;
blocks[123285]=B15_E195;
blocks[123291]=B15_E19B;
blocks[123308]=B15_E1AC;
blocks[123309]=B15_E1AD;
blocks[123316]=B15_E1B4;
blocks[123319]=B15_E1B7;
blocks[123326]=B15_E1BE;
blocks[123343]=B15_E1CF;
blocks[123345]=B15_E1D1;
blocks[123359]=B15_E1DF;
blocks[123414]=B15_E216;
blocks[123416]=B15_E218;
blocks[123424]=B15_E220;
blocks[123429]=B15_E225;
blocks[123437]=B15_E22D;
blocks[123442]=B15_E232;
blocks[123452]=B15_E23C;
blocks[123458]=B15_E242;
blocks[123462]=B15_E246;
blocks[123464]=B15_E248;
blocks[123472]=B15_E250;
blocks[123477]=B15_E255;
blocks[123484]=B15_E25C;
blocks[123487]=B15_E25F;
blocks[123511]=B15_E277;
blocks[123730]=B15_E352;
blocks[123737]=B15_E359;
blocks[123740]=B15_E35C;
blocks[123744]=B15_E360;
blocks[123747]=B15_E363;
blocks[123754]=B15_E36A;
blocks[123757]=B15_E36D;
blocks[123760]=B15_E370;
blocks[123777]=B15_E381;
blocks[123785]=B15_E389;
blocks[123788]=B15_E38C;
blocks[123791]=B15_E38F;
blocks[123804]=B15_E39C;
blocks[123810]=B15_E3A2;
blocks[123813]=B15_E3A5;
blocks[123819]=B15_E3AB;
blocks[123839]=B15_E3BF;
blocks[123844]=B15_E3C4;
blocks[123860]=B15_E3D4;
blocks[123863]=B15_E3D7;
blocks[123870]=B15_E3DE;
blocks[123873]=B15_E3E1;
blocks[123879]=B15_E3E7;
blocks[123882]=B15_E3EA;
blocks[123890]=B15_E3F2;
blocks[123891]=B15_E3F3;
blocks[123897]=B15_E3F9;
blocks[123900]=B15_E3FC;
blocks[123917]=B15_E40D;
blocks[123920]=B15_E410;
blocks[123927]=B15_E417;
blocks[123932]=B15_E41C;
blocks[123934]=B15_E41E;
blocks[123938]=B15_E422;
blocks[123942]=B15_E426;
blocks[123948]=B15_E42C;
blocks[123954]=B15_E432;
blocks[123960]=B15_E438;
blocks[123985]=B15_E451;
blocks[123989]=B15_E455;
blocks[123993]=B15_E459;
blocks[123996]=B15_E45C;
blocks[123999]=B15_E45F;
blocks[124005]=B15_E465;
blocks[124008]=B15_E468;
blocks[124011]=B15_E46B;
blocks[124017]=B15_E471;
blocks[124020]=B15_E474;
blocks[124053]=B15_E495;
blocks[124061]=B15_E49D;
blocks[124062]=B15_E49E;
blocks[124067]=B15_E4A3;
blocks[124075]=B15_E4AB;
blocks[124077]=B15_E4AD;
blocks[124081]=B15_E4B1;
blocks[124087]=B15_E4B7;
blocks[124095]=B15_E4BF;
blocks[124105]=B15_E4C9;
blocks[124113]=B15_E4D1;
blocks[124122]=B15_E4DA;
blocks[124124]=B15_E4DC;
blocks[124132]=B15_E4E4;
blocks[124133]=B15_E4E5;
blocks[124138]=B15_E4EA;
blocks[124146]=B15_E4F2;
blocks[124154]=B15_E4FA;
blocks[124163]=B15_E503;
blocks[124168]=B15_E508;
blocks[124170]=B15_E50A;
blocks[124174]=B15_E50E;
blocks[124177]=B15_E511;
blocks[124183]=B15_E517;
blocks[124188]=B15_E51C;
blocks[124194]=B15_E522;
blocks[124197]=B15_E525;
blocks[124203]=B15_E52B;
blocks[124207]=B15_E52F;
blocks[124221]=B15_E53D;
blocks[124223]=B15_E53F;
blocks[124226]=B15_E542;
blocks[124239]=B15_E54F;
blocks[124240]=B15_E550;
blocks[124253]=B15_E55D;
blocks[124255]=B15_E55F;
blocks[124260]=B15_E564;
blocks[124263]=B15_E567;
blocks[124270]=B15_E56E;
blocks[124288]=B15_E580;
blocks[124291]=B15_E583;
blocks[124304]=B15_E590;
blocks[124305]=B15_E591;
blocks[124309]=B15_E595;
blocks[124317]=B15_E59D;
blocks[124328]=B15_E5A8;
blocks[124330]=B15_E5AA;
blocks[124335]=B15_E5AF;
blocks[124338]=B15_E5B2;
blocks[124340]=B15_E5B4;
blocks[124346]=B15_E5BA;
blocks[124362]=B15_E5CA;
blocks[124367]=B15_E5CF;
blocks[124378]=B15_E5DA;
blocks[124383]=B15_E5DF;
blocks[124399]=B15_E5EF;
blocks[124403]=B15_E5F3;
blocks[124406]=B15_E5F6;
blocks[124411]=B15_E5FB;
blocks[124413]=B15_E5FD;
blocks[124433]=B15_E611;
blocks[124438]=B15_E616;
blocks[124441]=B15_E619;
blocks[124451]=B15_E623;
blocks[124454]=B15_E626;
blocks[124461]=B15_E62D;
blocks[124465]=B15_E631;
blocks[124469]=B15_E635;
blocks[124473]=B15_E639;
blocks[124475]=B15_E63B;
blocks[124478]=B15_E63E;
blocks[124479]=B15_E63F;
blocks[124501]=B15_E655;
blocks[124510]=B15_E65E;
blocks[124516]=B15_E664;
blocks[124523]=B15_E66B;
blocks[124557]=B15_E68D;
blocks[124562]=B15_E692;
blocks[124565]=B15_E695;
blocks[124568]=B15_E698;
blocks[124578]=B15_E6A2;
blocks[124582]=B15_E6A6;
blocks[124587]=B15_E6AB;
blocks[124590]=B15_E6AE;
blocks[124595]=B15_E6B3;
blocks[124600]=B15_E6B8;
blocks[124603]=B15_E6BB;
blocks[124609]=B15_E6C1;
blocks[124612]=B15_E6C4;
blocks[124631]=B15_E6D7;
blocks[124634]=B15_E6DA;
blocks[124642]=B15_E6E2;
blocks[124647]=B15_E6E7;
blocks[124671]=B15_E6FF;
blocks[124679]=B15_E707;
blocks[124682]=B15_E70A;
blocks[124690]=B15_E712;
blocks[124698]=B15_E71A;
blocks[124712]=B15_E728;
blocks[124713]=B15_E729;
blocks[124717]=B15_E72D;
blocks[124719]=B15_E72F;
blocks[124738]=B15_E742;
blocks[124755]=B15_E753;
blocks[124767]=B15_E75F;
blocks[124775]=B15_E767;
blocks[124784]=B15_E770;
blocks[124787]=B15_E773;
blocks[124791]=B15_E777;
blocks[124798]=B15_E77E;
blocks[124801]=B15_E781;
blocks[124808]=B15_E788;
blocks[124811]=B15_E78B;
blocks[124815]=B15_E78F;
blocks[124818]=B15_E792;
blocks[124824]=B15_E798;
blocks[124858]=B15_E7BA;
blocks[124861]=B15_E7BD;
blocks[124864]=B15_E7C0;
blocks[124879]=B15_E7CF;
blocks[124884]=B15_E7D4;
blocks[124904]=B15_E7E8;
blocks[124910]=B15_E7EE;
blocks[124915]=B15_E7F3;
blocks[124919]=B15_E7F7;
blocks[124944]=B15_E810;
blocks[124958]=B15_E81E;
blocks[124975]=B15_E82F;
blocks[124989]=B15_E83D;
blocks[125000]=B15_E848;
blocks[125006]=B15_E84E;
blocks[125016]=B15_E858;
blocks[125024]=B15_E860;
blocks[125032]=B15_E868;
blocks[125057]=B15_E881;
blocks[125065]=B15_E889;
blocks[125073]=B15_E891;
blocks[125081]=B15_E899;
blocks[125089]=B15_E8A1;
blocks[125137]=B15_E8D1;
blocks[125141]=B15_E8D5;
blocks[125147]=B15_E8DB;
blocks[125159]=B15_E8E7;
blocks[125164]=B15_E8EC;
blocks[125169]=B15_E8F1;
blocks[125173]=B15_E8F5;
blocks[125176]=B15_E8F8;
blocks[125180]=B15_E8FC;
blocks[125194]=B15_E90A;
blocks[125217]=B15_E921;
blocks[125222]=B15_E926;
blocks[125226]=B15_E92A;
blocks[125233]=B15_E931;
blocks[125237]=B15_E935;
blocks[125242]=B15_E93A;
blocks[125257]=B15_E949;
blocks[125280]=B15_E960;
blocks[125284]=B15_E964;
blocks[125291]=B15_E96B;
blocks[125305]=B15_E979;
blocks[125312]=B15_E980;
blocks[125318]=B15_E986;
blocks[125330]=B15_E992;
blocks[125335]=B15_E997;
blocks[125350]=B15_E9A6;
blocks[125355]=B15_E9AB;
blocks[125378]=B15_E9C2;
blocks[125381]=B15_E9C5;
blocks[125383]=B15_E9C7;
blocks[125393]=B15_E9D1;
blocks[125407]=B15_E9DF;
blocks[125418]=B15_E9EA;
blocks[125426]=B15_E9F2;
blocks[125428]=B15_E9F4;
blocks[125436]=B15_E9FC;
blocks[125439]=B15_E9FF;
blocks[125449]=B15_EA09;
blocks[125457]=B15_EA11;
blocks[125468]=B15_EA1C;
blocks[125488]=B15_EA30;
blocks[125493]=B15_EA35;
blocks[125496]=B15_EA38;
blocks[125506]=B15_EA42;
blocks[125509]=B15_EA45;
blocks[125524]=B15_EA54;
blocks[125540]=B15_EA64;
blocks[125542]=B15_EA66;
blocks[125552]=B15_EA70;
blocks[125559]=B15_EA77;
blocks[125575]=B15_EA87;
blocks[125591]=B15_EA97;
blocks[125594]=B15_EA9A;
blocks[125596]=B15_EA9C;
blocks[125606]=B15_EAA6;
blocks[125616]=B15_EAB0;
blocks[125619]=B15_EAB3;
blocks[125621]=B15_EAB5;
blocks[125631]=B15_EABF;
blocks[125638]=B15_EAC6;
blocks[125651]=B15_EAD3;
blocks[125660]=B15_EADC;
blocks[125663]=B15_EADF;
blocks[125671]=B15_EAE7;
blocks[125680]=B15_EAF0;
blocks[125701]=B15_EB05;
blocks[125710]=B15_EB0E;
blocks[125716]=B15_EB14;
blocks[125724]=B15_EB1C;
blocks[125729]=B15_EB21;
blocks[125732]=B15_EB24;
blocks[125740]=B15_EB2C;
blocks[125758]=B15_EB3E;
blocks[125777]=B15_EB51;
blocks[125783]=B15_EB57;
blocks[125787]=B15_EB5B;
blocks[125795]=B15_EB63;
blocks[125797]=B15_EB65;
blocks[125801]=B15_EB69;
blocks[125809]=B15_EB71;
blocks[125811]=B15_EB73;
blocks[125815]=B15_EB77;
blocks[125820]=B15_EB7C;
blocks[125829]=B15_EB85;
blocks[125833]=B15_EB89;
blocks[125837]=B15_EB8D;
blocks[125854]=B15_EB9E;
blocks[125855]=B15_EB9F;
blocks[125859]=B15_EBA3;
blocks[125861]=B15_EBA5;
blocks[125870]=B15_EBAE;
blocks[125873]=B15_EBB1;
blocks[125877]=B15_EBB5;
blocks[125882]=B15_EBBA;
blocks[125885]=B15_EBBD;
blocks[125900]=B15_EBCC;
blocks[125902]=B15_EBCE;
blocks[125919]=B15_EBDF;
blocks[125925]=B15_EBE5;
blocks[125928]=B15_EBE8;
blocks[125938]=B15_EBF2;
blocks[125941]=B15_EBF5;
blocks[125965]=B15_EC0D;
blocks[125973]=B15_EC15;
blocks[125977]=B15_EC19;
blocks[125983]=B15_EC1F;
blocks[125987]=B15_EC23;
blocks[125989]=B15_EC25;
blocks[125994]=B15_EC2A;
blocks[126004]=B15_EC34;
blocks[126009]=B15_EC39;
blocks[126018]=B15_EC42;
blocks[126026]=B15_EC4A;
blocks[126029]=B15_EC4D;
blocks[126033]=B15_EC51;
blocks[126037]=B15_EC55;
blocks[126046]=B15_EC5E;
blocks[126049]=B15_EC61;
blocks[126054]=B15_EC66;
blocks[126062]=B15_EC6E;
blocks[126064]=B15_EC70;
blocks[126072]=B15_EC78;
blocks[126075]=B15_EC7B;
blocks[126080]=B15_EC80;
blocks[126131]=B15_ECB3;
blocks[126136]=B15_ECB8;
blocks[126146]=B15_ECC2;
blocks[126149]=B15_ECC5;
blocks[126153]=B15_ECC9;
blocks[126176]=B15_ECE0;
blocks[126179]=B15_ECE3;
blocks[126203]=B15_ECFB;
blocks[126213]=B15_ED05;
blocks[126217]=B15_ED09;
blocks[126221]=B15_ED0D;
blocks[126226]=B15_ED12;
blocks[126233]=B15_ED19;
blocks[126236]=B15_ED1C;
blocks[126242]=B15_ED22;
blocks[126250]=B15_ED2A;
blocks[126254]=B15_ED2E;
blocks[126264]=B15_ED38;
blocks[126273]=B15_ED41;
blocks[126283]=B15_ED4B;
blocks[126292]=B15_ED54;
blocks[126301]=B15_ED5D;
blocks[126305]=B15_ED61;
blocks[126315]=B15_ED6B;
blocks[126316]=B15_ED6C;
blocks[126320]=B15_ED70;
blocks[126323]=B15_ED73;
blocks[126334]=B15_ED7E;
blocks[126338]=B15_ED82;
blocks[126341]=B15_ED85;
blocks[126345]=B15_ED89;
blocks[126350]=B15_ED8E;
blocks[126353]=B15_ED91;
blocks[126360]=B15_ED98;
blocks[126370]=B15_EDA2;
blocks[126386]=B15_EDB2;
blocks[126399]=B15_EDBF;
blocks[126402]=B15_EDC2;
blocks[126413]=B15_EDCD;
blocks[126421]=B15_EDD5;
blocks[126431]=B15_EDDF;
blocks[126439]=B15_EDE7;
blocks[126449]=B15_EDF1;
blocks[126459]=B15_EDFB;
blocks[126469]=B15_EE05;
blocks[126479]=B15_EE0F;
blocks[126484]=B15_EE14;
blocks[126489]=B15_EE19;
blocks[126499]=B15_EE23;
blocks[126505]=B15_EE29;
blocks[126509]=B15_EE2D;
blocks[126517]=B15_EE35;
blocks[126525]=B15_EE3D;
blocks[126535]=B15_EE47;
blocks[126537]=B15_EE49;
blocks[126547]=B15_EE53;
blocks[126550]=B15_EE56;
blocks[126555]=B15_EE5B;
blocks[126559]=B15_EE5F;
blocks[126562]=B15_EE62;
blocks[126566]=B15_EE66;
blocks[126571]=B15_EE6B;
blocks[126574]=B15_EE6E;
blocks[126586]=B15_EE7A;
blocks[126717]=B15_EEFD;
blocks[126725]=B15_EF05;
blocks[126733]=B15_EF0D;
blocks[126742]=B15_EF16;
blocks[126743]=B15_EF17;
blocks[126751]=B15_EF1F;
blocks[126759]=B15_EF27;
}
int colors[]={
#include "palette.inc"
};
int arenaSprite[432*240],arenaBG[256*240];int pix[61440];bool solid[61440];
static int Sample(u8* tiles,int tile,int u,int v){
 int off=(tile<<4)+v;return ((tiles[off]>>(7-u))&1)+2*((tiles[off+8]>>(7-u))&1);}
 int Col(int i){return colors[pal[i]&63];}
int hud[256*48],under[256*48];
extern int mapCode(int,int,const unsigned char*);
static int topCodes[3][33];
static void prepareTop(){
 int camera=scroll+256*(control&1);
 camera+=((r[218]*256+r[219]-camera+256)>>9)*512;
 int top=r[216]*240+r[217];
 top+=((scrollY-top%240+360)%240)-120;
 memset(topCodes,255,sizeof topCodes);
 if(gameOverScreen||camera<0||camera>1792||top<0||top>1680||r[232]>28||r[177]<128)return;
 for(int row=0;row<3;row++)for(int col=0;col<33;col++){
  int wx=(camera&~7)+col*8,wy=(top&~7)+row*8;
  if(wx<2048&&wy<1920)topCodes[row][col]=mapCode(wx,wy,r);
 }
}
int spriteRef[61440];void Picture(bool extraSprites){prepareTop();memset(spriteRef,0,sizeof spriteRef);
 memset(hud,0,sizeof hud);if(arenaRoom()&&wide)memset(arenaSprite,0,sizeof arenaSprite);
 for(int y=0;y<240;y++){
 int v=(y+scrollY)%240;
 for(int x=0;x<256;x++){
 int u=(x+scroll+256*(control&1))&511;
 int page=(u&256)*4,tx=(u&255)>>3,ty=v>>3;
 int tile=nt[page+ty*32+tx];
 int bank=banks[(tile>>7)]&126;
 int color=Sample(chr,bank*64+(tile&127),u&7,v&7);
 int attr=nt[page+960+(ty/4)*8+tx/4]>>((ty&2)*2+(tx&2))&3;
 // A vertical scroll can expose a tile before the 16x16 attribute update.
 if(y<16){
  int code=topCodes[(y+(scrollY&7))>>3][(x+(scroll&7))>>3];
  if(code>=0&&(code&255)==tile)attr=code>>8;
 }
 int p=y*256+x;solid[p]=color!=0;
 pix[p]=color==0?Col(0):Col(attr*4+color);
 }}
 if(arenaRoom()&&wide)memcpy(arenaBG,pix,sizeof arenaBG);if(extraSprites&&!gameOverScreen)drawExtra(pix,spriteRef,256,0,solid);
 int count[240]={},cut[240]={};
 if(!extraSprites)for(int i=0;i<256;i+=4)for(int y=oam[i]+1;y<240&&y<=oam[i]+8;y++)if(++count[y]<=8)cut[y]=i;
 for(int i=252;i>=0;i-=4){
 int y=oam[i]+1,x=oam[i+3],tile=oam[i+1],flags=oam[i+2];
 if(y>=240)continue;
 int bank=y<46&&tile>=64&&tile<128?53:banks[2+(tile>>6)];
 int index=bank*64+(tile&63);
 if(arenaRoom()&&wide&&!(tile>=64&&tile<128&&y<40&&x<128)){
  int player=short(r[211]*256+r[212]-arenaBase());
  int dx=(signed char)(x-r[212]);
  {
   int origin=88+(shownDX[i/4]?x+shownDX[i/4]:(!shownShot[i/4]&&tile<128&&dx>=-40&&dx<=40?player+dx:x));
   for(int j=0;j<8&&y+j<240;j++)for(int k=0;k<8;k++){
    int u=origin+k;if(u<0||u>=432)continue;
    int c=Sample(chr,index,(flags&64)?7-k:k,(flags&128)?7-j:j);
    if(c)arenaSprite[(y+j)*432+u]=Col(16+(flags&3)*4+c)|0x1000000;
   }
   continue;
  }
 }
 for(int j=0;j<8&&y+j<240;j++)for(int k=0;k<8&&x+k<256;k++){
 if(x+k<8||(!extraSprites&&i>cut[y+j]))continue;int c=Sample(chr,index,(flags&64)==0?k:7-k,(flags&128)==0?j:7-j);
 if(c==0)continue;
 int p=(y+j)*256+x+k;
 if((flags&32)!=0&&solid[p])continue;
 if(y<40 && tile>=64 && tile<128 && x<128){
 if(!hud[p])under[p]=pix[p];
 hud[p]=Col(16+(flags&3)*4+c);
 }
 spriteRef[p]=(y<40&&tile>=64&&tile<128&&x<128)?-1:((index+1)*65536+flags*256+j*8+k);pix[p]=Col(16+(flags&3)*4+c);
 }}
}
bool done(){return r[136]!=stage*2;}
u8* ram(){return r;}

unsigned char* palData(){return pal;}unsigned char* bankData(){return banks;}unsigned char* tileData(){return chr;}
void resetActors(){clearExtra();prevLeft=-1;pendingSpawn=0;clearDX();memset(pendingShot,0,sizeof pendingShot);memset(shownShot,0,sizeof shownShot);memset(entered,0,sizeof entered);memset(staged,0,sizeof staged);memset(shown,0,sizeof shown);}

void loadStage(int j,bool carry){
 int keep[]={183,184,187,188,190,166},saved[6];
 for(int i=0;i<6;i++)saved[i]=r[keep[i]];
 Reset();previousWide=false;stage=j;
 const u8* b=_binary_initial_bin_start+sizeof(Data)+j*4414;
 memcpy(&mem,b,4392);b+=4392;
 A=b[0];X=b[1];Y=b[2];S=b[3];Restore(b[4]);ctl=b[5];control=r[255];scroll=r[253];scrollY=r[252];previousWeapon=false;
 for(int i=0;i<16;i++)soundWrite(i,b[i+6]);
 if(carry){for(int i=0;i<6;i++)r[keep[i]]=saved[i];if((j==3||j==7||j==11||j==15||j==17)&&saved[0])r[183]=saved[0]>4?8:saved[0]+4; if(saved[0]==0)r[183]=8;}
 else if(j){r[183]=8;r[184]=0;r[187]=r[188]=0;}syncTrack();
}
void exactStage(int j){loadStage(j,false);memcpy(&mem,_binary_initial_bin_start+sizeof(Data)+j*4414,4392);}

