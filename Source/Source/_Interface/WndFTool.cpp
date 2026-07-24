#include "stdafx.h"

#ifdef __FTOOL
#include "WndFTool.h"
#include "resdata.h"
#include "defineText.h"
#include "DPClient.h"
#include "MsgHdr.h"
#include "ar.h"

#include "FTool.h"
extern CFTool g_FTool;

extern CDPClient g_DPlay;
extern BOOL IsDst_Rate( int nDstParam );
extern char *FindDstString( int nDstParam );

CWndFTool::CWndFTool()
{
}

CWndFTool::~CWndFTool()
{
	
}

BOOL CWndFTool::Initialize(CWndBase *pWndParent, DWORD dwStyle)
{
	return CWndNeuz::InitDialog( g_Neuz.GetSafeHwnd(), APP_FTOOL, 0, 0, pWndParent );
}

void CWndFTool::OnDestroy()
{
	
}

void CWndFTool::OnInitialUpdate()
{
	CWndNeuz::OnInitialUpdate();
	ReloadControls();
	MoveParentCenter();
}
BOOL CWndFTool::OnChildNotify(UINT message, UINT nID, LRESULT *pLResult)
{
	DWORD dwTab = g_WndMng.m_pWndTaskBar->m_nSlotIndex;
	if (message == WNM_SELCHANGE) {

	}
	else if (message == WNM_DBLCLK) {

	}
	else if (message == WNM_CLICKED) {
		switch (nID)
		{
		case WIDC_CHECK1: 
			g_FTool.SetActiv(((CWndButton*)GetDlgItem(WIDC_CHECK1))->GetCheck(), 0, dwTab);
			break;
		case WIDC_CHECK2:
			g_FTool.SetActiv(((CWndButton*)GetDlgItem(WIDC_CHECK2))->GetCheck(), 1, dwTab);
			break;
		case WIDC_CHECK3:
			g_FTool.SetActiv(((CWndButton*)GetDlgItem(WIDC_CHECK3))->GetCheck(), 2, dwTab);
			break;
		case WIDC_CHECK4:
			g_FTool.SetActiv(((CWndButton*)GetDlgItem(WIDC_CHECK4))->GetCheck(), 3, dwTab);
			break;
		case WIDC_CHECK5:
			g_FTool.SetActiv(((CWndButton*)GetDlgItem(WIDC_CHECK5))->GetCheck(), 4, dwTab);
			break;
		case WIDC_CHECK6:
			g_FTool.SetActiv(((CWndButton*)GetDlgItem(WIDC_CHECK6))->GetCheck(), 5, dwTab);
			break;
		case WIDC_CHECK7:
			g_FTool.SetActiv(((CWndButton*)GetDlgItem(WIDC_CHECK7))->GetCheck(), 6, dwTab);
			break;
		case WIDC_CHECK8:
			g_FTool.SetActiv(((CWndButton*)GetDlgItem(WIDC_CHECK8))->GetCheck(), 7, dwTab);
			break;
		case WIDC_CHECK9:
			g_FTool.SetActiv(((CWndButton*)GetDlgItem(WIDC_CHECK9))->GetCheck(), 8, dwTab);
			break;
		}
		g_Option.Save("neuz.ini");
	}
	else if (message == 768) {
		switch (nID)
		{
		case WIDC_EDIT1:
			g_FTool.SetDelay(atoi(((CWndEdit*)GetDlgItem(WIDC_EDIT1))->GetString())*1000, 0, dwTab);
			break;
		case WIDC_EDIT2:
			g_FTool.SetDelay(atoi(((CWndEdit*)GetDlgItem(WIDC_EDIT2))->GetString()) * 1000, 1, dwTab);
			break;
		case WIDC_EDIT3:
			g_FTool.SetDelay(atoi(((CWndEdit*)GetDlgItem(WIDC_EDIT3))->GetString()) * 1000, 2, dwTab);
			break;
		case WIDC_EDIT4:
			g_FTool.SetDelay(atoi(((CWndEdit*)GetDlgItem(WIDC_EDIT4))->GetString()) * 1000, 3, dwTab);
			break;
		case WIDC_EDIT5:
			g_FTool.SetDelay(atoi(((CWndEdit*)GetDlgItem(WIDC_EDIT5))->GetString()) * 1000, 4, dwTab);
			break;
		case WIDC_EDIT6:
			g_FTool.SetDelay(atoi(((CWndEdit*)GetDlgItem(WIDC_EDIT6))->GetString()) * 1000, 5, dwTab);
			break;
		case WIDC_EDIT7:
			g_FTool.SetDelay(atoi(((CWndEdit*)GetDlgItem(WIDC_EDIT7))->GetString()) * 1000, 6, dwTab);
			break;
		case WIDC_EDIT8:
			g_FTool.SetDelay(atoi(((CWndEdit*)GetDlgItem(WIDC_EDIT8))->GetString()) * 1000, 7, dwTab);
			break;
		case WIDC_EDIT9:
			g_FTool.SetDelay(atoi(((CWndEdit*)GetDlgItem(WIDC_EDIT9))->GetString()) * 1000, 8, dwTab);
			break;
		}

		g_Option.Save("neuz.ini");
	}
	return CWndNeuz::OnChildNotify(message,nID,pLResult);
}
BOOL CWndFTool::OnDropIcon(LPSHORTCUT pShortcut, CPoint point)
{
	
	return CWndNeuz::OnDropIcon(pShortcut, point);
}
void CWndFTool::OnDraw(C2DRender* p2DRender)
{
	DWORD dwTab = g_WndMng.m_pWndTaskBar->m_nSlotIndex;
	CPoint point;
	CWndTaskBar* pTaskBar = g_WndMng.m_pWndTaskBar;
	for (int nIndex = 0; nIndex < MAX_SLOT_ITEM; nIndex++) {
		if (pTaskBar->m_aSlotItem[dwTab][nIndex].IsEmpty())
			continue;
		DWORD dwStatic = 0;
		switch (nIndex) {
		case 0:
			dwStatic = WIDC_STATIC1;
			break;
		case 1:
			dwStatic = WIDC_STATIC2;
			break;
		case 2:
			dwStatic = WIDC_STATIC3;
			break;
		case 3:
			dwStatic = WIDC_STATIC4;
			break;
		case 4:
			dwStatic = WIDC_STATIC5;
			break;
		case 5:
			dwStatic = WIDC_STATIC6;
			break;
		case 6:
			dwStatic = WIDC_STATIC7;
			break;
		case 7:
			dwStatic = WIDC_STATIC8;
			break;
		case 8:
			dwStatic = WIDC_STATIC9;
			break;
		}

		point.x = GetWndCtrl(dwStatic)->rect.left;
		point.y = GetWndCtrl(dwStatic)->rect.top;
		if (pTaskBar->m_aSlotItem[dwTab][nIndex].m_dwShortcut == SHORTCUT_ITEM ) {
			ItemProp* pItemProp = prj.GetItemProp(g_pPlayer->GetItemId(pTaskBar->m_aSlotItem[dwTab][nIndex].m_dwId)->GetProp()->dwID);

			CString strIcon = pItemProp->szIcon;
			BYTE nLevel = 0;
			if (pItemProp->dwItemKind3 == IK3_EGG && pItemProp->dwID != II_PET_EGG)
			{
				nLevel = ((CItemElem*)g_pPlayer->GetItemId(pTaskBar->m_aSlotItem[dwTab][nIndex].m_dwId))->m_pPet->GetLevel();
				switch (nLevel)
				{
				case PL_D:
				case PL_C:
					strIcon.Replace(".", "_00.");
					break;
				case PL_B:
				case PL_A:
					strIcon.Replace(".", "_01.");
					break;
				case PL_S:
					strIcon.Replace(".", "_02.");
					break;
				}
			}

			CTexture* m_pTexture = CWndBase::m_textureMng.AddTexture(g_Neuz.m_pd3dDevice, MakePath(DIR_ITEM, strIcon), 0xffff00ff);
			m_pTexture->Render(p2DRender, point);
		}
		else {
			if (pTaskBar->m_aSlotItem[dwTab][nIndex].m_pTexture)
				p2DRender->RenderTexture(point, pTaskBar->m_aSlotItem[dwTab][nIndex].m_pTexture);
		}
	}
}
void CWndFTool::OnMouseWndSurface(CPoint point)
{
	CWndNeuz::OnMouseWndSurface(point);
}

