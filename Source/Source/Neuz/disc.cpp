#include "StdAfx.h"
#include "disc.h"
#include "Continent.h"

#ifdef __DISCORD_RPC
namespace Kia::Discord
{
	disc::disc() : CheckTimer(0), hb(0), started(time(nullptr)), hasChangedActivity(false)
	{
		createCore();
	}

	bool disc::createCore()
	{
		discord::Core* core{};
		switch (const discord::Result result = discord::Core::Create(CLIENT_ID, DiscordCreateFlags_NoRequireDiscord, &core); result)
		{
			case discord::Result::InvalidPermissions:
			case discord::Result::NotInstalled:
			case discord::Result::NotFound:
				CheckTimer = time(nullptr) + CheckDiscordInstalled;
				return false;
			case discord::Result::InternalError:
			case discord::Result::NotRunning:
				CheckTimer = time(nullptr) + CheckDiscordOpen;
				return false;
			case discord::Result::Ok:
				state.core.reset(core);
				if (state.core)
				{
					state.core->UserManager().OnCurrentUserUpdate.Connect([this]()
						{
							if (const discord::Result res = state.core->UserManager().GetCurrentUser(&state.currentUser); res != discord::Result::Ok)
								Error("Failed getting user %d", static_cast<unsigned int>(res));
						});


					mainActivity.SetType(discord::ActivityType::Playing);
					mainActivity.SetApplicationId(CLIENT_ID);
					mainActivity.SetDetails(defaultCharacterString);
					mainActivity.SetState(defaultLocationString);
					mainActivity.GetAssets().SetSmallImage(defaultDiscordIconSmall);
					mainActivity.GetAssets().SetLargeImage(defaultDiscordIconBig);
					hasChangedActivity = true;

					state.core->RunCallbacks();
					hb = time(nullptr) + HeartBeatTimer;
					CheckTimer = 0;
					return true;
				}
				return false;
			default:
				return false;
		}
	}
	
	void disc::heartbeat()
	{
		const time_t currentTime = time(nullptr);
		if (CheckTimer != 0 && currentTime > CheckTimer)
		{
			createCore();
			return;
		}

		if (hb > currentTime)
		{
			if (state.core == nullptr) 
			{
				CheckTimer = currentTime + CheckDiscordOpen;
				return;
			}
			hb = currentTime + HeartBeatTimer;
			if (hasChangedActivity)
				updateActivity();

			switch (state.core->RunCallbacks())
			{
				case discord::Result::InternalError:
				case discord::Result::NotRunning:
					CheckTimer = currentTime + CheckDiscordOpen;
					break;
				case discord::Result::InvalidPermissions:
				case discord::Result::NotInstalled:
				case discord::Result::NotFound:
					CheckTimer = currentTime + CheckDiscordInstalled;
					break;
				default:
					break;
			}
		}
	}

	void disc::updateCharacterName()
	{
		if (g_pPlayer && g_Option.discShowCharacter)
		{
			std::string tempstr = g_pPlayer->GetName();
			tempstr += "  |  ";
			tempstr += std::to_string(g_pPlayer->m_nLevel);
			switch (g_pPlayer->GetLegendChar())
			{
				case LEGEND_CLASS_MASTER: tempstr += "-M"; break;
				case LEGEND_CLASS_HERO: tempstr += "-H"; break;
				case LEGEND_CLASS_LEGENDHERO: tempstr += "-H"; break;
				case LEGEND_CLASS_NORMAL: default:  break;
			}
			mainActivity.SetDetails(tempstr.c_str());

			std::string classImage = "job";
			switch (g_pPlayer->m_nJob)
			{
				case JOB_VAGRANT: classImage += "vagrant"; break;
				case JOB_MERCENARY: classImage += "mercenary"; break;
				case JOB_ACROBAT: classImage += "acrobat"; break;
				case JOB_MAGICIAN: classImage += "magician"; break;
				case JOB_ASSIST: classImage += "assist"; break;
				case JOB_KNIGHT: classImage += "knight"; break;
				case JOB_BLADE: classImage += "blade"; break;
				case JOB_JESTER: classImage += "jester"; break;
				case JOB_RANGER: classImage += "ranger"; break;
				case JOB_RINGMASTER: classImage += "ringmaster"; break;
				case JOB_BILLPOSTER: classImage += "billposter"; break;
				case JOB_PSYCHIKEEPER: classImage += "psychikeeper"; break;
				case JOB_ELEMENTOR: classImage += "elementor"; break;
				case JOB_KNIGHT_MASTER: classImage += "knightmaster"; break;
				case JOB_BLADE_MASTER: classImage += "blademaster"; break;
				case JOB_JESTER_MASTER: classImage += "jestermaster"; break;
				case JOB_RANGER_MASTER: classImage += "rangermaster"; break;
				case JOB_RINGMASTER_MASTER: classImage += "ringmastermaster"; break;
				case JOB_BILLPOSTER_MASTER: classImage += "billpostermaster"; break;
				case JOB_PSYCHIKEEPER_MASTER: classImage += "psychikeepermaster"; break;
				case JOB_ELEMENTOR_MASTER: classImage += "elementormaster"; break;
				case JOB_KNIGHT_HERO: classImage += "knighthero"; break;
				case JOB_BLADE_HERO: classImage += "bladehero"; break;
				case JOB_JESTER_HERO: classImage += "jesterhero"; break;
				case JOB_RANGER_HERO: classImage += "rangerhero"; break;
				case JOB_RINGMASTER_HERO: classImage += "ringmasterhero"; break;
				case JOB_BILLPOSTER_HERO: classImage += "billposterhero"; break;
				case JOB_PSYCHIKEEPER_HERO: classImage += "psychikeeperhero"; break;
				case JOB_ELEMENTOR_HERO: classImage += "elementorhero"; break;
				case JOB_LORDTEMPLER_HERO: classImage += "lordtemplerhero"; break;
				case JOB_STORMBLADE_HERO: classImage += "stormbladehero"; break;
				case JOB_WINDLURKER_HERO: classImage += "windlurkerhero"; break;
				case JOB_CRACKSHOOTER_HERO: classImage += "crackshooterhero"; break;
				case JOB_FLORIST_HERO: classImage += "floristhero"; break;
				case JOB_FORCEMASTER_HERO: classImage += "forcemasterhero"; break;
				case JOB_MENTALIST_HERO: classImage += "mentalisthero"; break;
				case JOB_ELEMENTORLORD_HERO: classImage += "elementorlordhero"; break;
				default: classImage += "npc"; break;
			}
			mainActivity.GetAssets().SetSmallImage(classImage.c_str());
		}
		else
		{
			mainActivity.SetDetails(defaultCharacterString);
			mainActivity.GetAssets().SetSmallImage(defaultDiscordIconSmall);
		}

		hasChangedActivity = true;
	}

