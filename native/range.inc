extern int (*blocks[131072])();
extern int B12_9F78(),B13_BC54();
bool inView(int i){
 if(!wide||i<10||i>12)return false;
 unsigned char*m=ram();
 int cam=m[218]*256+m[219];
 int left=(m[137]&128)?cam-88:cam<88?0:cam>1704?1616:cam-88;
 int x=short(m[1408+i]*256+m[1424+i]-left);
 return x>=-7&&x<440;
}
int shotLimit(){
 int next=B12_9F78();
 return next==0x9fd7&&inView(ram()[31])?0x9f96:next;
}
int spreadLimit(){
 int next=B13_BC54();
 return next==0xbc59&&inView(ram()[33])?0xbc5a:next;
}
void installWide(){blocks[106360]=shotLimit;blocks[113748]=spreadLimit;}
