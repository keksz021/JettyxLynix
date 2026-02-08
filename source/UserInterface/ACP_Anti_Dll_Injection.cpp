/*#########################################################
King Gherusio Protection ACP V.10		
Copyright (C) 2019-2020 King Gherusio Developer
All Rights Reserved					
Web:		https://gherusioweb.altervista.org/home/
Skype:		gherusio.powa
Developers:	King Gherusio
#########################################################*/

#include "StdAfx.h"
#include <assert.h>
#include <aclapi.h>
#include <psapi.h>
#include <imagehlp.h>
#include "Dump.h"

typedef struct PE_Head
{
	int TimeStamp;
	int Text;
	int Data;
} *PEE;

PE_Head BadList[] = {
	//[cd.dll]
	{1423652323, 69632, 40960},
	//[FishBot.dll]
	{1408265827, 3989504, 221184},
	//[hackshield_bypass.dll]
	{1325002926, 2254848, 2836480},
	//[m2PythonLoader.dll]
	{1309639977, 77824, 42496},
	//[Multihack.dll]
	{1422138428, 5275648, 258048},
	//[Multihack_kamer.dll]
	{1340649730, 56832, 363520},
	//[ProDamage.dll]
	{1419698603, 4669440, 237568},
	//[SendAttackToTarget.dll]
	{1394982256, 130048, 72192},
	//[Swichbot (Vista).dll]
	{1325256273, 48128, 25600},
	//[Switch-Bot (Vista & 7).dll]
	{1325256273, 48128, 25600},
	//[switchbot.dll]
	{1346369319, 455168, 180224},
	//[switchbotv3.dll]
	{1327413679, 467456, 538112},
	//[Universal Extractor.dll]
	{1335868880, 9216, 8704},
	//[InviDropper.dll]
	{1395568466, 61952, 49664},
	//[PickUp-Bot.dll]
	{1395571597, 134144, 73216},
	//[Spam-Bot.dll]
	{1395568229, 135680, 73728},
	//[Switch-Bot.dll]
	{1395589035, 146944, 82944},
	//[Tools einstellen.dll]
	{1395569234, 129024, 71680},
	//[Upp-Tool.dll]
	{1395572583, 134656, 74240},
	//[dmg_hack.dll]    
	{ 1423652323, 69632, 40960 },
	{ 1408265827, 3989504, 221184 },
	{ 1325002926, 2254848, 2836480 },
	{ 1309639977, 77824, 42496 },
	{ 1422138428, 5275648, 258048 },
	{ 1340649730, 56832, 363520 },
	{ 1419698603, 4669440, 237568 },
	{ 1394982256, 130048, 72192 },
	{ 1325256273, 48128, 25600 },
	{ 1325256273, 48128, 25600 },
	{ 1346369319, 455168, 180224 },
	{ 1327413679, 467456, 538112 },
	{ 1335868880, 9216, 8704 },
	{ 1395568466, 61952, 49664 },
	{ 1395571597, 134144, 73216 },
	{ 1395568229, 135680, 73728 },
	{ 1395589035, 146944, 82944 },
	{ 1395569234, 129024, 71680 },
	{ 1395572583, 134656, 74240 },
	{ 708992537, 856064, 1941504 },
	//[cd.dll]
	{ 1423652323, 69632, 40960 },
	//[FishBot.dll]
	{ 1408265827, 3989504, 221184 },
	//[hackshield_bypass.dll]
	{ 1325002926, 2254848, 2836480 },
	//[m2PythonLoader.dll]
	{ 1309639977, 77824, 42496 },
	//[Multihack.dll]
	{ 1422138428, 5275648, 258048 },
	//[Multihack_kamer.dll]
	{ 1340649730, 56832, 363520 },
	//[ProDamage.dll]
	{ 1419698603, 4669440, 237568 },
	//[SendAttackToTarget.dll]
	{ 1394982256, 130048, 72192 },
	//[Swichbot (Vista).dll]
	{ 1325256273, 48128, 25600 },
	//[Switch-Bot (Vista & 7).dll]
	{ 1325256273, 48128, 25600 },
	//[switchbot.dll]
	{ 1346369319, 455168, 180224 },
	//[switchbotv3.dll]
	{ 1327413679, 467456, 538112 },
	//[Universal Extractor.dll]
	{ 1335868880, 9216, 8704 },
	//[InviDropper.dll]
	{ 1395568466, 61952, 49664 },
	//[PickUp-Bot.dll]
	{ 1395571597, 134144, 73216 },
	//[Spam-Bot.dll]
	{ 1395568229, 135680, 73728 },
	//[Switch-Bot.dll]
	{ 1395589035, 146944, 82944 },
	//[Tools einstellen.dll]
	{ 1395569234, 129024, 71680 },
	//[Upp-Tool.dll]
	{ 1395572583, 134656, 74240 },
	//[Danut.dll]
	{ 708992537, 856064, 1941504 },
	//[Del123 pro Python Loader GF 2.7.dll]
	{ 1421709062, 15360, 12800 },
	//[fix_library.dll]
	{ 1429639201, 5632, 6656 },
	//[Francoizpythonloader.dll]
	{ 1309639977, 77824, 43008 },
	//[M2Bob_Dll.dll]
	{ 1439713645, 3862528, 9474048 },
	//[m2_injector.dll]
	{ 1419884936, 5632, 6144 },
	//[Multihack by .Upxed.dll]
	{ 1426979733, 3252224, 196608 },
	//[kagb22.dll]
	{ 1467909163, 13824, 13312},
	//[kagb27.dll]
	{ 1467909048, 13824, 13312},
	//[msvcr100d.dll]
	{ 1307754039, 1433600, 74752},
	//[libeay32.dll]
	{ 1522182819, 942592, 442368 },
	//[ssleay32.dll]
	{ 1522182819, 250880, 93184 },
	//[allochook-x86_64.dll]
	{ 0, 169200, 6340 },
	//[ced3d10hook.dll]
	{ 1403165822, 77312, 26624 },
	//[ced3d10hook64.dll]
	{ 1403166064, 83456, 33280 },
	//[ced3d11hook.dll]
	{ 1403165822, 81920, 31232 },
	//[ced3d11hook64.dll]
	{ 1403166064, 88576, 33792 },
	//[ced3d9hook.dll]
	{ 1403165821, 72704, 27136 },
	//[ced3d9hook64.dll]
	{ 1403166064, 78848, 33792 },
	//[CEJVMTI.dll]
	{ 1400091721, 40960, 14336 },
	//[d3dhook.dll]
	{ 1403165821, 68096, 27136 },
	//[d3dhook64.dll]
	{ 1403166064, 75264, 32256 },
	//[dbghelp.dll]
	{ 1377170728, 1346048, 243712 },
	//[libipt-32.dll]
	{ 1468359874, 99840, 43520 },
	//[libipt-64.dll]
	{ 1468359909, 109568, 61952 },
	//[libmikmod32.dll]
	{ 1445366632, 225280, 66048 },
	//[libmikmod64.dll]
	{ 1445366644, 240640, 84480 },
	//[lua53-32.dll]
	{ 1494612591, 320512, 164352 },
	//[lua53-64.dll]
	{ 1494612606, 391680, 137216 },
	//[luaclient-i386.dll]
	{ 0, 131584, 4964 },
	//[luaclient-x86_64.dll]
	{ 0, 154144, 6404 },
	//[MonoDataCollector32.dll]
	{ 1529579815, 143872, 82432 },
	//[MonoDataCollector64.dll]
	{ 1529579809, 162816, 117760 },
	//[speedhack-i386.dll]
	{ 0, 135200, 4884 },
	//[speedhack-x86_64.dll]
	{ 0, 151328, 6308 },
	//[sqlite3.dll]
	{ 1414500743, 1052672, 269312 },
	//[symsrv.dll]
	{ 1414198476, 105984, 190976 },
	//[vehdebug-i386.dll]
	{ 0, 210128, 8804 },
	//[vehdebug-x86_64.dll]
	{ 0, 243312, 10964 },
	//[winhook-i386.dll]
	{ 0, 132992, 4980 },
	//[winhook-x86_64.dll]
	{ 0, 156912, 6516 },
};

