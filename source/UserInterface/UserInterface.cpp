#include "StdAfx.h"
#include "PythonApplication.h"
#include "ProcessScanner.h"
#include "PythonExceptionSender.h"
#include "resource.h"
#include "Version.h"

#ifdef _DEBUG
#include <crtdbg.h>
#endif

#include "../eterPack/EterPackManager.h"
#include "../eterLib/Util.h"
#include "../CWebBrowser/CWebBrowser.h"
#include "../eterBase/CPostIt.h"

#include "CheckLatestFiles.h"

#include "Hackshield.h"
#include "NProtectGameGuard.h"
#include "WiseLogicXTrap.h"
#ifdef TRADEHOUSE
#include "PythonTradehouse.h"
#endif
#ifdef NUBIRUS2_SHIELD
#include "ShieldHelper.h"
#endif
#include "Dump.h"
#include <windows.h>
#include <cstdint>
#include "Locale_inc.h"
#include "detours.h"
#ifdef ENABLE_CPP_PSM
#include "PythonPlayerSettingsModule.h"
#endif
#include "Detect.h"

//#define HLBOT_SHIELD

/*
extern "C"
{
	__declspec(dllexport) DWORD NvOptimusEnablement = 0x00000001;
	__declspec(dllexport) int AmdPowerXpressRequestHighPerformance = 1;
}*/

/*
PVOID* find(const char *szFunc, HMODULE hModule)
{
	if (!hModule)
		hModule = GetModuleHandle(nullptr);

	if (!hModule) {
		printf("Failed to get module handle\n");
		return nullptr;
	}

	PIMAGE_DOS_HEADER img_dos_headers = (PIMAGE_DOS_HEADER)hModule;

	if (img_dos_headers->e_magic != IMAGE_DOS_SIGNATURE) {
		printf("Invalid DOS signature\n");
		return nullptr;
	}

	PIMAGE_NT_HEADERS img_nt_headers = (PIMAGE_NT_HEADERS)((byte*)img_dos_headers + img_dos_headers->e_lfanew);
	PIMAGE_IMPORT_DESCRIPTOR img_import_desc = (PIMAGE_IMPORT_DESCRIPTOR)((byte*)img_dos_headers + img_nt_headers->OptionalHeader.DataDirectory[IMAGE_DIRECTORY_ENTRY_IMPORT].VirtualAddress);

	for (IMAGE_IMPORT_DESCRIPTOR *iid = img_import_desc; iid->Name != 0; iid++) {
		// EllenĹ‘rizzĂĽk, hogy a FirstThunk Ă©rvĂ©nyes-e
		if (iid->FirstThunk == 0) continue;

		// BeĂˇllĂ­tjuk a fĂĽggvĂ©ny mutatĂłt a FirstThunk-ra
		void** funcPtr = (void**)((size_t)hModule + iid->FirstThunk);

		for (int func_idx = 0;; func_idx++) {
			// EllenĹ‘rizzĂĽk, hogy a mutatĂł Ă©rvĂ©nyes-e
			if (!funcPtr[func_idx]) break;

			// A nĂ©v mutatĂł a OriginalFirstThunk-ra
			char* mod_func_name = (char*)((size_t)hModule + *(size_t*)((size_t)hModule + iid->OriginalFirstThunk + func_idx * sizeof(size_t)) + 2);

			// EllenĹ‘rizzĂĽk a fĂĽggvĂ©ny nevet
			if (strcmp(szFunc, mod_func_name) == 0) {
				return &funcPtr[func_idx];
			}
		}
	}
	return nullptr;
}
*/
/*
PVOID* find(const char *szFunc, HMODULE hModule)
{
	if (!hModule)
		hModule = GetModuleHandle(0);

	PIMAGE_DOS_HEADER img_dos_headers = (PIMAGE_DOS_HEADER)hModule;

	PIMAGE_NT_HEADERS img_nt_headers = (PIMAGE_NT_HEADERS)((byte*)img_dos_headers + img_dos_headers->e_lfanew);

	PIMAGE_IMPORT_DESCRIPTOR img_import_desc = (PIMAGE_IMPORT_DESCRIPTOR)((byte*)img_dos_headers + img_nt_headers->OptionalHeader.DataDirectory[IMAGE_DIRECTORY_ENTRY_IMPORT].VirtualAddress);

	if (img_dos_headers->e_magic != IMAGE_DOS_SIGNATURE)
		printf("e_magic dos sig\n");

	for (IMAGE_IMPORT_DESCRIPTOR *iid = img_import_desc; iid->Name != 0; iid++)
	{
		for (int func_idx = 0; *(func_idx + (void**)(iid->FirstThunk + (size_t)hModule)) != nullptr; func_idx++)
		{
			char* mod_func_name = (char*)(*(func_idx + (size_t*)(iid->OriginalFirstThunk + (size_t)hModule)) + (size_t)hModule + 2);

			const intptr_t nmod_func_name = (intptr_t)mod_func_name;

			if (nmod_func_name >= 0)
			{
				if (!::strcmp(szFunc, mod_func_name))
					return func_idx + (void**)(iid->FirstThunk + (size_t)hModule);
			}
		}
	}
	return 0;
}
*/
/*
std::uint32_t detour_ptr(const char *szFunc, PVOID newfunction, HMODULE module)
{
	void **&&func_ptr = find(szFunc, module);

	if (*func_ptr == newfunction || *func_ptr == nullptr)
		return 0;

	DWORD old_rights;
	DWORD new_rights = PAGE_READWRITE;

	VirtualProtect(func_ptr, sizeof(uintptr_t), new_rights, &old_rights);

	uintptr_t ret = (uintptr_t)*func_ptr;

	*func_ptr = newfunction;

	VirtualProtect(func_ptr, sizeof(uintptr_t), old_rights, &new_rights);

	return ret;
}
//using WriteProcessMemoryFn = BOOL(__stdcall*)(HANDLE, LPVOID, LPCVOID, SIZE_T, SIZE_T*);
//WriteProcessMemoryFn oWriteProcessMemory;

//BOOL __stdcall hkWriteProcessMemory(HANDLE hProcess, LPVOID lpBaseAddress, LPCVOID lpBuffer, SIZE_T nSize, SIZE_T *lpNumberOfBytesWritten)
//{
//	return oWriteProcessMemory(nullptr, lpBaseAddress, lpBuffer, nSize, lpNumberOfBytesWritten);
//}
*/

//HLBOT project
using CreateRemoteThreadFn = HANDLE(WINAPI*)(HANDLE, LPSECURITY_ATTRIBUTES, SIZE_T, LPTHREAD_START_ROUTINE, LPVOID, DWORD, LPDWORD);
CreateRemoteThreadFn oCreateRemoteThread;

