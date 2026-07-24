#ifndef __WND_AUTO_POWERUPS_H
#define __WND_AUTO_POWERUPS_H

#define POWERUPS_PER_PAGE	8
#ifdef __SYS_AUTO_POWER_UPS
class CWndAutoPowerUps : public CWndNeuz
{
public:
	CWndAutoPowerUps();
	~CWndAutoPowerUps();

	int				m_nCurrentPage;
	int				m_nMaxPage;
	CWndStatic* m_pWndStaticIcon[POWERUPS_PER_PAGE];
	CWndButton* m_pWndButton[POWERUPS_PER_PAGE];
	virtual void OnInitialUpdate();
	virtual void OnDraw(C2DRender* p2DRender);
	virtual BOOL Initialize(CWndBase* pWndParent = NULL, DWORD nType = MB_OK);
	virtual void OnMouseWndSurface(CPoint point);
	virtual BOOL OnDropIcon(LPSHORTCUT pShortcut, CPoint point = NULL);
	virtual void OnLButtonDblClk(UINT nFlags, CPoint point);
	virtual void OnRButtonDown(UINT nFlags, CPoint point);
	virtual BOOL OnChildNotify(UINT message, UINT nID, LRESULT* pLResult);
	virtual void OnDestroy();
	void UpdateValue(int i, DWORD dwItemId);
	void SetCurrentPage(int nPage);
};
#endif
#endif