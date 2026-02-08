#pragma once

void SendDiscordErrorLog(const char* errorMsg);

void InitializeDiscordErrorLogger();

extern class CDiscordWebhook g_DiscordWebhook; 