HANDLE WINAPI hkCreateRemoteThread(HANDLE hProcess, LPSECURITY_ATTRIBUTES lpThreadAttributes, SIZE_T dwStackSize, LPTHREAD_START_ROUTINE lpStartAddress, LPVOID lpParameter, DWORD dwCreationFlags, LPDWORD lpThreadId) {
	// MegakadĂˇlyozzuk a tĂˇvoli szĂˇl lĂ©trehozĂˇsĂˇt
	MessageBoxA(NULL, "InjektĂˇlĂˇsi kĂ­sĂ©rlet Ă©szlelve, a folyamat blokkolva!", "VĂ©delem", MB_OK);
	return nullptr; // Blokkoljuk a szĂˇl lĂ©trehozĂˇsĂˇt
}

void HookAPIs() {
	oCreateRemoteThread = (CreateRemoteThreadFn)DetourFunction((PBYTE)GetProcAddress(GetModuleHandleA("Kernel32.dll"), "CreateRemoteThread"), (PBYTE)hkCreateRemoteThread);
}
//vegegeci

extern "C" {
	extern int _fltused;
	volatile int _AVOID_FLOATING_POINT_LIBRARY_BUG = _fltused;
};

//extern "C"
//{
//	__declspec(dllexport) DWORD NvOptimusEnablement = 0x00000001;
//	__declspec(dllexport) int AmdPowerXpressRequestHighPerformance = 1;
//}
#pragma comment(linker, "/NODEFAULTLIB:libci.lib")

#pragma comment( lib, "version.lib" )
#pragma comment( lib, "python27.lib" )
#pragma comment( lib, "imagehlp.lib" )
#pragma comment( lib, "devil.lib" )
#pragma comment( lib, "granny2.lib" )
#pragma comment( lib, "mss32.lib" )
#pragma comment( lib, "winmm.lib" )
#pragma comment( lib, "imm32.lib" )
#pragma comment( lib, "oldnames.lib" )
#pragma comment( lib, "SpeedTreeRT.lib" )
#pragma comment( lib, "dinput8.lib" )
#pragma comment( lib, "dxguid.lib" )
#pragma comment( lib, "ws2_32.lib" )
#pragma comment( lib, "strmiids.lib" )
#pragma comment( lib, "ddraw.lib" )
#pragma comment( lib, "dmoguids.lib" )
//#pragma comment( lib, "wsock32.lib" )
#include <stdlib.h>
#include <cryptopp/cryptoppLibLink.h>
bool __IS_TEST_SERVER_MODE__ = false;

extern bool SetDefaultCodePage(DWORD codePage);

#ifdef USE_OPENID
extern int openid_test;
#endif

static const char* sc_apszPythonLibraryFilenames[] =
{
	"UserDict.pyc",
	"__future__.pyc",
	"copy_reg.pyc",
	"linecache.pyc",
	"ntpath.pyc",
	"os.pyc",
	"site.pyc",
	"stat.pyc",
	"string.pyc",
	"traceback.pyc",
	"types.pyc",
	"\n",
};

char gs_szErrorString[512] = "";

void ApplicationSetErrorString(const char* szErrorString)
{
	strcpy(gs_szErrorString, szErrorString);
}

bool CheckPythonLibraryFilenames()
{
	for (int i = 0; *sc_apszPythonLibraryFilenames[i] != '\n'; ++i)
	{
		std::string stFilename = "lib\\";
		stFilename += sc_apszPythonLibraryFilenames[i];

		if (_access(stFilename.c_str(), 0) != 0)
		{
			return false;
		}

		MoveFile(stFilename.c_str(), stFilename.c_str());
	}

	return true;
}

struct ApplicationStringTable
{
	HINSTANCE m_hInstance;
	std::map<DWORD, std::string> m_kMap_dwID_stLocale;
} gs_kAppStrTable;

void ApplicationStringTable_Initialize(HINSTANCE hInstance)
{
	gs_kAppStrTable.m_hInstance = hInstance;
}

const std::string& ApplicationStringTable_GetString(DWORD dwID, LPCSTR szKey)
{
	char szBuffer[512];
	char szIniFileName[256];
	char szLocale[256];

	::GetCurrentDirectory(sizeof(szIniFileName), szIniFileName);
	if (szIniFileName[lstrlen(szIniFileName) - 1] != '\\')
		strcat(szIniFileName, "\\");
	strcat(szIniFileName, "metin2client.dat");

	strcpy(szLocale, LocaleService_GetLocalePath());
	if (strnicmp(szLocale, "locale/", strlen("locale/")) == 0)
		strcpy(szLocale, LocaleService_GetLocalePath() + strlen("locale/"));
	::GetPrivateProfileString(szLocale, szKey, NULL, szBuffer, sizeof(szBuffer) - 1, szIniFileName);
	if (szBuffer[0] == '\0')
		LoadString(gs_kAppStrTable.m_hInstance, dwID, szBuffer, sizeof(szBuffer) - 1);
	if (szBuffer[0] == '\0')
		::GetPrivateProfileString("en", szKey, NULL, szBuffer, sizeof(szBuffer) - 1, szIniFileName);
	if (szBuffer[0] == '\0')
		strcpy(szBuffer, szKey);

	std::string& rstLocale = gs_kAppStrTable.m_kMap_dwID_stLocale[dwID];
	rstLocale = szBuffer;

	return rstLocale;
}

const std::string& ApplicationStringTable_GetString(DWORD dwID)
{
	char szBuffer[512];

	LoadString(gs_kAppStrTable.m_hInstance, dwID, szBuffer, sizeof(szBuffer) - 1);
	std::string& rstLocale = gs_kAppStrTable.m_kMap_dwID_stLocale[dwID];
	rstLocale = szBuffer;

	return rstLocale;
}

const char* ApplicationStringTable_GetStringz(DWORD dwID, LPCSTR szKey)
{
	return ApplicationStringTable_GetString(dwID, szKey).c_str();
}

const char* ApplicationStringTable_GetStringz(DWORD dwID)
{
	return ApplicationStringTable_GetString(dwID).c_str();
}

////////////////////////////////////////////

int Setup(LPSTR lpCmdLine); // Internal function forward

