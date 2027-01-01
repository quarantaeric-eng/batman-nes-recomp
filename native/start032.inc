extern "C" int loadcart();
static bool startupError(const wchar_t* fr,const wchar_t* en,DWORD code=0){
 wchar_t msg[1024];
 const wchar_t* text=PRIMARYLANGID(GetUserDefaultUILanguage())==LANG_FRENCH?fr:en;
 if(code)wsprintfW(msg,L"%s\\n\\nCode Windows / Windows code: %lu",text,code);
 MessageBoxW(NULL,code?msg:text,L"Batman NES v0.2.16",MB_ICONERROR);
 return false;
}
bool prepareGame(){
 wchar_t path[32768];if(!GetModuleFileNameW(NULL,path,32768))return startupError(L"Chemin du jeu inaccessible.",L"Cannot locate the game folder.",GetLastError());
 *wcsrchr(path,L'\\')=0;
 if(!SetCurrentDirectoryW(path)||!SetCurrentDirectoryW(L"app"))return startupError(L"Dossier app introuvable ou inaccessible. Extrayez tout le ZIP avant de lancer le jeu.",L"Cannot open the app folder. Extract the entire ZIP before starting the game.",GetLastError());
 if(GetFileAttributesW(L"prepare.py")==INVALID_FILE_ATTRIBUTES)return startupError(L"Fichier app/prepare.py absent ou inaccessible. Extrayez de nouveau le ZIP complet.",L"Missing or inaccessible app/prepare.py. Extract the complete ZIP again.",GetLastError());
 STARTUPINFOW si={};si.cb=sizeof(si);PROCESS_INFORMATION pi={};
 wchar_t cmd[]=L"python.exe -B prepare.py";
 if(!CreateProcessW(L".\\python.exe",cmd,NULL,NULL,FALSE,CREATE_NEW_CONSOLE,NULL,NULL,&si,&pi))return startupError(L"Impossible de démarrer app/python.exe. Vérifiez que le ZIP est entièrement extrait et que ce fichier est accessible.",L"Cannot start app/python.exe. Check that the entire ZIP was extracted and this file is accessible.",GetLastError());
 WaitForSingleObject(pi.hProcess,INFINITE);DWORD code=1;GetExitCodeProcess(pi.hProcess,&code);CloseHandle(pi.hProcess);CloseHandle(pi.hThread);
 if(code==42)return false; // The importer has already shown its diagnosis.
 if(code)return startupError(L"Arrêt inattendu du programme d’importation. Vérifiez les fichiers du dossier app.",L"Importer stopped unexpectedly. Check the files in the app folder.",code);
 if(!loadcart())return startupError(L"Import terminé mais données illisibles dans app/build. Vérifiez les droits de lecture.",L"Import finished but app/build data could not be read. Check read permissions.");
 return true;
}
int WINAPI WinMain(HINSTANCE inst,HINSTANCE,LPSTR args,int){
 if(rlFlag(L"--prepare"))return rlPrepare();
 managed=rlFlag(L"--rl");
 if(managed){if(!rlEnter()||!loadcart())return 20;}
 else if(!prepareGame())return 1;