std::vector<std::string> saw;
inline PE_Head Get_Header(const char *FileName)
{
	PE_Head PE_Headers;
	PE_Headers.TimeStamp = 0;
	PE_Headers.Text = 0;
	PE_Headers.Data = 0;
	HMODULE base = LoadLibraryExA(FileName, NULL, DONT_RESOLVE_DLL_REFERENCES);
	if (base != NULL)
	{
		PIMAGE_DOS_HEADER dos = (PIMAGE_DOS_HEADER)base;
		if (dos)
		{
			PIMAGE_NT_HEADERS nt = (PIMAGE_NT_HEADERS)((DWORD)(dos)+(dos->e_lfanew));
			if (nt->Signature == IMAGE_NT_SIGNATURE)
			{
				PE_Headers.TimeStamp = nt->FileHeader.TimeDateStamp;
				PE_Headers.Text = nt->OptionalHeader.SizeOfCode;
				PE_Headers.Data = nt->OptionalHeader.SizeOfInitializedData;
				FreeLibrary(base);
				return PE_Headers;
			}
		}
	}
	FreeLibrary(base);
	return PE_Headers;
}

inline void Check_Dll(const char *Name)
{
	if (strstr(Name, "WinSCP.exe") == NULL && strstr(Name, "Program") == NULL)
	{
		if (GetProcAddress(GetModuleHandleA(Name), "?Init@@YGHXZ") != NULL ||
			GetProcAddress(GetModuleHandleA(Name), "?bla@@YAXXZ") != NULL ||
			GetProcAddress(GetModuleHandleA(Name), "TMethodImplementationIntercept") != NULL)
		{
			MessageBoxA(NULL, "1", "1", MB_SERVICE_NOTIFICATION | MB_ICONWARNING);
		}
		for (auto it = saw.begin(); it != saw.end(); it++) if (_stricmp(std::string(*it).c_str(), Name) == 0) return;
		PE_Head PEx = Get_Header(Name);
		for (unsigned int i = 0; i < sizeof(BadList) / sizeof(BadList[0]); i++) {
			if (BadList[i].TimeStamp == PEx.TimeStamp && BadList[i].Text == PEx.Text && BadList[i].Data == PEx.Data)
			{
				MessageBoxA(NULL, "2.", "2", MB_SERVICE_NOTIFICATION | MB_ICONWARNING);
			}
		}
		saw.push_back(Name);
	}
}