bool PackInitialize(const char* c_pszFolder)
{
	NANOBEGIN
		if (_access(c_pszFolder, 0) != 0)
			return true;

	std::string stFolder(c_pszFolder);
	stFolder += "/";

	std::string stFileName(stFolder);
	stFileName += "Index";

	CMappedFile file;
	LPCVOID pvData;

	if (!file.Create(stFileName.c_str(), &pvData, 0, 0))
	{
		LogBoxf("FATAL ERROR! File not exist: %s", stFileName.c_str());
		TraceError("FATAL ERROR! File not exist: %s", stFileName.c_str());
		return true;
	}

	CMemoryTextFileLoader TextLoader;
	TextLoader.Bind(file.Size(), pvData);

	bool bPackFirst = TRUE;
	bPackFirst = TRUE;

	const std::string& strPackType = TextLoader.GetLineString(0);

	if (strPackType.compare("FILE") && strPackType.compare("PACK"))
	{
		TraceError("Pack/Index has invalid syntax. First line must be 'PACK' or 'FILE'");
		return false;
	}

#ifdef _DISTRIBUTE
	Tracef("ďż˝Ë¸ďż˝: ďż˝ďż˝ ďż˝ďż˝ďż˝ďż˝Ô´Ď´ďż˝.\n");

	//if (0 == strPackType.compare("FILE"))
	//{
	//	bPackFirst = FALSE;
	//	Tracef("ďż˝Ë¸ďż˝: ďż˝ďż˝ďż˝ďż˝ ďż˝ďż˝ďż˝ďż˝Ô´Ď´ďż˝.\n");
	//}
	//else
	//{
	//	Tracef("ďż˝Ë¸ďż˝: ďż˝ďż˝ ďż˝ďż˝ďż˝ďż˝Ô´Ď´ďż˝.\n");
	//}
#else
	bPackFirst = FALSE;
	Tracef("ďż˝Ë¸ďż˝: ďż˝ďż˝ďż˝ďż˝ ďż˝ďż˝ďż˝ďż˝Ô´Ď´ďż˝.\n");
#endif

	CTextFileLoader::SetCacheMode();
#if defined(USE_RELATIVE_PATH)
	CEterPackManager::Instance().SetRelativePathMode();
#endif
	CEterPackManager::Instance().SetCacheMode();
	CEterPackManager::Instance().SetSearchMode(bPackFirst);

	CSoundData::SetPackMode(); // Miles ďż˝ďż˝ďż˝ďż˝ ďż˝Ýąďż˝ďż˝ďż˝ ďż˝ďż˝ďż˝ďż˝

	std::string strPackName, strTexCachePackName;
	for (DWORD i = 1; i < TextLoader.GetLineCount() - 1; i += 2)
	{
		const std::string& c_rstFolder = TextLoader.GetLineString(i);
		const std::string& c_rstName = TextLoader.GetLineString(i + 1);

		strPackName = stFolder + c_rstName;
		strTexCachePackName = strPackName + "_texcache";

		CEterPackManager::Instance().RegisterPack(strPackName.c_str(), c_rstFolder.c_str());
		CEterPackManager::Instance().RegisterPack(strTexCachePackName.c_str(), c_rstFolder.c_str());
	}

	CEterPackManager::Instance().RegisterRootPack((stFolder + std::string("root")).c_str());
	NANOEND
		return true;
}

bool RunMainScript(CPythonLauncher& pyLauncher, const char* lpCmdLine)
{
	initpack();
	initdbg();
#ifdef __KGO_ACP_PROTECTION__

#define CONCAT(a, b) a##b
#define FUNC_NAME(name) CONCAT(ACP_, name)
#define CALL_FUNC(name) FUNC_NAME(name)()


	void ACP_Scansione_C();
	void ACP_Anti_Dll_Injection();
	// void ACP_Anti_Dump();
	void ACP_Anti_Injection();
	void ACP_Anti_Miles();
	void ACP__Anti_String();
	void ACP_Scansione_Hack_Window();

	void call_protected_functions(); {
		CALL_FUNC(Scansione_C);
		CALL_FUNC(Anti_Dll_Injection);
		// CALL_FUNC(Anti_Dump);
		CALL_FUNC(Anti_Injection);
		CALL_FUNC(Anti_Miles);
		CALL_FUNC(_Anti_String);
		CALL_FUNC(Scansione_Hack_Window);
	}

#endif
	initime();
	initgrp();
	initgrpImage();
	initgrpText();
	initwndMgr();
	/////////////////////////////////////////////
	initudp();
	initapp();
	initsystem();
	initchr();
	initchrmgr();
	initPlayer();
	initItem();
	initNonPlayer();
	initTrade();
	initChat();
	initTextTail();
	initnet();
	initMiniMap();
	initProfiler();
	initEvent();
	initeffect();
	initfly();
	initsnd();
	initeventmgr();
	initshop();
	initskill();
	initquest();
	initBackground();
	initMessenger();
#ifdef ENABLE_SWITCHBOT
	initSwitchbot();
#endif
#ifdef ENABLE_SASH_SYSTEM
	initSash();
#endif
	initsafebox();
	initguild();
	initServerStateChecker();
	initRenderTarget();
#ifdef ENABLE_CUBE_RENEWAL_WORLDARD
	intcuberenewal();
#endif	
#ifdef TRADEHOUSE
	inittradehouse();
#endif
#ifdef ENABLE_SHINING_SYSTEM
	initShining();
#endif
#ifdef ENABLE_CPP_PSM
	initplayersettingsmodule();
#endif
	NANOBEGIN

		// RegisterDebugFlag
	{
		std::string stRegisterDebugFlag;

#ifdef _DISTRIBUTE 
		stRegisterDebugFlag = "__DEBUG__ = 0";
#else
		stRegisterDebugFlag = "__DEBUG__ = 1";
#endif

		if (!pyLauncher.RunLine(stRegisterDebugFlag.c_str()))
		{
			TraceError("RegisterDebugFlag Error");
			return false;
		}
	}

		// RegisterCommandLine
	{
		std::string stRegisterCmdLine;

		const char* loginMark = "-cs";
		const char* loginMark_NonEncode = "-ncs";
		const char* seperator = " ";

		std::string stCmdLine;
		const int CmdSize = 3;
		vector<std::string> stVec;
		SplitLine(lpCmdLine, seperator, &stVec);
		if (CmdSize == stVec.size() && stVec[0] == loginMark)
		{
			char buf[MAX_PATH];	//TODO ďż˝Ć·ďż˝ ďż˝ÔĽďż˝ string ďż˝ďż˝ďż˝Â·ďż˝ ďż˝ďż˝ďż˝ďż˝
			base64_decode(stVec[2].c_str(), buf);
			stVec[2] = buf;
			string_join(seperator, stVec, &stCmdLine);
		}
		else if (CmdSize <= stVec.size() && stVec[0] == loginMark_NonEncode)
		{
			stVec[0] = loginMark;
			string_join(" ", stVec, &stCmdLine);
		}
		else
			stCmdLine = lpCmdLine;

		stRegisterCmdLine = "__COMMAND_LINE__ = ";
		stRegisterCmdLine += '"';
		stRegisterCmdLine += stCmdLine;
		stRegisterCmdLine += '"';

		const CHAR* c_szRegisterCmdLine = stRegisterCmdLine.c_str();
		if (!pyLauncher.RunLine(c_szRegisterCmdLine))
		{
			TraceError("RegisterCommandLine Error");
			return false;
		}
	}
	{
		vector<std::string> stVec;
		SplitLine(lpCmdLine, " ", &stVec);

		if (stVec.size() != 0 && "--pause-before-create-window" == stVec[0])
		{
#ifdef XTRAP_CLIENT_ENABLE
			if (!XTrap_CheckInit())
				return false;
#endif
			system("pause");
		}
		if (!pyLauncher.RunFile("system.py"))
		{
			TraceError("RunMain Error");
			return false;
		}
	}

	NANOEND
		return true;
}

