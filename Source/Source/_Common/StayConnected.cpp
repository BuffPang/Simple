#include "stdafx.h"
#ifdef __StayConnected

#include "StayConnected.h"
#ifdef __WORLDSERVER
#include "User.h"
extern CUserMng g_UserMng;
#endif

stayConnectedPlayer::stayConnectedPlayer() : connectionTime(g_tmCurrent), disconnectTime(0)
#ifdef __CLIENT
, onlineCount(0)
#endif
#ifdef __WORLDSERVER
, playTimePosition(0), playTimeBonus(nullptr)
#endif
{
}

stayConnectedPlayer::stayConnectedPlayer(const unsigned long time) : connectionTime(time), disconnectTime(0)
#ifdef __CLIENT
, onlineCount(0)
#endif
#ifdef __WORLDSERVER
, playTimePosition(0), playTimeBonus(nullptr)
#endif
{
}

#ifdef __CLIENT
stayConnectedPlayer* stayConnectedPlayer::getInstance()
{
	static stayConnectedPlayer playerConnected;
	return &playerConnected;
}
#endif

#ifdef __WORLDSERVER
stayConnectedHandler::stayConnectedHandler() : onlinePosition(0), currentOnlineBonus(nullptr)
{
	loadLuaFile();
}

stayConnectedHandler::~stayConnectedHandler()
{
}

stayConnectedHandler* stayConnectedHandler::getInstance()
{
	static stayConnectedHandler singletonClass;
	return &singletonClass;
}

bool stayConnectedHandler::loadLuaFile()
{
	playTimeList.clear();
	connectionList.clear();

	connectionBonus bn = connectionBonus();
	playTimeList.push_back(bn);
	connectionList.push_back(bn);

	CLuaBase lua;
	if (lua.RunScript("StayConnected.lua") != 0)
	{
		Error("Stay Connected not loaded.");
		currentOnlineBonus = &connectionList[0];
		return false;
	}

	lua.GetGloabal("tStayCon");
	lua.PushNil();
	while (lua.TableLoop(-2))
	{
		bn.required = static_cast<unsigned long>(lua.GetFieldToNumber(-1, "nCount"));
		bn.fExpBonus = static_cast<float>(lua.GetFieldToNumber(-1, "fExp"));
		bn.fPieceBonus = static_cast<float>(lua.GetFieldToNumber(-1, "fDropItem"));
		bn.fPenyaBonus = static_cast<float>(lua.GetFieldToNumber(-1, "fPenya"));
		playTimeList.push_back(bn);
		lua.Pop(1);
	}
	lua.Pop(0);
	std::sort(playTimeList.begin(), playTimeList.end(), [](const connectionBonus &a, const connectionBonus &b) { return b.required > a.required; });

	for (int i = 0; i + 1 < playTimeList.size(); ++i)
		playTimeList[i].nextRequired = playTimeList[i + 1].required;
	playTimeList[playTimeList.size() - 1].nextRequired = -1;


	lua.GetGloabal("tPlayerCount");
	lua.PushNil();
	while (lua.TableLoop(-2))
	{
		bn.required = static_cast<unsigned long>(lua.GetFieldToNumber(-1, "nCount"));
		bn.fExpBonus = static_cast<float>(lua.GetFieldToNumber(-1, "fExp"));
		bn.fPieceBonus = static_cast<float>(lua.GetFieldToNumber(-1, "fDropItem"));
		bn.fPenyaBonus = static_cast<float>(lua.GetFieldToNumber(-1, "fPenya"));
		connectionList.push_back(bn);
		lua.Pop(1);
	}
	lua.Pop(0);
	std::sort(connectionList.begin(), connectionList.end(), [](const connectionBonus &a, const connectionBonus &b) { return b.required > a.required; });

	for (int i = 0; i + 1 < connectionList.size(); ++i)
		connectionList[i].nextRequired = connectionList[i + 1].required;
	currentOnlineBonus = &connectionList[0];
	connectionList[playTimeList.size() - 1].nextRequired = -1;
	return true;
}

