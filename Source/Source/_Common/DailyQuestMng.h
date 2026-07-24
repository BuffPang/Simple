#pragma once
#ifdef __DAILY_QUEST
class CDailyQuestMng
{
public:
	struct DailyQuestProp
	{
		DWORD	dwId;
		CString stName;
		CString stDesc;
		DWORD dwTask;
		DWORD dwRequirement;
		DWORD dwRequirementAmount;
		DWORD dwRewardId;
		DWORD dwRewardAmount;
		BYTE byRewardFlag;

		DailyQuestProp()
		{
			dwId = 0;
			stName.Empty();
			stDesc.Empty();

			dwTask =
				dwRequirement =
				dwRequirementAmount =
				dwRewardId =
				dwRewardAmount =
				byRewardFlag = 0;
		}
	};

private:
	int m_nResetHour;
	int m_nResetMin;
	int	m_nQuestAmount;
	int m_nQuestPremiumAdd;
	map<DWORD, DailyQuestProp> m_mapDailyQuestProp;

public:
	CDailyQuestMng();
	~CDailyQuestMng();
	static	CDailyQuestMng* GetInstance(void);
	bool LoadScript(LPCTSTR lpszFileName);

#ifdef __WORLDSERVER
	void Process();
	void ChooseQuest(CUser* pUser, const CTime timeReset, const bool bReset);
	bool AddQuestNum(CUser* pUser, const DWORD dwType, const DWORD dwReq = NULL_ID, const __int64 iNum = 1) const;
	void ClaimItem(CUser* pUser, const DailyQuestProp* pQuestProp) const;
#endif

	const DailyQuestProp* GetDailyQuest(const DWORD dwId) const;
};
#endif