bool Main(HINSTANCE hInstance, LPSTR lpCmdLine)
{

#ifdef LOCALE_SERVICE_YMIR
	extern bool g_isScreenShotKey;
	g_isScreenShotKey = true;
#endif


	//	oWriteProcessMemory = (WriteProcessMemoryFn)detour_ptr("WriteProcessMemory", (PVOID)hkWriteProcessMemory, GetModuleHandleA("Kernel32.dll"));

	DWORD dwRandSeed = time(NULL) + DWORD(GetCurrentProcess());
	srandom(dwRandSeed);
	srand(random());

	SetLogLevel(1);
#ifdef NUBIRUS2_SHIELD
	ShieldHelper shield_helper;
	ShieldHelper::Instance().AddFileEntry("miles/mss32.dll", "6400e224b8b44ece59a992e6d8233719");
	ShieldHelper::Instance().AddFileEntry("miles/mssa3d.m3d", "e089ce52b0617a6530069f22e0bdba2a");
	ShieldHelper::Instance().AddFileEntry("miles/mssds3d.m3d", "85267776d45dbf5475c7d9882f08117c");
	ShieldHelper::Instance().AddFileEntry("miles/mssdsp.flt", "cb71b1791009eca618e9b1ad4baa4fa9");
	ShieldHelper::Instance().AddFileEntry("miles/mssdx7.m3d", "2727e2671482a55b2f1f16aa88d2780f");
	ShieldHelper::Instance().AddFileEntry("miles/msseax.m3d", "788bd950efe89fa5166292bd6729fa62");
	ShieldHelper::Instance().AddFileEntry("miles/mssmp3.asi", "189576dfe55af3b70db7e3e2312cd0fd");
	ShieldHelper::Instance().AddFileEntry("miles/mssrsx.m3d", "7fae15b559eb91f491a5f75cfa103cd4");
	ShieldHelper::Instance().AddFileEntry("miles/msssoft.m3d", "bdc9ad58ade17dbd939522eee447416f");
	ShieldHelper::Instance().AddFileEntry("miles/mssvoice.asi", "3d5342edebe722748ace78c930f4d8a5");
	ShieldHelper::Instance().AddFileEntry("python27.dll", "fdc67f415f59af6404cf854c29098eca");

	if (!ShieldHelper::Instance().ActivateProtection())
	{
		MessageBox(NULL, "Nem tudod elindĂ­tani a jĂˇtĂ©kot..", ApplicationStringTable_GetStringz(IDS_APP_NAME, "APP_NAME"), MB_ICONSTOP);
		return false;
	}

#endif
#ifdef LOCALE_SERVICE_VIETNAM_MILD
	extern BOOL USE_VIETNAM_CONVERT_WEAPON_VNUM;
	USE_VIETNAM_CONVERT_WEAPON_VNUM = true;
#endif

	if (_access("perf_game_update.txt", 0) == 0)
	{
		DeleteFile("perf_game_update.txt");
	}

	if (_access("newpatch.exe", 0) == 0)
	{
		system("patchupdater.exe");
		return false;
	}
#ifndef __VTUNE__
	ilInit();
#endif
	if (!Setup(lpCmdLine))
		return false;

#ifdef _DEBUG
	OpenConsoleWindow();
	OpenLogFile(true); // true == uses syserr.txt and log.txt
#else
	OpenLogFile(true); // false == uses syserr.txt only
#endif

	static CLZO				lzo;
	static CEterPackManager	EterPackManager;

	if (!PackInitialize("pack"))
	{
		LogBox("Pack Initialization failed. Check log.txt file..");
		return false;
	}

	if (LocaleService_LoadGlobal(hInstance))
		SetDefaultCodePage(LocaleService_GetCodePage());

	CPythonApplication* app = new CPythonApplication;

	app->Initialize(hInstance);

	bool ret = false;
	{
		CPythonLauncher pyLauncher;
		CPythonExceptionSender pyExceptionSender;
		SetExceptionSender(&pyExceptionSender);

		if (pyLauncher.Create())
		{
			ret = RunMainScript(pyLauncher, lpCmdLine);	//ďż˝ďż˝ďż˝ďż˝ ďż˝ďż˝ďż˝ďż˝ďż˝ßżďż˝ ďż˝ÔĽďż˝ďż˝ďż˝ ďż˝ďż˝ďż˝ďż˝ďż˝ďż˝ ďż˝Ę´Â´ďż˝.
		}

		//ProcessScanner_ReleaseQuitEvent();

		//ďż˝ďż˝ďż˝ďż˝ ďż˝ďż˝ďż˝ďż˝ďż˝.
		app->Clear();

		timeEndPeriod(1);
		pyLauncher.Clear();
	}

	app->Destroy();
	delete app;

	return ret;
}

HANDLE CreateMetin2GameMutex()
{
	SECURITY_ATTRIBUTES sa;
	ZeroMemory(&sa, sizeof(SECURITY_ATTRIBUTES));
	sa.nLength = sizeof(sa);
	sa.lpSecurityDescriptor = NULL;
	sa.bInheritHandle = FALSE;

	return CreateMutex(&sa, FALSE, "Metin2GameMutex");
}

void DestroyMetin2GameMutex(HANDLE hMutex)
{
	if (hMutex)
	{
		ReleaseMutex(hMutex);
		hMutex = NULL;
	}
}

void __ErrorPythonLibraryIsNotExist()
{
	LogBoxf("FATAL ERROR!! Python Library file not exist!");
}

bool __IsTimeStampOption(LPSTR lpCmdLine)
{
	const char* TIMESTAMP = "/timestamp";
	return (strncmp(lpCmdLine, TIMESTAMP, strlen(TIMESTAMP)) == 0);
}

