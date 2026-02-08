#include "StdAfx.h"
#include "DiscordWebhook.h"
#include "../EterBase/Debug.h"
#include <fstream>
#include <sstream>
#include <iomanip>
#include <vector>
#include <algorithm>

CDiscordWebhook g_DiscordWebhook;

CDiscordWebhook::CDiscordWebhook()
	: m_bInitialized(false)
{
}

CDiscordWebhook::~CDiscordWebhook()
{
}

bool CDiscordWebhook::Initialize(const char* webhookUrl)
{
	if (webhookUrl == NULL || webhookUrl[0] == '\0')
	{
		TraceError("CDiscordWebhook::Initialize - Invalid webhook URL");
		return false;
	}

	m_strWebhookUrl = webhookUrl;
	m_bInitialized = true;
	
	m_lastErrorHash = "";
	m_lastErrorTime = 0;
	
	Tracef("CDiscordWebhook::Initialize - Webhook initialized with URL: %s", webhookUrl);
	return true;
}

bool CDiscordWebhook::SendErrorLog(const char* playerName, const char* errorLog)
{
	if (!m_bInitialized)
	{
		TraceError("CDiscordWebhook::SendErrorLog - Webhook not initialized");
		return false;
	}

	std::string strErrorLog;
	
	if (errorLog != NULL && errorLog[0] != '\0')
	{
		strErrorLog = errorLog;
	}
	else
	{
		strErrorLog = ReadErrorLogFile();
		if (strErrorLog.empty())
		{
			TraceError("CDiscordWebhook::SendErrorLog - Failed to read error log file");
			return false;
		}
	}
	
	if (IsDuplicateError(strErrorLog))
	{
		TraceError("CDiscordWebhook::SendErrorLog - Skipping duplicate error");
		return false;
	}

	std::string jsonPayload = FormatJsonPayload(playerName, strErrorLog.c_str());
	
	bool result = SendWebhookRequest(jsonPayload.c_str());
	
	if (result)
	{
		m_lastErrorHash = GenerateErrorHash(strErrorLog);
		m_lastErrorTime = ELTimer_GetMSec();
	}
	
	return result;
}

bool CDiscordWebhook::IsDuplicateError(const std::string& errorLog)
{
	std::string currentHash = GenerateErrorHash(errorLog);
	
	if (currentHash == m_lastErrorHash && !m_lastErrorHash.empty())
	{
		DWORD currentTime = ELTimer_GetMSec();
		DWORD timeDiff = currentTime - m_lastErrorTime;
		
		if (timeDiff < 300000)
		{
			return true;
		}
	}
	
	return false;
}

std::string CDiscordWebhook::GenerateErrorHash(const std::string& errorLog)
{
	size_t maxLength = 100;
	std::string hashSource = errorLog.substr(0, errorLog.length() < maxLength ? errorLog.length() : maxLength);
	
	return hashSource;
}

