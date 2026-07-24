// WndArcane.cpp: implementation of the CWndNeuz class.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "AppDefine.h"
#include "Resdata.h"
#include "defineSound.h"
#include "definetext.h"
#include "DPClient.h"

#define		MAX_SLIDER		10

extern	CDPClient	g_DPlay;
#include "WndOption.h"
#ifdef __KiaOptions_wnd
UIOptionDefault::UIOptionDefault() : handler(nullptr), pButton{nullptr} 
{
}
UIOptionDefault::~UIOptionDefault() = default;

void UIOptionDefault::OnInitialUpdate()
{
	CWndNeuz::OnInitialUpdate();
	handler = dynamic_cast<CWndButtonTabs*>(GetDlgItem(WIDC_KIA000));
	if (handler)
	{
		for (int i = 0; i < 5; ++i)
		{
			pButton[i] = dynamic_cast<CWndButton*>(GetDlgItem(WIDC_KIA001 + i));
			if (!pButton[i])
			{
				g_WndMng.PutString("There seems to be an issue with this window. Please report this to an admin.");
				OnDestroy();
				return;
			}
		}

		const CRect rect = handler->GetWindowRect(0);
		// Create the windows
		optVideo.Create(WBS_CHILD | WBS_NODRAWFRAME, rect, handler, APP_KIA002); // 
		optGame.Create(WBS_CHILD | WBS_NODRAWFRAME, rect, handler, APP_KIA003);
		optSound.Create(WBS_CHILD | WBS_NODRAWFRAME, rect, handler, APP_KIA004);
		//optCamera.Create(WBS_CHILD | WBS_NODRAWFRAME, rect, handler, APP_KIA005);
		handler->reserve(3);

		CWndButtonTabs::Controller cnt;
		cnt.Caller_id = pButton[0]->m_nIdWnd;
		cnt.Opener = &optVideo;
		handler->InsertItem(cnt);

		cnt.Caller_id = pButton[1]->m_nIdWnd;
		cnt.Opener = &optGame;
		handler->InsertItem(cnt);

		cnt.Caller_id = pButton[2]->m_nIdWnd;
		cnt.Opener = &optSound;
		handler->InsertItem(cnt);

		//cnt.Caller = pButton[3]->m_nIdWnd;
		//cnt.Opener = &optCamera;
		//handler->InsertItem(cnt);

		handler->SetCurSel(0);
	}
	else
	{
		g_WndMng.PutString("There seems to be an issue with this window. Please report this to an admin.");
		OnDestroy();
		return;
	}
	MoveParentCenter();
}

BOOL UIOptionDefault::Initialize(CWndBase* pWndParent, DWORD dwWndId)
{ // APP_KIA001
	return InitDialog(g_Neuz.GetSafeHwnd(), dwWndId, 0, CPoint(0, 0), pWndParent);
}

void UIOptionDefault::OnSize(const UINT nType, const int cx, const int cy) 
{
	CWndNeuz::OnSize(nType, cx, cy);
}

BOOL UIOptionDefault::OnChildNotify(UINT message, UINT nID, LRESULT* pLResult)
{
	switch (nID)
	{
		case WIDC_KIA001:
		case WIDC_KIA002:
		case WIDC_KIA003:
		case WIDC_KIA004:
			if (handler)
				handler->ChangeTab(nID);
			break;
		default:
			break;
	}
	return CWndNeuz::OnChildNotify(message, nID, pLResult);
}



UIOptionVideo::UIOptionVideo() = default;
UIOptionVideo::~UIOptionVideo() = default;

void UIOptionVideo::OnInitialUpdate()
{
	CWndNeuz::OnInitialUpdate();

	CWndComboBox* pWndComboBox = dynamic_cast<CWndComboBox*>(GetDlgItem(WIDC_KIA001));
	pWndComboBox->AddWndStyle(EBS_READONLY);
	pWndComboBox->AddString("(4k) 3840 x 2160");
	pWndComboBox->AddString("(1440p) 2560 x 1440");
	pWndComboBox->AddString("(1080p) 1920 x 1080");
	pWndComboBox->AddString("(720p) 1280 x 720");
	pWndComboBox->AddString("(4:3) 1920 x 1440");
	pWndComboBox->AddString("(4:3) 1600 x 1200");
	pWndComboBox->AddString("(4:3) 1440 x 1080");
	pWndComboBox->AddString("(4:3) 1280 x 960");
	pWndComboBox->AddString("(4:3) 1024 x 768");
	pWndComboBox->AddString("(4:3) 800 x 600");
	pWndComboBox->AddString("(16:10) 1920 x 1200");
	pWndComboBox->AddString("(16:10) 1680 x 1050");
	pWndComboBox->AddString("(16:10) 1280 x 800");
	pWndComboBox->AddString("Custom");
	pWndComboBox->SetCurSel(g_Option.Default_Resolution_Setting);

	pWndComboBox = dynamic_cast<CWndComboBox*>(GetDlgItem(WIDC_KIA002));
	pWndComboBox->AddWndStyle(EBS_READONLY);
	pWndComboBox->AddString("Windowed Mode");
	pWndComboBox->AddString("FullScreen");
	//pWndComboBox->AddString("Borderless CenterWindow");
	//pWndComboBox->AddString("Fullscreen");
	pWndComboBox->SetCurSel(g_Option.m_bStartFullScreen != 0);

	// Object LOD based on range
	pWndComboBox = dynamic_cast<CWndComboBox*>(GetDlgItem(WIDC_KIA003));
	pWndComboBox->AddWndStyle(EBS_READONLY);
	pWndComboBox->AddString("Ultra");
	pWndComboBox->AddString("High");
	pWndComboBox->AddString("Medium");
	pWndComboBox->AddString("Low");
	pWndComboBox->AddString("Very Low");
	pWndComboBox->SetCurSel(g_Option.m_nObjectDetail);

	// Actual objects in camera basde on MD_RANGE etc
	pWndComboBox = dynamic_cast<CWndComboBox*>(GetDlgItem(WIDC_KIA004));
	pWndComboBox->AddWndStyle(EBS_READONLY);
	pWndComboBox->AddString("Ultra");
	pWndComboBox->AddString("High");
	pWndComboBox->AddString("Medium");
	pWndComboBox->AddString("Low");
	pWndComboBox->AddString("Very Low");
	pWndComboBox->SetCurSel(g_Option.m_nObjectDistant);

	// land lod
	pWndComboBox = dynamic_cast<CWndComboBox*>(GetDlgItem(WIDC_KIA005));
	pWndComboBox->AddWndStyle(EBS_READONLY);
	pWndComboBox->AddString("Ultra");
	pWndComboBox->AddString("High");
	pWndComboBox->AddString("Medium");
	pWndComboBox->AddString("Low");
	pWndComboBox->AddString("Very Low");
	pWndComboBox->SetCurSel(g_Option.m_nViewArea);

	// shadwo
	pWndComboBox = dynamic_cast<CWndComboBox*>(GetDlgItem(WIDC_KIA006));
	pWndComboBox->AddWndStyle(EBS_READONLY);
	pWndComboBox->AddString("High");
	pWndComboBox->AddString("Medium");
	pWndComboBox->AddString("Low");
	pWndComboBox->SetCurSel(g_Option.m_nShadow);

	pWndComboBox = dynamic_cast<CWndComboBox*>(GetDlgItem(WIDC_KIA007));
	pWndComboBox->AddWndStyle(EBS_READONLY);
	pWndComboBox->AddString("Off");
	pWndComboBox->AddString("2x");
	pWndComboBox->AddString("4x");
	pWndComboBox->AddString("8x");
	pWndComboBox->AddString("16x");
	pWndComboBox->SetCurSel(g_Option.MultiSampling);


	pWndComboBox = dynamic_cast<CWndComboBox*>(GetDlgItem(WIDC_KIA008));
	pWndComboBox->AddWndStyle(EBS_READONLY);
	pWndComboBox->AddString("Off");
	pWndComboBox->AddString("2x");
	pWndComboBox->AddString("4x");
	pWndComboBox->AddString("8x");
	pWndComboBox->AddString("16x");
	pWndComboBox->SetCurSel(static_cast<unsigned long>(sqrt(g_Option.Anisotropic)));


	pWndComboBox = dynamic_cast<CWndComboBox*>(GetDlgItem(WIDC_KIA009));
	pWndComboBox->AddWndStyle(EBS_READONLY);
	pWndComboBox->AddString("Ultra (4096)");
	pWndComboBox->AddString("High (2048)");
	pWndComboBox->AddString("Medium (1024)");
	pWndComboBox->AddString("Low (512)");
	pWndComboBox->AddString("Very Low (256)");
	pWndComboBox->SetCurSel(g_Option.FarPlane);


	CWndButton * pWndButton;
#ifdef __LinearMipmap
	pWndButton = static_cast<CWndButton*>(GetDlgItem(WIDC_EmptyButton01));
	pWndButton->SetCheck(g_Option.linearMip);
#endif

	//pWndButton = dynamic_cast<CWndButton*>(GetDlgItem(WIDC_KIA009));
	//pWndButton->SetCheck(g_Option.eRenderDist);
	//pWndButton = dynamic_cast<CWndButton*>(GetDlgItem(WIDC_KIA010));
	//pWndButton->SetCheck(g_Option.deathIndication);
#ifdef __DiShader
	pWndButton = static_cast<CWndButton*>(GetDlgItem(WIDC_EmptyButton08));
	pWndButton->SetCheck(g_Option.diShader);
#endif

#ifdef __DayNight
	pWndButton = dynamic_cast<CWndButton*>(GetDlgItem(WIDC_KIA010));
	pWndButton->SetCheck(g_Option.dayNight);
#endif
	pWndButton = dynamic_cast<CWndButton*>(GetDlgItem(WIDC_KIA011));
	pWndButton->SetCheck(g_Option.m_nWeatherEffect);

	pWndButton = dynamic_cast<CWndButton*>(GetDlgItem(WIDC_KIA012));
	pWndButton->SetCheck(g_Option.m_bSFXRender);

	//pWndButton = dynamic_cast<CWndButton*>(GetDlgItem(WIDC_KIA013));
	//pWndButton->SetCheck(g_Option.m_bSFXRenderOff);

	// fade in
	// other shit
}


