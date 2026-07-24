#pragma once
#include "Discord/discord.h"
#include <memory>
//#define CLIENT_ID 1074843443228053564

// https://github.com/Kiasti/FlyFFEdits/blob/main/Discord/discordImplemntation.md
// Private Implementation

namespace Kia::Discord
{
	constexpr long long CLIENT_ID = 1088079195827081278;
	constexpr char defaultLocationString[] = "https://simpleflyff.com";
	constexpr char defaultCharacterString[] = "";
	constexpr char defaultDiscordIconBig[] = "main";
	constexpr char defaultDiscordIconSmall[] = "jobnpc";
	constexpr time_t HeartBeatTimer = 1000 * 15;				// 15 seconds
	constexpr time_t CheckDiscordOpen = 1000 * 60;				// 60 seconds
	constexpr time_t CheckDiscordInstalled = 1000 * 60 * 10;	// 10 mins

	struct DiscordState
	{
		discord::User currentUser;
		std::unique_ptr<discord::Core> core;
	};

	struct discordFriend
	{
		std::string userStr;
		long long userid;
	};
	class disc
	{
		DiscordState state{};

		time_t CheckTimer;
		time_t hb;
		const time_t started;

		discord::Activity mainActivity{};
		std::string currentLocation;
		std::string currentLocationImage;
		bool hasChangedActivity;


		public:
			disc();
			~disc() = default;
			disc(disc&&) = delete;
			disc(const disc&) = delete;
			disc& operator=(const disc&) = delete;
			disc& operator=(disc&&) = delete;

			bool createCore();
			void updateActivity();
			void heartbeat();

			void showTimer(bool opt = false);
			void updateCharacterName();
			void toggleEnableLocation();
			void setLocationString(std::string_view name, unsigned long id = 0);
			static std::string getDiscordMapString(unsigned long id);

			void UpdatePartyInfo();

	};
}