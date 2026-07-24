#pragma once
#ifdef __StayConnected
struct connectionBonus
{
	float fExpBonus;
	float fPieceBonus;
	float fPenyaBonus;
	unsigned long required;
	unsigned long nextRequired;

	connectionBonus()
	{
		fExpBonus = 0.0f;
		fPieceBonus = 0.0f;
		fPenyaBonus = 0.0f;
		required = 0;
		nextRequired = -1;
	}
	explicit connectionBonus(const unsigned long next)
	{
		fExpBonus = 0.0f;
		fPieceBonus = 0.0f;
		fPenyaBonus = 0.0f;
		required = 0;
		nextRequired = next;
	}
};

enum connectionBonuses {
	fExp, fDropItem, fPenya
};

class stayConnectedPlayer
{
	unsigned long connectionTime;
	unsigned long disconnectTime;
#ifdef __WORLDSERVER
	friend class stayConnectedHandler;
	unsigned long playTimePosition;
	connectionBonus* playTimeBonus;
#endif
#ifdef __CLIENT
	connectionBonus playTimeBonus;
	connectionBonus onlineBonus;
	unsigned long onlineCount;
#endif

public:
	stayConnectedPlayer();
	explicit stayConnectedPlayer(unsigned long time);
	~stayConnectedPlayer() {};

	unsigned long getDisconnectTime() const { return disconnectTime; }
	unsigned long getConnectionTime() const { return connectionTime; }
	void setConnectionTime(const unsigned long set) { connectionTime = set; }
#ifdef __WORLDSERVER
	unsigned long getPlayTimePosition() const { return playTimePosition; }
	void setPlayTimePosition(const unsigned long set) { playTimePosition = set; }
	connectionBonus* getPPlayTimeBonus() const { return playTimeBonus; }
	connectionBonus getPlayTimeBonus() const { return *playTimeBonus; }
	bool isRemove() const { return disconnectTime != 0 ? disconnectTime + MIN(5) < g_tmCurrent : false; }
	bool hasDCTime() const { return disconnectTime != 0; }
	void setDCTime(const unsigned long time) { disconnectTime = time; }
#endif

#ifdef __CLIENT
	static stayConnectedPlayer* getInstance();
	void setOnlineCount(const unsigned long count) { onlineCount = count; }
	unsigned long getOnlineCount() const { return onlineCount; }
	void setplayTimeBonus(const connectionBonus& bonus) { playTimeBonus = bonus; }
	void setonlineBonus(const connectionBonus& bonus) { onlineBonus = bonus; }
	connectionBonus getPlayTimeBonus() const { return playTimeBonus; }
	connectionBonus getOnlineBonus() const { return onlineBonus; }
#endif
};


#ifdef __WORLDSERVER
class stayConnectedHandler
{
	std::map<unsigned long, stayConnectedPlayer> playerList;
	std::vector<connectionBonus> playTimeList;
	std::vector<connectionBonus> connectionList;

	long onlinePosition;
	connectionBonus* currentOnlineBonus;

public:
	stayConnectedHandler();
	~stayConnectedHandler();
	static stayConnectedHandler* getInstance();

	stayConnectedPlayer* getPlayer(const unsigned long id);
	stayConnectedPlayer* getPlayerAt(const unsigned long id);
	stayConnectedPlayer* createStayConnectedPlayer(unsigned long id);

	connectionBonus* getCurrentOnlineBonusP() const { return currentOnlineBonus; }
	connectionBonus getCurrentOnlineBonus() const { return *currentOnlineBonus; }

	bool loadLuaFile();
	bool processOnlineCount(const unsigned long count);
	void processTimerUpdate();
	void disconnectUser(unsigned long id);
	void resetPlaytimeBonus();
	void resetOnlineBonus(const unsigned long count);
	float getBonus(const unsigned long playerId, const connectionBonuses& bType = connectionBonuses::fExp);
};
#endif
#endif