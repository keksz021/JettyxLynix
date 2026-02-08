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

template <typename T>
string ConvertToString(T Numb)
{
	stringstream stream;
	stream << Numb;
	return stream.str();
}

std::string zerofill_windows(int mon)
{
	if (mon < 10)
	{
		return "0" + ConvertToString(mon);
	}
	else
	{
		return ConvertToString(mon);
	}
}

void TitleWindow(LPCSTR WindowTitle)
{
	HWND WinTitle = FindWindowA(NULL, WindowTitle);
	if( WinTitle > 0)
	{
		{
			using namespace std;
			//
			time_t t = time(NULL);
			struct tm TM;
			localtime_s(&TM, &t);
			//
			fstream textfile;
			textfile.open("hackshield.txt", ios::out | ios::app);
			textfile << "[" << zerofill_windows(TM.tm_mday) << "-" << zerofill_windows(1 + TM.tm_mon) << "-" << 1900 + TM.tm_year << " " << zerofill_windows(TM.tm_hour) << ":" << zerofill_windows(TM.tm_min) << ":" << zerofill_windows(TM.tm_sec) << "]" << " - LynixDefender : " << WindowTitle << " - Rosszindulatú oldal érzékelve." << endl;
			SendMessageA(WinTitle, WM_CLOSE, 0, 0);
		}
	}
}

void TitleCheckWindow()
{
	TitleWindow("ArtMoney PRO v7.27");
	TitleWindow("ArtMoney SE v7.31");
	TitleWindow("ArtMoney SE v7.32");
	TitleWindow("lalaker");
	TitleWindow("lalaker1");
	TitleWindow("Bypass");
	TitleWindow("Cheat");
	TitleWindow("Cheat Engine");
	TitleWindow("Cheat Engine.exe");
	TitleWindow("Cheat Engine 5.0");
	TitleWindow("Cheat Engine 5.1");
	TitleWindow("Cheat Engine 5.1.1");
	TitleWindow("Cheat Engine 5.2");
	TitleWindow("Cheat Engine 5.3");
	TitleWindow("Cheat Engine 5.4");
	TitleWindow("Cheat Engine 5.5");
	TitleWindow("Cheat Engine 5.6");
	TitleWindow("Cheat Engine 5.6.1");
	TitleWindow("Cheat Engine 6.0");
	TitleWindow("Cheat Engine 6.1");
	TitleWindow("Cheat Engine 6.3");
	TitleWindow("Cheat Engine 6.4");
	TitleWindow("HiDeToolz");
	TitleWindow("HideToolz");
	TitleWindow("1nj3ct0r");
	TitleWindow("injector");
	TitleWindow("Injector");
	TitleWindow("Olly Debugger");
	TitleWindow("Process Explorer 11.33");
	TitleWindow("Process Explorer");
	TitleWindow("Process Hacker");
	TitleWindow("T Search");
	TitleWindow("WPE PRO");
	TitleWindow("WPePro 0.9a");
	TitleWindow("WPePro 1.3");
	TitleWindow("ZhyperMu Packet Editor");
	TitleWindow("hacker");
	TitleWindow("rPE - rEdoX Packet Editor");
	TitleWindow("7x");
	TitleWindow("wallhack");
	TitleWindow("hile");
	TitleWindow("7x , hile");
	TitleWindow("lalaker2");
	TitleWindow("lalaker hile");
	TitleWindow("injectör");
	TitleWindow("mt2 hileleri");
	TitleWindow("megadosya");
	TitleWindow("hileler");
	TitleWindow("baypass");
	TitleWindow("metin2mod");
	TitleWindow("bot");
	TitleWindow("hilesi indir");
	TitleWindow("megadosya.com");
	TitleWindow("Injector Gadget");
	TitleWindow("[BETA] Hack Loader v1.0.3");
	TitleWindow("[BETA] Hack Loader");
	TitleWindow("Module loaded!");
	TitleWindow("Okcu Hilesi");
	TitleWindow("Mobber Hack");
	TitleWindow("IrcRest Python Loader");
	TitleWindow("Python Loader");
	TitleWindow("CurrPorts");
	TitleWindow("Moo0 Connection Watcher");
	TitleWindow("Open Ports Scanner");
	TitleWindow("PortExpert v1.6.1.9");
	TitleWindow("ProcNetMonitor");
	TitleWindow("TcpLogView");
	TitleWindow("TCPMonitor");
	TitleWindow("System Explorer");
	TitleWindow("GhostMouse 3.2.3");
	TitleWindow("[M24 Pro]");
	TitleWindow("MultiHack Injector");
	TitleWindow("N-Jector by NOOB");
	TitleWindow("Success!!");
	TitleWindow("Core hack 1.2");
	TitleWindow("Metin2 PServers Bypass by lalaker1");
	TitleWindow("Komut Ýstemi");
	TitleWindow("Shaiya Launcher");
	TitleWindow("Metin2 Launcher by NoviceHacker");
	TitleWindow("Chestille Metin2 PvP Bot");
	TitleWindow("[DF] Beta 2.0.0");
	TitleWindow("VMware vSphere Client");
	TitleWindow("Oto Tuþ V3");
	TitleWindow("Multi Macro Bot 1.0");
	TitleWindow("Extreme Injector v3.5 by master131");
	TitleWindow("PaidBot");
	TitleWindow("Dll-Injectorv2 by Padmak");
	TitleWindow("IrcRest Python Loader");
	TitleWindow("Dreamfancy");
	////////////////////////--M2-BOB--////////////////////////////
	TitleWindow("m2bob");
	TitleWindow("m2-bob");
	TitleWindow("M2-bob");
	TitleWindow("M2-Bob");
	TitleWindow("M2Bob");
	TitleWindow("M2Bob.net");
	TitleWindow("M2Bob.net -");
	TitleWindow("M2Bob.net - Ver");
	TitleWindow("M2Bob.net - Version");
	TitleWindow("M2BOB");
	TitleWindow("M2Bob.exe");
	TitleWindow("M2BoB.exe");
	TitleWindow("scriptautoeq");
	TitleWindow("scriptautoeq.py");
	TitleWindow("bob");
	TitleWindow("memorybreak");
	TitleWindow("break");
	TitleWindow("STmod");
	TitleWindow("STmod.exe");
	TitleWindow("Cheat Engine.exe");
	TitleWindow("M2BOB");
	TitleWindow("m2bob.net");
	TitleWindow("lalaker1.app");
	TitleWindow("127.0.0.1");
	TitleWindow("Macro Recorder");
	TitleWindow("Macro");
	////////////////////////--M2-BOB--////////////////////////////
}

void ACP_Scansione_Hack()
{
again:
	TitleCheckWindow();
	Sleep(2000);
	goto again;
}

void ACP_Scansione_Hack_Window()
{
	CreateThread(NULL, NULL, LPTHREAD_START_ROUTINE(ACP_Scansione_Hack), NULL, 0, 0);
}
