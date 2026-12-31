int checkInputs(){
 controlsPath="bindings-test.tmp";
 FILE*f=fopen(controlsPath,"wb");if(!f)return 80;
 int old[2][9];for(int i=0;i<2;++i)memcpy(old[i],preset[i],sizeof old[i]);
 old[0][4]='G';fwrite(old,1,sizeof old,f);fclose(f);controlsFile(false);
 if(binds[0][4]!='G'||binds[0][9]!=VK_F7||binds[0][10]!=VK_F9)return 81;
 if(stateInputs(65536,0,0)!=1||stateInputs(131072,0,0)!=2||stateInputs(0,1,1)!=3)return 82;
 page=2;choice=8;controlMenu(VK_DOWN);controlMenu(VK_RETURN);
 if(!captureKey||choice!=9)return 83;
 bindControl(1,131072);if(stateInputs(131072,0,0)!=1||stateInputs(65536,0,0)!=2)return 84;
 page=1;choice=10;bindControl(0,'G');controlsFile(false);
 if(binds[0][10]!='G'||binds[0][4]!=VK_F9||binds[1][10]!=65536)return 85;
 for(int d=1;d<=2;d++){page=d;choice=11;controlMenu(VK_RETURN);controlMenu(VK_DOWN);controlMenu(VK_RETURN);if(page)return 86;}
 controlsFile(false);if(memcmp(binds,preset,sizeof binds))return 87;
 return 0;
}
