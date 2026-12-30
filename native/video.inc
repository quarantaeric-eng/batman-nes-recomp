extern unsigned char filmBase[] asm("_binary_films_bin_start");
struct Film {
 bool playing,skip; int pixels[61440],last,count,dest; double start,pause;
 unsigned char *p,*end,*palette; unsigned read(int n=4){unsigned v=0;memcpy(&v,p,n);p+=n;return v;}
 bool decode(){
 if(end-p<4)return false;
 unsigned len=read();if(len>unsigned(end-p))return false;
 unsigned char*limit=p+len;
 while(p<limit){
 if(limit-p<4)return false;
 unsigned x=read(2),n=read(2);
 if(x+n>61440||limit-p<int(n))return false;
 while(n--)memcpy(pixels+x++,palette+4*(*p++),4);
 }
 ++last;return true;
 }
 void open(int i,int target){
 unsigned d[4];memcpy(d,filmBase+i*16,16);
 palette=filmBase+d[0];p=palette+1024;end=filmBase+d[1];
 count=d[2];dest=target;last=-1;skip=false;pause=0;playing=true;
}
} movie;
