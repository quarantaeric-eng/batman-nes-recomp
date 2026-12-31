#include "generated/returncore.cpp"
void coreTransfer(unsigned char*&ptr,bool load){
#define FIELD(v) {if(load)memcpy(&(v),ptr,sizeof(v));else memcpy(ptr,&(v),sizeof(v));ptr+=sizeof(v);}
FIELD(stage)
FIELD(A)
FIELD(X)
FIELD(Y)
FIELD(S)
FIELD(ctl)
FIELD(key)
FIELD(joy)
FIELD(vaddr)
FIELD(control)
FIELD(scroll)
FIELD(scrollY)
FIELD(C)
FIELD(N)
FIELD(Z)
FIELD(V)
FIELD(I)
FIELD(latch)
FIELD(gameOverScreen)
FIELD(previousWeapon)
FIELD(previousWide)
FIELD(pendingShot)
FIELD(shownShot)
FIELD(entered)
FIELD(staged)
FIELD(shown)
FIELD(pendingDX)
FIELD(shownDX)
FIELD(wide)
FIELD(unlimited)
FIELD(invincible)
FIELD(infiniteAmmo)

 if(load)clearExtra();if(load)memcpy(&mem,ptr,4392);else memcpy(ptr,&mem,4392);ptr+=4392;
}
void timeTransfer(unsigned char*&ptr,bool load){
 static_assert(sizeof(staged)+sizeof(shown)+sizeof(nextExtra)+sizeof(visibleExtra)+4392+2048<24576,"timeline entry too small");
 coreTransfer(ptr,load);
 #define EXTRA(v) if(load)memcpy(&(v),ptr,sizeof(v));else memcpy(ptr,&(v),sizeof(v));ptr+=sizeof(v);
 EXTRA(pendingSpawn) EXTRA(prevLeft) EXTRA(nextExtra) EXTRA(visibleExtra) EXTRA(changeTrack)
 #undef EXTRA
}
