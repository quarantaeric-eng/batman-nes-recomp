extern "C" int loadcart();
bool prepareGame(){
 wchar_t path[32768];if(!GetModuleFileNameW(NULL,path,32768))return false;
 *wcsrchr(path,L'\\')=0;
 if(!SetCurrentDirectoryW(path)||!SetCurrentDirectoryW(L"app"))return false;
 STARTUPINFOW si={};si.cb=sizeof(si);PROCESS_INFORMATION pi={};
 wchar_t cmd[]=L"python.exe -B prepare.py";
 if(!CreateProcessW(L".\\python.exe",cmd,NULL,NULL,FALSE,CREATE_NEW_CONSOLE,NULL,NULL,&si,&pi))return false;
 WaitForSingleObject(pi.hProcess,INFINITE);DWORD code=1;GetExitCodeProcess(pi.hProcess,&code);CloseHandle(pi.hProcess);CloseHandle(pi.hThread);
 return code==0&&loadcart();
}
int WINAPI WinMain(HINSTANCE inst,HINSTANCE,LPSTR args,int){
 if(rlFlag(L"--prepare"))return rlPrepare();
 managed=rlFlag(L"--rl");
 if(managed){if(!rlEnter()||!loadcart())return 20;}
 else if(!prepareGame()){MessageBoxW(NULL,L"Placez Batman (Japan).nes a cote du jeu. Si le probleme persiste, consultez app/import.log.",L"Batman NES v0.2.13",MB_ICONERROR);return 1;}