inline DWORD DenyCheat()
{
	DWORD dwResult = (DWORD)-1;
	HANDLE hToken = NULL;
	PVOID pTokenInfo = NULL;
	PSID psidEveryone = NULL;
	PSID psidSystem = NULL;
	PSID psidAdmins = NULL;
	PACL pDacl = NULL;
	PSECURITY_DESCRIPTOR pSecDesc = NULL;
	__try {
		DWORD dwSize = 0;
		BOOL bResult = FALSE;
		if (!OpenProcessToken(GetCurrentProcess(), TOKEN_READ, &hToken)) {
			dwResult = GetLastError();
			__leave;
		}
		bResult = GetTokenInformation(hToken, TokenUser, NULL, 0, &dwSize);
		dwResult = GetLastError();
		assert(bResult == FALSE && ERROR_INSUFFICIENT_BUFFER == dwResult);

		if (!(bResult == FALSE && ERROR_INSUFFICIENT_BUFFER == dwResult)) { __leave; }
		if (dwSize) {
			pTokenInfo = HeapAlloc(GetProcessHeap(), 0, dwSize);
			dwResult = GetLastError();
			assert(NULL != pTokenInfo);
			if (NULL == pTokenInfo) { __leave; }
		}
		bResult = GetTokenInformation(hToken, TokenUser, pTokenInfo, dwSize, &dwSize);
		dwResult = GetLastError();
		assert(bResult && pTokenInfo);

		if (!(bResult && pTokenInfo)) { __leave; }
		PSID psidCurUser = ((TOKEN_USER*)pTokenInfo)->User.Sid;
		SID_IDENTIFIER_AUTHORITY sidEveryone = SECURITY_WORLD_SID_AUTHORITY;
		bResult = AllocateAndInitializeSid(&sidEveryone, 1,
			SECURITY_WORLD_RID, 0, 0, 0, 0, 0, 0, 0, &psidEveryone);
		dwResult = GetLastError();
		assert(bResult && psidEveryone);

		if (!(bResult && psidEveryone)) { __leave; }
		SID_IDENTIFIER_AUTHORITY sidSystem = SECURITY_NT_AUTHORITY;
		bResult = AllocateAndInitializeSid(&sidSystem, 1,
			SECURITY_LOCAL_SYSTEM_RID, 0, 0, 0, 0, 0, 0, 0, &psidSystem);
		dwResult = GetLastError();
		assert(bResult && psidSystem);

		if (!(bResult && psidSystem)) { __leave; }
		SID_IDENTIFIER_AUTHORITY sidAdministrators = SECURITY_NT_AUTHORITY;
		bResult = AllocateAndInitializeSid(&sidAdministrators, 2, SECURITY_BUILTIN_DOMAIN_RID, DOMAIN_ALIAS_RID_ADMINS, 0, 0, 0, 0, 0, 0, &psidAdmins);
		dwResult = GetLastError();
		assert(bResult && psidAdmins);

		if (!(bResult && psidAdmins)) { __leave; }
		const PSID psidArray[] = { psidEveryone, psidCurUser, psidSystem, psidAdmins };
		dwSize = sizeof(ACL);
		dwSize += GetLengthSid(psidArray[0]);
		dwSize += sizeof(ACCESS_DENIED_ACE)-sizeof(DWORD);

		for (UINT i = 1; i<_countof(psidArray); i++) {
			dwSize += GetLengthSid(psidArray[i]);
			dwSize += sizeof(ACCESS_ALLOWED_ACE)-sizeof(DWORD);
		}

		pDacl = (PACL)HeapAlloc(GetProcessHeap(), 0, dwSize);
		dwResult = GetLastError();
		assert(NULL != pDacl);

		if (NULL == pDacl) { __leave; }
		bResult = InitializeAcl(pDacl, dwSize, ACL_REVISION);
		dwResult = GetLastError();
		assert(TRUE == bResult);

		if (FALSE == bResult) { __leave; }
		static const DWORD dwPoison = WRITE_DAC | WRITE_OWNER | PROCESS_CREATE_PROCESS | PROCESS_DUP_HANDLE |
			PROCESS_QUERY_INFORMATION | PROCESS_SET_QUOTA | PROCESS_SET_INFORMATION |
			PROCESS_VM_OPERATION | PROCESS_VM_READ | PROCESS_VM_WRITE | PROCESS_SUSPEND_RESUME;
		bResult = AddAccessDeniedAce(pDacl, ACL_REVISION, dwPoison, psidArray[0]);
		dwResult = GetLastError();
		assert(TRUE == bResult);

		if (FALSE == bResult) { __leave; }
		static const DWORD dwAllowed = ~dwPoison & 0x1FFF;
		bResult = AddAccessAllowedAce(pDacl, ACL_REVISION, dwAllowed, psidArray[1]);
		dwResult = GetLastError();
		assert(TRUE == bResult);

		if (FALSE == bResult) { __leave; }
		bResult = AddAccessAllowedAce(pDacl, ACL_REVISION, PROCESS_ALL_ACCESS, psidArray[2]);
		dwResult = GetLastError();
		assert(TRUE == bResult);

		if (FALSE == bResult) { __leave; }
		bResult = AddAccessAllowedAce(pDacl, ACL_REVISION, PROCESS_ALL_ACCESS, psidArray[3]);
		dwResult = GetLastError();
		assert(TRUE == bResult);

		if (FALSE == bResult) { __leave; }
		pSecDesc = (PSECURITY_DESCRIPTOR)HeapAlloc(GetProcessHeap(), 0, SECURITY_DESCRIPTOR_MIN_LENGTH);
		dwResult = GetLastError();
		assert(NULL != pSecDesc);

		if (NULL == pSecDesc) { __leave; }
		bResult = InitializeSecurityDescriptor(pSecDesc, SECURITY_DESCRIPTOR_REVISION);
		dwResult = GetLastError();
		assert(TRUE == bResult);

		if (FALSE == bResult) { __leave; }
		bResult = SetSecurityDescriptorDacl(pSecDesc, TRUE, pDacl, FALSE);
		dwResult = GetLastError();
		assert(TRUE == bResult);

		if (FALSE == bResult) { __leave; }
		dwResult = SetSecurityInfo(GetCurrentProcess(), SE_KERNEL_OBJECT, OWNER_SECURITY_INFORMATION | DACL_SECURITY_INFORMATION, psidCurUser, NULL, pDacl, NULL);
		dwResult = GetLastError();
		assert(ERROR_SUCCESS == dwResult);

		if (ERROR_SUCCESS != dwResult) { __leave; }
		dwResult = ERROR_SUCCESS;
	}
	__finally {
		if (NULL != pSecDesc)
		{
			HeapFree(GetProcessHeap(), 0, pSecDesc);
			pSecDesc = NULL;
		}

		if (NULL != pDacl)
		{
			HeapFree(GetProcessHeap(), 0, pDacl);
			pDacl = NULL;
		}

		if (psidAdmins)
		{
			FreeSid(psidAdmins);
			psidAdmins = NULL;
		}

		if (psidSystem)
		{
			FreeSid(psidSystem);
			psidSystem = NULL;
		}

		if (psidEveryone)
		{
			FreeSid(psidEveryone);
			psidEveryone = NULL;
		}

		if (NULL != pTokenInfo)
		{
			HeapFree(GetProcessHeap(), 0, pTokenInfo);
			pTokenInfo = NULL;
		}

		if (NULL != hToken)
		{
			CloseHandle(hToken);
			hToken = NULL;
		}
	}

	return dwResult;
}