std::string CDiscordWebhook::ReadErrorLogFile()
{
	std::ifstream file("syserr.txt");
	if (!file.is_open())
	{
		TraceError("CDiscordWebhook::ReadErrorLogFile - Failed to open syserr.txt");
		return "";
	}

	std::vector<std::string> lastLines;
	std::string line;
	while (std::getline(file, line))
	{
		lastLines.push_back(line);
		if (lastLines.size() > 50)
			lastLines.erase(lastLines.begin());
	}
	file.close();

	int tracebackStartIndex = -1;
	for (int i = static_cast<int>(lastLines.size()) - 1; i >= 0; --i)
	{
		if (lastLines[i].find("Traceback (most recent call last):") != std::string::npos)
		{
			tracebackStartIndex = i;
			break;
		}
	}

	if (tracebackStartIndex == -1)
	{
		std::stringstream ss;
		for (size_t i = (static_cast<int>(lastLines.size()) > 10) ? (lastLines.size() - 10) : 0; i < lastLines.size(); ++i)
		{
			size_t colonPos = lastLines[i].find("::");
			if (colonPos != std::string::npos && colonPos + 3 < lastLines[i].length())
				ss << lastLines[i].substr(colonPos + 3) << "\n";
			else
				ss << lastLines[i] << "\n";
		}
		return ss.str();
	}

	std::stringstream ss;
	bool foundEnd = false;
	
	ss << "Traceback (most recent call last):\n";
	
	for (size_t i = tracebackStartIndex + 1; i < lastLines.size(); ++i)
	{
		if (lastLines[i].empty() || lastLines[i].find("::") == std::string::npos)
			continue;
			
		size_t colonPos = lastLines[i].find("::");
		std::string content;
		
		if (colonPos != std::string::npos && colonPos + 3 < lastLines[i].length())
			content = lastLines[i].substr(colonPos + 3);
		else
			content = lastLines[i];
			
		content.erase(0, content.find_first_not_of(" \t\r\n"));
		content.erase(content.find_last_not_of(" \t\r\n") + 1);
		
		if (content.empty())
			continue;
			
		ss << content << "\n";
		
		if (content.find("SyntaxError") != std::string::npos ||
			content.find("NameError") != std::string::npos ||
			content.find("TypeError") != std::string::npos ||
			content.find("ValueError") != std::string::npos ||
			content.find("AttributeError") != std::string::npos ||
			content.find("ImportError") != std::string::npos ||
			content.find("IndexError") != std::string::npos ||
			content.find("KeyError") != std::string::npos ||
			content.find("ZeroDivisionError") != std::string::npos ||
			content.find("RuntimeError") != std::string::npos ||
			content.find("OSError") != std::string::npos ||
			content.find("IOError") != std::string::npos)
		{
			foundEnd = true;
			break;
		}
	}
	
	std::string content = ss.str();
	
	const size_t maxSize = 1800;
	if (content.size() > maxSize)
	{
		content = content.substr(0, maxSize) + "...\n[Error log truncated due to size]";
	}

	return content;
}

std::string CDiscordWebhook::FormatJsonPayload(const char* playerName, const char* errorLog)
{
	time_t rawtime;
	struct tm timeinfo;
	char timeBuffer[80];

	time(&rawtime);
	localtime_s(&timeinfo, &rawtime);
	strftime(timeBuffer, sizeof(timeBuffer), "%Y-%m-%d %H:%M:%S", &timeinfo);

	std::string escapedErrorLog = errorLog ? errorLog : "";
	
	size_t pos = 0;
	while ((pos = escapedErrorLog.find("\\", pos)) != std::string::npos) {
		escapedErrorLog.replace(pos, 1, "\\\\");
		pos += 2;
	}
	
	pos = 0;
	while ((pos = escapedErrorLog.find("\"", pos)) != std::string::npos) {
		escapedErrorLog.replace(pos, 1, "\\\"");
		pos += 2;
	}
	
	pos = 0;
	while ((pos = escapedErrorLog.find("\n", pos)) != std::string::npos) {
		escapedErrorLog.replace(pos, 1, "\\n");
		pos += 2;
	}

	std::stringstream ss;
	ss << "{";
	ss << "\"embeds\": [{";
	ss << "\"title\": \"Game Error Detected\",";
	ss << "\"color\": 16711680,";
	ss << "\"fields\": [";
	
	ss << "{";
	ss << "\"name\": \"Player\",";
	ss << "\"value\": \"" << (playerName ? playerName : "Unknown") << "\",";
	ss << "\"inline\": true";
	ss << "},";
	
	ss << "{";
	ss << "\"name\": \"Time\",";
	ss << "\"value\": \"" << timeBuffer << "\",";
	ss << "\"inline\": true";
	ss << "},";
	
	ss << "{";
	ss << "\"name\": \"Error Log\",";
	ss << "\"value\": \"```python\\n" << escapedErrorLog << "\\n```\"";
	ss << "}";
	
	ss << "]";
	ss << "}]}";

	return ss.str();
}

std::string CDiscordWebhook::UrlEncode(const std::string& input)
{
	std::ostringstream escaped;
	escaped.fill('0');
	escaped << std::hex;

	for (std::string::const_iterator i = input.begin(); i != input.end(); ++i)
	{
		char c = *i;
		if (isalnum(c) || c == '-' || c == '_' || c == '.' || c == '~')
		{
			escaped << c;
			continue;
		}

		escaped << '%' << std::setw(2) << int((unsigned char)c);
	}

	return escaped.str();
}

