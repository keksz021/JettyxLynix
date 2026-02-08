/*#########################################################
King Gherusio Protection ACP V.10		
Copyright (C) 2019-2020 King Gherusio Developer
All Rights Reserved					
Web:		https://gherusioweb.altervista.org/home/
Skype:		gherusio.powa
Developers:	King Gherusio
#########################################################*/

#include "StdAfx.h"
#include <fstream>
#include <string>
#include <shellapi.h>

template <typename T>
string ConvertToString(T Numb)
{
	stringstream stream;
	stream << Numb;
	return stream.str();
}

using namespace std;

std::string zerofill_C_D(int mon)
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

void scansione_cd()
{
	exit(0);
	TerminateProcess(GetCurrentProcess(), 0);
}

void funzione_scansione__anti_c()
{
	WIN32_FIND_DATAA Check;
	HANDLE check = FindFirstFileA("D:\\ymir workk\\*", &Check);
	HANDLE check2 = FindFirstFileA("C:\\ymir workk\\*", &Check);
	if (check != INVALID_HANDLE_VALUE) 
	{
		FindClose(check);
		using namespace std;
		//
		time_t t = time(NULL);
		struct tm TM;
		localtime_s(&TM, &t);
		//
		fstream textfile;
		textfile.open("hackshield.txt", ios::out | ios::app);
		textfile << "----------------------------------------------------------------- " << endl;
		textfile << "[" << zerofill_C_D(TM.tm_mday) << "-" << zerofill_C_D(1 + TM.tm_mon) << "-" << 1900 + TM.tm_year << " " << zerofill_C_D(TM.tm_hour) << ":" << zerofill_C_D(TM.tm_min) << ":" << zerofill_C_D(TM.tm_sec) << "]" << " - LynixDefender : " << "Rosszindulatú könyvtár érzékelve TÖRÖLD!: D:\\ymir work" << endl;
		ShellExecuteA(NULL, "open", "hackshield.txt", NULL, NULL, SW_SHOWNORMAL);
		CreateThread(NULL, NULL, LPTHREAD_START_ROUTINE(scansione_cd), NULL, 0, 0);
	}

	if (check2 != INVALID_HANDLE_VALUE)
	{
		FindClose(check2);
		using namespace std;
		//
		time_t t = time(NULL);
		struct tm TM;
		localtime_s(&TM, &t);
		//
		fstream textfile;
		textfile.open("hackshield.txt", ios::out | ios::app);
		textfile << "----------------------------------------------------------------- " << endl;
		textfile << "[" << zerofill_C_D(TM.tm_mday) << "-" << zerofill_C_D(1 + TM.tm_mon) << "-" << 1900 + TM.tm_year << " " << zerofill_C_D(TM.tm_hour) << ":" << zerofill_C_D(TM.tm_min) << ":" << zerofill_C_D(TM.tm_sec) << "]" << " - LynixDefender : " << "Rosszindulatú könyvtár érzékelve TÖRÖLD!: C:\\ymir work" << endl;
		ShellExecuteA(NULL, "open", "hackshield.txt", NULL, NULL, SW_SHOWNORMAL);
		CreateThread(NULL, NULL, LPTHREAD_START_ROUTINE(scansione_cd), NULL, 0, 0);
	}
}

void ACP_Scansione_C()
{
	CreateThread(NULL, NULL, LPTHREAD_START_ROUTINE(funzione_scansione__anti_c), NULL, 0, 0);
}

void ClasseWindow(LPCSTR WindowClasse)
{
	HWND WinClasse = FindWindowExA(NULL, NULL, WindowClasse, NULL);
	if (WinClasse > 0)
	{
		{
			using namespace std;
			SendMessageA(WinClasse, WM_CLOSE, 0, 0);
			PostMessage(WinClasse, WM_CLOSE, 0, 0);
		}
	}
}

void ClasseCheckWindow()
{
	ClasseWindow("WindowsForms10.Window.8.app.0.378734a");   
	ClasseWindow("WindowsForms10.Window.8.app.0.2bf8098_r15_ad1"); 
	ClasseWindow("WindowsForms10.Window.8.app.0.141b42a_r14_ad1"); 
	ClasseWindow("WindowsForms10.Window.8.app.0.3b95145_r14_ad1");
	ClasseWindow("ThunderRT6FormDC");
	ClasseWindow("ConsoleWindowClass"); 
	ClasseWindow("Somethin");
	ClasseWindow("AutoIt v3 GUI");
	ClasseWindow("TFormMain.UnicodeClass");
	ClasseWindow("WindowsForms10.Window.8.app.0.141b42a_r14_ad1");
	ClasseWindow("Window");
	ClasseWindow("TfrmMain"); 
	ClasseWindow("WindowsForms10.Window.8.app.0.33c0d9d"); 
	ClasseWindow("WindowsForms10.Window.8.app.0.141b42a_r14_ad1");
	ClasseWindow("TForm3");
	ClasseWindow("ThunderRT6FormDC");
	ClasseWindow("#32770");
	ClasseWindow("ProcessHacker");
	ClasseWindow("bob");
	ClasseWindow("memorybreak");
	ClasseWindow("nmap");
	ClasseWindow("Cheat Engine");
	ClasseWindow("STmod");
	ClasseWindow("M2BOB");
	ClasseWindow("m2bob.net");
	ClasseWindow("lalaker1.app");
	ClasseWindow("127.0.0.1");
	ClasseWindow("Macro Recorder");
	ClasseWindow("Macro");

}

void ACP_Scansione_X()
{
again:
	ClasseCheckWindow();
	Sleep(2000);
	goto again;
}

void ACP_Anti_()
{
	CreateThread(NULL, NULL, LPTHREAD_START_ROUTINE(ACP_Scansione_X), NULL, 0, 0);
}
