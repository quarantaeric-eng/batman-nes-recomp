// Optional entry points for the precompiled Windows runtime.
#include <shellapi.h>
static bool managed=false;
static bool rlFlag(const wchar_t* name){
 int n=0;
 auto argv=CommandLineToArgvW(GetCommandLineW(),&n);
 if(!argv)return false;
 bool found=false;
 for(int i=1;i<n;i++)if(!wcscmp(argv[i],name))found=true;
 LocalFree(argv);
 return found;
}
static int rlPrepare(){
 int n=0;
 auto argv=CommandLineToArgvW(GetCommandLineW(),&n);
 if(!argv)return 1;
 SetEnvironmentVariableW(L"BATMAN_INPUT",nullptr);
 for(int i=1;i<n;i++){
  if(!wcsncmp(argv[i],L"--game=",7))SetEnvironmentVariableW(L"BATMAN_INPUT",argv[i]+7);
  else if(!wcscmp(argv[i],L"--game")&&i+1<n)SetEnvironmentVariableW(L"BATMAN_INPUT",argv[++i]);
 }
 LocalFree(argv);
 wchar_t path[32768];
 DWORD len=GetModuleFileNameW(NULL,path,32768);
 if(!len||len>=32768)return 1;
 *wcsrchr(path,L'\\')=0;
 if(!SetCurrentDirectoryW(path)||!SetCurrentDirectoryW(L"app"))return 1;
 STARTUPINFOW si={};si.cb=sizeof(si);
 si.dwFlags=STARTF_USESTDHANDLES;
 si.hStdInput=GetStdHandle(STD_INPUT_HANDLE);
 si.hStdOutput=GetStdHandle(STD_OUTPUT_HANDLE);
 si.hStdError=si.hStdOutput;
 PROCESS_INFORMATION pi={};
 wchar_t cmd[]=L"python.exe -B -u prepare.py --prepare";
 if(!CreateProcessW(L".\\python.exe",cmd,NULL,NULL,TRUE,CREATE_NO_WINDOW,NULL,NULL,&si,&pi))return 1;
 WaitForSingleObject(pi.hProcess,INFINITE);
 DWORD code=1;
 GetExitCodeProcess(pi.hProcess,&code);
 CloseHandle(pi.hProcess);CloseHandle(pi.hThread);
 return int(code);
}
static bool rlEnter(){
 wchar_t dir[32768];
 DWORD n=GetEnvironmentVariableW(L"RECOMPLAUNCHER_DATA",dir,32768);
 return n&&n<32768&&SetCurrentDirectoryW(dir)&&SetCurrentDirectoryW(L"runtime");
}