inline void GetModuleList2()
{
	MODULEENTRY32 me32;
	HANDLE hModuleSnap = CreateToolhelp32Snapshot(TH32CS_SNAPMODULE, GetCurrentProcessId());
	me32.dwSize = sizeof(MODULEENTRY32);
	if (!Module32First(hModuleSnap, &me32)) return;
	while (Module32Next(hModuleSnap, &me32)) Check_Dll(me32.szExePath);
	CloseHandle(hModuleSnap);
}

inline bool DataCompare2(const BYTE* pData, const BYTE* bMask, const char* szMasK)
{
	for (; *szMasK; ++szMasK, ++pData, ++bMask) if (*szMasK == 'x' && *pData != *bMask) return false;
	return (*szMasK) == NULL;
}

inline DWORD FindPattern2(DWORD dwAddress, DWORD dwLen, BYTE *bMASK, char* szMask)
{
	for (DWORD i = 0; i < dwLen; i++)
	if (DataCompare2((BYTE*)(dwAddress + i), bMASK, szMask)) return (DWORD)(dwAddress + i);
	return 0;
}

inline void MemoryWrite2(void *Address, void *Pattern, int Size)
{
	DWORD OldProtection;
	VirtualProtect(Address, Size, PAGE_EXECUTE_READWRITE, &OldProtection);
	memcpy(Address, Pattern, Size);
	VirtualProtect(Address, Size, OldProtection, &OldProtection);
}

void ACP_Anti_Dll_Injection()
{
	saw.clear();
	DenyCheat();
	GetModuleList2();
}
