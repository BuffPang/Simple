#ifndef __WND_GOLD___HEADER
#define __WND_GOLD___HEADER

#if __VER >= 19
#define POINT_TO_SCREEN(rect, p) CPoint point2 = p; ClientToScreen(&point2); CRect DrawRect = rect; ClientToScreen(&DrawRect);
#define PUT_TOOL_TIP(rect, p, itm) POINT_TO_SCREEN(rect,p) g_WndMng.PutToolTip_Item(itm, point2, &DrawRect);
#ifdef __WEAPON_MERGE
class CWndConfirm : public CWndNeuz
{
public:
	CWndButton m_wndButton1;
	CWndButton m_wndButton2;

protected:
	CString m_strText;
	CWndText m_wndText;

public:
	virtual void OnInitialUpdate();
	virtual BOOL Initialize(CWndBase* pWndParent = NULL, DWORD dwStyle = 0);
	virtual BOOL OnChildNotify(UINT message, UINT nID, LRESULT* pLResult);
	void SetText(CString strText);
	void SetText(int nID);
};
#endif
#endif
#endif