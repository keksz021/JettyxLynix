/*#########################################################
King Gherusio Protection ACP V.10		
Copyright (C) 2019-2020 King Gherusio Developer
All Rights Reserved					
Web:		https://gherusioweb.altervista.org/home/
Skype:		gherusio.powa
Developers:	King Gherusio
#########################################################*/

#include "stdafx.h"
#include <fstream>
#include <string>
#include <shellapi.h>

void cikisstring()
{
	exit(0);
	TerminateProcess(GetCurrentProcess(), 0);
}

void TxtCheckWindow()
{
	POINT p;
	HWND DebugerFound = 0;
	for (int qy = 0; qy < 100; qy++)
	{
		for (int qx = 0; qx < 100; qx++)
		{
			p.x = qx * 20;
			p.y = qy * 20;
			DebugerFound = WindowFromPoint(p);
			char t[255];
			GetWindowTextA(DebugerFound, t, 225);
			if (
				strstr(t, "wpe pro") ||
				strstr(t, "musicinstructor") ||
				strstr(t, "Python Modules") ||
				strstr(t, "LevelBot") ||
				strstr(t, "Level Bot") ||
				strstr(t, "€RCÝYESLÝM") ||
				strstr(t, "M2 PVP : Yardýmcý Trainer") ||
				strstr(t, "LAG YAP") ||
				strstr(t, "Ultmate x") ||
				strstr(t, "Yaþýyor/Ölü") ||
				strstr(t, "wpe-pro.spt") ||
				strstr(t, "wpepro") ||
				strstr(t, "AutoIt") ||
				strstr(t, "timer_inject") ||
				strstr(t, "c_injectClick") ||
				strstr(t, "prodamage") ||
				strstr(t, "Module loaded!") ||
				strstr(t, "Okcu Hilesi") ||
				strstr(t, "Okçu Hack") ||
				strstr(t, "Okçu Hack") ||
				strstr(t, "Level Bot") ||
				strstr(t, "Balýk Botu") ||
				strstr(t, "Auto Damage") ||
				strstr(t, "Auto Damage on Attack") ||
				strstr(t, "Chestille Metin2 PvP Bot") ||
				strstr(t, "Spambot") ||
				strstr(t, "Lalaker") ||
				strstr(t, "Wallhack") ||
				strstr(t, "m2.exe") ||
				strstr(t, "M2Bob.exe") ||
				strstr(t, "M2Bob") ||
				strstr(t, "M2Bob Patcher") ||
				strstr(t, "Zoom hack") ||
				strstr(t, "Metin2 Hack v128") ||
				strstr(t, "HxD.exe") ||
				strstr(t, "lalaker1.app.v3.exe") ||
				strstr(t, "MemoryBreak-Patcher.exe") ||
				strstr(t, "MemoryBreak.exe") ||
				strstr(t, "ida.exe") ||
				strstr(t, "lalaker1.app.panel") ||
				strstr(t, "lalaker1.app.panel.link") ||
				strstr(t, "lalaker1.app.dll") ||
				strstr(t, "lalaker2.app.dll") ||
				strstr(t, "lalaker3.app.dll") ||
				strstr(t, "lalaker2.app.panel.link") ||
				strstr(t, "lalaker3.app.panel.link") ||
				strstr(t, "lalaker1.app.v3") ||
				strstr(t, "libtcc.dll") ||
				strstr(t, "kernel32.dll") ||
				strstr(t, "lalaker1.app.dll") ||
				strstr(t, "lalaker1.app.panel.link") ||
				strstr(t, "main.html") ||
				strstr(t, "Fox") ||
				strstr(t, "bots") ||
				strstr(t, ".app") ||
				strstr(t, "Copyright © 2019 lalaker1.app by lalaker1, all rights reserved.") ||
				strstr(t, "lalaker1.app by lalaker1") ||
				strstr(t, "Noname") ||
				strstr(t, "(F2)") ||
				strstr(t, "MD5") ||
				strstr(t, "md5") ||
				strstr(t, "anticheat") ||
				strstr(t, "bLalaker") ||
				strstr(t, "anticheat.antilalaker") ||
				strstr(t, "anticheat.antibob") ||
				strstr(t, "bBob") ||
				strstr(t, "Process32Next") ||
				strstr(t, "lalaker1.app.panel.link") ||
				strstr(t, "lalaker1.app.panel.Link") ||
				strstr(t, "ApplicationFrameHost.exe") ||
				strstr(t, "audiodg.exe") ||
				strstr(t, "MicrosoftEdgeCP.exe") ||
				strstr(t, "vray.exe") ||
				strstr(t, "Xdsh.exe") ||
				strstr(t, "Xdsh") ||
				strstr(t, "Select Game (F2)") ||
				strstr(t, "lalaker1.app.v2") ||
				strstr(t, "main.html") ||
			//	strstr(t, "index.html") ||
				strstr(t, "kernel32.dll") ||
				strstr(t, "src.exe") ||
				strstr(t, "checkbox") ||
				strstr(t, "libtcc.dll") ||
				strstr(t, "starter.exe lalaker1.app.v2") ||
				strstr(t, "starter.exe lalaker1.app.v2 (32 bites)") ||
				strstr(t, "Alkalmazás.exe") ||
				strstr(t, "random.exe") ||
				strstr(t, "build random .exe and inject") ||
				strstr(t, "S11 7") ||
				strstr(t, "S12 12") ||
				strstr(t, "S13 17") ||
				strstr(t, "S14 22") ||
				strstr(t, "S21 5") ||
				strstr(t, "S22 9") ||
				strstr(t, "S23 14") ||
				strstr(t, "S24 20") ||
				strstr(t, "S31 4") ||
				strstr(t, "S32 11") ||
				strstr(t, "S33 16") ||
				strstr(t, "S34 23") ||
				strstr(t, "S41 6") ||
				strstr(t, "S42 10") ||
				strstr(t, "S43 15") ||
				strstr(t, "S44 21") ||
				strstr(t, "0x67452301") ||
				strstr(t, "0xefcdab89") ||
				strstr(t, "0x98badcfe") ||
				strstr(t, "0x10325476") ||
				strstr(t, "0xd76aa478") ||
				strstr(t, "0xe8c7b756") ||
				strstr(t, "0x242070db") ||
				strstr(t, "0xc1bdceee") ||
				strstr(t, "0xf57c0faf") ||
				strstr(t, "0x4787c62a") ||
				strstr(t, "0xa8304613") ||
				strstr(t, "0xfd469501") ||
				strstr(t, "0x698098d8") ||
				strstr(t, "0x8b44f7af") ||
				strstr(t, "0xffff5bb1") ||
				strstr(t, "0x895cd7be") ||
				strstr(t, "0x6b901122") ||
				strstr(t, "0xfd987193") ||
				strstr(t, "0xa679438e") ||
				strstr(t, "0x49b40821") ||
				strstr(t, "127.0.0.1") ||
				strstr(t, "127.0.0.1:") ||
				strstr(t, "127.0.0.1:") ||
				strstr(t, "Start and crack") ||
				strstr(t, "MemoryBreak") ||
				strstr(t, "Process Hacker") ||
				strstr(t, "injector - python22.dll") ||
				strstr(t, "injector - python27.dll") ||
				strstr(t, "Extreme Injector") ||
				strstr(t, "_XcptFilter") ||
				strstr(t, "_except_handler3") ||
				strstr(t, "__getmainargs") ||
				strstr(t, "!This program cannot") ||
				strstr(t, "f‰EþëÛ") ||
				strstr(t, "EûëÝ¸/") ||
				strstr(t, "Á‘xÉÃU‰åì") ||
				strstr(t, "$Ul$Q‰éé") ||
				strstr(t, "l a l a k e r 1 . a p p") ||
				strstr(t, "h€S‡ Bi¢ê +00f") ||
				strstr(t, "NtWriteVirtualMemory") ||
				strstr(t, "ntdll.dll") ||
				strstr(t, "0x97D30") ||
				strstr(t, "0x97D40") ||
				strstr(t, "MiUKPTsvC0CRY") ||
				strstr(t, "lalaker1.app.panel.Ink") ||
				strstr(t, "lalaker1.app") ||
				strstr(t, "OpenProcess") ||
				strstr(t, "WriteProcessMemory") ||
				strstr(t, "MacroRecorder.ink") ||
				strstr(t, "TCursor") ||
				strstr(t, "Recorder.ink") ||
				strstr(t, "Automatic Mouse and Keyboard") ||
				strstr(t, "Smart click") ||
				//strstr(t, "TPIYEWR4YEV9H.exe") ||
				strstr(t, "M2-Bob"))
			{
				unsigned char * hack = (unsigned char*)GetProcAddress(GetModuleHandleA("kernel32.dll"), "OpenProcess");
				if (*(hack + 6) == 0xEA)
				{
				}
				else
				{
					{
						using namespace std;
						fstream textfile;
						textfile.open("hackshield.txt", ios::out | ios::app);
						textfile << "----------------------------------------------------------------- " << endl;
						textfile << " - LynixDefender : " << t << " - Érzékelve! // Detected." << endl;
						textfile << " - LynixDefender : " << "Játék Bezárása. // The game is closing." << endl;
						ShellExecuteA(NULL, "open", "hackshield.txt", NULL, NULL, SW_SHOWNORMAL);
						exit(0);
						TerminateProcess(GetCurrentProcess(), 0);
					}
				}
			}
		}
	}
}

void ACP_String()
{
again:
	TxtCheckWindow();
	Sleep(1000);
	goto again;
}

void ACP__Anti_String()
{
	CreateThread(NULL, NULL, LPTHREAD_START_ROUTINE(ACP_String), NULL, 0, 0);
}
