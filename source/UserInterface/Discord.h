#pragma once
#include "StdAfx.h"
#include "PythonCharacterManager.h"
#include "PythonBackground.h"
#include "PythonPlayer.h"
#include "PythonGuild.h"

namespace Discord
{
	const auto DiscordClientID = "949299838917410896";

	using DCDATA = std::pair<std::string, std::string>;

	/*NAME*/
	DCDATA GetNameData()
	{
		/*Map Name*/
		auto WarpName = std::string(CPythonBackground::Instance().GetWarpMapName());

		//atlasinfo.txt
		static const std::map<std::string, std::string> DCmapname {
			{ "metin2_map_a1", "Piros Főváros" },
			{ "metin2_map_b1", "Sárga Főváros" },
			{ "metin2_map_c1", "Kék Főváros" },
			{ "T2_pvp_map", "PvP Pálya" },
			{ "metin2_map_n_desert_01", "Yongbi Sivatag" },
			{ "mushroom_dungeon", "Varázs Torony Barlang" },
			{ "bellator2_keyto_farmmap", "Ördög Föld" },
			{ "metin2_map_oxevent", "OX Pálya" },
			{ "plechito_halloween2020_map", "Elátkozott Birodalom" },
			{ "Tarion2_asura2_farm_palya", "Ősi Birodalom" },
			{ "metin2_laurin_map", "Orkok Földje" },
			{ "metin2_map_wedding_01", "Házassági Pálya" },
			{ "easter2020_dungeon", "Húsvéti Pálya" },
		};

		auto MapName 	= "Tartózkodás: " + (DCmapname.count(WarpName) ? DCmapname.at(WarpName) : WarpName);

		/*CH Name*/
		auto CHName = "Név: " + std::string(CPythonPlayer::Instance().GetName());
		std::string GuildName;
		if (CPythonGuild::Instance().GetGuildName(CPythonPlayer::Instance().GetGuildID(), &GuildName))
			CHName += " Céh: " + GuildName;

		return { MapName, CHName };
	}

	/*RACE*/
	DCDATA GetRaceData()
	{
		auto pInstance = CPythonCharacterManager::Instance().GetMainInstancePtr();
		if (!pInstance)
			return { "","" };

		auto RACENUM = pInstance->GetRace();

		/*Image*/
		auto RaceImage = "race_" + std::to_string(RACENUM);

		/*Name*/
		auto RaceName = "Harcos";
		switch (RACENUM)
		{
		case NRaceData::JOB_ASSASSIN:
		case NRaceData::JOB_ASSASSIN + 4:
			RaceName = "Nindzsa";
			break;
		case NRaceData::JOB_SURA:
		case NRaceData::JOB_SURA + 4:
			RaceName = "Sura";
			break;
		case NRaceData::JOB_SHAMAN:
		case NRaceData::JOB_SHAMAN + 4:
			RaceName = "Sámán";
			break;
		}
		return { RaceImage , RaceName };
	}

	/*EMPIRE*/
	DCDATA GetEmpireData()
	{
		auto pInstance = CPythonCharacterManager::Instance().GetMainInstancePtr();
		if (!pInstance)
			return { "","" };

		auto EmpireID = pInstance->GetEmpireID();

		/*Image*/
		auto EmpireImage = "empire_" + std::to_string(EmpireID);

		/*Name*/
		auto EmpireName = "Piros";
		switch (EmpireID)
		{
		case 2:
			EmpireName = "Sárga";
			break;
		case 3:
			EmpireName = "Kék";
		}
		return { EmpireImage, EmpireName};
	}
}