BOOL UIOptionVideo::OnChildNotify(UINT message, UINT nID, LRESULT* pLResult)
{
	CWndButton* pWndButton;
	CWndComboBox* pWndComboBox;
	switch (nID)
	{
		case WIDC_KIA001:
			if (message == WNM_SELCHANGE || message == EN_CHANGE)
			{
				pWndComboBox = dynamic_cast<CWndComboBox*>(GetDlgItem(WIDC_KIA001));
				if (g_Option.Default_Resolution_Setting == pWndComboBox->GetCurSel())
					break;

				if (pWndComboBox->GetCurSel() == 13 || g_Option.m_bStartFullScreen)
				{
					pWndComboBox->SetCurSel(g_Option.Default_Resolution_Setting);
					break;
				}

				g_Option.Default_Resolution_Setting = pWndComboBox->GetCurSel();
				switch (g_Option.Default_Resolution_Setting)
				{
					case 0: g_Option.m_nResWidth = 3840; g_Option.m_nResHeight = 2160; break;
					case 1: g_Option.m_nResWidth = 2560; g_Option.m_nResHeight = 1440; break;
					case 2: g_Option.m_nResWidth = 1920; g_Option.m_nResHeight = 1080; break;
					case 3: g_Option.m_nResWidth = 1280; g_Option.m_nResHeight = 720; break;
					case 4: g_Option.m_nResWidth = 1920; g_Option.m_nResHeight = 1440; break;
					case 5: g_Option.m_nResWidth = 1600; g_Option.m_nResHeight = 1200; break;
					case 6: g_Option.m_nResWidth = 1440; g_Option.m_nResHeight = 1080; break;
					case 7: g_Option.m_nResWidth = 1280; g_Option.m_nResHeight = 960; break;
					case 8: g_Option.m_nResWidth = 1024; g_Option.m_nResHeight = 768; break;
					case 9: g_Option.m_nResWidth = 800; g_Option.m_nResHeight = 600; break;
					case 10: g_Option.m_nResWidth = 1920; g_Option.m_nResHeight = 1200; break;
					case 11: g_Option.m_nResWidth = 1680; g_Option.m_nResHeight = 1050; break;
					case 12: g_Option.m_nResWidth = 1280; g_Option.m_nResHeight = 800; break;
					default: break;
				}
				//g_pD3dApp->ChangeResolution();
			}
			break;

		case WIDC_KIA002:
			if (message == WNM_SELCHANGE || message == EN_CHANGE)
			{
				pWndComboBox = dynamic_cast<CWndComboBox*>(GetDlgItem(WIDC_KIA002));
				//const auto old = g_Option.m_bStartFullScreen;
				//g_Option.m_bStartFullScreen= pWndComboBox->GetCurSel();
				//if (!g_pD3dApp->ChangeWindowMode()) { g_WndMng.PutString("we put you to a different and supported setting. sorry noob."); g_Option.windowType = old; }
			}
			break;

		case WIDC_KIA003:
			if (message == WNM_SELCHANGE || message == EN_CHANGE)
			{
				pWndComboBox = dynamic_cast<CWndComboBox*>(GetDlgItem(WIDC_KIA003));
				if (pWndComboBox) 
					g_Option.m_nObjectDetail = pWndComboBox->GetCurSel();
			}
			break;

		case WIDC_KIA004:
			if (message == WNM_SELCHANGE || message == EN_CHANGE)
			{
				pWndComboBox = dynamic_cast<CWndComboBox*>(GetDlgItem(WIDC_KIA004));
				if (pWndComboBox) 
					g_Option.m_nObjectDistant = pWndComboBox->GetCurSel(); 
			}
			break;

		case WIDC_KIA005:
			if (message == WNM_SELCHANGE || message == EN_CHANGE)
			{
				pWndComboBox = dynamic_cast<CWndComboBox*>(GetDlgItem(WIDC_KIA005));
				if (pWndComboBox) 
					g_Option.m_nViewArea = pWndComboBox->GetCurSel(); 
				SetLODDetail(g_Option.m_nViewArea);
			}
			break;

		case WIDC_KIA006:
			if (message == WNM_SELCHANGE || message == EN_CHANGE)
			{
				pWndComboBox = dynamic_cast<CWndComboBox*>(GetDlgItem(WIDC_KIA006));
				if (pWndComboBox)
				{
					g_Option.m_nShadow = pWndComboBox->GetCurSel();
					if (g_Option.m_nShadow < 2) 
						CreateShadowMap(m_pApp->m_pd3dDevice, g_Neuz.m_d3dpp.BackBufferFormat);
				}
			}
			break;

		case WIDC_KIA007:
			if (message == WNM_SELCHANGE || message == EN_CHANGE)
			{
				pWndComboBox = dynamic_cast<CWndComboBox*>(GetDlgItem(WIDC_KIA007));
				g_Option.MultiSampling = pWndComboBox->GetCurSel();
				//if (!g_pD3dApp->ResetAntiAliasing()) 
				//	g_WndMng.PutString("we put you to a different and supported setting. sorry noob. v-v"); 
			}
			break;

		case WIDC_KIA008:
			if (message == WNM_SELCHANGE || message == EN_CHANGE)
			{
				pWndComboBox = dynamic_cast<CWndComboBox*>(GetDlgItem(WIDC_KIA008));
				if (pow(2, pWndComboBox->GetCurSel()) > g_pD3dApp->m_d3dCaps.MaxAnisotropy) 
					g_WndMng.PutString("Computer does not support this level of Anisotropy."); 
				else 
					g_Option.Anisotropic = pow(2, pWndComboBox->GetCurSel());
			}
			break;

		case WIDC_KIA009:
			if (message == WNM_SELCHANGE || message == EN_CHANGE)
			{
				pWndComboBox = dynamic_cast<CWndComboBox*>(GetDlgItem(WIDC_KIA009));
				g_Option.FarPlane = pWndComboBox->GetCurSel();
				switch (g_Option.FarPlane)
				{
					case 0: CWorld::m_fFarPlane = 4096.f; break;
					case 1: CWorld::m_fFarPlane = 2048.f; break;
					default:
					case 2: CWorld::m_fFarPlane = 1024.f; break;
					case 3: CWorld::m_fFarPlane = 512.f; break;	
					case 4: CWorld::m_fFarPlane = 256.f; break;
				}
				if (g_pPlayer)
				{
					if (auto* world = g_pPlayer->GetWorld())
						world->m_fFogEndValue = CWorld::m_fFarPlane / 1.5f;
				}
			}
			break;

//#ifdef __RenderDistance
//		case WIDC_EmptyButton02:
//			pWndButton = static_cast<CWndButton*>(GetDlgItem(WIDC_EmptyButton02));
//			g_Option.eRenderDist = pWndButton->GetCheck();
//			break;
//#endif
//#ifdef __CloseToDeathIndicator
//		case WIDC_EmptyButton03:
//			pWndButton = static_cast<CWndButton*>(GetDlgItem(WIDC_EmptyButton03));
//			g_Option.deathIndication = pWndButton->GetCheck();
//			break;
//#endif
//#ifdef __DiShader
//		case WIDC_EmptyButton08:
//			pWndButton = static_cast<CWndButton*>(GetDlgItem(WIDC_EmptyButton08));
//			g_Option.diShader = pWndButton->GetCheck();
//			break;
//#endif
#ifdef __DayNight
		case WIDC_KIA010:
			pWndButton = dynamic_cast<CWndButton*>(GetDlgItem(WIDC_KIA010));
			g_Option.dayNight = pWndButton->GetCheck();
			g_WorldMng.Get()->InitWorldEnvir();
			break;
#endif
		case WIDC_KIA011:
				pWndButton = dynamic_cast<CWndButton*>(GetDlgItem(WIDC_KIA011));
				g_Option.m_nWeatherEffect = pWndButton->GetCheck();
				break;
	
		case WIDC_KIA012:
			pWndButton = dynamic_cast<CWndButton*>(GetDlgItem(WIDC_KIA012));
			g_Option.m_bSFXRender = pWndButton->GetCheck();
			break;
		case WIDC_OK:
			Destroy();
		default: break;
	}
	return CWndNeuz::OnChildNotify(message, nID, pLResult);
}

BOOL UIOptionVideo::Initialize(CWndBase* pWndParent, DWORD)
{
	return InitDialog(g_Neuz.GetSafeHwnd(), APP_KIA002, 0, CPoint(0, 0), pWndParent);
}

void UIOptionVideo::OnSize(UINT nType, int cx, int cy)
{
	CWndNeuz::OnSize(nType, cx, cy);
}




UIOptionSound::UIOptionSound() = default;
UIOptionSound::~UIOptionSound() = default;
void UIOptionSound::OnInitialUpdate()
{
	CWndNeuz::OnInitialUpdate();

	for (int i = 0; i < 4; ++i)
		wnd_ctrl[i] = GetWndCtrl(WIDC_KIA000 + i);

	m_Texture.LoadTexture(g_Neuz.GetDevice(), MakePath(DIR_THEME, "WndVolumeBar.tga"), 0xffff00ff, TRUE);
	m_TexturePt.LoadTexture(g_Neuz.GetDevice(), MakePath(DIR_THEME, "ButtSpin.tga"), 0xffffffff, TRUE);
	m_nStep[0] = static_cast<int>(g_Option.m_fEffectVolume * 100);
	m_nStep[1] = static_cast<int>(g_Option.m_fBGMVolume * 100);
	m_nStep[2] = static_cast<int>(g_Option.m_fAmbiVolume * 100);
	m_nStep[3] = static_cast<int>(g_Option.m_fVoiceVol * 100);


	CWndButton* pButton = dynamic_cast<CWndButton*>(GetDlgItem(WIDC_KIA004));
	if (pButton)
		pButton->SetCheck(g_Option.m_bBattleBGM);
}

BOOL UIOptionSound::OnChildNotify(UINT message, UINT nID, LRESULT* pLResult)
{
	CWndButton* button;
	switch (nID)
	{	
		case WIDC_KIA004:
			button = dynamic_cast<CWndButton*>(GetDlgItem(WIDC_KIA004));
			g_Option.m_bBattleBGM = button->GetCheck();
			break;
		default: break;
	}
	return CWndNeuz::OnChildNotify(message, nID, pLResult);
}


void UIOptionSound::OnDraw(C2DRender* p2DRender)
{
	for (int i = 0; i < 4; ++i)
	{
		if (wnd_ctrl[i])
		{
			const CPoint pt1 = wnd_ctrl[i]->rect.TopLeft();
			const CPoint pt2 = wnd_ctrl[i]->rect.BottomRight() - wnd_ctrl[i]->rect.TopLeft();
			p2DRender->RenderFillRect(wnd_ctrl[i]->rect, 0);
			m_Texture.Render(p2DRender, pt1, pt2);

			CPoint pt = pt1;
			pt.x += GetStepPos(m_nStep[i], wnd_ctrl[i]->rect.right - wnd_ctrl[i]->rect.left, 100).x;
			m_TexturePt.Render(p2DRender, pt, CPoint(16, 16));
		}
	}
}

BOOL UIOptionSound::Initialize(CWndBase* pWndParent, DWORD)
{
	return InitDialog(g_Neuz.GetSafeHwnd(), APP_KIA004, 0, CPoint(0, 0), pWndParent);
}

void UIOptionSound::OnSize(const UINT nType, const int cx, const int cy)
{
	CWndNeuz::OnSize(nType, cx, cy);
}

void UIOptionSound::OnLButtonUp(UINT nFlags, CPoint point)
{
	PLAYSND(SND_NONE);
	ReleaseCapture();
	for (bool& i : m_bLButtonClick)
		i = false;
}

void UIOptionSound::OnLButtonDown(UINT nFlags, CPoint point)
{
	SetCapture();

	for (int i = 0; i < 4; ++i)
	{
		const int nResult = GetSliderStep(i, m_nStep[i], point);
		if (nResult == -1)
		{
			m_bLButtonClick[i] = true;
			return;
		}
		if (nResult == 1)
		{
			switch (i)
			{
				case 0:
				{
					g_Option.m_fBGMVolume = m_nStep[1] * 0.01f;
					SetVolume(g_Option.m_fBGMVolume);
					break;
				}
				case 1:
				{
					g_Option.m_fEffectVolume = m_nStep[i] * 0.01f;
					g_SoundMng.m_nSoundVolume = static_cast<int>(-(1.0f - g_Option.m_fEffectVolume) * 5000);
					break;
				}
				default:
					break;
			}
		}
	}
}

void UIOptionSound::OnMouseMove(UINT nFlags, CPoint point)
{
	for (int i = 0; i < 4; ++i)
	{
		if (m_bLButtonClick[i])
		{
			GetRangeSlider(i, m_nStep[i], point);

			if (i == 0)
			{
				g_Option.m_fBGMVolume = m_nStep[i] * 0.01f;
				SetVolume(g_Option.m_fBGMVolume);
			}
			else if (i == 1)
			{
				g_Option.m_fEffectVolume = m_nStep[i] * 0.01f;
				g_SoundMng.m_nSoundVolume = (int)(-(1.0f - g_Option.m_fEffectVolume) * 5000);
			}
		}
	}
}

CPoint UIOptionSound::GetStepPos(const int nStep, const int nWidth, const int nDivision)
{
	return nStep * (nWidth / (nDivision + 1));
}

int UIOptionSound::GetSliderStep(const DWORD dwWndId, int& nStep, const CPoint point) const
{
	if (!wnd_ctrl[dwWndId])
		return -1;

	CRect crect = wnd_ctrl[dwWndId]->rect;
	crect.left += GetStepPos(nStep, wnd_ctrl[dwWndId]->rect.right - wnd_ctrl[dwWndId]->rect.left, 100).x;
	crect.right = crect.left + 1;

	if (PtInRect(crect, point))
		return -1;

	crect = wnd_ctrl[dwWndId]->rect;
	if (PtInRect(crect, point))
	{
		if (const int nWidth = wnd_ctrl[dwWndId]->rect.right - wnd_ctrl[dwWndId]->rect.left; point.x > wnd_ctrl[dwWndId]->rect.left + GetStepPos(nStep, nWidth, 100).x)
			nStep += 1;
		else
			nStep -= 1;
		return 1;
	}
	return 0;
}

void UIOptionSound::GetRangeSlider(const DWORD dwWndId, int& nStep, const CPoint point) const
{
	if (!wnd_ctrl[dwWndId])
		return;

	const int nWidth = wnd_ctrl[dwWndId]->rect.right - wnd_ctrl[dwWndId]->rect.left;
	if (point.x > wnd_ctrl[dwWndId]->rect.left + GetStepPos(nStep, nWidth, 100).x)
		nStep += 1;
	if (point.x < wnd_ctrl[dwWndId]->rect.left + GetStepPos(nStep, nWidth, 100).x)
		nStep -= 1;

	if (nStep < 0)
		nStep = 0;

	if (nStep > 100)
		nStep = 100;
}