void CWndFTool::OnRButtonUp(UINT nFlags, CPoint point)
{
	
	CWndNeuz::OnRButtonUp(nFlags,point);
}
void CWndFTool::ReloadControls(void)
{
	
	DWORD dwTab = g_WndMng.m_pWndTaskBar->m_nSlotIndex;
	CWndEdit* pEdit1 = (CWndEdit*)GetDlgItem(WIDC_EDIT1);
	CWndEdit* pEdit2 = (CWndEdit*)GetDlgItem(WIDC_EDIT2);
	CWndEdit* pEdit3 = (CWndEdit*)GetDlgItem(WIDC_EDIT3);
	CWndEdit* pEdit4 = (CWndEdit*)GetDlgItem(WIDC_EDIT4);
	CWndEdit* pEdit5 = (CWndEdit*)GetDlgItem(WIDC_EDIT5);
	CWndEdit* pEdit6 = (CWndEdit*)GetDlgItem(WIDC_EDIT6);
	CWndEdit* pEdit7 = (CWndEdit*)GetDlgItem(WIDC_EDIT7);
	CWndEdit* pEdit8 = (CWndEdit*)GetDlgItem(WIDC_EDIT8);
	CWndEdit* pEdit9 = (CWndEdit*)GetDlgItem(WIDC_EDIT9);

	CWndButton* pWndCheck1 = (CWndButton*)GetDlgItem(WIDC_CHECK1);
	CWndButton* pWndCheck2 = (CWndButton*)GetDlgItem(WIDC_CHECK2);
	CWndButton* pWndCheck3 = (CWndButton*)GetDlgItem(WIDC_CHECK3);
	CWndButton* pWndCheck4 = (CWndButton*)GetDlgItem(WIDC_CHECK4);
	CWndButton* pWndCheck5 = (CWndButton*)GetDlgItem(WIDC_CHECK5);
	CWndButton* pWndCheck6 = (CWndButton*)GetDlgItem(WIDC_CHECK6);
	CWndButton* pWndCheck7 = (CWndButton*)GetDlgItem(WIDC_CHECK7);
	CWndButton* pWndCheck8 = (CWndButton*)GetDlgItem(WIDC_CHECK8);
	CWndButton* pWndCheck9 = (CWndButton*)GetDlgItem(WIDC_CHECK9);
	if (pEdit1 && pEdit2 && pEdit3 && pEdit4 && pEdit5 && pEdit6 && pEdit7 && pEdit8 && pEdit9 &&
		pWndCheck1 && pWndCheck2 && pWndCheck3 && pWndCheck4 && pWndCheck5 && pWndCheck6 && pWndCheck7 && pWndCheck8 && pWndCheck9) {
		CString str = "";

		str.Format("%d", g_FTool.GetDelay(0, dwTab)/FTOOL_MULTI);
		pEdit1->SetString(str);
		pWndCheck1->SetCheck(g_FTool.GetActiv(0, dwTab));
		pEdit1->AddWndStyle(EBS_NUMBER);

		str.Format("%d", g_FTool.GetDelay(1, dwTab) / FTOOL_MULTI);
		pEdit2->SetString(str);
		pWndCheck2->SetCheck(g_FTool.GetActiv(1, dwTab));
		pEdit2->AddWndStyle(EBS_NUMBER);

		str.Format("%d", g_FTool.GetDelay(2, dwTab) / FTOOL_MULTI);
		pEdit3->SetString(str);
		pWndCheck3->SetCheck(g_FTool.GetActiv(2, dwTab));
		pEdit3->AddWndStyle(EBS_NUMBER);

		str.Format("%d", g_FTool.GetDelay(3, dwTab) / FTOOL_MULTI);
		pEdit4->SetString(str);
		pWndCheck4->SetCheck(g_FTool.GetActiv(3, dwTab));
		pEdit4->AddWndStyle(EBS_NUMBER);

		str.Format("%d", g_FTool.GetDelay(4, dwTab) / FTOOL_MULTI);
		pEdit5->SetString(str);
		pWndCheck5->SetCheck(g_FTool.GetActiv(4, dwTab));
		pEdit5->AddWndStyle(EBS_NUMBER);

		str.Format("%d", g_FTool.GetDelay(5, dwTab) / FTOOL_MULTI);
		pEdit6->SetString(str);
		pWndCheck6->SetCheck(g_FTool.GetActiv(5, dwTab));
		pEdit6->AddWndStyle(EBS_NUMBER);

		str.Format("%d", g_FTool.GetDelay(6, dwTab) / FTOOL_MULTI);
		pEdit7->SetString(str);
		pWndCheck7->SetCheck(g_FTool.GetActiv(6, dwTab));
		pEdit7->AddWndStyle(EBS_NUMBER);

		str.Format("%d", g_FTool.GetDelay(7, dwTab) / FTOOL_MULTI);
		pEdit8->SetString(str);
		pWndCheck8->SetCheck(g_FTool.GetActiv(7, dwTab));
		pEdit8->AddWndStyle(EBS_NUMBER);

		str.Format("%d", g_FTool.GetDelay(8, dwTab) / FTOOL_MULTI);
		pEdit9->SetString(str);
		pWndCheck9->SetCheck(g_FTool.GetActiv(8, dwTab));
		pEdit9->AddWndStyle(EBS_NUMBER);
	}
}
#endif // __FTOOL