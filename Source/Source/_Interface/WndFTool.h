#ifdef __FTOOL
#ifndef __FTOOL_WNDH
#define __FTOOL_WNDH



#define POINT_TO_SCREEN(rect, p) CPoint point2 = p; ClientToScreen(&point2); CRect DrawRect = rect; ClientToScreen(&DrawRect);
#define PUT_TOOL_TIP(rect, p, itm) POINT_TO_SCREEN(rect,p) g_WndMng.PutToolTip_Item(itm, point2, &DrawRect);


class CWndFTool : public CWndNeuz
{
public:
	CWndFTool();
	~CWndFTool();
	
	virtual BOOL Initialize(CWndBase *pWndParent = NULL, DWORD dwStyle = 0);
	virtual void OnInitialUpdate();
	virtual BOOL OnChildNotify(UINT message, UINT nID, LRESULT *pLResult);
	virtual void OnDraw( C2DRender* p2DRender ); 
	virtual BOOL OnDropIcon(LPSHORTCUT pShortcut, CPoint point = 0);
	virtual void OnMouseWndSurface(CPoint point);
	virtual void OnDestroy();
	virtual void OnRButtonUp(UINT nFlags, CPoint point);

	void ReloadControls(void);

private:
	//
};
#endif // __FTOOL_WNDH
#endif // __FTOOL