	void disc::showTimer(const bool opt)
	{
		if (opt)
			mainActivity.GetTimestamps().SetStart(started);
		else
			mainActivity.GetTimestamps().SetStart(0);
		hasChangedActivity = true;
	}

	std::string disc::getDiscordMapString(const unsigned long id)
	{
		switch (id)
		{
			case CONT_FLARIS: return "world_flaris";
			case CONT_SAINTMORNING: return "world_saint";
			case CONT_RICIS: return "world_ricis";
			case CONT_ESTIA: return "world_harmonin";
			case CONT_DARKON12: return "world_darkon12";
			case CONT_DARKON3: return "world_darkon3";
			case CONT_HARMONIN: return "world_estia";
			case CONT_KAILLUN: return "world_kaillun";
			case CONT_BAHARA: return "world_bahara";
			case TOWN_SAINCITY: return "town_saincity";
			case TOWN_DARKEN: return "town_darken";
			case TOWN_ELIUN: return "town_elliun";
			case TOWN_FLARINENOSPLE: return "town_flarine";
			case CASHAREA_ASRIA: return "world_Azria";
			case CASHAREA_CORALICELAND: return "maploading_cisland";
			case CASHAREA_RARTESIA: return "world_Rartesia";
			case CASHAREA_DARKRARTESIA: return "world_darkRartesia";
			case DUNGEON_WdHeaven01: return "dungeon_wdheaven01";
			case DUNGEON_WdHeaven02: return "dungeon_wdheaven02";
			case DUNGEON_WdHeaven03: return "dungeon_wdheaven03";
			case DUNGEON_WdHeaven04: return "dungeon_wdheaven04";
			case DUNGEON_WdHeaven05: return "dungeon_wdheaven05";
			case DUNGEON_OMINOUS02: case DUNGEON_OMINOUS01: return "maploading_ominous";
			case DUNGEON_DREADFULCAVE: return "maploading_dreadfulcave";
			case DUNGEON_RUSTIA_2: case DUNGEON_RUSTIA_1: return "maploading_rustia";
			case DUNGEON_BEHEMOTH: return "maploading_behemoth";
			case DUNGEON_KALGAS: return "maploading_kalgas";
			case DUNGEON_UPRESIA_1: case DUNGEON_UPRESIA: return "dungeon_upresia";
			case DUNGEON_HERNEOS_1: case DUNGEON_HERNEOS: return "dungeon_herneos";
			case DUNGEON_SANPRES_1: case DUNGEON_SANPRES: return "maploading_flyship";
			case DUNGEON_MASDUNGEON: return "dungeon_Masdungeon";
			case DUNGEON_DEKANES: return "dungeon_dekanes";
			case DUNGEON_VOLCANE: return "dungeon_volcane";
			case DUNGEON_IBLESS: return "maploading_ibless";
			case DUNGEON_ContaminatedTrails: return "maploading_risiscontamin";
			case AREA_ARENA: return "maploading_arena";
			case AREA_GUIDLWAR: return "maploading_guildwar";
			case CONT_NODATA: default:
				return "world_flyff";
		}
	}


	void disc::setLocationString(const std::string_view name, const unsigned long id)
	{
		if (id == 0)
		{
			mainActivity.SetState(defaultLocationString);
			mainActivity.GetAssets().SetLargeImage(defaultDiscordIconBig);
			return;
		}

		const unsigned char locationMCD = CContinent::GetInstance()->getWorld();
		if (name.empty())
			currentLocation = CContinent::getLocationString(locationMCD);
		else
			currentLocation = name;

		currentLocationImage = getDiscordMapString(locationMCD);
		toggleEnableLocation();
	}

	void disc::toggleEnableLocation()
	{
		if (g_Option.discShowLocation)
		{
			mainActivity.SetState(currentLocation.c_str());
			mainActivity.GetAssets().SetLargeImage(currentLocationImage.c_str());
		}
		else
		{
			mainActivity.SetState(defaultLocationString);
			mainActivity.GetAssets().SetLargeImage(defaultDiscordIconBig);
		}
		hasChangedActivity = true;
	}

	void disc::updateActivity()
	{
		if (CheckTimer == 0)
		{
			state.core->ActivityManager().UpdateActivity(mainActivity, [](discord::Result result) {
				if (result != discord::Result::Ok)
				{
					Error("discord result bad activitiy or sumthing uwu %d", static_cast<int>(result));
				}
				});
			hasChangedActivity = false;
		}
	}

}
#endif