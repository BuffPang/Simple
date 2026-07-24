#include "StdAfx.h"
#include "DailyQuestMng.h"
#include "defineQuestTask.h"

#ifdef __DAILY_QUEST
#ifdef __WORLDSERVER
#include "User.h"
extern CUserMng				g_UserMng;
#include "DPDatabaseClient.h"
extern CDPDatabaseClient	g_dpDBClient;
#endif

CDailyQuestMng* CDailyQuestMng::GetInstance()
{
	static CDailyQuestMng s;
	return &s;
}

CDailyQuestMng::CDailyQuestMng() : m_nResetHour(0), m_nResetMin(0), m_nQuestAmount(0), m_nQuestPremiumAdd(0)
{
}
CDailyQuestMng::~CDailyQuestMng() = default;

bool CDailyQuestMng::LoadScript(const char* lpszFileName)
{
	CScript scanner;
	if (scanner.Load(lpszFileName, FALSE) == FALSE)
	{
		Error("%s File %s not found", __FUNCTION__, lpszFileName);
		return FALSE;
	}

	scanner.GetToken();
	while (scanner.tok != FINISHED)
	{
#ifdef __WORLDSERVER
		if (scanner.Token == "Settings")
		{
			scanner.GetToken(); // {
			scanner.GetToken();
			while (*scanner.token != '}')
			{
				if (scanner.Token == "ResetTime")
				{
					m_nResetHour = scanner.GetNumber();
					m_nResetMin = scanner.GetNumber();
				}
				else if (scanner.Token == "QuestAmount")
				{
					m_nQuestAmount = scanner.GetNumber();
				}
				else if (scanner.Token == "QuestPremiumAdd")
				{
					m_nQuestPremiumAdd = scanner.GetNumber();
				}
				scanner.GetToken();
			}
		}
		else
#endif
			if (scanner.Token == "DailyQuests")
			{
				scanner.GetToken(); // {
				scanner.GetToken();
				while (*scanner.token != '}')
				{
					DailyQuestProp daily;
					daily.dwId = atoi(scanner.Token);

					scanner.GetToken(); // {
					scanner.GetToken();

					while (*scanner.token != '}')
					{
						if (scanner.Token == "Name")
						{
							scanner.GetToken();
							daily.stName = scanner.Token;
						}
						else if (scanner.Token == "Desc")
						{
							scanner.GetToken();
							daily.stDesc = scanner.Token;
						}
						else if (scanner.Token == "Task")
						{
							daily.dwTask = scanner.GetNumber();
						}
						else if (scanner.Token == "Requirement")
						{
							daily.dwRequirement = scanner.GetNumber();
						}
						else if (scanner.Token == "RequirementAmount")
						{
							daily.dwRequirementAmount = scanner.GetNumber();
						}
						else if (scanner.Token == "RewardId")
						{
							daily.dwRewardId = scanner.GetNumber();
						}
						else if (scanner.Token == "RewardAmount")
						{
							daily.dwRewardAmount = scanner.GetNumber();
						}
						else if (scanner.Token == "RewardFlag")
						{
							daily.byRewardFlag = static_cast<BYTE>(scanner.GetNumber());
						}
						scanner.GetToken();
					}

					m_mapDailyQuestProp.insert({ daily.dwId, daily });

					scanner.GetToken();
				}
			}
		scanner.GetToken();
	}
	return TRUE;
}

const CDailyQuestMng::DailyQuestProp* CDailyQuestMng::GetDailyQuest(const DWORD dwId) const
{
	const auto iter = m_mapDailyQuestProp.find(dwId);
	if (iter != m_mapDailyQuestProp.end())
		return &iter->second;
	return nullptr;
}

#ifdef __WORLDSERVER
void CDailyQuestMng::Process()
{
	if (!m_mapDailyQuestProp.size())
		return;

	CTime time = CTime::GetCurrentTime();
	CTime timeNextReset(time.GetYear(), time.GetMonth(), time.GetDay(), m_nResetHour, m_nResetMin, 0);
	CTime timeLastReset(timeNextReset);

	if (time.GetTime() > timeNextReset.GetTime())
		timeNextReset += CTimeSpan(1, 0, 0, 0);

	if (time.GetTime() < timeLastReset.GetTime())
		timeLastReset -= CTimeSpan(1, 0, 0, 0);

	const map<DWORD, CUser*>& mapUsers = g_UserMng.GetUsersMapRef();
	for (const auto& [fst, snd] : mapUsers)
	{
		if (IsInvalidObj(snd))
			continue;

		const CTime playerTime = CTime(snd->m_DailyQuest.tTime);
		const bool bReset = time > playerTime;

		const int nAmount = snd->m_DailyQuest.nQuestAmount;
		int nLimit = m_nQuestAmount;

#ifdef __PREMIUM
		if (pUser->IsPremium())
			nLimit += m_nQuestPremiumAdd;
#endif

		if (!bReset && nAmount >= nLimit)
			continue;

		if (snd->m_DailyQuest.dwId == 0 || time > playerTime || snd->m_DailyQuest.bClaimed )
			ChooseQuest(snd, timeNextReset, bReset);
	}
}

