include "stdafx.h"
#include "WndGold.h"
#include "resdata.h"
#include "defineText.h"
#include "dpclient.h"
extern CDPClient g_DPlay;

#if __VER >= 19
#ifdef __WEAPON_MERGE
void CWndConfirm::OnInitialUpdate()
{
	CWndNeuz::OnInitialUpdate();
	CRect rect = GetClientRect();
	int x = m_rectClient.Width() / 2;
	int y = m_rectClient.Height() - 30;
	CSize size = CSize(60, 25);
	CRect rect2_1(x - size.cx - 10, y, (x - size.cx - 10) + size.cx, y + size.cy);
	CRect rect2_2(x + 10, y, (x + 10) + size.cx, y + size.cy);
	rect.DeflateRect(10, 10, 10, 35);
	m_wndText.AddWndStyle(WBS_VSCROLL);
	m_wndText.Create(WBS_NODRAWFRAME, rect, this, 0);
	m_wndText.SetString(m_strText, 0xffffffff);
	m_wndText.ResetString();
	m_wndButton1.Create("YES", 0, rect2_1, this, IDYES);
	m_wndButton2.Create("NO", 0, rect2_2, this, IDNO);
	m_wndButton1.SetTexture(m_pApp->m_pd3dDevice, MakePath(DIR_THEME, "ButtNormal00.tga"));
	m_wndButton2.SetTexture(m_pApp->m_pd3dDevice, MakePath(DIR_THEME, "ButtNormal00.tga"));
	m_wndButton1.FitTextureSize();
	m_wndButton2.FitTextureSize();
	MoveParentCenter();
}

void CWndConfirm::SetText(CString strText)
{
	m_strText = strText;
}

void CWndConfirm::SetText(int nID)
{
	m_strText = prj.GetText(nID);
}

BOOL CWndConfirm::Initialize(CWndBase* pWndParent, DWORD dwWndId)
{
	if (g_WndMng.m_pWndWorld && g_WndMng.m_pWndWorld->GetMouseMode() == 1)
	{
		g_WndMng.m_pWndWorld->SetMouseMode(0);
	}
	return CWndNeuz::InitDialog(g_Neuz.GetSafeHwnd(), APP_MESSAGEBOX, WBS_MODAL, CPoint(0, 0), pWndParent);
}

BOOL CWndConfirm::OnChildNotify(UINT message, UINT nID, LRESULT* pLResult)
{
	if (nID == IDYES || nID == IDNO)
	{
		GetParentWnd()->OnCommand(nID, message, this);
		Destroy();
	}
	return CWndNeuz::OnChildNotify(message, nID, pLResult);
}
#endif
#endif