UIOptionGame::UIOptionGame() = default;
UIOptionGame::~UIOptionGame() = default;
void UIOptionGame::OnInitialUpdate()
{
	CWndNeuz::OnInitialUpdate();

	// trade
	CWndComboBox* comboBox = dynamic_cast<CWndComboBox*>(GetDlgItem(WIDC_KIA000));
	comboBox->AddWndStyle(EBS_READONLY);
	comboBox->AddString("No");
	comboBox->AddString("Friends Only");
	//comboBox->AddString("Friends + Guild");
	comboBox->AddString("Everyone");
	comboBox->SetCurSel(g_Option.m_bTrade);

	//Say / Whisper
	comboBox = dynamic_cast<CWndComboBox*>(GetDlgItem(WIDC_KIA001));
	comboBox->AddWndStyle(EBS_READONLY);
	comboBox->AddString("No");
	comboBox->AddString("Friends Only");
	//comboBox->AddString("Friends + Guild + Party");
	comboBox->AddString("Everyone");
	comboBox->SetCurSel(g_Option.m_bSay);

	//Party Invite
	comboBox = dynamic_cast<CWndComboBox*>(GetDlgItem(WIDC_KIA002));
	comboBox->AddWndStyle(EBS_READONLY);
	comboBox->AddString("No");
	comboBox->AddString("Friends Only");
	comboBox->AddString("Everyone");
	comboBox->SetCurSel(g_Option.m_bParty);

	//Equip denial
	comboBox = dynamic_cast<CWndComboBox*>(GetDlgItem(WIDC_KIA003));
	comboBox->AddWndStyle(EBS_READONLY);
	comboBox->AddString("No");
	comboBox->AddString("Friends Only");
	comboBox->AddString("Everyone");

	int select = 0;
	if (!g_pPlayer->IsMode(EQUIP_DENIAL_MODE) && !g_pPlayer->IsMode(EQUIP_DENIAL_FRIEND_MODE))
		select = 2;
	else if (g_pPlayer->IsMode(EQUIP_DENIAL_FRIEND_MODE))
		select = 1;
	comboBox->SetCurSel(select);


	// Friend Req
	comboBox = dynamic_cast<CWndComboBox*>(GetDlgItem(WIDC_KIA004));
	comboBox->AddWndStyle(EBS_READONLY);
	comboBox->AddString("No");
	comboBox->AddString("Guild/Party");
	comboBox->AddString("Everyone");
	comboBox->SetCurSel(g_Option.m_bMessenger);

	// Damage Render
	comboBox = dynamic_cast<CWndComboBox*>(GetDlgItem(WIDC_KIA005));
	comboBox->AddWndStyle(EBS_READONLY);
	comboBox->AddString("Off");
	comboBox->AddString("Default");
	comboBox->AddString("Space");
	comboBox->AddString("Comma");
	comboBox->AddString("Period");
	comboBox->SetCurSel(g_Option.m_bDamageRender);

	// Pet View
	comboBox = dynamic_cast<CWndComboBox*>(GetDlgItem(WIDC_KIA006));
	comboBox->AddWndStyle(EBS_READONLY);
	comboBox->AddString("Default");
	comboBox->AddString("Alt + Click");
	comboBox->AddString("Hide");
	comboBox->SetCurSel(g_Option.holdAltToClickPet);

	// npc View
	comboBox = dynamic_cast<CWndComboBox*>(GetDlgItem(WIDC_KIA007));
	comboBox->AddWndStyle(EBS_READONLY);
	comboBox->AddString("Default");
	comboBox->AddString("Alt + Click");
	comboBox->AddString("Hide");
	comboBox->SetCurSel(g_Option.holdAltToClickNPC);

	// Player View
	comboBox = dynamic_cast<CWndComboBox*>(GetDlgItem(WIDC_KIA008));
	comboBox->AddWndStyle(EBS_READONLY);
	comboBox->AddString("Default");
	comboBox->AddString("Hide Names");
	comboBox->AddString("Hide Players");
	comboBox->SetCurSel(g_Option.m_nOtherPlayerName);

	// Heal Render

	// player Name
	CWndButton* pButton = dynamic_cast<CWndButton*>(GetDlgItem(WIDC_KIA009));
	pButton->SetCheck(g_Option.m_nPlayerName);

	// Monster Name
	pButton = dynamic_cast<CWndButton*>(GetDlgItem(WIDC_KIA010));
	pButton->SetCheck(g_Option.m_nMonName);

	// guild invite
	pButton = dynamic_cast<CWndButton*>(GetDlgItem(WIDC_KIA011));
	pButton->SetCheck(g_Option.m_bGuildInviteDecline);

	// Ignore npc
	pButton = dynamic_cast<CWndButton*>(GetDlgItem(WIDC_KIA012));
	pButton->SetCheck(g_Option.IgnoreNPCBubbles);

	// messenger join notification
	pButton = dynamic_cast<CWndButton*>(GetDlgItem(WIDC_KIA013));
	pButton->SetCheck(g_Option.m_bMessengerJoin);

	// Auto attack
	pButton = dynamic_cast<CWndButton*>(GetDlgItem(WIDC_KIA014));
	pButton->SetCheck(g_Option.m_bAutoAttack);

	// Detailed skills
	pButton = dynamic_cast<CWndButton*>(GetDlgItem(WIDC_KIA015));
	pButton->SetCheck(g_Option.m_bDetailedSkills);

	// global
	pButton = dynamic_cast<CWndButton*>(GetDlgItem(WIDC_KIA016));
	pButton->SetCheck(!g_Option.Disable_Global_Announce_Drop);
	pButton = dynamic_cast<CWndButton*>(GetDlgItem(WIDC_KIA017));
	pButton->SetCheck(!g_Option.Disable_Global_Announce_UpgradeMax);
	pButton = dynamic_cast<CWndButton*>(GetDlgItem(WIDC_KIA018));
	pButton->SetCheck(!g_Option.Disable_Global_Announce_BossKill);
	pButton = dynamic_cast<CWndButton*>(GetDlgItem(WIDC_KIA019));
	pButton->SetCheck(!g_Option.Disable_Global_Announce_LevelMax);

	// Language filter
	pButton = dynamic_cast<CWndButton*>(GetDlgItem(WIDC_KIA020));
	pButton->SetCheck(g_Option.m_nSlangWord);

	// transluce


	// ItemName
	pButton = dynamic_cast<CWndButton*>(GetDlgItem(WIDC_KIA022));
	pButton->SetCheck(g_Option.ViewItemNames);
}

BOOL UIOptionGame::OnChildNotify(UINT message, UINT nID, LRESULT* pLResult)
{
	CWndButton* pWndButton;
	CWndComboBox* pWndComboBox;
	switch (nID)
	{
		case WIDC_KIA000:
			if (message == WNM_SELCHANGE || message == EN_CHANGE)
			{
				pWndComboBox = dynamic_cast<CWndComboBox*>(GetDlgItem(WIDC_KIA000));
				if (pWndComboBox) 
					g_Option.m_bTrade = pWndComboBox->GetCurSel();
			}
			break;

		case WIDC_KIA001:
			if (message == WNM_SELCHANGE || message == EN_CHANGE)
			{
				pWndComboBox = dynamic_cast<CWndComboBox*>(GetDlgItem(WIDC_KIA001));
				if (pWndComboBox) 
					g_Option.m_bSay = pWndComboBox->GetCurSel();
			}
			break;

		case WIDC_KIA002:
			if (message == WNM_SELCHANGE || message == EN_CHANGE)
			{
				pWndComboBox = dynamic_cast<CWndComboBox*>(GetDlgItem(WIDC_KIA002));
				if (pWndComboBox) 
					g_Option.m_bParty = pWndComboBox->GetCurSel();
			}
			break;

		case WIDC_KIA003:
			if (message == WNM_SELCHANGE || message == EN_CHANGE)
			{
				pWndComboBox = dynamic_cast<CWndComboBox*>(GetDlgItem(WIDC_KIA003));
				if (pWndComboBox) 
					g_DPlay.SendQueryEquipSetting(pWndComboBox->GetCurSel());
			}
			break;

		// Friend req
		case WIDC_KIA004:
			if (message == WNM_SELCHANGE || message == EN_CHANGE)
			{
				pWndComboBox = dynamic_cast<CWndComboBox*>(GetDlgItem(WIDC_KIA004));
				if (pWndComboBox) 
					g_Option.m_bMessenger = pWndComboBox->GetCurSel(); 
			}
			break;

		case WIDC_KIA005:
			if (message == WNM_SELCHANGE || message == EN_CHANGE)
			{
				pWndComboBox = dynamic_cast<CWndComboBox*>(GetDlgItem(WIDC_KIA005));
				if (pWndComboBox)
					g_Option.m_bDamageRender = pWndComboBox->GetCurSel();
			}
			break;

		case WIDC_KIA006:
			if (message == WNM_SELCHANGE || message == EN_CHANGE)
			{
				pWndComboBox = dynamic_cast<CWndComboBox*>(GetDlgItem(WIDC_KIA006));
				if (pWndComboBox)
					g_Option.holdAltToClickPet = static_cast<unsigned char>(pWndComboBox->GetCurSel());
			}
			break;

		case WIDC_KIA007:
			if (message == WNM_SELCHANGE || message == EN_CHANGE)
			{
				pWndComboBox = dynamic_cast<CWndComboBox*>(GetDlgItem(WIDC_KIA007));
				if (pWndComboBox)
					g_Option.holdAltToClickNPC = static_cast<unsigned char>(pWndComboBox->GetCurSel());
			}
			break;

		case WIDC_KIA008:
			if (message == WNM_SELCHANGE || message == EN_CHANGE)
			{
				pWndComboBox = dynamic_cast<CWndComboBox*>(GetDlgItem(WIDC_KIA008));
				if (pWndComboBox)
					g_Option.m_nOtherPlayerName = pWndComboBox->GetCurSel();
			}
			break;

		case WIDC_KIA009:
			pWndButton = dynamic_cast<CWndButton*>(GetDlgItem(WIDC_KIA009));
			g_Option.m_nPlayerName = pWndButton->GetCheck();
			break;
		case WIDC_KIA010:
			pWndButton = dynamic_cast<CWndButton*>(GetDlgItem(WIDC_KIA010));
			g_Option.m_nMonName = pWndButton->GetCheck();
			break;
		case WIDC_KIA011:
			pWndButton = dynamic_cast<CWndButton*>(GetDlgItem(WIDC_KIA011));
			g_Option.m_bGuildInviteDecline = pWndButton->GetCheck();
			break;
		case WIDC_KIA012:
			pWndButton = dynamic_cast<CWndButton*>(GetDlgItem(WIDC_KIA012));
			g_Option.IgnoreNPCBubbles = pWndButton->GetCheck();
			break;
		case WIDC_KIA013:
			pWndButton = dynamic_cast<CWndButton*>(GetDlgItem(WIDC_KIA013));
			g_Option.m_bMessengerJoin = pWndButton->GetCheck();
			break;
		case WIDC_KIA014:
			pWndButton = dynamic_cast<CWndButton*>(GetDlgItem(WIDC_KIA014));
			g_Option.m_bAutoAttack = pWndButton->GetCheck();
			break;
		case WIDC_KIA015:
			pWndButton = dynamic_cast<CWndButton*>(GetDlgItem(WIDC_KIA015));
			g_Option.m_bDetailedSkills = pWndButton->GetCheck();
			break;
		case WIDC_KIA016:
			pWndButton = dynamic_cast<CWndButton*>(GetDlgItem(WIDC_KIA016));
			g_Option.Disable_Global_Announce_Drop = !pWndButton->GetCheck();
			break;
		case WIDC_KIA017:
			pWndButton = dynamic_cast<CWndButton*>(GetDlgItem(WIDC_KIA017));
			g_Option.Disable_Global_Announce_UpgradeMax = !pWndButton->GetCheck();
			break;
		case WIDC_KIA018:
			pWndButton = dynamic_cast<CWndButton*>(GetDlgItem(WIDC_KIA018));
			g_Option.Disable_Global_Announce_BossKill = !pWndButton->GetCheck();
			break;
		case WIDC_KIA019:
			pWndButton = dynamic_cast<CWndButton*>(GetDlgItem(WIDC_KIA019));
			g_Option.Disable_Global_Announce_LevelMax = !pWndButton->GetCheck();
			break;
		case WIDC_KIA020:
			pWndButton = dynamic_cast<CWndButton*>(GetDlgItem(WIDC_KIA019));
			g_Option.m_nSlangWord = pWndButton->GetCheck();
			{
				CWndChat* pWndChat = (CWndChat*)g_WndMng.GetApplet(APP_COMMUNICATION_CHAT);
				if (pWndChat)
					pWndChat->ToggleFilter();
			}

			break;

			// custom transl
			//
		// item names
		case WIDC_KIA022:
			pWndButton = dynamic_cast<CWndButton*>(GetDlgItem(WIDC_KIA022));
			g_Option.ViewItemNames = pWndButton->GetCheck();
			break;

		default:
			break;
	}
	return CWndNeuz::OnChildNotify(message, nID, pLResult);
}


