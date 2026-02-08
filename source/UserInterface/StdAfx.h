#pragma once

#pragma warning(disable:4702)
#pragma warning(disable:4100)
#pragma warning(disable:4201)
#pragma warning(disable:4511)
#pragma warning(disable:4663)
#pragma warning(disable:4018)
#pragma warning(disable:4245)

#if _MSC_VER >= 1400
//if don't use below, time_t is 64bit
#define _USE_32BIT_TIME_T
#endif

#include "../eterLib/StdAfx.h"
#include "../eterPythonLib/StdAfx.h"
#include "../gameLib/StdAfx.h"
#include "../scriptLib/StdAfx.h"
#include "../milesLib/StdAfx.h"
#include "../EffectLib/StdAfx.h"
#include "../PRTerrainLib/StdAfx.h"
#include "../SpeedTreeLib/StdAfx.h"


#ifndef __D3DRM_H__
#define __D3DRM_H__
#endif

#include <dshow.h>
#include <qedit.h>

#include "Locale.h"

#include "GameType.h"
extern DWORD __DEFAULT_CODE_PAGE__;

#define APP_NAME	"Lynix2"
#ifdef __KGO_ACP_PROTECTION__
#define APP_PROCESS "Lynix2.exe" // "metin2client.exe" change with your binary name.
#endif

enum 
{
	POINT_MAX_NUM = 255,	
	CHARACTER_NAME_MAX_LEN = 128,
#if defined(LOCALE_SERVICE_JAPAN)
	PLAYER_NAME_MAX_LEN = 16,
#else
	PLAYER_NAME_MAX_LEN = 12,
#endif
};


void initudp();
void initapp();
void initime();
void initsystem();
void initchr();
void initchrmgr();
void initChat();
void initTextTail();
void initime();
void initItem();
void initNonPlayer();
void initnet();
void initPlayer();
void initSectionDisplayer();
void initServerStateChecker();
void initTrade();
void initMiniMap();
void initProfiler();
void initEvent();
void initeffect();
void initsnd();
void initeventmgr();
void initBackground();
void initwndMgr();
void initshop();
void initpack();
void initskill();
void initfly();
void initquest();
void initsafebox();
void initguild();
void initMessenger();
#ifdef ENABLE_SWITCHBOT
void initSwitchbot();
#endif
#ifdef TRADEHOUSE
void inittradehouse();
#endif
#ifdef ENABLE_CUBE_RENEWAL_WORLDARD
void intcuberenewal();
#endif
void initShining();
#ifdef ENABLE_SASH_SYSTEM
void	initSash();
#endif
#ifdef ENABLE_CPP_PSM
void initplayersettingsmodule();
#endif

void initRenderTarget();

#ifdef __KGO_ACP_PROTECTION__
BOOL ListProcessModules(DWORD dwPID);
void systemx86_64_scan();
bool vKillProcess(const char *filename);
void AntiInjectScanProcess();
void vScanProbFake(string cExeFile);
void initCheat();
void initAntiInject();
#endif
#ifdef __KGO_ACP_PROTECTION__
void ACP_Scansione_C();
void ACP_Anti_Dll_Injection();
void ACP_Anti_Dump();
void ACP_Anti_Injection();
void ACP_Anti_Miles();
void ACP__Anti_String();//
void ACP_Scansione_Hack_Window();
#endif

extern const std::string& ApplicationStringTable_GetString(DWORD dwID);
extern const std::string& ApplicationStringTable_GetString(DWORD dwID, LPCSTR szKey);

extern const char* ApplicationStringTable_GetStringz(DWORD dwID);
extern const char* ApplicationStringTable_GetStringz(DWORD dwID, LPCSTR szKey);

extern void ApplicationSetErrorString(const char* szErrorString);