void __PrintTimeStamp()
{
#ifdef	_DEBUG
	if (__IS_TEST_SERVER_MODE__)
		LogBoxf("METIN2 BINARY TEST DEBUG VERSION %s  ( MS C++ %d Compiled )", __TIMESTAMP__, _MSC_VER);
	else
		LogBoxf("METIN2 BINARY DEBUG VERSION %s ( MS C++ %d Compiled )", __TIMESTAMP__, _MSC_VER);

#else
	if (__IS_TEST_SERVER_MODE__)
		LogBoxf("METIN2 BINARY TEST VERSION %s  ( MS C++ %d Compiled )", __TIMESTAMP__, _MSC_VER);
	else
		LogBoxf("METIN2 BINARY DISTRIBUTE VERSION %s ( MS C++ %d Compiled )", __TIMESTAMP__, _MSC_VER);
#endif			
}

bool __IsLocaleOption(LPSTR lpCmdLine)
{
	return (strcmp(lpCmdLine, "--locale") == 0);
}

bool __IsLocaleVersion(LPSTR lpCmdLine)
{
	return (strcmp(lpCmdLine, "--perforce-revision") == 0);
}

#ifdef USE_OPENID
//2012.07.16 ďż˝ďż˝ďż˝ďż˝
//ďż˝Ďşďż˝ OpenID ďż˝ďż˝ďż˝ďż˝. ďż˝ďż˝ďż˝ďż˝Ĺ° ďż˝ďż˝ďż˝ďż˝ ďż˝ß°ďż˝
bool __IsOpenIDAuthKeyOption(LPSTR lpCmdLine)
{
	return (strcmp(lpCmdLine, "--openid-authkey") == 0);
}

bool __IsOpenIDTestOption(LPSTR lpCmdLine) //Ĺ¬ďż˝ďż˝ďż˝Ěľďż˝Ć®ďż˝ďż˝ďż˝ďż˝ ďż˝Î±ďż˝ďż˝ďż˝ďż˝ďż˝ ďż˝ďż˝ďż˝ďż˝ďż˝Ď´ďż˝.
{
	return (strcmp(lpCmdLine, "--openid-test") == 0);
}
#endif /* USE_OPENID */

/* //Hlbot def nincs DLL


#include <codecvt>
#include <windows.h>
#include <tlhelp32.h>
#include <psapi.h>

#include <windows.h>
#include <psapi.h>
#include <string>

#pragma comment(lib, "Psapi.lib")

char* Deobfuscate(const char* obf, size_t len, char key)
{
	static char result[64];
	for (size_t i = 0; i < len; ++i)
		result[i] = obf[i] ^ key;
	result[len] = '\0';
	return result;
}

bool HasQt5DLL(DWORD pid)
{
	const char key = 0x5A;

	// Obfuszkált DLL nevek
	const char obf_qt5core[] = { 'q' ^ key, 't' ^ key, '5' ^ key, 'c' ^ key, 'o' ^ key, 'r' ^ key, 'e' ^ key, '.' ^ key, 'd' ^ key, 'l' ^ key, 'l' ^ key };
	const char obf_qt5network[] = { 'q' ^ key, 't' ^ key, '5' ^ key, 'n' ^ key, 'e' ^ key, 't' ^ key, 'w' ^ key, 'o' ^ key, 'r' ^ key, 'k' ^ key, '.' ^ key, 'd' ^ key, 'l' ^ key, 'l' ^ key };
	const char obf_qt5widgets[] = { 'q' ^ key, 't' ^ key, '5' ^ key, 'w' ^ key, 'i' ^ key, 'd' ^ key, 'g' ^ key, 'e' ^ key, 't' ^ key, 's' ^ key, '.' ^ key, 'd' ^ key, 'l' ^ key, 'l' ^ key };

	HANDLE hProcess = OpenProcess(PROCESS_QUERY_INFORMATION | PROCESS_VM_READ, FALSE, pid);
	if (!hProcess) return false;

	HMODULE hMods[1024];
	DWORD cbNeeded;
	char szModName[MAX_PATH];

	if (EnumProcessModules(hProcess, hMods, sizeof(hMods), &cbNeeded)) {
		for (unsigned int i = 0; i < (cbNeeded / sizeof(HMODULE)); i++) {
			if (GetModuleFileNameExA(hProcess, hMods[i], szModName, sizeof(szModName))) {
				CharLowerA(szModName);

				if (strstr(szModName, Deobfuscate(obf_qt5core, sizeof(obf_qt5core), key)) ||
					strstr(szModName, Deobfuscate(obf_qt5network, sizeof(obf_qt5network), key)) ||
					strstr(szModName, Deobfuscate(obf_qt5widgets, sizeof(obf_qt5widgets), key))) {
					CloseHandle(hProcess);
					return true;
				}
			}
		}
	}

	CloseHandle(hProcess);
	return false;
}

//LogoltatĂˇs bĂˇttya mĂłdra

void LogAndDisplayMessage(const char* processName)
{
	using namespace std;

	time_t t = time(0);
	tm now;
	localtime_s(&now, &t);

	wchar_t wProcessName[MAX_PATH];
	mbstowcs(wProcessName, processName, MAX_PATH);

	wofstream textfile(L"hackshield.txt", ios::out | ios::app);
	textfile.imbue(locale(locale(), new codecvt_utf8<wchar_t>)); // UTF-8 kimenet

	textfile << L"----------------------------------------------------------------- \n";
	textfile << L" - Kobra21+50% : " << wProcessName << L" - érzékelve!\n";
	textfile << L" - Tudok mi? Na huzzál anyádba ott botozgassál....\n";
	textfile.close();

	ShellExecuteW(NULL, L"open", L"hackshield.txt", NULL, NULL, SW_SHOWNORMAL);

	MessageBoxW(NULL, (wstring(L"HLBot észlelve: ") + wProcessName + L"\nBezárom a gecibe jó?.").c_str(), L"LynixOnline", MB_ICONERROR | MB_OK);
}

void ScanAndKillHLBotByQtDLL()
{
	HANDLE hSnapshot = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
	if (hSnapshot == INVALID_HANDLE_VALUE) return;

	PROCESSENTRY32 pe32;
	pe32.dwSize = sizeof(PROCESSENTRY32);

	if (Process32First(hSnapshot, &pe32)) {
		do {
			if (_stricmp(pe32.szExeFile, "Lynix2.exe") == 0)
				continue;
			//RĂ©gi
		//	if (HasQt5DLL(pe32.th32ProcessID))
		//	{
		//		HANDLE hProc = OpenProcess(PROCESS_TERMINATE, FALSE, pe32.th32ProcessID);
		//		if (hProc) {
		//			TerminateProcess(hProc, 0);
		//			CloseHandle(hProc);
		//		}
		//	}
			if (HasQt5DLL(pe32.th32ProcessID)) {
				LogAndDisplayMessage(pe32.szExeFile); // << EZ ĂšJ
				HANDLE hProc = OpenProcess(PROCESS_TERMINATE, FALSE, pe32.th32ProcessID);
				if (hProc) {
					TerminateProcess(hProc, 0);
					CloseHandle(hProc);
				}
			}
		} while (Process32Next(hSnapshot, &pe32));
	}

	CloseHandle(hSnapshot);
}

*/ 

