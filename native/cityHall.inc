// Gotham City Hall: preserve the two outer piers and the central facade.
static int cityHallColumn(int x,int y){
 if(x<48)return x;
 if(x>=384)return x-176;
 if(y>=160)return 96+(x&31);
 if(x>=136&&x<296)return x-88;
 if(y>=80&&y<112)return 48+(x&15);
 return 96+((x-8)&31);
}


// 3-4: retain both NES walls and the central machinery at their native scale.
static int factoryColumn(int x,int y){
 if(x<64)return x;
 if(x>=368)return x-176;
 if(y>=200)return 32+(x-32)%176;
 if(y>=32&&y<48)return 48+(x-48)%64;
 if(x<152)return (y<112?64:48)+(x&7);
 if(x>=280)return (y>=64&&y<80?200:184)+(x&7);
 return x-88;
}


// 4-4. Keep walls, pistons and vents intact. Lengthen only connecting runs.
static int machineColumn(int x,int y){
 if(y<48)return x&63;
 if(y>=208){
  if(x>=48&&x<80)return 48+(x&15);
  if((x>=144&&x<208)||(x>=256&&x<304)||(x>=368&&x<400))return 112+(x&15);
  if(x<48)return x;
 }
 if(x<32)return x;
 if(x<64)return 28;
 if(x<144)return x-32;
 if(x<208)return 96+(x&7);
 if(x<256)return x-96;
 if(x<304)return 160+(x&15);
 if(x<368)return x-144;
 if(x<400)return 226;
 return x-176;
}

// Cathedral: one additional window bay and two complete arches under the beam.
static int towerColumn(int x,int y){
 if(x<96)return x;
 if(x<224)return x-80;
 if(x<320)return y<88?128+(x&15):96+(x-224)%48;
 return x-176;
}