BOOL UIOptionGame::Initialize(CWndBase* pWndParent, DWORD)
{
	return InitDialog(g_Neuz.GetSafeHwnd(), APP_KIA003, 0, CPoint(0, 0), pWndParent);
}

void UIOptionGame::OnSize(UINT nType, int cx, int cy)
{
	CWndNeuz::OnSize(nType, cx, cy);
}


UIOptionCamera::UIOptionCamera() = default;
UIOptionCamera::~UIOptionCamera() = default;
BOOL UIOptionCamera::Initialize(CWndBase* pWndParent, DWORD)
{
	return InitDialog(g_Neuz.GetSafeHwnd(), APP_KIA005, 0, CPoint(0, 0), pWndParent);
}

void UIOptionCamera::OnSize(UINT nType, int cx, int cy)
{
	CWndNeuz::OnSize(nType, cx, cy);
}


BOOL UIOptionCamera::OnChildNotify(UINT message, UINT nID, LRESULT* pLResult)
{
	return CWndNeuz::OnChildNotify(message, nID, pLResult);
}

void UIOptionCamera::OnInitialUpdate()
{
	CWndNeuz::OnInitialUpdate();
	const CRect rectRoot = m_pWndRoot->GetLayoutRect();
	const CPoint point(rectRoot.right - GetWindowRect().Width(), 110);
	Move(point);
	MoveParentCenter();
}

#else
CWndTotalOption::CWndTotalOption() 
{ 
} 
CWndTotalOption::~CWndTotalOption() 
{ 
} 

void CWndTotalOption::UpdateDataAll()
{
	//m_OptTabVideoSnd
}

void CWndTotalOption::OnDraw( C2DRender* p2DRender ) 
{ 
} 
void CWndTotalOption::OnInitialUpdate() 
{ 
	CWndNeuz::OnInitialUpdate(); 

	//	여기에 코딩하면 됩니다
	CWndTabCtrl* pWndTabCtrl = (CWndTabCtrl*)GetDlgItem( WIDC_TABCTRL1 );
	CRect rect = GetClientRect();
	rect.left = 5;
	rect.top = 0;

	
	
#if __VER >= 12 // __UPDATE_OPT
	m_OptTabVideoSnd.Create( WBS_CHILD | WBS_NODRAWFRAME, rect, pWndTabCtrl, APP_OPTEX_AV12);
	m_OptTabGame.Create( WBS_CHILD | WBS_NODRAWFRAME, rect, pWndTabCtrl, APP_OPTEX_GAME12);
#else
	m_OptTabVideoSnd.Create( WBS_CHILD | WBS_NODRAWFRAME, rect, pWndTabCtrl, APP_OPTEX_AV );
	m_OptTabGame.Create( WBS_CHILD | WBS_NODRAWFRAME, rect, pWndTabCtrl, APP_OPTEX_GAME );
	m_OptTabEtc.Create( WBS_CHILD | WBS_NODRAWFRAME, rect, pWndTabCtrl, APP_OPTEX_ETC );
#ifdef __SFX_OPT
	m_OptTabSound.Create( WBS_CHILD | WBS_NODRAWFRAME, rect, pWndTabCtrl, APP_OPTEX_SOUND);
#endif
#endif
	WTCITEM tabTabItem;
	tabTabItem.mask = WTCIF_TEXT | WTCIF_PARAM;

#if __VER >= 12 // __UPDATE_OPT
	tabTabItem.pszText = prj.GetText(TID_TOOLTIP_OPT_VIDEOAUDIO);
	//tabTabItem.pszText = prj.GetText(TID_APP_OPTION_VIDEO);
	tabTabItem.pWndBase = &m_OptTabVideoSnd;
	pWndTabCtrl->InsertItem( 0, &tabTabItem );

	tabTabItem.pszText = prj.GetText(TID_TOOLTIP_OPT_GAME);
	//tabTabItem.pszText = prj.GetText(TID_APP_OPTION_GAME);
	tabTabItem.pWndBase = &m_OptTabGame;
	pWndTabCtrl->InsertItem( 1, &tabTabItem );
#else
	tabTabItem.pszText = prj.GetText(TID_TOOLTIP_OPT_VIDEOAUDIO);
	//tabTabItem.pszText = prj.GetText(TID_APP_OPTION_VIDEO);
	tabTabItem.pWndBase = &m_OptTabVideoSnd;
	pWndTabCtrl->InsertItem( 0, &tabTabItem );

	tabTabItem.pszText = prj.GetText(TID_TOOLTIP_OPT_ETC);
	//tabTabItem.pszText = prj.GetText(TID_APP_OPTION_ETC);
	tabTabItem.pWndBase = &m_OptTabEtc;
	pWndTabCtrl->InsertItem( 1, &tabTabItem );
	
	tabTabItem.pszText = prj.GetText(TID_TOOLTIP_OPT_GAME);
	//tabTabItem.pszText = prj.GetText(TID_APP_OPTION_GAME);
	tabTabItem.pWndBase = &m_OptTabGame;
	pWndTabCtrl->InsertItem( 2, &tabTabItem );
#ifdef __SFX_OPT
	tabTabItem.pszText = prj.GetText(TID_TOOLTIP_OPT_SOUND);
	tabTabItem.pWndBase = &m_OptTabSound;
	pWndTabCtrl->InsertItem( 3, &tabTabItem );
#endif
#endif
	MoveParentCenter();	
} 
// 처음 이 함수를 부르면 윈도가 열린다.
BOOL CWndTotalOption::Initialize( CWndBase* pWndParent, DWORD dwWndId ) 
{ 
	return CWndNeuz::InitDialog( g_Neuz.GetSafeHwnd(), dwWndId, 0, CPoint( 0, 0 ), pWndParent );
} 

BOOL CWndTotalOption::OnCommand( UINT nID, DWORD dwMessage, CWndBase* pWndBase ) 
{ 
	return CWndNeuz::OnCommand( nID, dwMessage, pWndBase ); 
} 
void CWndTotalOption::OnSize( UINT nType, int cx, int cy ) \
{ 
	CWndNeuz::OnSize( nType, cx, cy ); 
} 
void CWndTotalOption::OnLButtonUp( UINT nFlags, CPoint point ) 
{ 
} 
void CWndTotalOption::OnLButtonDown( UINT nFlags, CPoint point ) 
{ 
} 
BOOL CWndTotalOption::OnChildNotify( UINT message, UINT nID, LRESULT* pLResult ) 
{ 
	switch( nID )
	{
	}
		
	return CWndNeuz::OnChildNotify( message, nID, pLResult ); 
} 

CWndOption::CWndOption() 
{ 
} 
CWndOption::~CWndOption() 
{ 
} 
void CWndOption::OnDraw( C2DRender* p2DRender ) 
{ 
} 
void CWndOption::OnInitialUpdate() 
{ 
	CWndNeuz::OnInitialUpdate(); 

	CWndButton* pWndAlpha = (CWndButton*)GetDlgItem( WIDC_CHECK1 );
	pWndAlpha->SetCheck( g_Option.m_nWindowAlpha == 255 ? FALSE : TRUE);
	CWndButton* pWndButton[ 4 ];

	pWndButton[ 0 ] = (CWndButton*)GetDlgItem( WIDC_RADIO1 );
	pWndButton[ 1 ] = (CWndButton*)GetDlgItem( WIDC_RADIO2 );
	pWndButton[ 0 ]->SetGroup( TRUE );
	pWndButton[ g_Option.m_nSlangWord ]->SetCheck( TRUE );



	// 인터페이스 방식(구버전이 디폴트)
	pWndButton[ 0 ] = (CWndButton*)GetDlgItem( WIDC_RADIO7 );
	pWndButton[ 1 ] = (CWndButton*)GetDlgItem( WIDC_RADIO8 );
#ifdef __Y_INTERFACE_VER3
	pWndButton[ 2 ] = (CWndButton*)GetDlgItem( WIDC_RADIO12 );
#endif //__Y_INTERFACE_VER3
	pWndButton[ 0 ]->SetGroup( TRUE );
	pWndButton[ g_Option.m_nInterface ]->SetCheck( TRUE );

	pWndButton[ 0 ] = (CWndButton*)GetDlgItem( WIDC_CHECK4 );
	if(pWndButton[ 0 ])
	pWndButton[ 0 ]->SetCheck( g_Option.m_bCameraLock );

	// 비행시 롤링 효과.
	CWndButton* pWndRoll = (CWndButton*)GetDlgItem( WIDC_CHECK3 );		
	pWndRoll->SetCheck( g_Option.m_bRollEffect );

	#if __VER >= 11 // __ADD_ZOOMOPT
	CWndButton* pWndZoom = (CWndButton*)GetDlgItem( WIDC_CHECK5 );		
	pWndZoom->SetCheck(!g_Option.m_bZoomLimit);
	#endif
	CRect rectRoot = m_pWndRoot->GetLayoutRect();
	CRect rectWindow = GetWindowRect();
	CPoint point( rectRoot.right - rectWindow.Width(), 110 );
	Move( point );
	MoveParentCenter();
} 
// 처음 이 함수를 부르면 윈도가 열린다.
BOOL CWndOption::Initialize( CWndBase* pWndParent, DWORD /*dwWndId*/ ) 
{ 
	// Daisy에서 설정한 리소스로 윈도를 연다.
	return CWndNeuz::InitDialog( g_Neuz.GetSafeHwnd(), APP_OPTION_ETC, 0, CPoint( 0, 0 ), pWndParent );
} 
/*
  직접 윈도를 열때 사용 
BOOL CWndOption::Initialize( CWndBase* pWndParent, DWORD dwWndId ) 
{ 
	CRect rectWindow = m_pWndRoot->GetWindowRect(); 
	CRect rect( 50 ,50, 300, 300 ); 
	SetTitle( _T( "title" ) ); 
	return CWndNeuz::Create( WBS_THICKFRAME | WBS_MOVE | WBS_SOUND | WBS_CAPTION, rect, pWndParent, dwWndId ); 
} 
*/
BOOL CWndOption::OnCommand( UINT nID, DWORD dwMessage, CWndBase* pWndBase ) 
{ 
	return CWndNeuz::OnCommand( nID, dwMessage, pWndBase ); 
} 
void CWndOption::OnSize( UINT nType, int cx, int cy ) \
{ 
	CWndNeuz::OnSize( nType, cx, cy ); 
} 
void CWndOption::OnLButtonUp( UINT nFlags, CPoint point ) 
{ 
} 
void CWndOption::OnLButtonDown( UINT nFlags, CPoint point ) 
{ 
} 
BOOL CWndOption::OnChildNotify( UINT message, UINT nID, LRESULT* pLResult ) 
{ 
	CWndButton* pWndAlpha = (CWndButton*)GetDlgItem( WIDC_CHECK1 );
	/* CWndButton* pWndHelp = (CWndButton*)GetDlgItem(WIDC_CHECK2); */
	CWndButton* pWndRoll = (CWndButton*)GetDlgItem( WIDC_CHECK3 );
	CWndButton* pWndCamearaLock = (CWndButton*)GetDlgItem( WIDC_CHECK4 );
#if __VER >= 11 // __ADD_ZOOMOPT
	CWndButton* pWndZoomLimit   = (CWndButton*)GetDlgItem( WIDC_CHECK5 );
#endif

	switch( nID )
	{
	case WIDC_CHECK1: // 윈도 반투명 옵션 
		if( pWndAlpha->GetCheck() )
			CWndBase::m_nAlpha = g_Option.m_nWindowAlpha = 128;
		else
			CWndBase::m_nAlpha = g_Option.m_nWindowAlpha = 255;
		break;
	case WIDC_CHECK3:	// 비행시 롤링 효과.
		if( pWndRoll->GetCheck() )
			g_Option.m_bRollEffect = TRUE;
		else
			g_Option.m_bRollEffect = FALSE;
		break;
	case WIDC_CHECK4:
		{
			if( pWndCamearaLock->GetCheck() )
				g_Option.m_bCameraLock = TRUE;
			else
				g_Option.m_bCameraLock = FALSE;			
		}
		break;
#if __VER >= 11 // __ADD_ZOOMOPT
	case WIDC_CHECK5:
		{
			if( pWndZoomLimit->GetCheck() )
				g_Option.m_bZoomLimit = FALSE;
			else
				g_Option.m_bZoomLimit = TRUE;			
		}	
		break;
#endif

	case WIDC_RADIO1:
		g_Option.m_nSlangWord = 0;
		break;
	case WIDC_RADIO2:
		g_Option.m_nSlangWord = 1;
		break;
	case WIDC_RADIO7:	// 휠로 카메라 / 우클릭 스킬의 고전방식
		g_Option.m_nInterface = 0;
		break;
	case WIDC_RADIO8:	// 우클릭 카메라 / 좌클릭+X 스킬의 신방식.
		g_Option.m_nInterface = 1;
		break;
#ifdef __Y_INTERFACE_VER3
	case WIDC_RADIO12:
		g_Option.m_nInterface = 2;
		break;
#endif //__Y_INTERFACE_VER3
	}
	return CWndNeuz::OnChildNotify( message, nID, pLResult ); 
} 

