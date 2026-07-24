#include "StdAfx.h"
#include "BuyBack.h"

namespace BuyBack
{
	bool BuyBackPlayer::Add(CItemElem&& item)
	{
		return Fake_Inventory.Add(&item);
	}

	bool BuyBackPlayer::RemoveAtIndex(const unsigned char SlotID)
	{
		Fake_Inventory.RemoveAtId(SlotID);
		return true;
	}

	void BuyBackPlayer::Serialize(CAr& ar)
	{
		Fake_Inventory.Serialize(ar);
	}

	void BuyBackPlayer::Reorganize()
	{
		CItemContainer<CItemElem> tmp;
		tmp.SetItemContainer(ITYPE_ITEM, Fake_Inventory.GetMax());
		CItemElem* pItemElem;
		for (int i = 0; i < Fake_Inventory.GetMax(); i++)
		{
			pItemElem = Fake_Inventory.GetAt(i);
			if (pItemElem)
			{
				tmp.Add(pItemElem);
			}
		}

		Fake_Inventory.Clear();
		for (int i = 0; i < tmp.GetMax(); i++)
		{
			pItemElem = tmp.GetAt(i);
			if (pItemElem)
			{
				Fake_Inventory.Add(pItemElem);
			}
		}
	}
	CItemElem* BuyBackPlayer::GetAtIndex(const unsigned char SlotID)
	{
		return Fake_Inventory.GetAt(SlotID);
	}
	[[nodiscard]] bool BuyBackPlayer::IsFull()
	{
		return Fake_Inventory.GetCount() >= Fake_Inventory.GetMax();
	}

#ifdef __WORLDSERVER
	bool BuyBackPlayer::AllowedToRequestData()
	{
		if (Next_Allowed_Request != 0)
		{
			if (Next_Allowed_Request < GetTickCount())
			{
				Next_Allowed_Request = GetTickCount() + SEC(10);
				return true;
			}
		}
		else
			Next_Allowed_Request = GetTickCount();
		return false;
	}
#endif

	void BuyBackManager::Load()
	{
		CScript s;
		if (!s.Load("BuyBackInfo.txt"))
			return;

		s.GetToken();
		while (s.tok != FINISHED)
		{
			if (s.Token == "Maximum")
				Maximum = s.GetNumber();
			else if (s.Token == "Max_DC_Timer")
				Max_DC_Timer = s.GetNumber();
			else if (s.Token == "Allowe_DC_Timer")
				Allow_DC_Timer = s.GetNumber() != 0;
			s.GetToken();
		}
	}

	BuyBackPlayer& BuyBackManager::GetPlayer(
#ifdef __WORLDSERVER
	const unsigned long Player_ID
#endif
	) 
	{
#ifdef __WORLDSERVER
			return Player_List[Player_ID];
#else
			return Player_List;
#endif
	}

#ifdef __WORLDSERVER
	void BuyBackManager::Process()
	{
		for (auto iter = Player_List.begin(); iter != Player_List.end(); )
		{
			if (const auto dctime = iter->second.GetDCTimer(); dctime != 0 && dctime > g_tmCurrent)
				iter = Player_List.erase(iter);
			else
				++iter;
		}
	}
	void BuyBackManager::DisconnectUser(const unsigned long Player_ID)
	{
		if (!Allow_DC_Timer)
		{
			if (const auto location = Player_List.find(Player_ID); location != Player_List.end())
				Player_List.erase(location);
		}
		else
			Player_List[Player_ID].SetDCTimer(g_tmCurrent);
	}
#endif


	bool BuyBackManager::Add(CItemElem&& item
#ifdef __WORLDSERVER
		, const unsigned long Player_ID
#endif
	)
	{
#ifdef __CLIENT
		Player_List.Add(std::move(item));
#else
		if (const auto location = Player_List.find(Player_ID); location != Player_List.end())
			location->second.Add(std::move(item));
#endif

		return true;
	}

	bool BuyBackManager::RemoveAtIndex(const unsigned char SlotID
#ifdef __WORLDSERVER
		, const unsigned long Player_ID
#endif
	)
	{
#ifdef __CLIENT
		return Player_List.RemoveAtIndex(SlotID);
#else
		if (const auto location = Player_List.find(Player_ID); location != Player_List.end())
		{
			location->second.RemoveAtIndex(SlotID);
			return true;
		}
		return false;
#endif
	}

	void BuyBackManager::Reorganize(
#ifdef __WORLDSERVER
		const unsigned long Player_ID
#endif
	)
	{
#ifdef __WORLDSERVER
		if (const auto location = Player_List.find(Player_ID); location != Player_List.end())
			location->second.Reorganize();

#else
		Player_List.Reorganize();
#endif
	}
#ifdef __CLIENT
	void BuyBackManager::Serialize(CAr& ar)
	{
		Player_List.Serialize(ar);
	}
#endif



};