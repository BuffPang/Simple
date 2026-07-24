#pragma once


#include "item.h"
#include <map>
namespace BuyBack
{
	inline size_t Maximum = 50;
	inline time_t Max_DC_Timer = MIN(5);
	inline bool Allow_DC_Timer = true;

	class BuyBackPlayer
	{
		CItemContainer<CItemElem> Fake_Inventory;
		time_t DC_Timer = 0;
#ifdef __WORLDSERVER
		time_t Next_Allowed_Request = 0;
#endif

		public:
			BuyBackPlayer() {
				Fake_Inventory.SetItemContainer(ITYPE_ITEM, Maximum);
			}
			[[nodiscard]] time_t GetDCTimer() const noexcept {
				return DC_Timer;
			}
			void SetDCTimer(const time_t t) noexcept {
				DC_Timer = t;
			}
			[[nodiscard]] bool ContainsElements() { return Fake_Inventory.ContainsElements(); }
			bool Add(CItemElem&& item);
			bool RemoveAtIndex(unsigned char SlotID);
			void Reorganize();
			void Serialize(CAr &ar);
			CItemElem* GetAtIndex(unsigned char SlotID);
			bool IsFull();
			unsigned long GetCount() { return Fake_Inventory.GetCount(); }
#ifdef __WORLDSERVER
			bool AllowedToRequestData();
#endif
	};

	class BuyBackManager
	{
#ifdef __WORLDSERVER
		std::map<unsigned long, BuyBackPlayer> Player_List;
#else
		BuyBackPlayer Player_List;
#endif

		public:
			void Load();

			BuyBackPlayer& GetPlayer(
#ifdef __WORLDSERVER
				unsigned long Player_ID
#endif
			);
#ifdef __WORLDSERVER
			void Process();
			void DisconnectUser(unsigned long Player_ID);
#endif

			bool Add(CItemElem&& item
#ifdef __WORLDSERVER
				, unsigned long Player_ID
#endif			
			);

			bool RemoveAtIndex(unsigned char SlotID
#ifdef __WORLDSERVER
				, unsigned long Player_ID
#endif
			);

			void Reorganize(
#ifdef __WORLDSERVER
				unsigned long Player_ID
#endif
			);
#ifdef __CLIENT
			void Serialize(CAr& ar);
#endif

	};
	inline BuyBackManager Sys;
}