///////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////

CWndOptSound::CWndOptSound() 
{ 
	m_bLButtonClick = FALSE;
	m_bLButtonClick2 = FALSE;
	
	m_nStep[0] = 0;
	m_nStep[1] = 0;
} 
CWndOptSound::~CWndOptSound() 
{ 
} 
void CWndOptSound::OnDraw( C2DRender* p2DRender ) 
{ 
	CPoint pt;

	LPWNDCTRL lpWndCtrl = GetWndCtrl( WIDC_CUSTOM1 );
	CPoint pt1 = lpWndCtrl->rect.TopLeft();
	CPoint pt2 = lpWndCtrl->rect.BottomRight() - lpWndCtrl->rect.TopLeft();
	p2DRender->RenderFillRect( lpWndCtrl->rect, 0);	
	m_Texture.Render( p2DRender, pt1, pt2 );
	pt = pt1;
	pt.x += GetStepPos( m_nStep[0], lpWndCtrl->rect.right - lpWndCtrl->rect.left, 10 ).x;
	m_TexturePt.Render( p2DRender, pt, CPoint( 16, 16 ) );
	
	lpWndCtrl = GetWndCtrl( WIDC_CUSTOM2 );
	pt1 = lpWndCtrl->rect.TopLeft();
	pt2 = lpWndCtrl->rect.BottomRight() - lpWndCtrl->rect.TopLeft();
	m_Texture.Render( p2DRender, pt1, pt2 );
	pt = pt1;
	pt.x += GetStepPos( m_nStep[1], lpWndCtrl->rect.right - lpWndCtrl->rect.left, 10 ).x;
	m_TexturePt.Render( p2DRender, pt, CPoint( 16, 16 ) );

} 
void CWndOptSound::OnInitialUpdate() 
{ 
	CWndNeuz::OnInitialUpdate(); 
	CRect rectRoot = m_pWndRoot->GetLayoutRect();
	CRect rectWindow = GetWindowRect();
	CPoint point( rectRoot.right - rectWindow.Width(), 110 );
	Move( point );
	MoveParentCenter();

	CWndButton* pWndButton[ 3 ];

	pWndButton[ 1 ] = (CWndButton*)GetDlgItem( WIDC_VOICEON );
	pWndButton[ 0 ] = (CWndButton*)GetDlgItem( WIDC_VOICEOFF );
	if( ::GetLanguage() == LANG_JAP )
	{
		
		pWndButton[ 1 ]->SetGroup( TRUE );
		pWndButton[ g_Option.m_bVoice ]->SetCheck( TRUE );
	}
	else
	{
		CWndStatic* pWndVoice = (CWndStatic*)GetDlgItem(WIDC_STATIC2);
		pWndVoice->SetVisible(FALSE);
		pWndButton[ 1 ]->SetVisible(FALSE);
		pWndButton[ 0 ]->SetVisible(FALSE);
	}
	m_Texture.LoadTexture( g_Neuz.GetDevice(), MakePath( DIR_THEME, "WndVolumeBar.tga" ), 0xffff00ff, TRUE );
	m_TexturePt.LoadTexture( g_Neuz.GetDevice(), MakePath( DIR_THEME, "ButtSpin.tga" ), 0xffffffff, TRUE );		
#if __VER < 12 // __UPDATE_OPT
	pWndButton[ 0 ] = (CWndButton*)GetDlgItem( WIDC_MSHIGH );
	pWndButton[ 1 ] = (CWndButton*)GetDlgItem( WIDC_MSMID );
	pWndButton[ 2 ] = (CWndButton*)GetDlgItem( WIDC_MSLOW );
	pWndButton[ 0 ]->SetGroup( TRUE );
	pWndButton[ g_Option.m_MouseSpeed ]->SetCheck( TRUE );
#endif
	m_nStep[0] = (int)( g_Option.m_fEffectVolume * 10 );
	m_nStep[1] = (int)( g_Option.m_fBGMVolume * 10 );

} 
// 처음 이 함수를 부르면 윈도가 열린다.
BOOL CWndOptSound::Initialize( CWndBase* pWndParent, DWORD /*dwWndId*/ ) 
{ 
	// Daisy에서 설정한 리소스로 윈도를 연다.
	return CWndNeuz::InitDialog( g_Neuz.GetSafeHwnd(), APP_OPTEX_SOUND, 0, CPoint( 0, 0 ), pWndParent );
} 
/*
  직접 윈도를 열때 사용 
BOOL CWndOptSound::Initialize( CWndBase* pWndParent, DWORD dwWndId ) 
{ 
	CRect rectWindow = m_pWndRoot->GetWindowRect(); 
	CRect rect( 50 ,50, 300, 300 ); 
	SetTitle( _T( "title" ) ); 
	return CWndNeuz::Create( WBS_THICKFRAME | WBS_MOVE | WBS_SOUND | WBS_CAPTION, rect, pWndParent, dwWndId ); 
} 
*/
BOOL CWndOptSound::OnCommand( UINT nID, DWORD dwMessage, CWndBase* pWndBase ) 
{ 
	return CWndNeuz::OnCommand( nID, dwMessage, pWndBase ); 
} 
void CWndOptSound::OnSize( UINT nType, int cx, int cy )
{ 
	CWndNeuz::OnSize( nType, cx, cy ); 
} 
void CWndOptSound::OnLButtonUp( UINT nFlags, CPoint point ) 
{ 
	PLAYSND(SND_NONE);
	ReleaseCapture();
	m_bLButtonClick = FALSE;
	m_bLButtonClick2 = FALSE;
} 
void CWndOptSound::OnLButtonDown( UINT nFlags, CPoint point ) 
{ 
	SetCapture();

	int nResult = 0;
	nResult = GetSliderStep( WIDC_CUSTOM1, m_nStep[0], point );	
	if( nResult == -1 )
	{
		m_bLButtonClick = TRUE;
		return;
	}
	else
	if( nResult == 1 )
	{
		g_Option.m_fEffectVolume	= m_nStep[0]*0.1f;
		g_SoundMng.m_nSoundVolume	= (int)( -(1.0f-g_Option.m_fEffectVolume)*5000 );
	}
	/////////////////////////////////////////
	nResult = GetSliderStep( WIDC_CUSTOM2, m_nStep[1], point );	
	if( nResult == -1 )
	{
		m_bLButtonClick2 = TRUE;
		return;
	}
	else
	if( nResult == 1 )
	{
		g_Option.m_fBGMVolume = m_nStep[1]*0.1f;
		SetVolume(g_Option.m_fBGMVolume);		
	}

} 

void CWndOptSound::OnMouseMove(UINT nFlags, CPoint point)
{
	if( m_bLButtonClick )
	{
		GetRangeSlider( WIDC_CUSTOM1, m_nStep[0], point );

		g_Option.m_fEffectVolume	= m_nStep[0]*0.1f;
		g_SoundMng.m_nSoundVolume	= (int)( -(1.0f-g_Option.m_fEffectVolume)*5000 );
	}

	if( m_bLButtonClick2 )
	{
		GetRangeSlider( WIDC_CUSTOM2, m_nStep[1], point );

		g_Option.m_fBGMVolume = m_nStep[1]*0.1f;
		SetVolume(g_Option.m_fBGMVolume);
	}
}
BOOL CWndOptSound::OnChildNotify( UINT message, UINT nID, LRESULT* pLResult ) 
{ 
	switch(nID)
	{
		case WIDC_VOICEON:
			g_Option.m_bVoice = 1;
			break;
		case WIDC_VOICEOFF:
			g_Option.m_bVoice = 0;
			break;
#if __VER < 12 // __UPDATE_OPT
		case WIDC_MSLOW:
			g_Option.m_MouseSpeed = 2;
			break;
		case WIDC_MSMID:
			g_Option.m_MouseSpeed = 1;
			break;
		case WIDC_MSHIGH:
			g_Option.m_MouseSpeed = 0;
			break;
#endif
	};
	return CWndNeuz::OnChildNotify( message, nID, pLResult ); 
} 

CPoint CWndOptSound::GetStepPos(int nStep, int nWidth, int nDivision)
{
	return nStep * (nWidth / (nDivision+1));
}

int CWndOptSound::GetSliderStep(DWORD dwWndId, int &nStep, CPoint point )
{
	LPWNDCTRL lpWndCtrl = GetWndCtrl( dwWndId );	
	CRect crect = lpWndCtrl->rect;
	
	crect.left += GetStepPos( nStep, lpWndCtrl->rect.right - lpWndCtrl->rect.left, MAX_SLIDER ).x;
	crect.right = crect.left+16;
	
	if( PtInRect( crect, point ) )
	{
		return -1;
	}
	
	crect = lpWndCtrl->rect;
	if( PtInRect( crect, point ) )
	{
		int nWidth = lpWndCtrl->rect.right - lpWndCtrl->rect.left;
		
		if( point.x > lpWndCtrl->rect.left+GetStepPos( nStep, nWidth, MAX_SLIDER ).x )
			nStep += 1;//nWidth / 10;
		else
			nStep -= 1;//nWidth / 10;

		return 1;
	}

	return 0;
}

void CWndOptSound::GetRangeSlider(DWORD dwWndId, int &nStep, CPoint point)
{
	LPWNDCTRL lpWndCtrl = GetWndCtrl( dwWndId );	
	int nWidth = lpWndCtrl->rect.right - lpWndCtrl->rect.left;
	
	if( point.x > lpWndCtrl->rect.left+GetStepPos( nStep, nWidth, MAX_SLIDER ).x )
		nStep += 1;//nWidth / 10;
	if( point.x < lpWndCtrl->rect.left+GetStepPos( nStep, nWidth, MAX_SLIDER ).x )
		nStep -= 1;//nWidth / 10;
	
	if( nStep < 0 )
		nStep = 0;
	
	if( nStep > MAX_SLIDER )
		nStep = MAX_SLIDER;
}

HRESULT CWndOptSound::InvalidateDeviceObjects()
{
#ifdef __YDEBUG
	m_Texture.Invalidate();
	m_TexturePt.Invalidate();
#endif //__YDEBUG
	return CWndNeuz::InvalidateDeviceObjects();
}
HRESULT CWndOptSound::RestoreDeviceObjects()
{
#ifdef __YDEBUG
	m_Texture.SetInvalidate(m_pApp->m_pd3dDevice);
	m_TexturePt.SetInvalidate(m_pApp->m_pd3dDevice);
#endif //__YDEBUG
	return CWndNeuz::RestoreDeviceObjects();
}


CWndOptVideo::CWndOptVideo() 
{ 
	m_bLButtonClick = FALSE;
	m_bLButtonClick2 = FALSE;
	
	m_nStep[0] = 0;
	m_nStep[1] = 0;

#if __VER >= 8 //__Y_GAMMA_CONTROL_8
	m_nStep[2] = 0;
	m_nStep[3] = 0;
	m_nStep[4] = 0;

	m_bLButtonClick3 = FALSE;
	m_bLButtonClick4 = FALSE;
	m_bLButtonClick5 = FALSE;

	memset( m_nBrightTable, 0, sizeof(int) * 11 );
#endif //__Y_GAMMA_CONTROL_8
} 
CWndOptVideo::~CWndOptVideo() 
{ 
	g_Option.Save( "neuz.ini" );	
} 
HRESULT CWndOptVideo::InvalidateDeviceObjects()
{
#ifdef __YDEBUG
	m_Texture.Invalidate();
	m_TexturePt.Invalidate();
#endif //__YDEBUG
	return CWndNeuz::InvalidateDeviceObjects();
}
HRESULT CWndOptVideo::RestoreDeviceObjects()
{
#ifdef __YDEBUG
	m_Texture.SetInvalidate(m_pApp->m_pd3dDevice);
	m_TexturePt.SetInvalidate(m_pApp->m_pd3dDevice);
#endif //__YDEBUG
	return CWndNeuz::RestoreDeviceObjects();
}

CPoint CWndOptVideo::GetStepPos(int nStep, int nWidth, int nDivision)
{
	if(nDivision == 1 && nStep)
		return nStep * nWidth - 16;
	else
		return nStep * (nWidth / (nDivision+1));
}

