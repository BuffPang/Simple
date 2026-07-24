#pragma once
#if defined(__CLIENT)
#include "WndNeuz.h"
#include "WndControl.h"
#endif

#if defined(__SmeltSafety2)
namespace Kia
{
	enum class EUpgradeTimer : time_t {
		Default = SEC(1), //2
		Quick = SEC(1),
		Long = SEC(1) //4
	};
	
	template <EUpgradeTimer ee = EUpgradeTimer::Default> [[nodiscard]] constexpr time_t GetUpgradeTimerT() noexcept {
		return static_cast<std::underlying_type_t<EUpgradeTimer>>(ee);
	}

	//[[nodiscard]] inline time_t GetUpgradeTimer(EUpgradeTimer&& ee) {
	//	return static_cast<std::underlying_type_t<EUpgradeTimer>>(ee);
	//}
#if defined(__CLIENT)
	enum class EUpgradeSetting : unsigned char {
		none, normal, ultimate, jewel, element, piercing, baruna
	};

	class CWndNewUpgrade final : public CWndNeuz
	{
		EUpgradeSetting setting;
		CItemElem* itemElem;
		CTexture* itemTex, * matTex, * scrollTex, * scroll2Tex;

		unsigned long matId, scrollId, scroll2Id;
		unsigned long matCount, scrollCount, scrollCount2;

		LPDIRECT3DVERTEXBUFFER9 m_pVertexBufferGauge, m_pVertexBufferSuccessImage, m_pVertexBufferFailureImage;
		CTexture* m_pNowGaugeTexture, * m_pSuccessTexture, * m_pFailureTexture;
		unsigned long enchantStart, enchantEnd;
		float m_fGaugeRate;
		int failures, successes;

		CWndStatic* currentUpgradeStatic, * currentSettingStatic;
		CWndButton* startbutton, * endButton, * resetButton;
		CWndEdit* maxLimitEdit;

		unsigned long maxValue;
		unsigned char result;
		bool start;

		public:
			CWndNewUpgrade();
			~CWndNewUpgrade() override;

			CWndNewUpgrade(CWndNewUpgrade const&) = delete;
			CWndNewUpgrade& operator =(CWndNewUpgrade const&) = delete;
			CWndNewUpgrade(CWndNewUpgrade&&) = delete;
			CWndNewUpgrade& operator=(CWndNewUpgrade&&) = delete;

			[[nodiscard]] unsigned long GetDefaultMax() const;
			[[nodiscard]] unsigned long GetCurValue() const;
			void UpdateUpgradeStatic() const;
			void ResetMats();

			bool SetItem(CItemElem* item);
			void CheckScroll();
			void CheckScroll2();
			void UpdateReturn(unsigned char value = 0);
			static CItemElem* GetFirstOfItemId(unsigned long itemId);

			BOOL OnDropIcon(LPSHORTCUT pShortcut, CPoint point) override;
			void OnLButtonUp(UINT nFlags, CPoint point) override;
			BOOL Initialize(CWndBase* pWndParent = nullptr, DWORD dwWndId = 0) override;
			BOOL OnChildNotify(UINT message, UINT nID, LRESULT* pLResult) override;
			void OnDraw(C2DRender* p2DRender) override;
			void OnInitialUpdate() override;
			BOOL Process() override;
			HRESULT RestoreDeviceObjects() override;
			HRESULT InvalidateDeviceObjects() override;
			HRESULT DeleteDeviceObjects() override;


			/**
			 *	@brief	Generate function based on compile time to set mode.
			*/
			template <EUpgradeSetting ups = EUpgradeSetting::none> void SetMode()
			{
				if constexpr(ups == EUpgradeSetting::normal)
				{
					setting = EUpgradeSetting::normal;
					SetTitle("Normal Upgrade");
					currentSettingStatic->SetTitle("General Upgrading");
				}
				else if constexpr (ups == EUpgradeSetting::ultimate)
				{
					setting = EUpgradeSetting::ultimate;
					SetTitle("Ultimate Upgrade");
					currentSettingStatic->SetTitle("Ultimate Upgrading");
				}
				else if constexpr (ups == EUpgradeSetting::jewel)
				{
					setting = EUpgradeSetting::jewel;
					SetTitle("Accessory Upgrade");
					currentSettingStatic->SetTitle("Accessory Upgrading");
				}
				else if constexpr (ups == EUpgradeSetting::piercing)
				{
					setting = EUpgradeSetting::piercing;
					SetTitle("Piercing");
					currentSettingStatic->SetTitle("Piercing");
				}
				else if constexpr (ups == EUpgradeSetting::element)
				{
					setting = EUpgradeSetting::element;
					SetTitle("Element Upgrade");
					currentSettingStatic->SetTitle("Element Upgrade");
				}
				else if constexpr (ups == EUpgradeSetting::none)
				{
					setting = EUpgradeSetting::none;
					SetTitle("Upgrade");
					currentSettingStatic->SetTitle("Upgrade");
				}
			}


	};
#endif
}
#endif
