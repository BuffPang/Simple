#ifdef __WEAPON_MERGE
class CWndWeaponMergeCancel : public CWndNeuz
{
private:
	LPWNDCTRL m_CtrlWeapon;
	CWndStatic* m_pStCost;
	LPWNDCTRL m_CtrlGauge;
	CWndButton* m_pStart;
	CItemElem* m_pItemSource;
	CItemElem* m_pItemDest;
	CItemElem* m_pItemProt;
	CModelObject* m_pDestModel;
	CItemElem* m_pItemElem;
	CTexture m_TexGaugeProcess;
	LPDIRECT3DVERTEXBUFFER9 m_pVBProcess;
	char m_nStatus;
	int m_nCost;
	BOOL m_bRenderGauge;
	clock_t m_clkEnd;

public:
	CWndWeaponMergeCancel();
	virtual ~CWndWeaponMergeCancel();
	virtual void OnInitialUpdate(); //OK
	virtual BOOL Initialize(CWndBase* pWndParent = NULL, DWORD dwWndId = 0); //OK
	virtual BOOL Process(); //PACKET
	virtual void OnDestroy();
	virtual void OnDraw(C2DRender* p2DRender);
	virtual BOOL OnChildNotify(UINT message, UINT nID, LRESULT* pLResult);
	virtual BOOL OnDropIcon(LPSHORTCUT pShortcut, CPoint point = 0);
	virtual void OnMouseWndSurface(CPoint point);
	virtual BOOL OnCommand(UINT nID, DWORD dwMessage, CWndBase* pWndBase);
	virtual HRESULT RestoreDeviceObjects();
	virtual HRESULT DeleteDeviceObjects();
	virtual HRESULT InvalidateDeviceObjects();
	BOOL SetItem(CItemElem* pItem);

private:
	void CalcCancelCosts();
	void Clear(bool bProt = false);
};

class CWndWeaponMerge : public CWndNeuz
{
private:
	LPWNDCTRL m_CtrlWeaponDest;
	LPWNDCTRL m_CtrlWeaponSource;
	LPWNDCTRL m_CtrlProtScroll;
	LPWNDCTRL m_CtrlRenderWeapon;
	LPWNDCTRL m_CtrlOutputStats;
	CItemElem* m_pItemSource;
	CItemElem* m_pItemDest;
	CItemElem* m_pItemProt;
	CWndButton* pButtonStart;
	CModelObject* m_pDestModel;
	CEditString m_editSwordOption;
	float m_fRotate;
	char m_nStatus;
	int m_nCount;
	int m_nDelay;
	float m_nEyeYPos;
	float m_fAddRot;

public:
	CWndWeaponMerge();
	virtual BOOL OnDropIcon(LPSHORTCUT pShortcut, CPoint point = 0);
	virtual BOOL OnChildNotify(UINT message, UINT nID, LRESULT* pLResult);
	virtual void OnInitialUpdate();
	virtual BOOL Initialize(CWndBase* pWndParent = 0, DWORD dwWndId = 0);
	virtual void OnDraw(C2DRender* p2DRender);
	virtual void OnMouseWndSurface(CPoint point);
	virtual void OnRButtonUp(UINT nFlags, CPoint point);
	virtual BOOL OnCommand(UINT nID, DWORD dwMessage, CWndBase* pWndBase = NULL);
	virtual BOOL Process();
	virtual void OnDestroy();
	BOOL SetItem(CItemElem* pItem, short nSlot = -1);

private:
	int RegisterWeapon(CItemElem* pItem, CItemElem* pOther);
	bool CompareItemLevel(ItemProp* pPropSource, ItemProp* pPropDest);
	void Clear(bool bProt = false);
};
#endif