void CWndOptVideo::OnDraw( C2DRender* p2DRender ) 
{ 
	CPoint pt;
#ifdef __SFX_OPT
	LPWNDCTRL lpWndCtrl = GetWndCtrl( WIDC_CUSTOM2 );
	CPoint pt1 = lpWndCtrl->rect.TopLeft();
	CPoint pt2 = lpWndCtrl->rect.BottomRight() - lpWndCtrl->rect.TopLeft();
	p2DRender->RenderFillRect( lpWndCtrl->rect, 0);	
	m_Texture.Render( p2DRender, pt1, pt2 );
	pt = pt1;
	pt.x += GetStepPos( m_nStep[0], lpWndCtrl->rect.right - lpWndCtrl->rect.left, 5 ).x;
	m_TexturePt.Render( p2DRender, pt, CPoint( 16, 16 ) );
	
	lpWndCtrl = GetWndCtrl( WIDC_CUSTOM3 );
	pt1 = lpWndCtrl->rect.TopLeft();
	pt2 = lpWndCtrl->rect.BottomRight() - lpWndCtrl->rect.TopLeft();
	m_Texture.Render( p2DRender, pt1, pt2 );
	pt = pt1;
	pt.x += GetStepPos( m_nStep[1], lpWndCtrl->rect.right - lpWndCtrl->rect.left, 1 ).x;
	m_TexturePt.Render( p2DRender, pt, CPoint( 16, 16 ) );
#else
	LPWNDCTRL lpWndCtrl = GetWndCtrl( WIDC_CUSTOM2 );
	CPoint pt1 = lpWndCtrl->rect.TopLeft();
	CPoint pt2 = lpWndCtrl->rect.BottomRight() - lpWndCtrl->rect.TopLeft();
	p2DRender->RenderFillRect( lpWndCtrl->rect, 0);	
	m_Texture.Render( p2DRender, pt1, pt2 );
	pt = pt1;
	pt.x += GetStepPos( m_nStep[0], lpWndCtrl->rect.right - lpWndCtrl->rect.left, 10 ).x;
	m_TexturePt.Render( p2DRender, pt, CPoint( 16, 16 ) );
	
	lpWndCtrl = GetWndCtrl( WIDC_CUSTOM3 );
	pt1 = lpWndCtrl->rect.TopLeft();
	pt2 = lpWndCtrl->rect.BottomRight() - lpWndCtrl->rect.TopLeft();
	m_Texture.Render( p2DRender, pt1, pt2 );
	pt = pt1;
	pt.x += GetStepPos( m_nStep[1], lpWndCtrl->rect.right - lpWndCtrl->rect.left, 10 ).x;
	m_TexturePt.Render( p2DRender, pt, CPoint( 16, 16 ) );
#endif
#if __VER >= 8 //__Y_GAMMA_CONTROL_8
	lpWndCtrl = GetWndCtrl( WIDC_CUSTOM1 );
	pt1 = lpWndCtrl->rect.TopLeft();
	pt2 = lpWndCtrl->rect.BottomRight() - lpWndCtrl->rect.TopLeft();
	m_Texture.Render( p2DRender, pt1, pt2 );
	pt = pt1;
	pt.x += GetStepPos( m_nStep[2], lpWndCtrl->rect.right - lpWndCtrl->rect.left, 10 ).x;
	m_TexturePt.Render( p2DRender, pt, CPoint( 16, 16 ) );

	lpWndCtrl = GetWndCtrl( WIDC_CUSTOM4 );
	pt1 = lpWndCtrl->rect.TopLeft();
	pt2 = lpWndCtrl->rect.BottomRight() - lpWndCtrl->rect.TopLeft();
	m_Texture.Render( p2DRender, pt1, pt2 );
	pt = pt1;
	pt.x += GetStepPos( m_nStep[3], lpWndCtrl->rect.right - lpWndCtrl->rect.left, 10 ).x;
	m_TexturePt.Render( p2DRender, pt, CPoint( 16, 16 ) );

	lpWndCtrl = GetWndCtrl( WIDC_CUSTOM5 );
	pt1 = lpWndCtrl->rect.TopLeft();
	pt2 = lpWndCtrl->rect.BottomRight() - lpWndCtrl->rect.TopLeft();
	m_Texture.Render( p2DRender, pt1, pt2 );
	pt = pt1;
	pt.x += GetStepPos( m_nStep[4], lpWndCtrl->rect.right - lpWndCtrl->rect.left, 10 ).x;
	m_TexturePt.Render( p2DRender, pt, CPoint( 16, 16 ) );
#endif //__Y_GAMMA_CONTROL_8


} 
void CWndOptVideo::OnInitialUpdate() 
{ 
	CWndNeuz::OnInitialUpdate(); 
	CRect rectRoot = m_pWndRoot->GetLayoutRect();
	CRect rectWindow = GetWindowRect();
	CPoint point( rectRoot.right - rectWindow.Width(), 110 );
	Move( point );
	MoveParentCenter();

	CWndButton* pWndButton[ 3 ];

	pWndButton[ 0 ] = (CWndButton*)GetDlgItem( WIDC_OBJECT_LOD_HIGH );
	pWndButton[ 1 ] = (CWndButton*)GetDlgItem( WIDC_OBJECT_LOD_MID );
	pWndButton[ 2 ] = (CWndButton*)GetDlgItem( WIDC_OBJECT_LOD_LOW );
	pWndButton[ 0 ]->SetGroup( TRUE );
	pWndButton[ g_Option.m_nObjectDetail ]->SetCheck( TRUE );

	pWndButton[ 0 ] = (CWndButton*)GetDlgItem( WIDC_OBJECT_DISTANT_HIGH );
	pWndButton[ 1 ] = (CWndButton*)GetDlgItem( WIDC_OBJECT_DISTANT_MID );
	pWndButton[ 2 ] = (CWndButton*)GetDlgItem( WIDC_OBJECT_DISTANT_LOW );
	pWndButton[ 0 ]->SetGroup( TRUE );
	pWndButton[ g_Option.m_nObjectDistant ]->SetCheck( TRUE );

	pWndButton[ 0 ] = (CWndButton*)GetDlgItem( WIDC_TERRAIN_LOD_HIGH );
	pWndButton[ 1 ] = (CWndButton*)GetDlgItem( WIDC_TERRAIN_LOD_MID );
	pWndButton[ 2 ] = (CWndButton*)GetDlgItem( WIDC_TERRAIN_LOD_LOW );
	pWndButton[ 0 ]->SetGroup( TRUE );
	pWndButton[ g_Option.m_nViewArea ]->SetCheck( TRUE );

	pWndButton[ 0 ] = (CWndButton*)GetDlgItem( WIDC_SHADOW_HIGH );
	pWndButton[ 1 ] = (CWndButton*)GetDlgItem( WIDC_SHADOW_MID );
	pWndButton[ 2 ] = (CWndButton*)GetDlgItem( WIDC_SHADOW_LOW );
	pWndButton[ 0 ]->SetGroup( TRUE );
	pWndButton[ g_Option.m_nShadow ]->SetCheck( TRUE );
	if( g_Neuz.m_d3dCaps.MaxSimultaneousTextures <= 2 ) 
	{
		pWndButton[ 0 ]->EnableWindow( FALSE );
		pWndButton[ 1 ]->EnableWindow( FALSE );
		pWndButton[ 2 ]->EnableWindow( FALSE );
	}
#ifdef __SFX_OPT
	if( ::GetLanguage() == LANG_KOR || ::GetLanguage() == LANG_JAP)
	{
		pWndButton[ 0 ] = (CWndButton*)GetDlgItem( WIDC_CHECK4 );
		if(pWndButton[ 0 ])
			pWndButton[ 0 ]->SetVisible(FALSE);
	}
#else
	pWndButton[ 1 ] = (CWndButton*)GetDlgItem( WIDC_VOICEON );
	pWndButton[ 0 ] = (CWndButton*)GetDlgItem( WIDC_VOICEOFF );
	pWndButton[ 1 ]->SetGroup( TRUE );
	pWndButton[ g_Option.m_bVoice ]->SetCheck( TRUE );

	pWndButton[ 0 ] = (CWndButton*)GetDlgItem( WIDC_GLOWON );
	pWndButton[ 1 ] = (CWndButton*)GetDlgItem( WIDC_GLOWOFF );
	pWndButton[ 0 ]->SetGroup( TRUE );
	if( g_Neuz.m_d3dCaps.PixelShaderVersion >= D3DPS_VERSION(1,1) )
	{
		pWndButton[ g_Option.m_nBloom^1 ]->SetCheck( TRUE );
	} else
	{
		pWndButton[0]->EnableWindow( FALSE );
		pWndButton[1]->EnableWindow( FALSE );
	}

	pWndButton[ 0 ] = (CWndButton*)GetDlgItem( WIDC_CHECK5 );
	pWndButton[ 0 ]->SetCheck(!g_Option.m_bSFXRenderOff);

#endif
#ifdef __YENV
	pWndButton[ 0 ] = (CWndButton*)GetDlgItem( WIDC_SEPCBUMPCHECK );

	if( g_bUsableVS && g_dwUsablePS_Level == 2 )
	{
		pWndButton[0]->EnableWindow( TRUE );
	}
	else
	{
		pWndButton[0]->EnableWindow( FALSE );
	}

	if( g_Option.m_bSpecBump )
	{
		pWndButton[0]->SetCheck( TRUE );
	}
	else
	{
		pWndButton[0]->SetCheck( FALSE );
	}
	if( g_Neuz.m_bFakeFullMode )
	{
		pWndButton[ 0 ] = (CWndButton*)GetDlgItem( WIDC_CHECK4 );
		if(pWndButton[ 0 ])
			pWndButton[ 0 ]->SetCheck(!g_Option.m_bStartFullScreen);
	}
#endif //__YENV	
	
	pWndButton[ 0 ] = (CWndButton*)GetDlgItem( WIDC_CHECK6 );
	pWndButton[ 0 ]->SetCheck(g_Option.m_nPlayerName);
	pWndButton[ 0 ] = (CWndButton*)GetDlgItem( WIDC_CHECK7 );
	pWndButton[ 0 ]->SetCheck(g_Option.m_nOtherPlayerName);
	pWndButton[ 0 ] = (CWndButton*)GetDlgItem( WIDC_CHECK8 );
	pWndButton[ 0 ]->SetCheck(g_Option.m_nMonName);	
	pWndButton[ 0 ] = (CWndButton*)GetDlgItem( WIDC_CHECK2 );
	pWndButton[ 0 ]->SetCheck(g_Option.m_bDamageRender);
#if __VER >= 12 // __UPDATE_OPT
	pWndButton[ 0 ] = (CWndButton*)GetDlgItem( WIDC_CHECK1);
	pWndButton[ 0 ]->SetCheck(!g_Option.m_bZoomLimit);
#ifndef __CS_ON_OFF // _RemoveMask
	pWndButton[ 0 ] = (CWndButton*)GetDlgItem( WIDC_VIEWMASK );
	pWndButton[ 0 ]->SetCheck(g_Option.m_bViewMask);
	if(g_pPlayer && g_pPlayer->IsOptionRenderMask() != g_Option.m_bViewMask)
		g_DPlay.SendOptionEnableRenderMask( g_Option.m_bViewMask );
#endif
	pWndButton[ 0 ] = (CWndButton*)GetDlgItem( WIDC_CHECK5 );
	if(pWndButton[ 0 ])
	pWndButton[ 0 ]->SetCheck( g_Option.m_bCameraLock );
#else
	pWndButton[ 0 ] = (CWndButton*)GetDlgItem( WIDC_VISIBLEKEEPTIME );
	pWndButton[ 0 ]->SetCheck(g_Option.m_bVisibleBuffTimeRender);	
#endif
	m_Texture.LoadTexture( g_Neuz.GetDevice(), MakePath( DIR_THEME, "WndVolumeBar.tga" ), 0xffff00ff, TRUE );
	m_TexturePt.LoadTexture( g_Neuz.GetDevice(), MakePath( DIR_THEME, "ButtSpin.tga" ), 0xffffffff, TRUE );		
#ifdef __SFX_OPT
	m_nStep[0] = g_Option.m_nSfxLevel;
	m_nStep[1] = !g_Option.m_bSFXRenderOff;
#else
	pWndButton[ 0 ] = (CWndButton*)GetDlgItem( WIDC_MOUSE_HIGH );
	pWndButton[ 1 ] = (CWndButton*)GetDlgItem( WIDC_MOUSE_MID );
	pWndButton[ 2 ] = (CWndButton*)GetDlgItem( WIDC_MOUSE_LOW );
	pWndButton[ 0 ]->SetGroup( TRUE );
	pWndButton[ g_Option.m_MouseSpeed ]->SetCheck( TRUE );

	m_nStep[0] = g_Option.m_fEffectVolume * 10;
	m_nStep[1] = g_Option.m_fBGMVolume * 10;
#endif

	pWndButton[ 0 ] = (CWndButton*)GetDlgItem( WIDC_CHECK3 );
	if(pWndButton[ 0 ]) pWndButton[ 0 ]->SetCheck(g_Option.m_nWeatherEffect);

#if __VER >= 8 //__Y_GAMMA_CONTROL_8
	m_nBrightTable[0] = -40;
	m_nBrightTable[1] = -30;
	m_nBrightTable[2] = -20;
	m_nBrightTable[3] = -10;
	m_nBrightTable[4] = 0;
	m_nBrightTable[5] = 10;
	m_nBrightTable[6] = 20;
	m_nBrightTable[7] = 30;
	m_nBrightTable[8] = 40;
	m_nBrightTable[9] = 50;
	m_nBrightTable[10] = 60;

	for( int i=0; i<11; i++ )
	{
		if( m_nBrightTable[i] == g_Option.m_nOverBright )
		{
			m_nStep[3] = i;
			break;
		}
	}

	m_nStep[2] = (int)( g_Option.m_fGamma * 5 );
	m_nStep[4] = (int)( g_Option.m_fContrast * 5 );
#endif //__Y_GAMMA_CONTROL_8
} 
// 처음 이 함수를 부르면 윈도가 열린다.
BOOL CWndOptVideo::Initialize( CWndBase* pWndParent, DWORD /*dwWndId*/ ) 
{ 
	// Daisy에서 설정한 리소스로 윈도를 연다.
	return CWndNeuz::InitDialog( g_Neuz.GetSafeHwnd(), APP_OPTION_VIDEO, 0, CPoint( 0, 0 ), pWndParent );
} 
/*
  직접 윈도를 열때 사용 
BOOL CWndOptVideo::Initialize( CWndBase* pWndParent, DWORD dwWndId ) 
{ 
	CRect rectWindow = m_pWndRoot->GetWindowRect(); 
	CRect rect( 50 ,50, 300, 300 ); 
	SetTitle( _T( "title" ) ); 
	return CWndNeuz::Create( WBS_THICKFRAME | WBS_MOVE | WBS_SOUND | WBS_CAPTION, rect, pWndParent, dwWndId ); 
} 
*/
BOOL CWndOptVideo::OnCommand( UINT nID, DWORD dwMessage, CWndBase* pWndBase ) 
{ 
	return CWndNeuz::OnCommand( nID, dwMessage, pWndBase ); 
} 
void CWndOptVideo::OnSize( UINT nType, int cx, int cy )
{ 
	CWndNeuz::OnSize( nType, cx, cy ); 
} 
void CWndOptVideo::OnLButtonUp( UINT nFlags, CPoint point ) 
{ 
	PLAYSND(SND_NONE);
	ReleaseCapture();
	m_bLButtonClick = FALSE;
	m_bLButtonClick2 = FALSE;
#if __VER >= 8 //__Y_GAMMA_CONTROL_8
	m_bLButtonClick3 = FALSE;
	m_bLButtonClick4 = FALSE;
	m_bLButtonClick5 = FALSE;
#endif //__Y_GAMMA_CONTROL_8
} 
void CWndOptVideo::OnLButtonDown( UINT nFlags, CPoint point ) 
{ 

	SetCapture();

	int nResult = 0;
#ifdef __SFX_OPT
	nResult = GetSliderStep( WIDC_CUSTOM2, m_nStep[0], point, 5);	
	if( nResult == -1 )
	{
		m_bLButtonClick = TRUE;
		return;
	}
	else
	if( nResult == 1 )
	{
		g_Option.m_nSfxLevel = m_nStep[0];
	}
	/////////////////////////////////////////
	nResult = GetSliderStep( WIDC_CUSTOM3, m_nStep[1], point, 1);	
	if( nResult == -1 )
	{
		m_bLButtonClick2 = TRUE;
		return;
	}
	else
	if( nResult == 1 )
	{
		g_Option.m_bSFXRenderOff = !m_nStep[1];
	}
#else
	nResult = GetSliderStep( WIDC_CUSTOM2, m_nStep[0], point );	
	if( nResult == -1 )
	{
		m_bLButtonClick = TRUE;
		return;
	}
	else
	if( nResult == 1 )
	{
		g_Option.m_fEffectVolume = m_nStep[0]*0.1f;
		g_SoundMng.m_nSoundVolume = -(1.0f-g_Option.m_fEffectVolume)*5000;		
	}
	/////////////////////////////////////////
	nResult = GetSliderStep( WIDC_CUSTOM3, m_nStep[1], point );	
	if( nResult == -1 )
	{
		m_bLButtonClick2 = TRUE;
		return;
	}
	else
	if( nResult == 1 )
	{
		g_Option.m_fBGMVolume = m_nStep[1]*0.1f;
		SetVolume(g_Option.m_fBGMVolume);		
	}
#endif
#if __VER >= 8 //__Y_GAMMA_CONTROL_8
	/////////////////////////////////////////
	nResult = GetSliderStep( WIDC_CUSTOM1, m_nStep[2], point );	
#ifdef __DISABLE_GAMMA_WND
	if( g_Neuz.m_bStartFullscreen )
	{
#endif
		if( nResult == -1 )
		{
			m_bLButtonClick3 = TRUE;
			return;
		}
		else
		if( nResult == 1 )
		{
			g_Option.m_fGamma = (FLOAT)m_nStep[2] / (FLOAT)5.0f;
			g_Neuz.Drv_SetGamma( g_Neuz.GetSafeHwnd(), g_Option.m_fGamma, g_Option.m_nOverBright, g_Option.m_fContrast );
		}
		/////////////////////////////////////////
		nResult = GetSliderStep( WIDC_CUSTOM4, m_nStep[3], point );	
		if( nResult == -1 )
		{
			m_bLButtonClick4 = TRUE;
			return;
		}
		else
		if( nResult == 1 )
		{
			g_Option.m_nOverBright = m_nBrightTable[m_nStep[3]];
			g_Neuz.Drv_SetGamma( g_Neuz.GetSafeHwnd(), g_Option.m_fGamma, g_Option.m_nOverBright, g_Option.m_fContrast );
		}
		/////////////////////////////////////////
		nResult = GetSliderStep( WIDC_CUSTOM5, m_nStep[4], point );	
		if( nResult == -1 )
		{
			m_bLButtonClick5 = TRUE;
			return;
		}
		else
		if( nResult == 1 )
		{
			g_Option.m_fContrast = (FLOAT)m_nStep[4] / (FLOAT)5.0f;
			g_Neuz.Drv_SetGamma( g_Neuz.GetSafeHwnd(), g_Option.m_fGamma, g_Option.m_nOverBright, g_Option.m_fContrast );
		}
#ifdef __DISABLE_GAMMA_WND
	}
#endif
#endif //__Y_GAMMA_CONTROL_8
} 

