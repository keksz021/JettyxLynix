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
#include "Locale_inc.h"

void Iniezione()
{
	{
		using namespace std;
		fstream textfile;
		textfile.open("hackshield.txt", ios::out | ios::app);
		textfile << "----------------------------------------------------------------- " << endl;
		textfile << " - LynixDefender : " << "Dll Injektor Érzékelve." << endl;
		textfile << " - LynixDefender : " << "Dll Érzékelve." << endl;
		textfile << " - LynixDefender : " << "Játék bezárása." << endl;
		ShellExecuteA(NULL, "open", "hackshield.txt", NULL, NULL, SW_SHOWNORMAL);
		exit(0);
	}
}

void I_loop()
{
	if 	(GetModuleHandle("speedhack.dll")     ||
		(GetModuleHandle("speed-hack.dll"))  ||
		(GetModuleHandle("speed-hack.dll"))  ||
		(GetModuleHandle("speed_hack.dll"))  ||
		(GetModuleHandle("hack_speed.dll"))  ||
		(GetModuleHandle("hack-speed.dll"))  ||
		(GetModuleHandle("hackspeed.dll"))   ||
		(GetModuleHandle("hack.dll"))        ||
		(GetModuleHandle("wpepro.dll"))      ||
		(GetModuleHandle("Cr4ck3r.dll"))     ||
		(GetModuleHandle("wpeprospy.dll"))   ||
		(GetModuleHandle("engine.dll"))      || 
		(GetModuleHandle("CheatEngine.dll")) || 
		(GetModuleHandle("c.e.dll"))         || 
		(GetModuleHandle("cheat.dll"))		 ||
		(GetModuleHandle("hile.dll"))		 ||
		(GetModuleHandle("hack.dll"))		 ||
		(GetModuleHandle("karacabay.dll"))	 ||
		(GetModuleHandle("bypass.dll"))		 ||
		(GetModuleHandle("ProDamage++.dll")) ||
		(GetModuleHandle("ProDamage.dll"))	 ||
		(GetModuleHandle("smoll.dll"))        )
	{
		Iniezione();
	}
}

void ACP_Scansione_Injection()
{
again:
	I_loop();
	Sleep(5000);
	goto again;
}

void ACP_Anti_Injection()
{
	CreateThread(NULL, NULL, LPTHREAD_START_ROUTINE(ACP_Scansione_Injection), NULL, 0, 0);
}