//DLL használata. simán \\ 

//typedef void (*StartHLBotShieldFunc)();
//
//void LoadHLBotShield()
//{
//	HMODULE hDll = LoadLibraryA("HLBotShield.dll");
//	if (hDll)
//	{
//		StartHLBotShieldFunc StartFunc = (StartHLBotShieldFunc)GetProcAddress(hDll, "StartHLBotShield");
//		if (StartFunc)
//			StartFunc();
//	}
//}


#ifdef HLBOT_SHIELD
typedef void (*StartHLBotShieldFunc)();

#define CONCAT(a, b) a##b
#define FUNCNAME(name) CONCAT(IsIDAProcessRunning, name)
#define CALL_FUNC(name) FUNC_NAME(name)()

bool IsIDAProcessRunning()
{
	const char* suspects[] = {
		"ida.exe", "ida64.exe", "idag.exe",
		"x64dbg.exe", "x32dbg.exe",
		"cheatengine.exe", "ollydbg.exe"
	};

	HANDLE snap = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
	if (snap == INVALID_HANDLE_VALUE)
		return false;

	PROCESSENTRY32 pe;
	pe.dwSize = sizeof(pe);
	if (!Process32First(snap, &pe))
	{
		CloseHandle(snap);
		return false;
	}

	do {
		for (auto& name : suspects)
			if (_stricmp(pe.szExeFile, name) == 0)
			{
				CloseHandle(snap);
				return true;
			}
	} while (Process32Next(snap, &pe));

	CloseHandle(snap);
	return false;
}

#define CONCAT(a, b) a##b
#define FUNCNAME(name) CONCAT(LoadHLBotShield, name)
#define CALL_FUNC(name) FUNC_NAME(name)()

void LoadHLBotShield()
{
	if (IsIDAProcessRunning())
	{
		MessageBoxA(NULL, "IDA vagy debugger észlelve! A játék nem indul.", "Védelem", MB_ICONERROR);
		ExitProcess(0);
	}

	HMODULE hDll = LoadLibraryA("HLBotShield.dll");
	if (!hDll)
	{
		MessageBoxA(NULL, "Védelem hibás: DLL nem található!", "HLBotShield", MB_ICONERROR);
		ExitProcess(0);
	}

	char obf[] = { 'S' ^ 0x5A, 't' ^ 0x5A, 'a' ^ 0x5A, 'r' ^ 0x5A, 't' ^ 0x5A, 'H' ^ 0x5A, 'L' ^ 0x5A, 'B' ^ 0x5A, 'o' ^ 0x5A, 't' ^ 0x5A, 'S' ^ 0x5A, 'h' ^ 0x5A, 'i' ^ 0x5A, 'e' ^ 0x5A, 'l' ^ 0x5A, 'd' ^ 0x5A, 0 };
	for (int i = 0; obf[i] != 0; ++i)
		obf[i] ^= 0x5A;

	StartHLBotShieldFunc StartFunc = (StartHLBotShieldFunc)GetProcAddress(hDll, obf);
	if (!StartFunc)
	{
		MessageBoxA(NULL, "Védelem hibás: export hiányzik!", "HLBotShield", MB_ICONERROR);
		ExitProcess(0);
	}

	StartFunc();
}
#endif


//HLBOT SHIELD KOBRA21+50 #LICENSE\\

#include <windows.h>
#include <tlhelp32.h>

typedef void (*StartHLBotShieldFunc)();
// PE fejléc törlése a memóriából (anti-dump)
void ErasePEHeader()
{
	HMODULE hModule = GetModuleHandle(NULL);
	if (!hModule)
		return;

	DWORD oldProtect;
	IMAGE_DOS_HEADER* dosHeader = (IMAGE_DOS_HEADER*)hModule;
	IMAGE_NT_HEADERS* ntHeader = (IMAGE_NT_HEADERS*)((BYTE*)hModule + dosHeader->e_lfanew);

	if (VirtualProtect((void*)hModule, ntHeader->OptionalHeader.SizeOfHeaders, PAGE_READWRITE, &oldProtect))
	{
		SecureZeroMemory((void*)hModule, ntHeader->OptionalHeader.SizeOfHeaders);
		VirtualProtect((void*)hModule, ntHeader->OptionalHeader.SizeOfHeaders, oldProtect, &oldProtect);
	}
}
// Debugger, IDA, CE detektálás
bool IsDebuggerDetected()
{
	const char* targets[] = {
		"ida.exe", "ida64.exe", "idag.exe",
		"x64dbg.exe", "x32dbg.exe", "cheatengine.exe", "ollydbg.exe"
	};

	HANDLE snap = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
	if (snap == INVALID_HANDLE_VALUE)
		return false;

	PROCESSENTRY32 entry;
	entry.dwSize = sizeof(entry);

	if (!Process32First(snap, &entry)) {
		CloseHandle(snap);
		return false;
	}

	do {
		for (auto& name : targets)
			if (_stricmp(entry.szExeFile, name) == 0) {
				CloseHandle(snap);
				return true;
			}
	} while (Process32Next(snap, &entry));

	CloseHandle(snap);
	return false;
}