void CWndOptVideo::OnMouseMove(UINT nFlags, CPoint point)
{
#ifdef __SFX_OPT
	if( m_bLButtonClick )
	{
		GetRangeSlider( WIDC_CUSTOM2, m_nStep[0], point, 5);
		g_Option.m_nSfxLevel = m_nStep[0];
	}

	if( m_bLButtonClick2 )
	{
		GetRangeSlider( WIDC_CUSTOM3, m_nStep[1], point,1);
		g_Option.m_bSFXRenderOff = !m_nStep[1];
	}
#else
	if( m_bLButtonClick )
	{
		GetRangeSlider( WIDC_CUSTOM2, m_nStep[0], point );

		g_Option.m_fEffectVolume = m_nStep[0]*0.1f;
		g_SoundMng.m_nSoundVolume = -(1.0f-g_Option.m_fEffectVolume)*5000;
	}

	if( m_bLButtonClick2 )
	{
		GetRangeSlider( WIDC_CUSTOM3, m_nStep[1], point );

		g_Option.m_fBGMVolume = m_nStep[1]*0.1f;
		SetVolume(g_Option.m_fBGMVolume);
	}
#endif

#if __VER >= 8 //__Y_GAMMA_CONTROL_8
#ifdef __DISABLE_GAMMA_WND
	if(g_Neuz.m_bStartFullscreen)
	{
#endif
		if( m_bLButtonClick3 )
		{
			GetRangeSlider( WIDC_CUSTOM1, m_nStep[2], point );
			g_Option.m_fGamma = (FLOAT)m_nStep[2] / (FLOAT)5.0f;
			g_Neuz.Drv_SetGamma( g_Neuz.GetSafeHwnd(), g_Option.m_fGamma, g_Option.m_nOverBright, g_Option.m_fContrast );
		}
		if( m_bLButtonClick4 )
		{
			GetRangeSlider( WIDC_CUSTOM4, m_nStep[3], point );
			g_Option.m_nOverBright = m_nBrightTable[m_nStep[3]];
			g_Neuz.Drv_SetGamma( g_Neuz.GetSafeHwnd(), g_Option.m_fGamma, g_Option.m_nOverBright, g_Option.m_fContrast );
		}
		if( m_bLButtonClick5 )
		{
			GetRangeSlider( WIDC_CUSTOM5, m_nStep[4], point );
			g_Option.m_fContrast = (FLOAT)m_nStep[4] / (FLOAT)5.0f;
			g_Neuz.Drv_SetGamma( g_Neuz.GetSafeHwnd(), g_Option.m_fGamma, g_Option.m_nOverBright, g_Option.m_fContrast );
		}
#ifdef __DISABLE_GAMMA_WND
	}
#endif
#endif //__Y_GAMMA_CONTROL_8
}

