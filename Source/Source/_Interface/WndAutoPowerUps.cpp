#include "stdafx.h"
#include "defineText.h"
#include "AppDefine.h"
#include "WndManager.h"
#include "WndAutoPowerUps.h"

#ifdef __CLIENT
#include "DPClient.h"
extern	CDPClient	g_DPlay;
#endif

#ifdef __SYS_AUTO_POWER_UPS
CWndAutoPowerUps::CWndAutoPowerUps()
{
	m_nCurrentPage = 0;
	m_nMaxPage = 0;
}

CWndAutoPowerUps::~CWndAutoPowerUps()
{
}

void CWndAutoPowerUps::OnMouseWndSurface(CPoint point)
{
	for (int i = NULL; i < POWERUPS_PER_PAGE; i++)
	{
		ItemProp* pItemProp = prj.GetItemProp(g_Option.m_AutoPowerUps[m_nCurrentPage * POWERUPS_PER_PAGE + i]);
		if (pItemProp)
		{
			CRect hitrect = GetWndCtrl(WIDC_STATICP01 + i)->rect;
			CPoint point = GetMousePoint();
			if (hitrect.PtInRect(point))
			{
				CPoint point2 = point;
				ClientToScreen(&point2);
				ClientToScreen(&hitrect);
				CItemElem item;
				item.m_dwItemId = pItemProp->dwID;
				item.m_nItemNum = 1;
				g_WndMng.PutToolTip_Item(&item, point2, &hitrect);
			}
		}
	}
}

void CWndAutoPowerUps::OnDraw(C2DRender* p2DRender)
{
	for (int i = NULL; i < POWERUPS_PER_PAGE; i++)
	{
		CRect rct = GetWndCtrl(WIDC_STATICP01 + i)->rect;
		ItemProp* pItemProp = prj.GetItemProp(g_Option.m_AutoPowerUps[m_nCurrentPage * POWERUPS_PER_PAGE + i]);
		if (pItemProp)
		{
			CTexture* pTexture = CWndBase::m_textureMng.AddTexture(D3DDEVICE, MakePath(DIR_ITEM, pItemProp->szIcon), 0xffff00ff);
			if (pTexture)
				pTexture->Render(p2DRender, rct.TopLeft());
		}
	}

	if (m_nMaxPage > 0) {
		int xPos = 0;
		for (int i = 0; i < m_nMaxPage + 1; i++)
		{
			CString edit;
			edit.Format("%d ", i + 1);
			if (i == m_nCurrentPage)
				p2DRender->TextOut(113 + xPos, 168, edit, 0xff0000ff);
			else
				p2DRender->TextOut(113 + xPos, 168 + 5, edit, 0xff000000);
			xPos += 15;
		}
	}
}

void CWndAutoPowerUps::OnInitialUpdate()
{
	CWndNeuz::OnInitialUpdate();
	for (int i = NULL; i < MAX_AUTO_POWER_UPS; i++)
	{
		if (g_Option.m_AutoPowerUps[i] == NULL)
		{
			g_Option.m_CheckAutoPowerUps[i] = NULL;
			g_Option.m_AutoPowerUps[i] = NULL;
		}
	}

	for (int i = 0; i < POWERUPS_PER_PAGE; i++)
	{
		m_pWndStaticIcon[i] = (CWndStatic*)GetDlgItem(WIDC_STATICP01 + i);
		m_pWndButton[i] = (CWndButton*)GetDlgItem(WIDC_CHECKP01 + i);
	}

	m_nMaxPage = MAX_AUTO_POWER_UPS / POWERUPS_PER_PAGE;
	if (MAX_AUTO_POWER_UPS % POWERUPS_PER_PAGE == 0)
		m_nMaxPage--;

	SetCurrentPage(0);
	MoveParentCenter();
}

BOOL CWndAutoPowerUps::Initialize(CWndBase* pWndParent, DWORD)
{
	return CWndNeuz::InitDialog(g_Neuz.GetSafeHwnd(), APP_AUTO_POWERUP, 0, CPoint(0, 0), pWndParent);
}

BOOL CWndAutoPowerUps::OnDropIcon(LPSHORTCUT pShortcut, CPoint point)
{
	CWndBase* pWndFrame = pShortcut->m_pFromWnd->GetFrameWnd();
	if (!(pShortcut->m_dwShortcut == SHORTCUT_ITEM) && !(pWndFrame->GetWndId() == APP_INVENTORY))
		return FALSE;

	CItemElem* pItemElem = (CItemElem*)g_pPlayer->GetItemId(pShortcut->m_dwId);
	if (!pItemElem)
		return FALSE;

	if (pItemElem->GetProp()->isInValidAutoPowerUp())
	{
		g_WndMng.PutString("This item cannot be put in the list.", NULL, prj.GetTextColor(TID_MMI_NOTUPGRADE));
		return FALSE;
	}

	DWORD dwItemID = pItemElem->m_dwItemId;
	for (int i = NULL; i < MAX_AUTO_POWER_UPS; i++)
	{
		if (g_Option.m_AutoPowerUps[i] == dwItemID)
		{
			g_WndMng.PutString("This item is already in your list.", NULL, prj.GetTextColor(TID_MMI_NOTUPGRADE));
			return FALSE;
		}
	}
	for (int i = NULL; i < POWERUPS_PER_PAGE; i++)
	{
		if (GetWndCtrl(WIDC_STATICP01 + i)->rect.PtInRect(point))
		{
			UpdateValue(i, dwItemID);
			return TRUE;
		}
	}
	return CWndNeuz::OnDropIcon(pShortcut, point);
}

