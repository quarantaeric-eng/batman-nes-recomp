// Gotham City Hall: preserve the two outer piers and the central facade.
static int cityHallColumn(int x,int y){
 if(x<48)return x;
 if(x>=384)return x-176;
 if(y>=160)return 96+(x&31);
 if(x>=136&&x<296)return x-88;
 if(y>=80&&y<112)return 48+(x&15);
 return 96+((x-8)&31);
}