void CWndOptVideo::OnMouseWndSurface( CPoint point )
{
}
BOOL CWndOptVideo::OnChildNotify( UINT message, UINT nID, LRESULT* pLResult ) 
{ 
	CWndButton* pWndButton		= (CWndButton*)*pLResult;
	CWndButton* pWndZoomLimit   = (CWndButton*)GetDlgItem( WIDC_CHECK1 );
#if __VER >= 12 // __UPDATE_OPT
	CWndButton* pWndCamearaLock = (CWndButton*)GetDlgItem( WIDC_CHECK5 );
#endif
	switch( nID )
	{
	case WIDC_OBJECT_LOD_HIGH:
		g_Option.m_nObjectDetail = 0;
		break;
	case WIDC_OBJECT_LOD_MID:
		g_Option.m_nObjectDetail = 1;
		break;
	case WIDC_OBJECT_LOD_LOW:
		g_Option.m_nObjectDetail = 2;
		break;

	case WIDC_OBJECT_DISTANT_HIGH:
		g_Option.m_nObjectDistant = 0;
		break;
	case WIDC_OBJECT_DISTANT_MID:
		g_Option.m_nObjectDistant = 1;
		break;
	case WIDC_OBJECT_DISTANT_LOW:
		g_Option.m_nObjectDistant = 2;
		break;

	case WIDC_TERRAIN_LOD_HIGH:
		g_Option.m_nViewArea = 0;
		SetLODDetail( g_Option.m_nViewArea );
		break;
	case WIDC_TERRAIN_LOD_MID:
		g_Option.m_nViewArea = 1;
		SetLODDetail( g_Option.m_nViewArea );
		break;
	case WIDC_TERRAIN_LOD_LOW:
		g_Option.m_nViewArea = 2;
		SetLODDetail( g_Option.m_nViewArea );
		break;

	case WIDC_SHADOW_HIGH:
		g_Option.m_nShadow = 0;
		CreateShadowMap( m_pApp->m_pd3dDevice, g_Neuz.m_d3dpp.BackBufferFormat );
		break;
	case WIDC_SHADOW_MID:
		g_Option.m_nShadow = 1;
		CreateShadowMap( m_pApp->m_pd3dDevice, g_Neuz.m_d3dpp.BackBufferFormat );
		break;
	case WIDC_SHADOW_LOW:
		g_Option.m_nShadow = 2;
		break;
#ifdef __SFX_OPT
	case WIDC_CHECK4:
		if( g_Neuz.m_bFakeFullMode && ::GetLanguage() != LANG_KOR)
		{
			pWndButton = (CWndButton*)GetDlgItem( WIDC_CHECK4 );
			if(pWndButton)
			{
				g_Option.m_bStartFullScreen = !(pWndButton->GetCheck());
				g_WndMng.OpenMessageBox( prj.GetText(TID_GAME_GAME_RESETTING), MB_OK, this );
			}
		}
		break;
#else
	case WIDC_GLOWON:
		if( g_Neuz.m_d3dCaps.PixelShaderVersion >= D3DPS_VERSION(1,1) )
		{
			g_Option.m_nBloom = 1; 
			g_Glare.Create( D3DDEVICE, D3DFMT_R5G6B5, g_Option.m_nResWidth, g_Option.m_nResHeight - 48 );
		}
		break;
	case WIDC_GLOWOFF:
		g_Option.m_nBloom = 0;
		break;
	case WIDC_VOICEON:
		g_Option.m_bVoice = 1;
		break;
	case WIDC_VOICEOFF:
		g_Option.m_bVoice = 0;
		break;
	case WIDC_CHECK5:
		pWndButton = (CWndButton*)GetDlgItem( WIDC_CHECK5 );
		g_Option.m_bSFXRenderOff = !pWndButton->GetCheck();
		break;
	case WIDC_MOUSE_HIGH:
		g_Option.m_MouseSpeed = 0;
		break;
	case WIDC_MOUSE_MID:
		g_Option.m_MouseSpeed = 1;
		break;
	case WIDC_MOUSE_LOW:
		g_Option.m_MouseSpeed = 2;
		break;
	case WIDC_CHECK4:
		if( g_Neuz.m_bFakeFullMode )
		{
			pWndButton = (CWndButton*)GetDlgItem( WIDC_CHECK4 );
			g_Option.m_bStartFullScreen = !(pWndButton->GetCheck());
			g_WndMng.OpenMessageBox( prj.GetText(TID_GAME_GAME_RESETTING), MB_OK, this );
		}
		break;
#endif
#ifdef __YENV
	case WIDC_SEPCBUMPCHECK:
		// 설정값을 바로 적용하는것이 아니라 종료할때 적용한다
		// 옵션중 다시 시작해야 적용되는것들을 위한 변수..( 범프맵... )
		pWndButton = (CWndButton*)GetDlgItem( WIDC_SEPCBUMPCHECK );
		if( pWndButton->GetCheck() != g_Option.m_bSpecBump )
		{
			g_Option.m_bExitChange = TRUE;
			g_WndMng.OpenMessageBox( prj.GetText(TID_GAME_GAME_RESETTING), MB_OK, this );
		}
		else
			g_Option.m_bExitChange = FALSE;
		break;
#endif //__YENV
	case WIDC_CHECK2:
		pWndButton = (CWndButton*)GetDlgItem( WIDC_CHECK2 );
		g_Option.m_bDamageRender = pWndButton->GetCheck();
		break;

	case WIDC_CHECK6:
		pWndButton = (CWndButton*)GetDlgItem( WIDC_CHECK6 );
		g_Option.m_nPlayerName = pWndButton->GetCheck();
		break;
	case WIDC_CHECK7:
		pWndButton = (CWndButton*)GetDlgItem( WIDC_CHECK7 );
		g_Option.m_nOtherPlayerName = pWndButton->GetCheck();
		break;
	case WIDC_CHECK8:
		pWndButton = (CWndButton*)GetDlgItem( WIDC_CHECK8 );
		g_Option.m_nMonName = pWndButton->GetCheck();
		break;
#if __VER >= 12 // __UPDATE_OPT
	case WIDC_CHECK1:
	{
		if( pWndZoomLimit->GetCheck() )
			g_Option.m_bZoomLimit = FALSE;
		else
			g_Option.m_bZoomLimit = TRUE;			
	}	
	break;
#ifndef __CS_ON_OFF
	case WIDC_VIEWMASK:
		pWndButton = (CWndButton*)GetDlgItem( WIDC_VIEWMASK );
		g_Option.m_bViewMask = pWndButton->GetCheck();
		g_DPlay.SendOptionEnableRenderMask( pWndButton->GetCheck() );
		break;
#endif
	case WIDC_CHECK5:
		{
			if( pWndCamearaLock->GetCheck() )
				g_Option.m_bCameraLock = TRUE;
			else
				g_Option.m_bCameraLock = FALSE;			
		}
		break;
#else
	case WIDC_VISIBLEKEEPTIME:
		pWndButton = (CWndButton*)GetDlgItem( WIDC_VISIBLEKEEPTIME );
		g_Option.m_bVisibleBuffTimeRender = pWndButton->GetCheck();
		break;
#endif
	case WIDC_CHECK3:
		pWndButton = (CWndButton*)GetDlgItem( WIDC_CHECK3 );
		if(pWndButton) g_Option.m_nWeatherEffect = pWndButton->GetCheck();
		break;
	/*
	case WIDC_EFFECTONOFF:
		{
			CWndButton* pButton = (CWndButton*)GetDlgItem(WIDC_EFFECTONOFF);
			g_Option.m_bEffect = pButton->GetCheck();
			pButton->SetCheck( g_Option.m_bEffect );
		}
		break;
	case WIDC_BMGONOFF:
		{
			CWndButton* pButton = (CWndButton*)GetDlgItem(WIDC_BMGONOFF);
			g_Option.m_bMusic = pButton->GetCheck();
			pButton->SetCheck( g_Option.m_bMusic );

			// 음악 끄고 켜기
			SetOn( g_Option.m_bMusic );
		}
		break;
	*/
		
/*		
	case WIDC_SOUND_ON:
		g_Option.m_nSoundEffect = g_SoundMng.m_nSoundVolume = 1;
		break;
	case WIDC_SOUND_OFF:
		g_Option.m_nSoundEffect = g_SoundMng.m_nSoundVolume = 0;
		break;

	case WIDC_MUSIC_ON:
		g_Option.m_fMusicVolume = 1.0f;
		SetVolume( 1.0f );
		break;
	case WIDC_MUSIC_OFF:
		g_Option.m_fMusicVolume = 0.0f;
		SetVolume( 0.0f );
		break;
*/
	case WIDC_OK:
		Destroy();
	}
	return CWndNeuz::OnChildNotify( message, nID, pLResult ); 
} 


CWndOptWindow::CWndOptWindow() 
{ 
} 
CWndOptWindow::~CWndOptWindow() 
{ 
} 
void CWndOptWindow::OnDraw( C2DRender* p2DRender ) 
{ 
} 
void CWndOptWindow::OnInitialUpdate() 
{ 
	CWndNeuz::OnInitialUpdate(); 

	CWndButton* pWndEffect = (CWndButton*)GetDlgItem( WIDC_CHECK );
	pWndEffect->SetCheck( g_Option.m_nWindowAlpha == 255 ? FALSE : TRUE);

	CWndButton* pWndButton[ 3 ];

	pWndButton[ 0 ] = (CWndButton*)GetDlgItem( WIDC_RADIO1 );
	pWndButton[ 1 ] = (CWndButton*)GetDlgItem( WIDC_RADIO2 );
	pWndButton[ 2 ] = (CWndButton*)GetDlgItem( WIDC_RADIO3 );
	pWndButton[ 0 ]->SetGroup( TRUE );
	pWndButton[ g_Option.m_nWindowEffect ]->SetCheck( TRUE );
/*
	pWndButton[ 0 ] = (CWndButton*)GetDlgItem( WIDC_OBJECT_DISTANT_HIGH );
	pWndButton[ 1 ] = (CWndButton*)GetDlgItem( WIDC_OBJECT_DISTANT_MID );
	pWndButton[ 2 ] = (CWndButton*)GetDlgItem( WIDC_OBJECT_DISTANT_LOW );
	pWndButton[ 0 ]->SetGroup( TRUE );
*/

	CRect rectRoot = m_pWndRoot->GetLayoutRect();
	CRect rectWindow = GetWindowRect();
	CPoint point( rectRoot.right - rectWindow.Width(), 110 );
	Move( point );
	MoveParentCenter();
} 
// 처음 이 함수를 부르면 윈도가 열린다.
BOOL CWndOptWindow::Initialize( CWndBase* pWndParent, DWORD /*dwWndId*/ ) 
{ 
	// Daisy에서 설정한 리소스로 윈도를 연다.
	return CWndNeuz::InitDialog( g_Neuz.GetSafeHwnd(), APP_OPTION_WINDOW, 0, CPoint( 0, 0 ), pWndParent );
} 
/*
  직접 윈도를 열때 사용 
BOOL CWndOptWindow::Initialize( CWndBase* pWndParent, DWORD dwWndId ) 
{ 
	CRect rectWindow = m_pWndRoot->GetWindowRect(); 
	CRect rect( 50 ,50, 300, 300 ); 
	SetTitle( _T( "title" ) ); 
	return CWndNeuz::Create( WBS_THICKFRAME | WBS_MOVE | WBS_SOUND | WBS_CAPTION, rect, pWndParent, dwWndId ); 
} 
*/
BOOL CWndOptWindow::OnCommand( UINT nID, DWORD dwMessage, CWndBase* pWndBase ) 
{ 
	return CWndNeuz::OnCommand( nID, dwMessage, pWndBase ); 
} 
void CWndOptWindow::OnSize( UINT nType, int cx, int cy ) \
{ 
	CWndNeuz::OnSize( nType, cx, cy ); 
} 
void CWndOptWindow::OnLButtonUp( UINT nFlags, CPoint point ) 
{ 
} 
void CWndOptWindow::OnLButtonDown( UINT nFlags, CPoint point ) 
{ 
} 
BOOL CWndOptWindow::OnChildNotify( UINT message, UINT nID, LRESULT* pLResult ) 
{ 
	CWndButton* pWndAlpha = (CWndButton*)GetDlgItem( WIDC_CHECK );
	CWndButton* pWndEffect = (CWndButton*)GetDlgItem( WIDC_RADIO1 );
	switch( nID )
	{
	case WIDC_CHECK:
		if( pWndAlpha->GetCheck() )
			CWndBase::m_nAlpha = g_Option.m_nWindowAlpha = 128;
		else
			CWndBase::m_nAlpha = g_Option.m_nWindowAlpha = 255;
	case WIDC_RADIO1:
		break;
	}
	return CWndNeuz::OnChildNotify( message, nID, pLResult ); 
} 



int CWndOptVideo::GetSliderStep(DWORD dwWndId, int &nStep, CPoint point )
{
	LPWNDCTRL lpWndCtrl = GetWndCtrl( dwWndId );	
	CRect crect = lpWndCtrl->rect;
	
	crect.left += GetStepPos( nStep, lpWndCtrl->rect.right - lpWndCtrl->rect.left, MAX_SLIDER ).x;
	crect.right = crect.left+16;
	
	if( PtInRect( crect, point ) )
	{
		return -1;
	}
	
	crect = lpWndCtrl->rect;
	if( PtInRect( crect, point ) )
	{
		int nWidth = lpWndCtrl->rect.right - lpWndCtrl->rect.left;
		
		if( point.x > lpWndCtrl->rect.left+GetStepPos( nStep, nWidth, MAX_SLIDER ).x )
			nStep += 1;//nWidth / 10;
		else
			nStep -= 1;//nWidth / 10;

		return 1;
	}

	return 0;
}

int CWndOptVideo::GetSliderStep(DWORD dwWndId, int &nStep, CPoint point, int nDivision)
{
	LPWNDCTRL lpWndCtrl = GetWndCtrl( dwWndId );	
	CRect crect = lpWndCtrl->rect;
	
	crect.left += GetStepPos( nStep, lpWndCtrl->rect.right - lpWndCtrl->rect.left, nDivision ).x;
	crect.right = crect.left+16;
	
	if( PtInRect( crect, point ) )
	{
		return -1;
	}
	
	crect = lpWndCtrl->rect;
	if( PtInRect( crect, point ) )
	{
		int nWidth = lpWndCtrl->rect.right - lpWndCtrl->rect.left;
		
		if( point.x > lpWndCtrl->rect.left+GetStepPos( nStep, nWidth, nDivision ).x )
			nStep += 1;//nWidth / 10;
		else
			nStep -= 1;//nWidth / 10;

		return 1;
	}

	return 0;
}

void CWndOptVideo::GetRangeSlider(DWORD dwWndId, int &nStep, CPoint point, int nDivision)
{
	LPWNDCTRL lpWndCtrl = GetWndCtrl( dwWndId );	
	int nWidth = lpWndCtrl->rect.right - lpWndCtrl->rect.left;
	
	if( point.x > lpWndCtrl->rect.left+GetStepPos( nStep, nWidth, nDivision ).x )
		nStep += 1;//nWidth / 10;
	if( point.x < lpWndCtrl->rect.left+GetStepPos( nStep, nWidth, nDivision ).x )
		nStep -= 1;//nWidth / 10;
	
	if( nStep < 0 )
		nStep = 0;
	
	if( nStep > nDivision )
		nStep = nDivision;
}

void CWndOptVideo::GetRangeSlider(DWORD dwWndId, int &nStep, CPoint point)
{
	LPWNDCTRL lpWndCtrl = GetWndCtrl( dwWndId );	
	int nWidth = lpWndCtrl->rect.right - lpWndCtrl->rect.left;
	
	if( point.x > lpWndCtrl->rect.left+GetStepPos( nStep, nWidth, MAX_SLIDER ).x )
		nStep += 1;//nWidth / 10;
	if( point.x < lpWndCtrl->rect.left+GetStepPos( nStep, nWidth, MAX_SLIDER ).x )
		nStep -= 1;//nWidth / 10;
	
	if( nStep < 0 )
		nStep = 0;
	
	if( nStep > MAX_SLIDER )
		nStep = MAX_SLIDER;
}

#endif