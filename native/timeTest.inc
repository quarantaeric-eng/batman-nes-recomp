int timeTest(){
 timeline.path="time-test.cfg";menu=true;home=false;page=0;choice=11;
 menuKey(VK_DOWN);if(choice!=17)return 21;menuKey(VK_RETURN);
 menuKey(VK_DOWN);if(choice!=18)return 22;menuKey(VK_RIGHT);
 timeline.back=timeline.forward=true;timeline.prefs(false);
 if(timeline.back||timeline.forward)return 23;
 timeline.rate(0);if(timeline.rate(-32768)!=1||timeline.rate(32767)!=1)return 24;
 menuKey(VK_LEFT);menuKey(VK_UP);menuKey(VK_RETURN);
 if(!timeline.forward||!timeline.back||timeline.rate(32767)!=1)return 25;
 timeline.rate(0);int last=1;
 for(int i=0;i<32768;i++){
  int v=timeline.rate(i);
  if(v<last||v>last+1||v>8||(i<10000&&v!=1)||timeline.rate(-i)!=(v==1?1:-v))return 26;
  last=v;
 }
 if(last!=8||timeline.rate(-32768)!=-8)return 27;
 menu=false;wide=false;loadStage(0,false);audio.reset();
 FILE*f=fopen("route.bin","rb");if(!f)return 28;
 unsigned char keys[1830];if(fread(keys,1,1830,f)!=1830)return 29;fclose(f);
 Timeline::Entry sample[4]={};short pcm[800];
 auto run=[&](int i){timeline.push();Frame(keys[i]);audio.render(pcm);};
 for(int i=0;i<1829;i++){
  if(i==26)timeline.transfer(sample[0],false);
  if(i==1793)timeline.transfer(sample[1],false);
  run(i);
 }
 timeline.transfer(sample[2],false);
 if(timeline.count!=1803)return 30;
 for(int i=0;i<6;i++)if(timeline.rewind(6)!=6)return 31;
 timeline.transfer(sample[3],false);
 if(memcmp(sample+1,sample+3,sizeof sample[0]))return 32;
 for(int i=1793;i<1829;i++)run(i);
 timeline.transfer(sample[3],false);
 if(memcmp(sample+2,sample+3,sizeof sample[0]))return 33;
 if(timeline.rewind(9999)!=1803||timeline.rewind(2)!=0)return 34;
 timeline.transfer(sample[3],false);
 if(memcmp(sample,sample+3,sizeof sample[0]))return 35;
 timeline.push();Frame(2);if(timeline.count!=1)return 36;
 enterStage(1,false);if(timeline.count)return 37;
 return 0;
}
