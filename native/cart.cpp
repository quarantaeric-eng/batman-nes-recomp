#include <cstdio>
extern "C" {
alignas(16) unsigned char _binary_initial_bin_start[345988];
alignas(16) unsigned char _binary_films_bin_start[42794773];
bool readcart(const char*name,unsigned char*dest,size_t n){
 FILE*f=fopen(name,"rb");if(!f)return false;
 bool ok=fread(dest,1,n,f)==n;fclose(f);return ok;
}
int loadcart(){
 return readcart("build/initial.bin",_binary_initial_bin_start,345988)&&readcart("build/films.bin",_binary_films_bin_start,42794773);
}
}
