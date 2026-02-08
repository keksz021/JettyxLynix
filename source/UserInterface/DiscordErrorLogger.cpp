#include "StdAfx.h"
#include "DiscordWebhook.h"
#include "PythonPlayer.h"
#include "../EterBase/Debug.h"

extern CDiscordWebhook g_DiscordWebhook;

static std::string s_tracebackBuffer;
static bool s_isCollectingTraceback = false;
static DWORD s_lastSendTime = 0;
static const DWORD RATE_LIMIT_MS = 5000; // Send at most one message every 5 seconds

void SendDiscordErrorLog(const char* errorMsg)
{
	if (!g_DiscordWebhook.IsInitialized())
	{
		// Initialize it with the URL
		g_DiscordWebhook.Initialize("https://discord.com/api/webhooks/1351177386896523296/icNgnTzvfM0YWbCjP7eZsdyEeGCODnGIAryaNqWF5L6xLDb4qTA6nu-hxI1BL9GVDI9c");
	}

	DWORD currentTime = ELTimer_GetMSec();
	
	if (strstr(errorMsg, "Traceback (most recent call last):") != NULL)
	{

		if (s_isCollectingTraceback && !s_tracebackBuffer.empty())
		{

			if (currentTime - s_lastSendTime >= RATE_LIMIT_MS)
			{

				const char* playerName = "Unknown";
				try
				{
					if (&CPythonPlayer::Instance())
					{
						const char* name = CPythonPlayer::Instance().GetName();
						if (name && *name)
							playerName = name;
					}
				}
				catch (...)
				{
					playerName = "Unknown";
				}
				
				g_DiscordWebhook.SendErrorLog(playerName, s_tracebackBuffer.c_str());
				s_lastSendTime = currentTime;
			}
		}
		
		s_tracebackBuffer = errorMsg;
		s_isCollectingTraceback = true;
		return;
	}
	
	if (!s_isCollectingTraceback)
	{
		if (strstr(errorMsg, "Error") != NULL || 
			strstr(errorMsg, "Exception") != NULL ||
			strstr(errorMsg, "File ") != NULL)
		{
			s_tracebackBuffer = "Traceback (most recent call last):\n";
			s_tracebackBuffer += errorMsg;
			s_isCollectingTraceback = true;
			return;
		}
		else
		{
			return;
		}
	}
	
	if (!s_tracebackBuffer.empty() && s_tracebackBuffer[s_tracebackBuffer.length()-1] != '\n')
		s_tracebackBuffer += "\n";
	s_tracebackBuffer += errorMsg;
	
	bool isEndOfTraceback = 
		(strstr(errorMsg, "SyntaxError") != NULL) || 
		(strstr(errorMsg, "NameError") != NULL) || 
		(strstr(errorMsg, "TypeError") != NULL) || 
		(strstr(errorMsg, "ValueError") != NULL) ||
		(strstr(errorMsg, "AttributeError") != NULL) ||
		(strstr(errorMsg, "ImportError") != NULL) ||
		(strstr(errorMsg, "IndexError") != NULL) ||
		(strstr(errorMsg, "KeyError") != NULL) ||
		(strstr(errorMsg, "ZeroDivisionError") != NULL) ||
		(strstr(errorMsg, "RuntimeError") != NULL) ||
		(strstr(errorMsg, "OSError") != NULL) ||
		(strstr(errorMsg, "IOError") != NULL) ||
		(strstr(errorMsg, "invalid syntax") != NULL);
	
	if (isEndOfTraceback && !s_tracebackBuffer.empty())
	{
		if (currentTime - s_lastSendTime >= RATE_LIMIT_MS)
		{
			const char* playerName = "Unknown";
			try
			{
				if (&CPythonPlayer::Instance())
				{
					const char* name = CPythonPlayer::Instance().GetName();
					if (name && *name)
						playerName = name;
				}
			}
			catch (...)
			{
				playerName = "Unknown";
			}
			
			g_DiscordWebhook.SendErrorLog(playerName, s_tracebackBuffer.c_str());
			
			s_tracebackBuffer.clear();
			s_isCollectingTraceback = false;
			s_lastSendTime = currentTime;
		}
	}
	
	// If the buffer gets too large, send it anyway
	if (s_tracebackBuffer.length() > 1500)
	{
		if (currentTime - s_lastSendTime >= RATE_LIMIT_MS)
		{
			const char* playerName = "Unknown";
			try
			{
				if (&CPythonPlayer::Instance())
				{
					const char* name = CPythonPlayer::Instance().GetName();
					if (name && *name)
						playerName = name;
				}
			}
			catch (...)
			{
				playerName = "Unknown";
			}
			

			g_DiscordWebhook.SendErrorLog(playerName, s_tracebackBuffer.c_str());
			
			s_tracebackBuffer.clear();
			s_isCollectingTraceback = false;
			s_lastSendTime = currentTime;
		}
	}
}

void InitializeDiscordErrorLogger()
{
	g_DiscordWebhook.Initialize("https://discord.com/api/webhooks/1351177386896523296/icNgnTzvfM0YWbCjP7eZsdyEeGCODnGIAryaNqWF5L6xLDb4qTA6nu-hxI1BL9GVDI9c");
	
	s_tracebackBuffer.clear();
	s_isCollectingTraceback = false;
	s_lastSendTime = 0;
} 