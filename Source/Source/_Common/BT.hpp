#pragma once
#include <string>

#ifdef __Bugtrap
#include "../../Library/BugTrap/BugTrap.h"
#pragma comment(lib,"BugTrap.lib")

namespace BugTrap
{
	constexpr const char* DefaultEmail = "YourEmail@gmail.com";
	constexpr unsigned long DefaultServerFlags = BTF_DETAILEDMODE;
	constexpr unsigned long DefaultClientFlags = /*BTF_LISTPROCESSES | BTF_SCREENCAPTURE |*/ BTF_DETAILEDMODE | BTF_DESCRIBEERROR | BTF_ATTACHREPORT;
	constexpr const char* DefaultServerIp = NEUZ_IPSET;//"127.0.0.1"; // Where the servers will drop dump files.
	constexpr const char* DefaultClientIp = NEUZ_IPSET;//"127.0.0.1"; // where the users' will try to upload their files from neuz.
	constexpr short DefaultServerPort = 9999;
	constexpr short DefaultClientPort = 9999;
	constexpr BUGTRAP_ACTIVITY DefaultServerAType = BTA_SENDREPORT;
	constexpr BUGTRAP_ACTIVITY DefaultClientAType = BTA_SHOWUI;

	struct BT_INFO
	{
		std::string applicationName;
		std::string supportEmail;
		std::string supportIp;
		short portId{};
		unsigned long flags{};
		unsigned long activityType{};
	};

	static BT_INFO btInfo;
	static void SetupFromInfo()
	{
		BT_InstallSehFilter();
		BT_SetAppName(btInfo.applicationName.c_str());
		BT_SetSupportEMail(btInfo.supportEmail.c_str());
		BT_SetFlags(btInfo.flags);
		BT_SetSupportServer(btInfo.supportIp.c_str(), btInfo.portId);
		BT_SetActivityType(static_cast<BUGTRAP_ACTIVITY>(btInfo.activityType));
	}
	static void SetupExceptionHandler(std::string&& serverName, const bool isServer = true)
	{
		//if (isServer) // currently disable?
			//return;

		BT_InstallSehFilter();
		BT_SetAppName(serverName.c_str());
		BT_SetSupportEMail(DefaultEmail);
		BT_SetFlags(isServer ? DefaultServerFlags : DefaultClientFlags);
		BT_SetSupportServer(isServer ? DefaultServerIp : DefaultClientIp, isServer ? DefaultServerPort : DefaultClientPort);
		BT_SetActivityType(isServer ? DefaultServerAType : DefaultClientAType);
	}
	static void Uninstall()
	{
		BT_UninstallSehFilter();
	}
	
	enum class Server : unsigned char {
		Local, Test, Main
	};
	
	static void SwapSupportServer(Server&& srv)
	{
		switch (srv)
		{
			case Server::Local:
				BT_SetSupportServer("127.0.0.7", DefaultClientPort);
				break;
			case Server::Main:
				BT_SetSupportServer(NEUZ_IPSET, DefaultClientPort);
				break;
			case Server::Test:
				BT_SetSupportServer(NEUZ_TEST_IPSET, DefaultClientPort);
				break;
		}
	}
}

#endif
