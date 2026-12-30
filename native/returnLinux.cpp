#include <cstring>
#include "wide024.inc"
extern bool wide;
#include "range.inc"
#include "audio.inc"
#include "video.inc"
bool wide=true;
extern bool unlimited,invincible,infiniteAmmo;
void Link();void Reset();void Frame(int);void Picture(bool);bool done();void installEnemies();void loadStage(int,bool);
extern "C" {
void initgame(){Link();installWide();installEnemies();Reset();audio.reset();}
void room(int j,int carry){audio.reset();previousWeapon=false;loadStage(j,carry);}
int tick(int b,int prev,int opts,short *buf){
 previousWeapon=prev;wide=opts&1;unlimited=opts&2;invincible=opts&4;infiniteAmmo=opts&16;
 try{Frame(b);}catch(int a){return -100000-a;}
 audio.render(buf);
 if(done())return ram()[136]==255?99:ram()[136]/2;
 Picture(opts&8);if(wide)extend();return -1;
}
void *screenbuf(int full){return full?widePix:pix;}
int filmstart(int j){movie.open(j,0);return movie.count;}
void *filmframe(int frame){while(movie.last<frame)if(!movie.decode())return nullptr;return movie.pixels;}
}



#include "victory023.inc"




#include "night.inc"

#include "returnslot.inc"