void CWndAutoPowerUps::OnLButtonDblClk(UINT nFlags, CPoint point)
{
	for (int i = NULL; i < POWERUPS_PER_PAGE; i++)
	{
		if (GetWndCtrl(WIDC_STATICP01 + i)->rect.PtInRect(point))
		{
			UpdateValue(i, NULL);
			return;
		}
	}
}

void CWndAutoPowerUps::OnRButtonDown(UINT nFlags, CPoint point)
{
	for (int i = NULL; i < POWERUPS_PER_PAGE; i++)
	{
		if (GetWndCtrl(WIDC_STATICP01 + i)->rect.PtInRect(point))
		{
			UpdateValue(i, NULL);
			return;
		}
	}
}

BOOL CWndAutoPowerUps::OnChildNotify(UINT message, UINT nID, LRESULT* pLResult)
{
	for (int i = NULL; i < POWERUPS_PER_PAGE; i++)
	{
		if (nID == WIDC_CHECKP01 + i)
		{
			g_Option.m_CheckAutoPowerUps[m_nCurrentPage * POWERUPS_PER_PAGE + i] = !g_Option.m_CheckAutoPowerUps[m_nCurrentPage * POWERUPS_PER_PAGE + i];
			break;
		}
	}
	switch (nID)
	{
	case WIDC_BUTTON1:
	{
		if (m_nCurrentPage == 0)
			SetCurrentPage(m_nMaxPage);
		else
			SetCurrentPage(--m_nCurrentPage);

	}
	break;
	case WIDC_BUTTON2:
	{
		if (m_nCurrentPage == m_nMaxPage)
			SetCurrentPage(0);
		else
			SetCurrentPage(++m_nCurrentPage);

	}
	break;
	case WIDC_BUTTON3:
	{
		for (auto i = 0; i < MAX_AUTO_POWER_UPS; i++)
		{
			g_Option.m_CheckAutoPowerUps[i] = false;
		}

		for (auto i = 0; i < POWERUPS_PER_PAGE; ++i)
		{
			m_pWndButton[i]->SetCheck(false);
		}
	}
	break;
	case WIDC_BUTTON4:
	{
		for (auto i = 0; i < MAX_AUTO_POWER_UPS; i++)
		{
			if (g_Option.m_AutoPowerUps[i] > NULL)
				g_Option.m_CheckAutoPowerUps[i] = true;
		}

		for (auto i = 0; i < POWERUPS_PER_PAGE; ++i)
		{
			if (g_Option.m_AutoPowerUps[m_nCurrentPage * POWERUPS_PER_PAGE + i])
				m_pWndButton[i]->SetCheck(true);
		}
	}
	break;
	}
	return CWndNeuz::OnChildNotify(message, nID, pLResult);
}

void CWndAutoPowerUps::UpdateValue(int i, DWORD dwItemId)
{
	g_Option.m_AutoPowerUps[m_nCurrentPage * POWERUPS_PER_PAGE + i] = dwItemId;
	bool isNull = dwItemId > NULL;
	m_pWndButton[i]->SetCheck(false);
	m_pWndButton[i]->EnableWindow(isNull);
	g_Option.m_CheckAutoPowerUps[m_nCurrentPage * POWERUPS_PER_PAGE + i] = false;
}

void CWndAutoPowerUps::OnDestroy()
{
#ifdef __BTRIGGER_USER_SETTINGS
	g_Neuz.SaveUserOption();
#else
	g_Option.SaveAutoPowerUps();
#endif
}

void CWndAutoPowerUps::SetCurrentPage(int nPage)
{
	m_nCurrentPage = nPage;
	if (m_nCurrentPage == m_nMaxPage)
	{
		const auto rest = MAX_AUTO_POWER_UPS % POWERUPS_PER_PAGE;
		for (auto i = 0; i < POWERUPS_PER_PAGE; ++i)
		{
			m_pWndButton[i]->SetVisible(TRUE);
			m_pWndStaticIcon[i]->SetVisible(TRUE);
		}
		if (rest > 0)
		{
			for (auto i = POWERUPS_PER_PAGE - 1; i >= rest; i--)
			{
				m_pWndButton[i]->SetVisible(FALSE);
				m_pWndStaticIcon[i]->SetVisible(FALSE);
			}
		}
	}
	else
	{
		for (auto i = 0; i < POWERUPS_PER_PAGE; ++i)
		{
			m_pWndButton[i]->SetVisible(TRUE);
			m_pWndStaticIcon[i]->SetVisible(TRUE);
		}
	}

	for (int i = NULL; i < POWERUPS_PER_PAGE; i++)
	{
		m_pWndButton[i]->SetCheck(g_Option.m_CheckAutoPowerUps[m_nCurrentPage * POWERUPS_PER_PAGE + i]);
		m_pWndButton[i]->EnableWindow(g_Option.m_AutoPowerUps[m_nCurrentPage * POWERUPS_PER_PAGE + i] != NULL);

	}
}
#endif