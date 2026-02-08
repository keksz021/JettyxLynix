#pragma once

#include <windows.h>
#include <wininet.h>
#include <string>
#include <vector>

#pragma comment(lib, "wininet.lib")

class CDiscordWebhook
{
public:
	CDiscordWebhook();
	~CDiscordWebhook();

	bool Initialize(const char* webhookUrl);


	bool SendErrorLog(const char* playerName, const char* errorLog = NULL);

	bool IsInitialized() const { return m_bInitialized; }

private:
	bool SendWebhookRequest(const char* jsonPayload);

	std::string ReadErrorLogFile();

	std::string FormatJsonPayload(const char* playerName, const char* errorLog);

	std::string UrlEncode(const std::string& input);

	bool IsDuplicateError(const std::string& errorLog);
	std::string GenerateErrorHash(const std::string& errorLog);

	bool m_bInitialized;
	std::string m_strWebhookUrl;
	
	std::string m_lastErrorHash;
	DWORD m_lastErrorTime;
};

extern CDiscordWebhook g_DiscordWebhook; 