void CDailyQuestMng::ChooseQuest(CUser* pUser, const CTime timeReset, const bool bReset)
{
	auto quest = m_mapDailyQuestProp.begin();
	std::advance(quest, xRandom(m_mapDailyQuestProp.size()));

	if (pUser->m_DailyQuest.dwId == quest->first)
		return;

	const DAILYQUEST daily { quest->first, 0, false, timeReset.GetTime(), bReset ? 1 : pUser->m_DailyQuest.nQuestAmount + 1};
	pUser->m_DailyQuest = daily;
	pUser->SendDailyQuest(true);

	if (pUser->GetWorld())
		g_dpDBClient.SavePlayer(pUser, pUser->GetWorld()->GetID(), pUser->GetPos(), pUser->GetLayer());
}

bool CDailyQuestMng::AddQuestNum(CUser* pUser, const DWORD dwTask, const DWORD dwReq, const __int64 iNum) const
{
	if (!pUser)
		return false;

	const auto pQuestProp = GetDailyQuest(pUser->m_DailyQuest.dwId);
	if (!pQuestProp)
		return false;

	if (pQuestProp->dwTask != dwTask)
		return false;

	CString str;
	str.Format("\nDQMNG: Checking: dwTask %d, dwReq %d of %d", dwTask, dwReq, pQuestProp->dwRequirement);
	OutputDebugString(str);

	if (pQuestProp->dwRequirement && pQuestProp->dwRequirement != dwReq)
		return false;

	if (pUser->m_DailyQuest.dwNumCompleted >= pQuestProp->dwRequirementAmount)
		return false;

	pUser->m_DailyQuest.dwNumCompleted += iNum;
	pUser->SendDailyQuestNum();
	if (pUser->m_DailyQuest.dwNumCompleted >= pQuestProp->dwRequirementAmount)
	{
		ClaimItem(pUser, pQuestProp);
	}

	return true;
}

void CDailyQuestMng::ClaimItem(CUser* pUser, const DailyQuestProp* pQuestProp) const
{
	if (pUser->m_DailyQuest.dwId == 0)
		return;
	if (pUser->m_DailyQuest.bClaimed)
		return;
	if (pUser->m_DailyQuest.dwNumCompleted < pQuestProp->dwRequirementAmount)
		return;
	if (pQuestProp->dwRewardId == 0)
		return;

	CItemElem itemelem;
	itemelem.m_dwItemId = pQuestProp->dwRewardId;
	itemelem.m_nItemNum = pQuestProp->dwRewardAmount;
	itemelem.m_byFlag = pQuestProp->byRewardFlag;
	itemelem.SetSerialNumber();

	ItemProp* pItemProp = itemelem.GetProp();
	if (!pUser->CreateItem(&itemelem))
	{
		if (pItemProp)
		{
			if (pItemProp->dwPackMax == 1)
			{
				int num = itemelem.m_nItemNum;
				itemelem.m_nItemNum = 1;
				while (num > 0)
				{
					g_dpDBClient.SendQueryPostMail(pUser->m_idPlayer, 0, itemelem, 0, "Daily Quest", "Reward");
					num--;
				}
			}
			else
			{
				g_dpDBClient.SendQueryPostMail(pUser->m_idPlayer, 0, itemelem, 0, "Daily Quest", "Reward");
			}


			CString str;
			str.Format("You got %d %s via Mail for your Daily Quest!", itemelem.m_nItemNum, pItemProp->szName);
			pUser->AddText(str);
		}
	}
	else
	{
		if (pItemProp)
		{
			CString str;
			str.Format("You got %d %s for your Daily Quest!", itemelem.m_nItemNum, pItemProp->szName);
			pUser->AddText(str);
		}
	}

	pUser->m_DailyQuest.bClaimed = true;

	if (pUser->GetWorld())
		g_dpDBClient.SavePlayer(pUser, pUser->GetWorld()->GetID(), pUser->GetPos(), pUser->GetLayer());
}
#endif
#endif