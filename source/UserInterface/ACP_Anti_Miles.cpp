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

template <typename T>
string ConvertToString(T Numb)
{
	stringstream stream;
	stream << Numb;
	return stream.str();
}

using namespace std;

std::string zerofill_miles(int mon)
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

void controllo()
{
	exit(0);
	TerminateProcess(GetCurrentProcess(), 0);
}

void ACP_Scansione_Miles()
{
	WIN32_FIND_DATAA Miles;
	HANDLE Mil = FindFirstFileA("miles\\*", &Miles);
	if (!(Miles.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY))
	{
		if (_stricmp(Miles.cFileName, "mss32.dll") != 0 && _stricmp(Miles.cFileName, "mssa3d.m3d") != 0 && _stricmp(Miles.cFileName, "mssds3d.m3d") != 0 && _stricmp(Miles.cFileName, "mssdsp.flt") != 0 && _stricmp(Miles.cFileName, "mssdx7.m3d") != 0 && _stricmp(Miles.cFileName, "msseax.m3d") != 0 && _stricmp(Miles.cFileName, "mssmp3.asi") != 0 && _stricmp(Miles.cFileName, "mssrsx.m3d") != 0 && _stricmp(Miles.cFileName, "msssoft.m3d") != 0 && _stricmp(Miles.cFileName, "mssvoice.asi") != 0 && _stricmp(Miles.cFileName, "mssvoice.flt") != 0)
		{
			std::string File(Miles.cFileName);
			if (File.find(".dll") != std::string::npos || File.find(".asi") != std::string::npos || File.find(".m3d") != std::string::npos || File.find(".flt") != std::string::npos || File.find(".py") != std::string::npos || File.find(".mix") != std::string::npos || File.find(".bat") != std::string::npos || File.find(".xml") != std::string::npos)
			{
				using namespace std;
				//
				time_t t = time(NULL);
				struct tm TM;
				localtime_s(&TM, &t);
				//
				fstream textfile;
				textfile.open("hackshield.txt", ios::out | ios::app);
				textfile << "----------------------------------------------------------------- " << endl;
				textfile << "[" << zerofill_miles(TM.tm_mday) << "-" << zerofill_miles(1 + TM.tm_mon) << "-" << 1900 + TM.tm_year << " " << zerofill_miles(TM.tm_hour) << ":" << zerofill_miles(TM.tm_min) << ":" << zerofill_miles(TM.tm_sec) << "]" << " - LynixDefender : " << "Nem megfelelõ fájl a könyvtárban érzékelve." << endl;
				textfile << "[" << zerofill_miles(TM.tm_mday) << "-" << zerofill_miles(1 + TM.tm_mon) << "-" << 1900 + TM.tm_year << " " << zerofill_miles(TM.tm_hour) << ":" << zerofill_miles(TM.tm_min) << ":" << zerofill_miles(TM.tm_sec) << "]" << " - LynixDefender : " << "Érzékelt Fájl  : " << File << endl;
				ShellExecuteA(NULL, "open", "hackshield.txt", NULL, NULL, SW_SHOWNORMAL);
				CreateThread(NULL, NULL, LPTHREAD_START_ROUTINE(controllo), NULL, 0, 0);
			}
		}
	}

	while (FindNextFileA(Mil, &Miles))
	{
		if (!(Miles.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY))
		{
			if (_stricmp(Miles.cFileName, "mss32.dll") != 0 && _stricmp(Miles.cFileName, "mssa3d.m3d") != 0 && _stricmp(Miles.cFileName, "mssds3d.m3d") != 0 && _stricmp(Miles.cFileName, "mssdsp.flt") != 0 && _stricmp(Miles.cFileName, "mssdx7.m3d") != 0 && _stricmp(Miles.cFileName, "msseax.m3d") != 0 && _stricmp(Miles.cFileName, "mssmp3.asi") != 0 && _stricmp(Miles.cFileName, "mssrsx.m3d") != 0 && _stricmp(Miles.cFileName, "msssoft.m3d") != 0 && _stricmp(Miles.cFileName, "mssvoice.asi") != 0 && _stricmp(Miles.cFileName, "mssvoice.flt") != 0)
			{
				std::string File(Miles.cFileName);
				if (File.find(".dll") != std::string::npos || File.find(".asi") != std::string::npos || File.find(".m3d") != std::string::npos || File.find(".flt") != std::string::npos || File.find(".py") != std::string::npos || File.find(".mix") != std::string::npos || File.find(".bat") != std::string::npos || File.find(".xml") != std::string::npos)
				{
					using namespace std;
					//
					time_t t = time(NULL);
					struct tm TM;
					localtime_s(&TM, &t);
					//
					fstream textfile;
					textfile.open("hackshield.txt", ios::out | ios::app);
					textfile << "----------------------------------------------------------------- " << endl;
					textfile << "[" << zerofill_miles(TM.tm_mday) << "-" << zerofill_miles(1 + TM.tm_mon) << "-" << 1900 + TM.tm_year << " " << zerofill_miles(TM.tm_hour) << ":" << zerofill_miles(TM.tm_min) << ":" << zerofill_miles(TM.tm_sec) << "]" << " - LynixDefender : " << "Külsõ fájl érzékelve! " << endl;
					textfile << "[" << zerofill_miles(TM.tm_mday) << "-" << zerofill_miles(1 + TM.tm_mon) << "-" << 1900 + TM.tm_year << " " << zerofill_miles(TM.tm_hour) << ":" << zerofill_miles(TM.tm_min) << ":" << zerofill_miles(TM.tm_sec) << "]" << " - LynixDefender : " << " " << File << endl;
					ShellExecuteA(NULL, "open", "hackshield.txt", NULL, NULL, SW_SHOWNORMAL);
					CreateThread(NULL, NULL, LPTHREAD_START_ROUTINE(controllo), NULL, 0, 0);
				}
			}
		}
	}
	////////////////////////////////////////////////////////////////////////////////////////////////////////
	FindClose(Mil);
	WIN32_FIND_DATAA Current;
	HANDLE Cur = FindFirstFileA("*", &Current);
	if (!(Current.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY))
	{
		std::string FileC(Current.cFileName);
		if (FileC.find(".asi") != std::string::npos || FileC.find(".m3d") != std::string::npos || FileC.find(".flt") != std::string::npos || FileC.find(".mix") != std::string::npos || FileC.find(".py") != std::string::npos || FileC.find(".bat") != std::string::npos || FileC.find(".pyc") != std::string::npos || FileC.compare("logininfo.py") == 0)
		{
			using namespace std;
			//
			time_t t = time(NULL);
			struct tm TM;
			localtime_s(&TM, &t);
			//
			fstream textfile;
			textfile.open("hackshield.txt", ios::out | ios::app);
			textfile << "----------------------------------------------------------------- " << endl;
			textfile << "[" << zerofill_miles(TM.tm_mday) << "-" << zerofill_miles(1 + TM.tm_mon) << "-" << 1900 + TM.tm_year << " " << zerofill_miles(TM.tm_hour) << ":" << zerofill_miles(TM.tm_min) << ":" << zerofill_miles(TM.tm_sec) << "]" << " - LynixDefender : " << "Külsõ fájl érzékelve, a fõ könyvtárban!" << endl;
			textfile << "[" << zerofill_miles(TM.tm_mday) << "-" << zerofill_miles(1 + TM.tm_mon) << "-" << 1900 + TM.tm_year << " " << zerofill_miles(TM.tm_hour) << ":" << zerofill_miles(TM.tm_min) << ":" << zerofill_miles(TM.tm_sec) << "]" << " - LynixDefender : " << "Detected File : " << FileC << endl;
			ShellExecuteA(NULL, "open", "hackshield.txt", NULL, NULL, SW_SHOWNORMAL);
			CreateThread(NULL, NULL, LPTHREAD_START_ROUTINE(controllo), NULL, 0, 0);
		}
	}

	while (FindNextFileA(Cur, &Current))
	{
		if (!(Current.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY))
		{
			std::string FileC(Current.cFileName);
			if (FileC.find(".asi") != std::string::npos || FileC.find(".m3d") != std::string::npos || FileC.find(".flt") != std::string::npos || FileC.find(".mix") != std::string::npos || FileC.find(".py") != std::string::npos || FileC.find(".bat") != std::string::npos || FileC.find(".pyc") != std::string::npos || FileC.compare("logininfo.py") == 0)
			{
				using namespace std;
				//
				time_t t = time(NULL);
				struct tm TM;
				localtime_s(&TM, &t);
				//
				fstream textfile;
				textfile.open("hackshield.txt", ios::out | ios::app);
				textfile << "----------------------------------------------------------------- " << endl;
				textfile << "[" << zerofill_miles(TM.tm_mday) << "-" << zerofill_miles(1 + TM.tm_mon) << "-" << 1900 + TM.tm_year << " " << zerofill_miles(TM.tm_hour) << ":" << zerofill_miles(TM.tm_min) << ":" << zerofill_miles(TM.tm_sec) << "]" << " - LynixDefender : " << "Rosszindulatú fájl érzékelve a fõ könyvtárban!." << endl;
				textfile << "[" << zerofill_miles(TM.tm_mday) << "-" << zerofill_miles(1 + TM.tm_mon) << "-" << 1900 + TM.tm_year << " " << zerofill_miles(TM.tm_hour) << ":" << zerofill_miles(TM.tm_min) << ":" << zerofill_miles(TM.tm_sec) << "]" << " - LynixDefender : " << " " << FileC << endl;
				ShellExecuteA(NULL, "open", "hackshield.txt", NULL, NULL, SW_SHOWNORMAL);
				CreateThread(NULL, NULL, LPTHREAD_START_ROUTINE(controllo), NULL, 0, 0);
			}
		}
	}

	FindClose(Cur);
}

void ACP_Controllo_Miles()
{
again:
	ACP_Scansione_Miles();
	Sleep(20000);
	goto again;
}

void ACP_Anti_Miles()
{
	CreateThread(NULL, NULL, LPTHREAD_START_ROUTINE(ACP_Controllo_Miles), NULL, 0, 0);
}