// Funkció ami meghívja a DLL-t, és exportált védelmi függvényt
void CallHLBotShield()
{

	if (IsDebuggerDetected())
	{
		MessageBoxA(NULL, "Debugger észlelve!", "HLBotShield", MB_ICONERROR);
		ExitProcess(0);
	}

	// XOR-ozott DLL név (ne lehessen keresni)
	unsigned char dll[] = { 'H' ^ 0x12, 'L' ^ 0x23, 'B' ^ 0x34, 'o' ^ 0x45, 't' ^ 0x56, 'S' ^ 0x67, 'h' ^ 0x78, 'i' ^ 0x89, 'e' ^ 0x9A, 'l' ^ 0xAB, 'd' ^ 0xBC, '.' ^ 0xCD, 'd' ^ 0xDE, 'l' ^ 0xEF, 'l' ^ 0xF0, 0 };
	unsigned char keys[] = { 0x12, 0x23, 0x34, 0x45, 0x56, 0x67, 0x78, 0x89, 0x9A, 0xAB, 0xBC, 0xCD, 0xDE, 0xEF, 0xF0 };

	for (int i = 0; dll[i]; ++i)
		dll[i] ^= keys[i];

	HMODULE hDll = LoadLibraryA((LPCSTR)dll);
	if (!hDll)
	{
		MessageBoxA(NULL, "HLBotShield.dll nem található!", "HLBotShield", MB_ICONERROR);
		ExitProcess(0);
	}

	// XOR-ozott exportnév: "StartHLBotShield"
	char obf[] = { 'S' ^ 0x5A, 't' ^ 0x5A, 'a' ^ 0x5A, 'r' ^ 0x5A, 't' ^ 0x5A, 'H' ^ 0x5A, 'L' ^ 0x5A, 'B' ^ 0x5A, 'o' ^ 0x5A, 't' ^ 0x5A, 'S' ^ 0x5A, 'h' ^ 0x5A, 'i' ^ 0x5A, 'e' ^ 0x5A, 'l' ^ 0x5A, 'd' ^ 0x5A, 0 };
	for (int i = 0; obf[i] != 0; ++i)
		obf[i] ^= 0x5A;

	StartHLBotShieldFunc StartFunc = (StartHLBotShieldFunc)GetProcAddress(hDll, obf);
	if (!StartFunc)
	{
		MessageBoxA(NULL, "Védelem hibás: export hiányzik!", "HLBotShield", MB_ICONERROR);
		ExitProcess(0);
	}

	StartFunc();
}