stayConnectedPlayer* stayConnectedHandler::getPlayer(const unsigned long id)
{
	std::map<unsigned long, stayConnectedPlayer>::iterator it = playerList.find(id);
	if (it != playerList.end())
		return &it->second;
	return nullptr;
}
stayConnectedPlayer* stayConnectedHandler::getPlayerAt(const unsigned long id)
{
	if (playerList.size() >= id)
		return nullptr;
	return &playerList.at(id);
}

void stayConnectedHandler::processTimerUpdate()
{
	for (std::map<unsigned long, stayConnectedPlayer>::iterator it = playerList.begin(); it != playerList.end();)
	{
		if (it->second.isRemove())
			it = playerList.erase(it);
		else
		{
			if (it->second.playTimePosition + 1 < playTimeList.size())
			{
				if (g_tmCurrent - it->second.connectionTime > playTimeList[it->second.playTimePosition + 1].required)
				{
					it->second.playTimeBonus = &playTimeList[++it->second.playTimePosition];
					if (!it->second.hasDCTime())
					{
						CUser* pUser = static_cast<CUser*>(prj.GetUserByID(it->first));
						if (IsValidObj(pUser))
							pUser->sendPlayTimeBonus(*it->second.playTimeBonus);
					}
				}
			}
			++it;
		}
	}
}

bool stayConnectedHandler::processOnlineCount(const unsigned long count)
{
	if (onlinePosition + 1 < connectionList.size())
	{
		if (count >= connectionList[onlinePosition + 1].required)
		{
			currentOnlineBonus = &connectionList[++onlinePosition];
			return true;
		}
	}
	if (onlinePosition > 0)
	{
		if (count < connectionList[onlinePosition].required)
		{
			currentOnlineBonus = &connectionList[--onlinePosition];
			return true;
		}
	}
	return false;
}

stayConnectedPlayer* stayConnectedHandler::createStayConnectedPlayer(const unsigned long id)
{
	const std::map<unsigned long, stayConnectedPlayer>::iterator it = playerList.find(id);
	if (it != playerList.end())
	{
		if (it->second.hasDCTime())
			it->second.setDCTime(0);
		return &it->second;
	}

	stayConnectedPlayer wew;
	std::pair<std::map<unsigned long, stayConnectedPlayer>::iterator, bool> temp = playerList.insert(std::map<unsigned long, stayConnectedPlayer>::value_type(id, wew));
	if (!temp.second)
		return nullptr;

	temp.first->second.playTimeBonus = &playTimeList[0];
	return &temp.first->second;
}

void stayConnectedHandler::disconnectUser(const unsigned long id)
{
	const std::map<unsigned long, stayConnectedPlayer>::iterator it = playerList.find(id);
	if (it != playerList.end())
		it->second.disconnectTime = g_tmCurrent;
}

void stayConnectedHandler::resetPlaytimeBonus()
{
	for (std::map<unsigned long, stayConnectedPlayer>::iterator it = playerList.begin(); it != playerList.end(); ++it)
	{
		int trash = 0;
		for (size_t i = 0; i < playTimeList.size(); ++i)
		{
			if (g_tmCurrent >= playTimeList[i].required + it->second.connectionTime)
				trash = i;
		}
		it->second.playTimePosition = trash;
		it->second.playTimeBonus = &playTimeList[trash];
	}
}

void stayConnectedHandler::resetOnlineBonus(const unsigned long count)
{
	int trash = 0;
	for (size_t i = 0; i < connectionList.size(); ++i)
	{
		if (count >= connectionList[i].required)
			trash = i;
	}
	onlinePosition = trash;
	currentOnlineBonus = &connectionList[onlinePosition];
}

float stayConnectedHandler::getBonus(const unsigned long playerId, const connectionBonuses& bType)
{
	stayConnectedPlayer* snPlayer = getPlayer(playerId);
	if (snPlayer)
	{
		connectionBonus* playerBonus = snPlayer->getPPlayTimeBonus();
		switch (bType)
		{
			case connectionBonuses::fExp: 
				return playerBonus->fExpBonus + currentOnlineBonus->fExpBonus;
			case connectionBonuses::fDropItem: 
				return playerBonus->fPieceBonus + currentOnlineBonus->fPieceBonus;
			case connectionBonuses::fPenya: 
				return playerBonus->fPenyaBonus + currentOnlineBonus->fPenyaBonus;
		}
	}
	return 0.0f;
}
#endif
#endif