bool CDiscordWebhook::SendWebhookRequest(const char* jsonPayload)
{
	static DWORD s_lastRateLimitTime = 0;
	static DWORD s_rateLimitWaitTime = 0;
	
	DWORD currentTime = ELTimer_GetMSec();
	if (s_rateLimitWaitTime > 0 && currentTime - s_lastRateLimitTime < s_rateLimitWaitTime)
	{
		TraceError("CDiscordWebhook::SendWebhookRequest - Rate limited, waiting %d ms before retrying", 
				s_rateLimitWaitTime - (currentTime - s_lastRateLimitTime));
		return false;
	}
	
	HINTERNET hInternet = InternetOpenA("Metin2 Client", INTERNET_OPEN_TYPE_DIRECT, NULL, NULL, 0);
	if (!hInternet)
	{
		TraceError("CDiscordWebhook::SendWebhookRequest - InternetOpen failed with error %d", GetLastError());
		return false;
	}

	std::string url = m_strWebhookUrl;
	std::string host, path;
	
	if (url.find("https://") == 0)
	{
		url = url.substr(8);
	}
	else if (url.find("http://") == 0)
	{
		url = url.substr(7);
	}
	
	size_t slashPos = url.find('/');
	if (slashPos != std::string::npos)
	{
		host = url.substr(0, slashPos);
		path = url.substr(slashPos);
	}
	else
	{
		host = url;
		path = "/";
	}

	HINTERNET hConnect = InternetConnectA(hInternet, host.c_str(), INTERNET_DEFAULT_HTTPS_PORT, NULL, NULL, INTERNET_SERVICE_HTTP, 0, 0);
	if (!hConnect)
	{
		TraceError("CDiscordWebhook::SendWebhookRequest - InternetConnect failed with error %d", GetLastError());
		InternetCloseHandle(hInternet);
		return false;
	}

	HINTERNET hRequest = HttpOpenRequestA(hConnect, "POST", path.c_str(), NULL, NULL, NULL, INTERNET_FLAG_SECURE | INTERNET_FLAG_RELOAD, 0);
	if (!hRequest)
	{
		TraceError("CDiscordWebhook::SendWebhookRequest - HttpOpenRequest failed with error %d", GetLastError());
		InternetCloseHandle(hConnect);
		InternetCloseHandle(hInternet);
		return false;
	}

	const char* headers = "Content-Type: application/json\r\n";
	HttpAddRequestHeadersA(hRequest, headers, -1, HTTP_ADDREQ_FLAG_ADD);

	BOOL bResult = HttpSendRequestA(hRequest, NULL, 0, (LPVOID)jsonPayload, strlen(jsonPayload));
	if (!bResult)
	{
		TraceError("CDiscordWebhook::SendWebhookRequest - HttpSendRequest failed with error %d", GetLastError());
		InternetCloseHandle(hRequest);
		InternetCloseHandle(hConnect);
		InternetCloseHandle(hInternet);
		return false;
	}

	DWORD statusCode = 0;
	DWORD statusCodeSize = sizeof(statusCode);
	HttpQueryInfoA(hRequest, HTTP_QUERY_STATUS_CODE | HTTP_QUERY_FLAG_NUMBER, &statusCode, &statusCodeSize, NULL);

	if (statusCode == 429)
	{
		char retryAfter[32] = {0};
		DWORD retryAfterSize = sizeof(retryAfter);
		if (HttpQueryInfoA(hRequest, HTTP_QUERY_RETRY_AFTER, retryAfter, &retryAfterSize, NULL))
		{
			s_rateLimitWaitTime = atoi(retryAfter) * 1000;
		}
		else
		{
			s_rateLimitWaitTime = 5000;
		}
		
		s_lastRateLimitTime = currentTime;
		
		TraceError("CDiscordWebhook::SendWebhookRequest - Rate limited (429), waiting %d ms before retrying", 
				s_rateLimitWaitTime);
		
		InternetCloseHandle(hRequest);
		InternetCloseHandle(hConnect);
		InternetCloseHandle(hInternet);
		return false;
	}
	else if (statusCode < 200 || statusCode >= 300)
	{
		TraceError("CDiscordWebhook::SendWebhookRequest - HTTP request failed with status code %d", statusCode);
		InternetCloseHandle(hRequest);
		InternetCloseHandle(hConnect);
		InternetCloseHandle(hInternet);
		return false;
	}

	s_rateLimitWaitTime = 0;

	InternetCloseHandle(hRequest);
	InternetCloseHandle(hConnect);
	InternetCloseHandle(hInternet);

	Tracef("CDiscordWebhook::SendWebhookRequest - Successfully sent webhook request");
	return true;
} 