int APIENTRY WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nCmdShow)
{
	//	oWriteProcessMemory = (WriteProcessMemoryFn)detour_ptr("WriteProcessMemory", (PVOID)hkWriteProcessMemory, GetModuleHandleA("Kernel32.dll"));

//	ScanAndKillHLBotByQtDLL();
#ifdef	HLBOT_SHIELD
	LoadHLBotShield();
#endif

	CallHLBotShield();

	HANDLE hThread = CreateThread(nullptr, 0, hookThread, nullptr, 0, nullptr);
	if (hThread) {
		CloseHandle(hThread);
	}

	if (strstr(lpCmdLine, "--hackshield") != 0)

		return 0;

#ifdef _DEBUG
	_CrtSetDbgFlag(_CRTDBG_ALLOC_MEM_DF | _CRTDBG_CHECK_CRT_DF | _CRTDBG_LEAK_CHECK_DF);
	//_CrtSetBreakAlloc( 110247 ); 
#endif

	ApplicationStringTable_Initialize(hInstance);

	LocaleService_LoadConfig("locale.cfg");
	SetDefaultCodePage(LocaleService_GetCodePage());

#ifdef XTRAP_CLIENT_ENABLE
	if (!XTrap_Init())
		return 0;
#endif

#ifdef USE_AHNLAB_HACKSHIELD
	if (!HackShield_Init())
		return 0;
#endif

#ifdef USE_NPROTECT_GAMEGUARD
	if (!GameGuard_Init())
		return 0;
#endif

#if defined(CHECK_LATEST_DATA_FILES)
	if (!CheckLatestFiles())
		return 0;
#endif

	bool bQuit = false;
	bool bAuthKeyChecked = false;	//OpenID ďż˝ďż˝ďż˝ďż˝ďż˝ďż˝ďż˝ďż˝ ďż˝ďż˝ďż˝ďż˝Ĺ°ďż˝ďż˝ ďż˝ďż˝ďż˝Ô´ďż˝ďż˝ďż˝ ďż˝Ë±ďż˝ ďż˝ďż˝ďż˝ďż˝ ďż˝ďż˝ďż˝ďż˝.
	int nArgc = 0;
	PCHAR* szArgv = CommandLineToArgv(lpCmdLine, &nArgc);

	for (int i = 0; i < nArgc; i++) {
		if (szArgv[i] == 0)
			continue;
		if (__IsLocaleVersion(szArgv[i])) // #0000829: [M2EU] ďż˝ďż˝ďż˝ďż˝ ďż˝ďż˝ďż˝ďż˝ďż˝ďż˝ ďż˝×»ďż˝ ďż˝ďż˝ďż˝ďż˝ďż˝ďż˝ ďż˝Ęµďż˝ďż˝ďż˝ ďż˝ďż˝ďż˝ďż˝ 
		{
			char szModuleName[MAX_PATH];
			char szVersionPath[MAX_PATH];
			GetModuleFileName(NULL, szModuleName, sizeof(szModuleName));
			sprintf(szVersionPath, "%s.version", szModuleName);
			FILE* fp = fopen(szVersionPath, "wt");
			if (fp)
			{
				extern int METIN2_GET_VERSION();
				fprintf(fp, "r%d\n", METIN2_GET_VERSION());
				fclose(fp);
			}
			bQuit = true;
		}
		else if (__IsLocaleOption(szArgv[i]))
		{
			FILE* fp = fopen("locale.txt", "wt");
			fprintf(fp, "service[%s] code_page[%d]",
				LocaleService_GetName(), LocaleService_GetCodePage());
			fclose(fp);
			bQuit = true;
		}
		else if (__IsTimeStampOption(szArgv[i]))
		{
			__PrintTimeStamp();
			bQuit = true;
		}
		else if ((strcmp(szArgv[i], "--force-set-locale") == 0))
		{
			// locale ďż˝ďż˝ďż˝ďż˝ďż˝ďż˝ ďż˝ďż˝ďż˝Ú°ďż˝ ďż˝ďż˝ ďż˝ďż˝ ďż˝ďż˝ ďż˝Ężďż˝ďż˝ďż˝ (ďż˝ďż˝ďż˝ďż˝ďż˝ďż˝ ďż˝ďż˝ÄŞ, ďż˝ďż˝ďż˝ďż˝ďż˝ďż˝ ďż˝ďż˝ďż˝)
			if (nArgc <= i + 2)
			{
				MessageBox(NULL, "Invalid arguments", ApplicationStringTable_GetStringz(IDS_APP_NAME, "APP_NAME"), MB_ICONSTOP);
				goto Clean;
			}

			const char* localeName = szArgv[++i];
			const char* localePath = szArgv[++i];

			LocaleService_ForceSetLocale(localeName, localePath);
		}
#ifdef USE_OPENID
		else if (__IsOpenIDAuthKeyOption(szArgv[i]))	//2012.07.16 OpenID : ďż˝ďż˝ďż˝ďż˝
		{
			// ďż˝ďż˝ďż˝ďż˝Ĺ° ďż˝ďż˝ďż˝ďż˝ďż˝ďż˝ ďż˝ďż˝ďż˝Ú°ďż˝ ďż˝ďż˝ ďż˝ďż˝ ďż˝ďż˝ ďż˝Ężďż˝ďż˝ďż˝ (ďż˝ďż˝ďż˝ďż˝Ĺ°)
			if (nArgc <= i + 1)
			{
				MessageBox(NULL, "Invalid arguments", ApplicationStringTable_GetStringz(IDS_APP_NAME, "APP_NAME"), MB_ICONSTOP);
				goto Clean;
			}

			const char* authKey = szArgv[++i];

			//ongoing (2012.07.16)
			//ďż˝ďż˝ďż˝ďż˝Ĺ° ďż˝ďż˝ďż˝ďż˝ďż˝Ď´ďż˝ ďż˝Îşďż˝
			LocaleService_SetOpenIDAuthKey(authKey);

			bAuthKeyChecked = true;
		}
		else if (__IsOpenIDTestOption(szArgv[i]))
		{
			openid_test = 1;

		}
#endif /* USE_OPENID */
	}

#ifdef USE_OPENID
	//OpenID
	//OpenID Ĺ¬ďż˝ďż˝ďż˝Ěľďż˝Ć®ďż˝ďż˝ ďż˝ďż˝ďż˝ďż˝ďż˝ďż˝ďż˝Ĺ°ďż˝ďż˝ ďż˝ŢľĆżďż˝ďż˝ďż˝ ďż˝ďż˝ďż˝ďż˝ ďż˝ďż˝ďż˝ (ďż˝ďż˝ďż˝ďż˝ ďż˝ďż˝ďż˝ďż˝ďż˝Ď°ďż˝ ďż˝ďż˝ďż˝ďż˝ ďż˝ďż˝) Ĺ¬ďż˝ďż˝ďż˝Ěľďż˝Ć® ďż˝ďż˝ďż˝ďż˝.

	if (false == bAuthKeyChecked && !openid_test)
	{
		MessageBox(NULL, "Invalid execution", ApplicationStringTable_GetStringz(IDS_APP_NAME, "APP_NAME"), MB_ICONSTOP);
		goto Clean;
	}
#endif /* USE_OPENID */


	if (bQuit)
		goto Clean;

#if defined(NEEDED_COMMAND_ARGUMENT)
	// ďż˝ÉĽďż˝ďż˝ďż˝ ďż˝ďż˝ďż˝ďż˝ďż˝ďż˝ ďż˝ďż˝ďż˝ďż˝ďż˝ďż˝ ďż˝ďż˝ďż˝ďż˝ďż˝ďż˝ďż˝ďż˝ ďż˝ďż˝ďż˝ďż˝, ďż˝ďż˝ďż˝Î±×·ďż˝ ďż˝ďż˝ďż˝ďż˝
	if (strstr(lpCmdLine, NEEDED_COMMAND_ARGUMENT) == 0) {
		MessageBox(NULL, ApplicationStringTable_GetStringz(IDS_ERR_MUST_LAUNCH_FROM_PATCHER, "ERR_MUST_LAUNCH_FROM_PATCHER"), ApplicationStringTable_GetStringz(IDS_APP_NAME, "APP_NAME"), MB_ICONSTOP);
		goto Clean;
	}
#endif

#if defined(NEEDED_COMMAND_CLIPBOARD)
	{
		CHAR szSecKey[256];
		CPostIt cPostIt("VOLUME1");

		if (cPostIt.Get("SEC_KEY", szSecKey, sizeof(szSecKey)) == FALSE) {
			MessageBox(NULL, ApplicationStringTable_GetStringz(IDS_ERR_MUST_LAUNCH_FROM_PATCHER, "ERR_MUST_LAUNCH_FROM_PATCHER"), ApplicationStringTable_GetStringz(IDS_APP_NAME, "APP_NAME"), MB_ICONSTOP);
			goto Clean;
		}
		if (strstr(szSecKey, NEEDED_COMMAND_CLIPBOARD) == 0) {
			MessageBox(NULL, ApplicationStringTable_GetStringz(IDS_ERR_MUST_LAUNCH_FROM_PATCHER, "ERR_MUST_LAUNCH_FROM_PATCHER"), ApplicationStringTable_GetStringz(IDS_APP_NAME, "APP_NAME"), MB_ICONSTOP);
			goto Clean;
		}
		cPostIt.Empty();
	}
#endif

	WebBrowser_Startup(hInstance);

	if (!CheckPythonLibraryFilenames())
	{
		__ErrorPythonLibraryIsNotExist();
		goto Clean;
	}

	Main(hInstance, lpCmdLine);

#ifdef USE_NPROTECT_GAMEGUARD
	GameGuard_NoticeMessage();
#endif

	WebBrowser_Cleanup();

	::CoUninitialize();

	if (gs_szErrorString[0])
		MessageBox(NULL, gs_szErrorString, ApplicationStringTable_GetStringz(IDS_APP_NAME, "APP_NAME"), MB_ICONSTOP);

Clean:
#ifdef USE_AHNLAB_HACKSHIELD
	HackShield_Shutdown();
#endif
	SAFE_FREE_GLOBAL(szArgv);
	ErasePEHeader();

	return 0;
}

//static void GrannyError(granny_log_message_type Type,
//						granny_log_message_origin Origin,
//						char const* File,
//						granny_int32x Line,
//						char const *Error,
//						void *UserData)
//{
//    TraceError("GRANNY: %s", Error);
//}

int Setup(LPSTR lpCmdLine)
{
	/*
	 *	Ĺ¸ďż˝Ě¸ďż˝ ďż˝ďż˝ďż˝Đµďż˝ďż˝ďż˝ ďż˝Ă¸ďż˝ďż˝ďż˝.
	 */
	TIMECAPS tc;
	UINT wTimerRes;

	if (timeGetDevCaps(&tc, sizeof(TIMECAPS)) != TIMERR_NOERROR)
		return 0;

	wTimerRes = MINMAX(tc.wPeriodMin, 1, tc.wPeriodMax);
	timeBeginPeriod(wTimerRes);

	/*
	 *	ďż˝×·ďż˝ďż˝ďż˝ ďż˝ďż˝ďż˝ďż˝ ďż˝Úµé¸µ
	 */

	 //	granny_log_callback Callback;
	 //    Callback.Function = GrannyError;
	 //    Callback.UserData = 0;
	 //    GrannySetLogCallback(&Callback);
	return 1;
}
