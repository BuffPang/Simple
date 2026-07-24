#include "stdafx.h"
#include "defineObj.h"
#include "defineSound.h"
#include "defineText.h"
#include "defineItem.h"
#include "AppDefine.h"

#include "DialogMsg.h"  
#include "ClientMsg.h"  
#include "DPClient.h"
#include "MsgHdr.h"
#include "WndMessenger.h"
#include "WndIndirectTalk.h"
#include "..\_UnhandledException\ExceptionHandler.h"
#include "guild.h"

#include "WorldMap.h"
#include "Commonctrl.h"

#ifdef __ZONE_AFFICHAGE
#include "CZoneText.h"
extern CZoneText g_ZoneText;
extern CZoneDesc g_ZoneDesc;
#endif

#if __VER >= 12 // __SECRET_ROOM
#include "SecretRoom.h"
#endif // __SECRET_ROOM

extern	CGuildMng	g_GuildMng;
extern	CDPClient	g_DPlay;

#include "party.h"
extern	CParty		g_Party;
extern	CPartyMng	g_PartyMng;

#include "eveschool.h"
extern CGuildCombat g_GuildCombatMng;
#include "WndSummonFriend.h"

#ifdef __LANG_1013
#include "langman.h"
#endif	// __LANG_1013

#include "yUtil.h"
extern CFLASH g_Flash;

#ifdef __ITEM_SEARCH
#include "WndBagEx.h"
#endif

#include "defineskill.h"

#if __VER >= 11 // __SYS_PLAYER_DATA
#include "playerdata.h"
#endif	// __SYS_PLAYER_DATA

#if __VER >= 13 // __HONORABLE_TITLE
#include "honor.h"
#endif	// __HONORABLE_TITLE

#ifdef __SYS_ITEMTRANSY
#include "wndchangeface.h"
#endif //__SYS_ITEMTRANSY

#if __VER >= 15 // __GUILD_HOUSE
#include "GuildHouse.h"
#include "WndGuildHouse.h"
#endif

#if __VER >= 15 // __CAMPUS
#include "Campus.h"
#include "CampusHelper.h"
#endif // __CAMPUS

#ifdef __IMPROVE_MAP_SYSTEM
#include "WndMapEx.h"
#endif // __IMPROVE_MAP_SYSTEM

#ifdef __StayConnected
#include "StayConnected.h"
#endif

int g_nSkillCurSelect;


const int MAX_POWER_GAUGE = 1800;
const DWORD POWER_ATK_DELAY = 1800;

#ifndef __HELP_BUG_FIX
//ÇïÇÁ ÀÌÁß»ý¼º ¹æÁö
vector<CString> g_vecHelpInsKey;
#endif //__HELP_BUG_FIX

CCaption::CCaption()
{
	m_nCount = 0;
}
CCaption::~CCaption()
{
	RemoveAll();
}
void CCaption::RemoveAll()
{
	for( int i = 0; i < m_aCaption.GetSize(); i++ )
	{
		LPCAPTION lpCaption = ( LPCAPTION ) m_aCaption.GetAt( i );
		safe_delete( lpCaption );
	}
	m_aCaption.RemoveAll();
	m_nCount = 0;
	m_bEnd = FALSE;
}
void CCaption::Process()
{
	if(	m_nCount == 0 && m_aCaption.GetSize() )
		m_nCount = 1;
	if( m_bEnd )
	{
		if( m_timer.IsTimeOut() )
		{
			for( int i = 0; i < m_aCaption.GetSize(); i++ )
			{
				LPCAPTION lpCaption = ( LPCAPTION ) m_aCaption.GetAt( i );
				lpCaption->m_nAlpha -= 3;
				if( lpCaption->m_nAlpha < 0 )
					lpCaption->m_nAlpha = 0;
			}		
		}
	}
	else
	for( int i = 0; i < m_nCount; i++ )
	{
		LPCAPTION lpCaption = ( LPCAPTION ) m_aCaption.GetAt( i );
		lpCaption->m_fAddScale += 0.002f;
		lpCaption->m_fXScale += lpCaption->m_fAddScale;
		lpCaption->m_fYScale += lpCaption->m_fAddScale;
		if( lpCaption->m_fXScale > 1.0f ) 
			lpCaption->m_fXScale = 1.0f; 
		if( lpCaption->m_fYScale > 1.0f ) 
			lpCaption->m_fYScale = 1.0f;
		if( lpCaption->m_fXScale > 0.1f ) 
		{ 
			if( i == m_nCount - 1 ) 
			{ 
				m_nCount++; 
				if( m_nCount > m_aCaption.GetSize() ) 
				{
					m_nCount = m_aCaption.GetSize();
					if( lpCaption->m_fYScale >= 1.0f ) 
					{
						m_bEnd = TRUE;
						m_timer.Set( SEC( 5 ) );
					}
				}
				break; 
			}
		}
	}
}
HRESULT CCaption::InitDeviceObjects( LPDIRECT3DDEVICE9 pd3dDevice )
{
	return S_OK;
}
HRESULT CCaption::DeleteDeviceObjects()
{
	RemoveAll();
	return S_OK;
}
HRESULT CCaption::RestoreDeviceObjects()
{
	return S_OK;
}
HRESULT CCaption::InvalidateDeviceObjects()
{
	RemoveAll();
	return S_OK;
}
void CCaption::Render( CPoint ptBegin, C2DRender* p2DRender )
{
	//CD3DFont* pFontOld = p2DRender->GetFont();
	int nCount = m_nCount > m_aCaption.GetSize() ? m_aCaption.GetSize() : m_nCount;

	for( int i = 0; i < nCount; i++ )
	{
		LPCAPTION lpCaption = ( LPCAPTION ) m_aCaption.GetAt( i );
		//p2DRender->SetFont( lpCaption->m_pFont );
		CRect rect = p2DRender->m_clipRect;//GetWndRect();
		CPoint point = CPoint( rect.Width() / 2, 0 );


		CSize size = lpCaption->m_size;

		FLOAT fXScale = ( 7.0f - lpCaption->m_fXScale * 6.0f ); // ÃÖ´ë 7¹è »çÀÌÁî 
		FLOAT fYScale = ( 7.0f - lpCaption->m_fYScale * 6.0f ); // ÃÖ´ë 7¹è »çÀÌÁî 
		point.x	= (LONG)( point.x - ( ( size.cx / 2 ) * fXScale ) );
		//point.y -= ( size.cy / 2 ) * fYScale;
		point += ptBegin;

//		CWndWorld* pWndWorld = (CWndWorld*)g_WndMng.GetWndBase( APP_WORLD );

		if( lpCaption->m_nAlpha )
		{
			if( ::GetLanguage() != LANG_JAP )
			{
				if( g_osVersion <= WINDOWS_ME )
					CWndBase::m_Theme.m_pFontCaption->DrawText( (FLOAT)( point.x ), (FLOAT)( point.y ), fXScale, fYScale, D3DCOLOR_ARGB(  (int)(lpCaption->m_fXScale * 255) - ( 255 - lpCaption->m_nAlpha), 250, 250, 255 ), lpCaption->m_szCaption );
				else
				{
					if( lpCaption->m_texture.m_pTexture )
						p2DRender->RenderTexture( CPoint( point.x, point.y ), &lpCaption->m_texture, (int)(lpCaption->m_fXScale * 255) - ( 255 - lpCaption->m_nAlpha), fXScale, fYScale  );
					else
					{
						lpCaption->m_pFont->DrawText( (FLOAT)( point.x ), (FLOAT)( point.y ), fXScale, fYScale, D3DCOLOR_ARGB(  (int)(lpCaption->m_fXScale * 255) - ( 255 - lpCaption->m_nAlpha), 250, 250, 255 ), lpCaption->m_szCaption );
					}
				}
			}
			else
			{
				CWndBase::m_Theme.m_pFontCaption->DrawText( (FLOAT)( point.x ), (FLOAT)( point.y ), fXScale, fYScale, D3DCOLOR_ARGB(  (int)(lpCaption->m_fXScale * 255) - ( 255 - lpCaption->m_nAlpha), 250, 250, 255 ), lpCaption->m_szCaption );			
			}
		}
		ptBegin.y += size.cy;
	}
//	p2DRender->SetFont( pFontOld );
}
void CCaption::AddCaption( LPCTSTR lpszCaption, CD3DFontAPI* pFont, BOOL bChatLog, DWORD dwColor )
{
	if( m_bEnd && m_timer.IsTimeOut() )
		RemoveAll();
	CSize size;

	if( ::GetLanguage() != LANG_JAP )
	{
		if( g_osVersion <= WINDOWS_ME )
			CWndBase::m_Theme.m_pFontCaption->GetTextExtent( lpszCaption, &size );
		else
			pFont->GetTextExtent( lpszCaption, &size );
	}
	else
		CWndBase::m_Theme.m_pFontCaption->GetTextExtent( lpszCaption, &size );	

	LPCAPTION lpCaption = new CAPTION;
	strcpy( lpCaption->m_szCaption, lpszCaption );
	lpCaption->m_pFont = pFont;
	lpCaption->m_fXScale = 0.0f;
	lpCaption->m_fYScale = 0.0f;
	lpCaption->m_fAddScale = 0.0f;
	lpCaption->m_nAlpha = 255;
	lpCaption->m_size = size;

	m_aCaption.Add( lpCaption );
#if __VER >= 8 //__Y_CHAT_SYSTEM_8
	if( bChatLog && g_WndMng.m_pWndChatLog )
	{
		g_WndMng.m_pWndChatLog->PutString( lpszCaption );
	}
#endif //__Y_CHAT_SYSTEM_8
	m_bEnd = FALSE;

	if( ::GetLanguage() != LANG_JAP )
	{
		if( g_osVersion <= WINDOWS_ME )
			return;
	}
	else
	{
		return;
	}

	LPDIRECT3DDEVICE9 pd3dDevice = g_Neuz.m_pd3dDevice;

	// ¿©ºÐÀ» ¸¸µéÀÚ 
	size.cx += 16 + 64; 
	size.cy += 16;

	D3DVIEWPORT9 viewportOld;
	pd3dDevice->GetViewport(&viewportOld);

	D3DVIEWPORT9 viewport;
	viewport.X      = 0;
	viewport.Y      = 0;
	viewport.Width  = size.cx;
	viewport.Height = size.cy;
	viewport.MinZ   = 0.0f;
	viewport.MaxZ   = 1.0f;
	pd3dDevice->SetViewport(&viewport);

	D3DDeviceCombo* pDeviceCombo = g_Neuz.m_d3dSettings.PDeviceCombo();
	HRESULT hr = g_Neuz.m_pD3D->CheckDeviceFormat( D3DADAPTER_DEFAULT,
                                      D3DDEVTYPE_HAL,
                                      pDeviceCombo->AdapterFormat,
                                      D3DUSAGE_RENDERTARGET,
                                      D3DRTYPE_TEXTURE,
                                      D3DFMT_A8R8G8B8 );
	if( hr == D3D_OK )
	{
		AdjustSize( &size );
		if( lpCaption->m_texture.CreateTexture( pd3dDevice, size.cx, size.cy, 0, D3DUSAGE_RENDERTARGET, D3DFMT_A8R8G8B8, D3DPOOL_DEFAULT ) )
		{
			IDirect3DSurface9* pOldSurface;
			IDirect3DSurface9* pOldSurfaceZ;
			IDirect3DSurface9* pDstSurface; 
			pd3dDevice->GetRenderTarget( 0, &pOldSurface );
			pd3dDevice->GetDepthStencilSurface( &pOldSurfaceZ );
			lpCaption->m_texture.m_pTexture->GetSurfaceLevel( 0, &pDstSurface );
			pd3dDevice->SetRenderTarget( 0, pDstSurface );//, pOldSurfaceZ );

			pd3dDevice->Clear(0, NULL, D3DCLEAR_TARGET | D3DCLEAR_ZBUFFER, 0x00000000/*CWorld::m_dwBgColor*/, 1.0f, 0);
			if( pd3dDevice->BeginScene() == S_OK )
			{
				lpCaption->m_pFont->DrawText( 8, 8, 1.0f, 1.0f, dwColor, lpCaption->m_szCaption );
				pd3dDevice->EndScene();
			}
			pd3dDevice->SetRenderTarget( 0, pOldSurface );//, pOldSurfaceZ );
			pOldSurface->Release();
			pOldSurfaceZ->Release();
			pDstSurface->Release();
			pd3dDevice->SetViewport(&viewportOld);
		}
	}
}
HRESULT CCapTime::InitDeviceObjects( LPDIRECT3DDEVICE9 pd3dDevice )
{
	return S_OK;
}
HRESULT CCapTime::DeleteDeviceObjects()
{
	m_texture.DeleteDeviceObjects();
	return S_OK;
}
HRESULT CCapTime::RestoreDeviceObjects()
{
	return S_OK;
}
HRESULT CCapTime::InvalidateDeviceObjects()
{
	m_texture.DeleteDeviceObjects();
	return S_OK;
}

CCapTime::CCapTime()
{
	m_fXScale = 1.0f;
	m_fYScale= 1.0f;
	m_fAddScale = 0;
	m_nAlpha = 255;
	m_nTime = 0;
	m_bRender = FALSE;
	m_nStep = 0;
//	m_size
}
CCapTime::~CCapTime()
{
}
void CCapTime::Render( CPoint ptBegin, C2DRender* p2DRender )
{
	if( m_bRender == FALSE )
		return;

	if( ::GetLanguage() != LANG_JAP )
	{
		if( m_texture.m_pTexture == NULL )
			return;
	}

	// CEditString¿¡¼­ ÆùÆ® class°¡ ´Ù¸£±â ¶§¹®¿¡ Init¸¦ ÇÒ ¼ö ¾ø´Ù. 
	CEditString strTemp;
	CString strTime;
	strTime.Format( GETTEXT( TID_QUEST_LIMIT_TIME ), m_nTime );
	strTemp.AddParsingString( strTime );
	strTime = strTemp;

	//p2DRender->SetFont( lpCaption->m_pFont );
	CRect rect = p2DRender->m_clipRect;//GetWndRect();
	CPoint point = CPoint( rect.Width() / 2, 0 );
	FLOAT fXScale = m_fXScale; // ÃÖ´ë 7¹è »çÀÌÁî 
	FLOAT fYScale = m_fYScale; // ÃÖ´ë 7¹è »çÀÌÁî 
	point.x	= (LONG)( point.x - ( ( m_size.cx / 2 ) * fXScale ) );
	point.y	= (LONG)( point.y - ( ( m_size.cy / 2 ) * fYScale ) );
	point += ptBegin;

	//CWndWorld* pWndWorld = (CWndWorld*)g_WndMng.GetWndBase( APP_WORLD );

	if(  m_nAlpha )
	{
		if( ::GetLanguage() != LANG_JAP )
		{
			if( g_osVersion <= WINDOWS_ME )
				CWndBase::m_Theme.m_pFontCaption->DrawText( (FLOAT)( point.x ), (FLOAT)( point.y ), fXScale, fYScale, D3DCOLOR_ARGB(  (int)(m_fXScale * 255) - ( 255 - m_nAlpha), 250, 250, 255 ), strTime );
			else
			{
				if( m_texture.m_pTexture )
					p2DRender->RenderTexture( CPoint( point.x, point.y ), &m_texture, (int) m_nAlpha, fXScale, fYScale  );
				else
				{
					m_pFont->DrawText( (FLOAT)( point.x ), (FLOAT)( point.y ), fXScale, fYScale, D3DCOLOR_ARGB(  (int)(m_fXScale * 255) - ( 255 - m_nAlpha), 250, 250, 255 ), strTime );
				}
			}
		}
		else
		{
			CWndBase::m_Theme.m_pFontCaption->DrawText( (FLOAT)( point.x ), (FLOAT)( point.y ), fXScale, fYScale, D3DCOLOR_ARGB(  (int)(m_fXScale * 255) - ( 255 - m_nAlpha), 250, 250, 255 ), strTime );		
		}
	}
}
void CCapTime::SetTime( int nTime, CD3DFontAPI* pFont )
{
 	m_nTime = nTime;
	CEditString strTemp;
	CString strTime;
	strTime.Format( GETTEXT( TID_QUEST_LIMIT_TIME ), m_nTime );
	strTemp.AddParsingString( strTime );
	strTime = strTemp;
	m_bRender = TRUE;

//	CSize size;
	m_fAddScale = 0.001f;
	m_fXScale = 1.0f;
	m_fYScale = 1.0f;
	m_nStep = 0;
	m_nAlpha = 0;

	if( ::GetLanguage() != LANG_JAP )
	{
		if( g_osVersion <= WINDOWS_ME )
			CWndBase::m_Theme.m_pFontCaption->GetTextExtent( strTime, &m_size );
		else
			pFont->GetTextExtent( strTime, &m_size );

		if( g_osVersion <= WINDOWS_ME )
			return;
	}
	else
	{
		CWndBase::m_Theme.m_pFontCaption->GetTextExtent( strTime, &m_size );
		return;	
	}


	LPDIRECT3DDEVICE9 pd3dDevice = g_Neuz.m_pd3dDevice;

	m_pFont = pFont;
	m_size.cx += 16;// + 64; 
	m_size.cy += 16;

	D3DVIEWPORT9 viewportOld;
	pd3dDevice->GetViewport(&viewportOld);

	D3DVIEWPORT9 viewport;
	viewport.X      = 0;
	viewport.Y      = 0;
	viewport.Width  = m_size.cx;
	viewport.Height = m_size.cy;
	viewport.MinZ   = 0.0f;
	viewport.MaxZ   = 1.0f;
	pd3dDevice->SetViewport(&viewport);

	D3DDeviceCombo* pDeviceCombo = g_Neuz.m_d3dSettings.PDeviceCombo();
	HRESULT hr = g_Neuz.m_pD3D->CheckDeviceFormat( D3DADAPTER_DEFAULT,
                                      D3DDEVTYPE_HAL,
                                      pDeviceCombo->AdapterFormat,
                                      D3DUSAGE_RENDERTARGET,
                                      D3DRTYPE_TEXTURE,
                                      D3DFMT_A8R8G8B8 );
	if( hr == D3D_OK )
	{
		CSize size = m_size;
		AdjustSize( &size );
		if( m_texture.CreateTexture( pd3dDevice, size.cx, size.cy, 0, D3DUSAGE_RENDERTARGET, D3DFMT_A8R8G8B8, D3DPOOL_DEFAULT ) )
		{
			IDirect3DSurface9* pOldSurface;
			IDirect3DSurface9* pOldSurfaceZ;
			IDirect3DSurface9* pDstSurface; 
			pd3dDevice->GetRenderTarget( 0, &pOldSurface );
			pd3dDevice->GetDepthStencilSurface( &pOldSurfaceZ );
			m_texture.m_pTexture->GetSurfaceLevel( 0, &pDstSurface );
			pd3dDevice->SetRenderTarget( 0, pDstSurface );//, pOldSurfaceZ );

			pd3dDevice->Clear(0, NULL, D3DCLEAR_TARGET | D3DCLEAR_ZBUFFER, 0x00000000/*CWorld::m_dwBgColor*/, 1.0f, 0);
			if( pd3dDevice->BeginScene() == S_OK )
			{
				pFont->DrawText( 8, 8, 1.0f, 1.0f, D3DCOLOR_ARGB(  255, 255, 255, 255 ), strTime );
				pd3dDevice->EndScene();
			}
			pd3dDevice->SetRenderTarget( 0, pOldSurface );//, pOldSurfaceZ );
			pOldSurface->Release();
			pOldSurfaceZ->Release();
			pDstSurface->Release();
			pd3dDevice->SetViewport(&viewportOld);
		}
	}
}
void CCapTime::Process()
{

	if( m_nStep == 0 )
	{
		m_nAlpha += 3;
		if( m_nAlpha >= 255 )
		{
			m_nAlpha = 255;
			m_nStep++;
		}
	}
	else
	{	m_fAddScale += 0.001f;
		m_fXScale += m_fAddScale;
		m_fYScale -= m_fAddScale;
		m_nAlpha -= 5;
		if( m_nAlpha < 0 )
			m_nAlpha = 0;
		if( m_fXScale > 3.0f ) 
			m_fXScale = 3.0f; 
		if( m_fYScale < 0.0f ) 
			m_fYScale = 0.0f;
		if( m_fXScale > 0.1f ) 
		{ 
		/*f( i == m_nCount - 1 ) 
			{ 
				m_nCount++; 
				if( m_nCount > m_aCaption.GetSize() ) 
				{
					m_nCount = m_aCaption.GetSize();
					if( m_fYScale >= 1.0f ) 
					{
						m_bEnd = TRUE;
						m_timer.Set( SEC( 3 ) );
					}
				}
				break; 
			}*/
		}	
	}
}
CCapTime g_CapTime;
CCaption g_Caption1;

///////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////
D3DXVECTOR3 CWndWorld::m_vTerrainPoint;

#ifdef __YCLOTH
CCloth g_Cloth;
#endif

CWndWorld::CWndWorld()
#ifdef __BUFF_1107
:
m_buffs( NULL )
#endif	// __BUFF_1107
{
	m_bFreeMove = FALSE;
	m_bBGM = FALSE;
	SetFullMax( TRUE );
//	m_pWndWorld = this;
	g_WndMng.m_pWndWorld = this;
	m_fHigh = -1.0f;
	m_fLow  = 999999.0f;
	//m_bCameraLock=FALSE;
	//m_pSelectObj = NULL;
	m_bNewSelect = TRUE;
	m_bFlyMove = FALSE;
	//m_pWndDialog = NULL;
	m_nMouseMode = 0;

	s_bUped = s_bDowned = s_bLefted = s_bRighted = FALSE;
	s_bCombatKeyed = s_bFlyKeyed = s_bAccKeyed = FALSE;
	s_bTempKeyed = FALSE;
	m_bTemp2ed = FALSE;
	m_bTemp3ed	= FALSE;
	s_bBoarded = FALSE;
	
	m_bSelectTarget = FALSE;
	m_timerFocusAttack.Set( 500 );

	m_dwIdBgmMusic = 0;
//#if __VER >= 9
//	m_dwIdBgmMusicOld	= 0;
//#endif	//
#ifdef __VRCAMERA
	m_bCameraMode = FALSE;
#endif

	m_pVBGauge = NULL;
	m_vTerrainPoint = D3DXVECTOR3( 0.0f, 0.0f, 0.0f );
	m_bAutoAttack = FALSE;
	m_dwNextSkill = NEXTSKILL_NONE;

	//m_pCaptureObj = NULL;

	//m_pWndTradeGold = NULL;
	m_objidTracking		= NULL_ID;
	m_dwDropTime	= GetTickCount();
	
	m_vTelePos = D3DXVECTOR3( 0.0f, 0.0f ,0.0f );

	m_nSelect = 0;
	ClearFlyTarget();
	m_fRollAng = 0;
	m_pFontAPICaption = NULL;
	m_pFontAPITitle = NULL;
	m_pFontAPITime = NULL;

	m_bFirstFlying = FALSE;
#ifndef __BUFF_1107
	m_partySkillState.Init();
#endif	// __BUFF_1107
	m_pBuffTexture.clear();
	m_pBuffTexture.resize(3);

	m_dwOneSecCount = GetTickCount();

	for( int j = 0 ; j < SM_MAX ; ++j )
	{
		m_dwSMItemTexture[j] = NULL;
		m_bSMFlsh[j] = FALSE;
		m_nSMAlpha[j] = 192;
	}

#ifndef __HELP_BUG_FIX
	// ÇïÇÁ ÀÌÁß »ý¼º ¹æÁö
	g_vecHelpInsKey.clear();
#endif //__HELP_BUG_FIX

#ifndef __NO_GUIDESYSTEM
	m_pWndGuideSystem = NULL;
#endif
	m_nDubleUp = 0;
	m_timerAutoRunPush.Set( 200 );
	m_timerAutoRun.Set( 200 );
	m_timerAutoRunBlock.Set( 200 );

	m_dwPowerTick = 0;	
	m_idLastTarget	= NULL_ID;
	
	n_nMoverSelectCount = 0;
	m_dwGuildCombatTime = 0xffffffff;
	memset( &m_QuestTime, 0, sizeof(m_QuestTime) );
	memset( m_szGuildCombatStr, 0, sizeof(char) * 64 );	
	m_pSelectRenderObj= NULL;
	m_IsMailTexRender = FALSE;
	m_mapGC_GuildStatus.clear();
	m_bCtrlInfo = FALSE;
	m_bCtrlPushed = FALSE;
	m_bRenderFPS  = FALSE;

	m_rcCheck.reserve( 4 );
	
#ifdef __YAUTOATTACK
	m_bAttackDbk = FALSE;
#endif //__YAUTOATTACK

#if __VER >= 8 // __CSC_VER8_3
	m_pWndBuffStatus = NULL;
#endif //__CSC_VER8_3

#if __VER >= 8 // __CSC_VER8_5
	m_bShiftPushed = FALSE;
	m_bAngelFinish = FALSE;
#endif //__CSC_VER8_5

#if __VER >= 11 // __GUILD_COMBAT_1TO1
	m_bGuildCombat1to1Wait = FALSE;
#endif //__GUILD_COMBAT_1TO1
#if __VER >= 11 // __CSC_VER11_2
	m_pNextTargetObj = NULL;
	m_pRenderTargetObj = NULL;
#endif //__CSC_VER11_2

#if __VER >= 12 // __SECRET_ROOM
	memset( m_szSecretRoomStr, 0, sizeof(char) * 256 );
	
	for(int i=0; i<MAX_KILLCOUNT_CIPHERS; i++)
	{
		m_stKillCountCiphers[i].bDrawMyGuildKillCount = TRUE;
		m_stKillCountCiphers[i].szMyGuildKillCount = '0';
		m_stKillCountCiphers[i].ptPos = CPoint(0,0);
		m_stKillCountCiphers[i].fScaleX = 1.0f;
		m_stKillCountCiphers[i].fScaleY = 1.0f;
		m_stKillCountCiphers[i].nAlpha = 255;
	}

	m_bFlashBackground = FALSE;
#endif //__SECRET_ROOM
#if __VER >= 13 // __QUEST_HELPER
	m_bSetQuestNPCDest = FALSE;
#endif //__QUEST_HELPER
#if __VER >= 15 // __IMPROVE_QUEST_INTERFACE
	m_vDestinationArrow = D3DXVECTOR3( -1.0F, 0.0F, -1.0F );
#endif // __IMPROVE_QUEST_INTERFACE
}

CWndWorld::~CWndWorld()
{
	//SAFE_DELETE( m_pWndDialog );
	g_ClientMsg.ClearAllMessage();
	DeleteDeviceObjects();
}
int nColor;
BOOL g_bAlpha;
FLOAT g_fXScale, g_fYScale;
FLOAT g_fAddScale;
int		g_nFlySpeed = 0;
int		g_nDrift = 0;
void CWndWorld::OnDraw( C2DRender* p2DRender )
{
#ifdef __ZONE_AFFICHAGE
	g_ZoneText.Render(p2DRender);
	g_ZoneDesc.Render(p2DRender);
#endif // __ZONE_AFFICHAGE

	if( g_pPlayer && m_bRenderFPS )
	{
		TCHAR strFPS[32];
		_stprintf( strFPS, "%.02f FPS", g_Neuz.m_fFPS );
		p2DRender->TextOut( 5,  105 , strFPS, D3DCOLOR_ARGB( 255, 0, 255, 255 ) );				
	}

	g_DialogMsg.Render( p2DRender );

	g_Caption1.Render( CPoint( 0, 184 * p2DRender->m_clipRect.Height() / 768 ), p2DRender );
	g_CapTime.Render( CPoint( 0, 50 * p2DRender->m_clipRect.Height() / 768 ), p2DRender );	
}

void CWndWorld::Projection( LPDIRECT3DDEVICE9 pd3dDevice )
{
	// Frame Window¿Í °ü·ÃµÈ Viewport ¼¼ÆÃ 
	CRect rectRoot = m_pWndRoot->GetWindowRect();
	D3DVIEWPORT9 viewport;
	viewport.X      = 0;
	viewport.Y      = 0;
	viewport.Width  = rectRoot.Width();
	viewport.Height = rectRoot.Height();
	viewport.MinZ   = 0.0f;
	viewport.MaxZ   = 1.0f;

	if( 0 ) //bFull ) 
	{
		/*
		CWndBase* pWndFull 
			= g_WndMng.FindFullWnd();
		if(pWndFull)
			viewport.Width = CLIENT_WIDTH - pWndFull->GetWindowRect().Width();
		else
			viewport.Width = CLIENT_WIDTH;
		pd3dDevice->SetViewport( &viewport );
		*/
	}
	else
	{
		//CWndWorld* pWndWorld = (CWndWorld*)g_WndMng.GetApplet( APP_WORLD );
		CRect rect = GetClientRect();
		viewport.Width = rect.Width();
		viewport.Height = rect.Height();
		//m_pd3dDevice->SetViewport(&viewport);
	}
	// ÇÁ·ÎÁ§¼Ç 
	g_WorldMng.Get()->Projection( pd3dDevice, viewport.Width, viewport.Height );
}

BOOL CWndWorld::OnEraseBkgnd(C2DRender* p2DRender)
{
	_PROFILE("CWndWorld::OnEraseBkgnd()");
	CHECK1();

	Projection( D3DDEVICE );
	// CNeuzApp:Render()¿¡µµ Clear°¡ ÀÖ¾î Áßº¹µÇ¹Ç·Î Áö¿üÀ½. -XuZhu-
	//p2DRender->m_pd3dDevice->Clear(0, NULL,  D3DCLEAR_TARGET, CWorld::m_dwBgColor, 1.0f, 0 ) ;
	//if( m_nWinSize != WSIZE_MAX )
		//p2DRender->m_pd3dDevice->Clear(0, NULL, D3DCLEAR_ZBUFFER | D3DCLEAR_TARGET, D3DCOLOR_ARGB( 255, 90, 146, 222 ), 1.0f, 0 ) ;
	DWORD dwColor = CWorld::GetDiffuseColor();
	p2DRender->m_pd3dDevice->Clear(0, NULL, D3DCLEAR_ZBUFFER | D3DCLEAR_TARGET, dwColor /*D3DCOLOR_ARGB( 255, 255, 255, 255 )*/, 1.0f, 0 ) ;

	if( g_pPlayer == NULL )		return FALSE;

	LPDIRECT3DDEVICE9 pd3dDevice = p2DRender->m_pd3dDevice;

	CWorld* pWorld = g_WorldMng.Get();
	// ÇÊµå Ãâ·Â 
	pWorld->SetCamera( &g_Neuz.m_camera );
	CHECK1();
/*
	if( pFocus  )
	{
		CMover* pMover = (CMover*)pFocus;
		CModelObject* pModel = (CModelObject*)pMover->m_pModel;
		for( int i=0; i<MAX_ELEMENT; i++ )
			pModel->SetEffect( i, XE_HIGHLIGHT_OBJ );
	}	
*/			
	pWorld->Render( pd3dDevice, m_Theme.m_pFontWorld );
	CHECK2("Render World" );

	pd3dDevice->SetRenderState( D3DRS_ALPHABLENDENABLE,   TRUE );
	pd3dDevice->SetRenderState( D3DRS_SRCBLEND,  D3DBLEND_SRCALPHA );
	pd3dDevice->SetRenderState( D3DRS_DESTBLEND, D3DBLEND_INVSRCALPHA );
	pd3dDevice->SetRenderState( D3DRS_ZWRITEENABLE, FALSE );
	pd3dDevice->SetRenderState( D3DRS_ZENABLE, FALSE );
	pd3dDevice->SetRenderState( D3DRS_ALPHABLENDENABLE,   TRUE );
	pd3dDevice->SetRenderState( D3DRS_ALPHATESTENABLE, TRUE );
	pd3dDevice->SetRenderState( D3DRS_ALPHAREF,        0x08 );
	
#ifdef __COLOSSEUM
	if ( dwColosseumStartSplashTick > g_tmCurrent )
	{
		int nAlpha = ( dwColosseumStartSplashTick - g_tmCurrent ) / 32;
		if( nAlpha > 255 )
			nAlpha = 255;

		int x = (GetClientRect().Width() / 2) - (m_TexColosseumStart.m_size.cx / 2);
		int y = (GetClientRect().Height() / 2) - (m_TexColosseumStart.m_size.cy / 2);
		m_TexColosseumStart.Render( &g_Neuz.m_2DRender, CPoint(x, y) , nAlpha );
	}
#endif //__COLOSSEUM
	
	CObj *pFocus = pWorld->GetObjFocus();
#ifndef __RemoveGaugePower
	int nGaugeValue;
	int nPower = GetGaugePower(&nGaugeValue);
	BOOL bRenderGauge = FALSE;
	DWORD dwShootItemKind = 0;

	// ¿Ïµå³ª ½ºÅ×ÇÁ¸¦ µé°í ÀÖÀ» ¶§´Â ¸¶¹ý °ÔÀÌÁö Ãâ·Â 
	CItemElem* pItemElem = g_pPlayer->GetWeaponItem();

	// small change to style
	if (pFocus && pFocus->GetType() == OT_MOVER && g_pPlayer->IsLive() && pItemElem && pItemElem->GetProp())
	{
		if (ItemProp* iProp = pItemElem->GetProp(); iProp->dwItemKind3 == IK3_BOW
#ifdef __CROSSBOW
			|| iProp->dwItemKind3 == IK3_CROSSBOW
#endif
			)
		{
			bRenderGauge = true;
			if (m_bLButtonDown && m_bSelectTarget && nPower >= MAX_CHARGE_LEVEL)
				dwShootItemKind = IK3_BOW;
		}
		else if (iProp->dwItemKind3 == IK3_WAND)
		{
			if (m_bLButtonDown && m_bSelectTarget && ((g_pPlayer->GetManaPoint() >= 5 && nPower >= MAX_CHARGE_LEVEL || nPower >= MAX_CHARGE_LEVEL - 1)))
				dwShootItemKind = IK3_WAND;
		}
	}

	if (dwShootItemKind)
	{
		ASSERT(nPower > 0);
		if (g_pPlayer->IsAttackAble(pFocus))
		{
			OBJID idTarget = ((CCtrl*)pFocus)->GetId();
			switch (dwShootItemKind)
			{
				case IK3_WAND:
					m_dwPowerTick = ::GetTickCount() + POWER_ATK_DELAY;
#ifdef __RangeHackFixes
					g_pPlayer->CMD_SetMagicAttack(idTarget, nPower, g_pPlayer->m_fArrivalRange);
#else
					g_pPlayer->CMD_SetMagicAttack(idTarget, nPower);
#endif
					break;
				case IK3_BOW:
#ifdef __CROSSBOW
				case IK3_CROSSBOW:
#endif
					m_dwPowerTick = ::GetTickCount() + POWER_ATK_DELAY;
#ifdef __RangeHackFixes
					g_pPlayer->CMD_SetRangeAttack(idTarget, nPower, g_pPlayer->m_fArrivalRange);
#else
					g_pPlayer->CMD_SetRangeAttack(idTarget, nPower);
#endif
					break;
			}
		}
	}

	if (bRenderGauge)
	{
		if (nPower == -1)	// ÃÊ°í´Ü°è °ø°Ý ÈÄ µô·¹ÀÌ »óÅÂ?
			nPower = MAX_CHARGE_LEVEL;		// Ç® °ÔÀÌÁö·Î ±×¸°´Ù
		else if (m_bLButtonDown == FALSE || m_bSelectTarget == FALSE)
			nPower = 0;					// ±×¸®Áö ¾Ê´Â´Ù.

		g_pPlayer->RenderGauge(pd3dDevice, nPower);	// 0-4
	}
#endif
	// ºñÇà½Ã ÅÍº¸°ÔÀÌÁö
	if( g_pPlayer->IsFly() )
	{
		// ÃÖ´ë 12ÃÊ °¡¼ÓÀ» ±âÁØÀ¸·ÎÇÑ °¡¼Ó °ÔÀÌÁö.
		g_pPlayer->RenderTurboGauge( pd3dDevice, 0xff0000ff, g_pPlayer->m_tmAccFuel, 12 * 1000 );
	}
	
	D3DXVECTOR3 v3CameraDir, v3PartyMemberDir;
	v3CameraDir = g_Neuz.m_camera.m_vLookAt - g_Neuz.m_camera.m_vPos;
	D3DXVec3Normalize( &v3CameraDir, &v3CameraDir );

	for( int i = 0 ; i < g_Party.GetSizeofMember() ; i++ )
	{
		u_long idPlayer = g_Party.GetPlayerId( i );
		CMover* pMover  = prj.GetUserByID( idPlayer );
		
		if( pMover == g_pPlayer )
			continue;
		
		if( !IsValidObj(pMover) )
			continue;
		
		v3PartyMemberDir = pMover->GetPos() - g_Neuz.m_camera.m_vPos;
		D3DXVec3Normalize( &v3PartyMemberDir, &v3PartyMemberDir );

		if( D3DXVec3Dot( &v3CameraDir, &v3PartyMemberDir ) < 0.0f )
			continue;
		
		pMover->RenderHP( g_Neuz.m_pd3dDevice );
	}
	
	if( IsValidObj(g_pPlayer) )
	{
		if( CWorld::m_nZoomLevel == 0 )
		{
			_PROFILE("Render Player HP, Casting, Gauge, ...");

			g_pPlayer->RenderHP( g_Neuz.m_pd3dDevice );
			g_pPlayer->RenderCasting( g_Neuz.m_pd3dDevice );
			g_pPlayer->RenderPVPCount( g_Neuz.m_pd3dDevice );
			g_pPlayer->RenderCtrlCasting( g_Neuz.m_pd3dDevice );
#if __VER >= 10 // __LEGEND	//	9Â÷ Àü½Â½Ã½ºÅÛ	Neuz, World, Trans
			g_pPlayer->RenderSkillCasting( g_Neuz.m_pd3dDevice );
#endif	//__LEGEND	//	9Â÷ Àü½Â½Ã½ºÅÛ	Neuz, World, Trans
#if __VER >= 11 // __SYS_COLLECTING
			g_pPlayer->RenderCltGauge( g_Neuz.m_pd3dDevice );
#endif
		}
	}
	
	if( pFocus && pFocus->GetType() == OT_MOVER )
	{
		if( ((CMover *)pFocus)->IsMode( TRANSPARENT_MODE ) )		// »ó´ë°¡ Åõ¸íÈ­ »óÅÂ¸é
			pWorld->SetObjFocus( NULL );							// Å¸°ÙÀâÀº°Å Ç®¸².
#ifdef __MonsterHPBars
		else if (g_Option.MonsterHPBars)
		{
			if (!dynamic_cast<CMover*>(pFocus)->IsPeaceful())
			{
				v3PartyMemberDir = dynamic_cast<CMover*>(pFocus)->GetPos() - g_Neuz.m_camera.m_vPos;
				D3DXVec3Normalize(&v3PartyMemberDir, &v3PartyMemberDir);

				if (D3DXVec3Dot(&v3CameraDir, &v3PartyMemberDir) >= 0.0f)
					dynamic_cast<CMover*>(pFocus)->RenderHP(g_Neuz.m_pd3dDevice);
			}
		}
#endif

	}


#ifdef __AIO_BULK_FIX_001
	if (IsValidObjID(GuildHouse->m_dwSelectedObjID) && prj.GetCtrl(GuildHouse->m_dwSelectedObjID))
		RenderSelectObj(&(g_Neuz.m_2DRender), prj.GetCtrl(GuildHouse->m_dwSelectedObjID));
	else if (IsValidObj(pWorld->GetObjFocus()))
		RenderSelectObj(p2DRender, pWorld->GetObjFocus());
	else if (IsValidObj(m_pSelectRenderObj))
		RenderSelectObj(p2DRender, m_pSelectRenderObj);
#else
	RenderSelectObj(p2DRender, pWorld->GetObjFocus());
	if (IsValidObj(m_pSelectRenderObj))
	{
		RenderSelectObj(&(g_Neuz.m_2DRender), m_pSelectRenderObj);
	}
#endif

	// ³¯±â ¸ðµå°¡ ¾Æ´Ï¸é °íµµ°è Ãâ·Â ¾ÈÇÏ°í Á¾·á 
	if( g_pPlayer && g_pPlayer->m_pActMover->IsFly() == TRUE )
		RenderAltimeter();


	//p2DRender->SetFont( 	CWndBase::m_Theme.m_pFontWorld );
	//g_ClientMsg.Render( CPoint( 0, 0 ), p2DRender );
	//p2DRender->SetFont( 	CWndBase::m_Theme.m_pFontText );

	CRect rectClient = GetClientRect();
	g_Neuz.m_camera.Transform( g_Neuz.m_pd3dDevice, g_WorldMng.Get() );

#ifdef __CLIENT
	// ¸Ó¸®À§¿¡ ¶ß´Â µ¥¹ÌÁö ¼ýÀÚ¸¦ À§ÇØ °ÔÀÓÈ­¸é ºäÇ¥Æ®¸¦ ¹Þ¾ÆµÒ.
	g_DamageNumMng.m_matView = g_Neuz.m_camera.m_matView;
	g_DamageNumMng.m_matProj = g_WorldMng.Get()->m_matProj;
	pd3dDevice->GetViewport( &g_DamageNumMng.m_viewport );
#endif
	
	if( g_pPlayer->IsDie() )	// Á×¾úÀ»¶© Å¸°ÙÆÃÀ» ¸øÇÏµµ·Ï ÇÏÀÚ. ÀÌ°Í¶«¿¡ ÆÃ±â´õ¶ó.
		CObj::m_pObjHighlight = NULL;
	else
		HighlightObj( GetMousePoint() );

	CRect rect = GetClientRect();
	D3DXVECTOR3 vRayEnd;
	
	g_DamageNumMng.Render();
	if( g_WndMng.m_pWndTaskBar->m_nCurQueue >= 0 )
	{
		int nCount = 5 - g_WndMng.m_pWndTaskBar->m_nCurQueue % 5;
		g_DamageNumMng.m_textPackNum.Render( p2DRender, CPoint( rectClient.Width() - 20, rectClient.Height() - 20 ), nCount );
	}
	CHECK2( "Render WndWorld" );
	RenderArrow();

	RenderWantedArrow();

	m_pApp->m_pd3dDevice->SetRenderState( D3DRS_SRCBLEND,  D3DBLEND_SRCALPHA );
	m_pApp->m_pd3dDevice->SetRenderState( D3DRS_DESTBLEND, D3DBLEND_INVSRCALPHA );
	m_pApp->m_pd3dDevice->SetRenderState( D3DRS_LIGHTING, FALSE );
	m_pApp->m_pd3dDevice->SetRenderState( D3DRS_FOGENABLE, FALSE );

	// LIGHT / FOG°¡ ²¨Áø»óÅÂ¿¡¼­ µå·Î¿ì µÇ¾î¾ß ÇÑ´Ù,.
	// ºñÇàÁß »ç°æ¹Ý°æÀÌ³»¿¡ µé¾î¿À´Â ÇÃ·¹ÀÌ¾îµéÀº »ç°¢Å×µÎ¸®°¡ ÃÄÁø´Ù.
	{
		int	i, nSize = m_aFlyTarget.GetSize();
		CRect rect;
		CMover *pMover;
		OBJID idMover;
		
		for( i = 0; i < nSize; i ++ )
		{
			idMover = m_aFlyTarget.GetAt(i);
			pMover = prj.GetMover( idMover );
			if( IsValidObj(pMover) )
			{
				GetBoundRect( pMover, &rect );		// È­¸é»ó¿¡¼­ÀÇ ¹Ù¿îµå ·ºÆ®¸¦ ±¸ÇÔ.
				g_Neuz.m_2DRender.RenderRect( rect, D3DCOLOR_ARGB(0xff, 255, 32, 32) );
			}
		}
	}

	g_Flash.RenderFlash( p2DRender );

#if __VER >= 8 //__CSC_VER8_1 È­¸é Clear½Ã ¹öÇÁµµ ¾Èº¸ÀÌ°Ô ÇÔ.
	if(!g_WndMng.m_clearFlag)
		RenderBuff( p2DRender );
#else
	RenderBuff( p2DRender );
#endif //__CSC_VER8_1

#ifdef __INTERNALSERVER
	if( m_QuestTime.bFlag )
	{
		CD3DFont* pOldFont = g_Neuz.m_2DRender.GetFont();
		g_Neuz.m_2DRender.SetFont( CWndBase::m_Theme.m_pFontGuildCombatText );
		
		CTimeSpan ct( ((m_QuestTime.dwQuestTime - GetTickCount()) / 1000) );
		
		char szMsg[256] = { 0 };			
		
		sprintf( szMsg, "%s %.2d:%.2d:%.2d", m_szGuildCombatStr, ct.GetHours(), ct.GetMinutes(), ct.GetSeconds() );
		
		if( ct.GetHours() <=0 && ct.GetMinutes() <=0 && ct.GetSeconds() <=0 )
			m_QuestTime.bFlag = FALSE;
		
		int nX = m_rectWindow.Width() / 2;
		int nY = 110;
		
		CSize cSize = p2DRender->m_pFont->GetTextExtent( szMsg );
		nX -= (cSize.cx / 2);
		
		p2DRender->TextOut( nX, nY, szMsg, 0xffffffff, 0xff990099 );
		g_Neuz.m_2DRender.SetFont( pOldFont );		
	}
#endif //__INTERNALSERVER

	if( m_dwGuildCombatTime != 0xffffffff )
	{
		CD3DFont* pOldFont = g_Neuz.m_2DRender.GetFont();
		g_Neuz.m_2DRender.SetFont( CWndBase::m_Theme.m_pFontGuildCombatText );
		
		CTimeSpan ct( ((m_dwGuildCombatTime - GetTickCount()) / 1000) );

		char szMsg[256] = { 0 };			
		
#if __VER >= 11 // __GUILD_COMBAT_1TO1
		if(m_bGuildCombat1to1Wait)
		{
			CString strMsg, strSec;
			strSec.Format(prj.GetText(TID_GAME_GUILDCOMBAT_1TO1_WAITSEC), ct.GetSeconds());
			strMsg.Format("%s %s", m_szGuildCombatStr, strSec);				
			sprintf( szMsg, strMsg );
		}
		else
			sprintf( szMsg, "%s %.2d:%.2d:%.2d", m_szGuildCombatStr, ct.GetHours(), ct.GetMinutes(), ct.GetSeconds() );
#else //__GUILD_COMBAT_1TO1
		sprintf( szMsg, "%s %.2d:%.2d:%.2d", m_szGuildCombatStr, ct.GetHours(), ct.GetMinutes(), ct.GetSeconds() );
#endif //__GUILD_COMBAT_1TO1

		if( ct.GetHours() <=0 && ct.GetMinutes() <=0 && ct.GetSeconds() <=0 )
			m_dwGuildCombatTime = 0xffffffff;

		int nX = m_rectWindow.Width() / 2;
		int nY = 110;

		CSize cSize = p2DRender->m_pFont->GetTextExtent( szMsg );
		nX -= (cSize.cx / 2);
		
		p2DRender->TextOut( nX, nY, szMsg, 0xffffffff, 0xff990099 );
		g_Neuz.m_2DRender.SetFont( pOldFont );		
	}

#if __VER >= 11 // __GUILD_COMBAT_1TO1
	if( g_pPlayer && g_pPlayer->GetWorld() && g_GuildCombat1to1Mng.IsPossibleMover(g_pPlayer) )
	{
//		if(g_GuildCombat1to1Mng.m_nState == CGuildCombat1to1Mng::GC1TO1_ENTRANCE || g_GuildCombat1to1Mng.m_nState == CGuildCombat1to1Mng::GC1TO1_WAR)
		{
			DrawGuildCombat1to1Info(p2DRender);
			DrawGuildCombat1to1PlayerInfo(p2DRender);
			DrawGuildCombat1ot1GuildInfo(p2DRender);
		}
	}
#endif //__GUILD_COMBAT_1TO1

#if __VER >= 12 // __SECRET_ROOM
	DWORD dwSecretTime = CSecretRoomMng::GetInstance()->m_dwRemainTime;

	if( dwSecretTime != 0 )
	{
		CD3DFont* pOldFont = g_Neuz.m_2DRender.GetFont();
		g_Neuz.m_2DRender.SetFont( CWndBase::m_Theme.m_pFontGuildCombatText );

		CTimeSpan ct( ((dwSecretTime - GetTickCount()) / 1000) );

		char szMsg[256] = { 0 };			

		sprintf( szMsg, "%s %.2d:%.2d:%.2d", m_szSecretRoomStr, ct.GetHours(), ct.GetMinutes(), ct.GetSeconds() );

		if( ct.GetHours() <=0 && ct.GetMinutes() <=0 && ct.GetSeconds() <=0 )
		{
			dwSecretTime = 0;
			CSecretRoomMng::GetInstance()->m_dwRemainTime = 0;
		}

		int nX = m_rectWindow.Width() / 2;
		int nY = 110;

		CSize cSize = p2DRender->m_pFont->GetTextExtent( szMsg );
		nX -= (cSize.cx / 2);

		p2DRender->TextOut( nX, nY, szMsg, 0xffffffff, 0xff990099 );
		g_Neuz.m_2DRender.SetFont( pOldFont );		
	}

	if( g_pPlayer && CSecretRoomMng::GetInstance()->m_nState >= SRCONT_WAR )
	{
		if( CSecretRoomMng::GetInstance()->IsInTheSecretRoom( g_pPlayer ) )
			DrawSecretRoomInfo(p2DRender);
	}
#endif //__SECRET_ROOM

	if( g_pPlayer && g_pPlayer->GetWorld() && g_pPlayer->GetWorld()->GetID() == WI_WORLD_GUILDWAR )
	{
		int		nGap  = 16;
		int		nRate = 0;
		CString strFormat;
		CPoint  cPoint = CPoint(GetClientRect().Width() - 150, 200);
		char szBuf[MAX_NAME] = {0,};		
		
		// ±æµå¼øÀ§ Ãâ·Â
		CRect crBoard;

		crBoard.left = cPoint.x - 10;
		crBoard.top  = cPoint.y - 10;
		crBoard.right = cPoint.x + 140;
		crBoard.bottom = crBoard.top + ((m_mmapGuildCombat_GuildPrecedence.size()+3) * 16);
		p2DRender->RenderFillRect( crBoard, D3DCOLOR_ARGB( 30, 0, 0, 0 ) );

		DWORD dwFontColor = 0xFF9ED3FF;
		int     nPoint;
		int     nOldPoint = 0xffffffff;
		CString str;		
		p2DRender->TextOut( cPoint.x+10, cPoint.y, prj.GetText(TID_GAME_GUILDCOMBAT_RATE), 0xFFEBAD18, 0xFF000000 );
		cPoint.y += ( nGap + (nGap / 2) );		
		for( multimap<int, CString>::reverse_iterator i = m_mmapGuildCombat_GuildPrecedence.rbegin(); i != m_mmapGuildCombat_GuildPrecedence.rend(); ++i )
		{
			nPoint  = i->first;
			str		= i->second;
			
			if( nOldPoint != nPoint )
				nRate++;

//			if( nPoint > 0 )
			{
				if( g_pPlayer->GetGuild() )
				{
					if( stricmp( str, g_pPlayer->GetGuild()->m_szGuild ) == 0 )
						dwFontColor = 0xFF9ED3FF;
					else
						dwFontColor = 0xFFFFFF99;
				}else
				{
					dwFontColor = 0xFFFFFF99;
				}
				

				memset( szBuf, 0, sizeof(CHAR)*MAX_NAME );

				GetStrCut( str, szBuf, 5 );
				
				if( 5 <= GetStrLen(str) )
				{
					strcat( szBuf, "..." );
				}
				else
				{
					strcpy( szBuf, str );
				}			

				if( nOldPoint != nPoint )
				{
					strFormat.Format( "%2d", nRate );
					p2DRender->TextOut( cPoint.x, cPoint.y,strFormat, dwFontColor, 0xFF000000 );
				}
				else
				{					
					strFormat = "  ";
					p2DRender->TextOut( cPoint.x, cPoint.y,strFormat, dwFontColor, 0xFF000000 );
				}

				strFormat.Format( "%s", szBuf );
				p2DRender->TextOut( cPoint.x+25, cPoint.y,strFormat, dwFontColor, 0xFF000000 );
				
				strFormat.Format( "%d", nPoint );
				p2DRender->TextOut( cPoint.x+110, cPoint.y,strFormat, dwFontColor, 0xFF000000 );
			
			}

			cPoint.y += nGap;
			nOldPoint = nPoint;
		}

		// °³ÀÎ¼øÀ§ Ãâ·Â
		dwFontColor = 0xFFFFFF99;
		nOldPoint = 0xffffffff;
		nRate = 0;
		cPoint.y += 50;

		crBoard.left = cPoint.x - 10;
		crBoard.top  = cPoint.y - 10;
		crBoard.right = cPoint.x + 140;
		crBoard.bottom = crBoard.top + ((m_mmapGuildCombat_PlayerPrecedence.size()+3) * 16);
		p2DRender->RenderFillRect( crBoard, D3DCOLOR_ARGB( 30, 0, 0, 0 ) );
		
		BOOL bPlayerRender = FALSE;
		int  nPlayerRate   = 0;
		int  nPlayerPoint  = 0;
		const int nMaxRender = 10;
		int nMaxIndex = 0;
		u_long uiPlayer;
		p2DRender->TextOut( cPoint.x+10, cPoint.y, prj.GetText(TID_GAME_GUILDCOMBAT_PERSON_RATE), 0xFFEBAD18, 0xFF000000 );
		cPoint.y += ( nGap + (nGap / 2) );
		for( multimap<int, u_long>::reverse_iterator j = m_mmapGuildCombat_PlayerPrecedence.rbegin(); j != m_mmapGuildCombat_PlayerPrecedence.rend(); ++j )
		{ 
			nPoint			= j->first;
			uiPlayer		= j->second;	

			
			if( nOldPoint != nPoint )
				nRate++;

			nMaxIndex++;		
			
			if( nMaxIndex > nMaxRender )
			{
				if( uiPlayer == g_pPlayer->m_idPlayer )
				{
					nPlayerPoint  = nPoint;
					nPlayerRate   = nRate;
					bPlayerRender = FALSE;
					break;
				}
				else
				{
					continue;
				}
			}
			else	
			if( uiPlayer == g_pPlayer->m_idPlayer )
			{
				bPlayerRender = TRUE;
			}				

//			if( nPoint > 0 )
			{
#if __VER >= 11 // __SYS_PLAYER_DATA
				str	= CPlayerDataCenter::GetInstance()->GetPlayerString( uiPlayer );
#else	// __SYS_PLAYER_DATA
				str = prj.GetPlayerString( uiPlayer );
				if( str.IsEmpty() )
					g_DPlay.SendQueryPlayerString( uiPlayer, QPS_GUILD_MEMBER );
#endif	// __SYS_PLAYER_DATA
				memset( szBuf, 0, sizeof(CHAR)*MAX_NAME );
				
				GetStrCut( str, szBuf, 5 );
				
				if( 5 <= GetStrLen(str) )
				{
					strcat( szBuf, "..." );
				}
				else
				{
					strcpy( szBuf, str );
				}			

				if( uiPlayer == g_pPlayer->m_idPlayer )
				{
					dwFontColor = 0xFF9ED3FF;
				}
				else
				{
					dwFontColor = 0xFFFFFF99;
				}
				
				if( nOldPoint != nPoint )
				{
					strFormat.Format( "%2d", nRate );
					p2DRender->TextOut( cPoint.x, cPoint.y,strFormat, dwFontColor, 0xFF000000 );
				}
				else
				{					
					strFormat = "  ";
					p2DRender->TextOut( cPoint.x, cPoint.y,strFormat, dwFontColor, 0xFF000000 );
				}
				
				strFormat.Format( "%s", szBuf );
				p2DRender->TextOut( cPoint.x+25, cPoint.y,strFormat, dwFontColor, 0xFF000000 );
				
				strFormat.Format( "%d", nPoint );
				p2DRender->TextOut( cPoint.x+110, cPoint.y,strFormat, dwFontColor, 0xFF000000 );
			}

			cPoint.y += nGap;
			nOldPoint = nPoint;			
		}

		if( m_mmapGuildCombat_PlayerPrecedence.size() && bPlayerRender == FALSE )
		{
			cPoint.y += nGap;

			str = g_pPlayer->GetName();
			memset( szBuf, 0, sizeof(CHAR)*MAX_NAME );
			
			GetStrCut( str, szBuf, 5 );
			
			if( 5 <= GetStrLen(str) )
			{
				strcat( szBuf, "..." );
			}
			else
			{
				strcpy( szBuf, str );
			}						

			dwFontColor = 0xFF9ED3FF;
			strFormat.Format( "%2d", nPlayerRate );
			p2DRender->TextOut( cPoint.x, cPoint.y,strFormat, dwFontColor, 0xFF000000 );
			strFormat.Format( "%s", szBuf );
			p2DRender->TextOut( cPoint.x+25, cPoint.y,strFormat, dwFontColor, 0xFF000000 );			
			strFormat.Format( "%d", nPlayerPoint );
			p2DRender->TextOut( cPoint.x+110, cPoint.y,strFormat, dwFontColor, 0xFF000000 );
		}
	}
		
	// ±æµå¿øµé ¸®½ºÆ® & ºÎÈ° Á¤º¸
	if( g_pPlayer && g_pPlayer->GetGuild() )
	{
		int nState = IsGCStatusPlayerWar(g_pPlayer->m_idPlayer);

		if( nState != -1 && nState != -2 )
		{	
			CString str;
			int   nRate = 0;
			int	  nGap  = 16;
			__GUILDRATE GuildRate;
			DWORD dwFontColor = 0xFFFFFF99;
			char szBuf[MAX_NAME] = {0,};
			
			CPoint cPoint;
			CRect  crBoard;

			cPoint.x = 10;
			cPoint.y = 150;

			crBoard.left = cPoint.x - 5;
			crBoard.top  = cPoint.y - 30;
			crBoard.right = cPoint.x + 130;
			
			crBoard.bottom = crBoard.top + ((m_vecGuildCombat_GuildStatus.size()+2) * 16);
			p2DRender->RenderFillRect( crBoard, D3DCOLOR_ARGB( 30, 0, 0, 0 ) );

			BOOL bJoinMessage = FALSE;
			BOOL bJoinReady = FALSE;
			BOOL bSpace     = FALSE;
			
			CString strFormat = g_pPlayer->GetGuild()->m_szGuild;
			p2DRender->TextOut( cPoint.x, cPoint.y-(nGap+5) ,strFormat, 0xFFEBAD18, 0xFF000000 );

			CRect   cRectHP;
			CMover* pObjMember = NULL;
			int		nLeftTemp = 0;

			for( int k = 0; k < (int)( m_vecGuildCombat_GuildStatus.size() ); k++ )
			{
				GuildRate = m_vecGuildCombat_GuildStatus[k];

				nRate++;

#if __VER >= 11 // __SYS_PLAYER_DATA
				str	= CPlayerDataCenter::GetInstance()->GetPlayerString( GuildRate.m_uidPlayer );
#else	// __SYS_PLAYER_DATA
				str = prj.GetPlayerString( GuildRate.m_uidPlayer );
#endif	// __SYS_PLAYER_DATA
				
				memset( szBuf, 0, sizeof(CHAR)*MAX_NAME );
				
				GetStrCut( str, szBuf, 5 );
				
				if( 5 <= GetStrLen(str) )
				{
					strcat( szBuf, "..." );
				}
				else
				{
					strcpy( szBuf, str );
				}			

				if( GuildRate.m_uidPlayer == g_pPlayer->m_idPlayer  )
				{
					dwFontColor = 0xFF9ED3FF;

					// ÁÖÀÎ°øÀÌ°í µé¾î°¥ Â÷·ÊÀÌ¸é¼­ ¶óÀÌÇÁ°¡ ³²¾Æ ÀÖÀ¸¸é ¸Þ¼¼Áö Ãâ·Â
					if( GuildRate.bJoinReady == TRUE && GuildRate.nLife > 0 )
						bJoinMessage = TRUE;
				}
				else
				{
					dwFontColor = 0xFFFFFF99;
				}
				
				// ´ÙÀ½Â÷·Ê¿¡ ÃâÀüÇÒ °æ¿ì¶ó¸é ¸Þ¼¼Áö¸¦ ¶ç¿öÁØ´Ù.
				if( GuildRate.bJoinReady && GuildRate.nLife > 0 )
				{
					cPoint.y += nGap;
					bJoinReady = TRUE;
				}
				
				// ºÎÈ°±âÈ¸°¡ ¾ø´Â »ç¶÷µéÀº ÀÌ¸§À» È¸»öÀ¸·Î Ç¥½ÃÇÑ´Ù.
				if( GuildRate.nLife <= 0 && bSpace == FALSE )
				{
					cPoint.y += nGap;
					bSpace = TRUE;
				}

				if( bJoinReady || bSpace )
				{
					if( bJoinReady )
					{
						dwFontColor = 0xFF00CB00;
						bJoinReady  = FALSE;
					}
					else
					if( bSpace )
					{
						dwFontColor = 0xFFCBCBCB;
					}
				}

				if( GetGCStatusDefender( GuildRate.m_uidPlayer ) == GuildRate.m_uidPlayer )
				{
					p2DRender->TextOut( cPoint.x - 6, cPoint.y, "D", dwFontColor, 0xFF000000 );
				}

				strFormat.Format( "%2d", nRate );
				p2DRender->TextOut( cPoint.x, cPoint.y,strFormat, dwFontColor, 0xFF000000 );
				
				strFormat.Format( "%s", szBuf );
				p2DRender->TextOut( cPoint.x+25, cPoint.y,strFormat, dwFontColor, 0xFF000000 );
				
				nLeftTemp = GuildRate.nLife-1;

				if( nLeftTemp < 0 )
					nLeftTemp = 0;
				
				strFormat.Format( "%d", nLeftTemp );
				p2DRender->TextOut( cPoint.x+110, cPoint.y,strFormat, dwFontColor, 0xFF000000 );

				// HP¹Ù¸¦ ±×¸°´Ù.
				pObjMember = prj.GetUserByID( GuildRate.m_uidPlayer );
				FLOAT fPersent	= ( IsValidObj( pObjMember ) ? (FLOAT)pObjMember->GetHitPoint() / (FLOAT)pObjMember->GetMaxHitPoint() : 0 );
				
				const FLOAT fFullWidth = 60;
				FLOAT fDrawHP = fFullWidth*fPersent;

				cRectHP.SetRect( cPoint.x+140, cPoint.y, (int)( cPoint.x+140+fFullWidth ), cPoint.y + 11 );
				p2DRender->RenderFillRect( cRectHP, D3DCOLOR_ARGB( 100, 0, 0, 0)  );

				cRectHP.DeflateRect( 1, 1, (int)( (fFullWidth-fDrawHP)+1 ), 1 );
				p2DRender->RenderFillRect( cRectHP, D3DCOLOR_ARGB( 100, 0, 255, 0)  );
				////////////////////////////////////
				
				cPoint.y += nGap;			
			}
			
			if( bJoinMessage && g_GuildCombatMng.m_nState == CGuildCombat::WAR_STATE )
			{
				CD3DFont* pOldFont = g_Neuz.m_2DRender.GetFont();
				g_Neuz.m_2DRender.SetFont( CWndBase::m_Theme.m_pFontGuildCombatText );				

				strFormat   = prj.GetText(TID_GAME_GUILDCOMBAT_JOIN_READY);
				int nCenter = p2DRender->m_pFont->GetTextExtent( strFormat ).cx / 2;
				int nY      = p2DRender->m_pFont->GetTextExtent( strFormat ).cy;
				p2DRender->TextOut( (g_Option.m_nResWidth / 2 ) - nCenter, (g_Option.m_nResHeight / 2 )-150, strFormat, 0xFFFFFF00, 0xFF000000 );
				
				strFormat = prj.GetText(TID_GAME_GUILDCOMBAT_JOIN_READY2);
				nCenter = p2DRender->m_pFont->GetTextExtent( strFormat ).cx / 2;
				p2DRender->TextOut( (g_Option.m_nResWidth / 2 ) - nCenter, ((g_Option.m_nResHeight / 2 )-148)+nY, strFormat, 0xFFFFFF00, 0xFF000000 );

				g_Neuz.m_2DRender.SetFont( pOldFont );		
			}
		}
	}

	
	{
		char szMsgGuild[128] = { 0 };			
		char szMsg[128] = {0,};
		int nX = 20;
		int nY = (m_rectWindow.Height()/2) - 80;
		CSize cSize = p2DRender->m_pFont->GetTextExtent( m_szGuildCombatStr );
				
		CRect crect;

		int nCount = 0;
		for( vector<__GuildCombatJoin>::iterator  itv = m_vGuildCombatSort.begin() ; itv != m_vGuildCombatSort.end() ; ++itv )
		{
			if( 9 < nCount )
				break;

#ifdef __S_BUG_GC
			BOOL bFind = FALSE;
			__GuildCombatJoin GuildCombatJoin;
			for( int gci = 0 ; gci < (int)( m_vecGuildCombatJoin.size() ) ; ++gci )
			{
				if( ((__GuildCombatJoin)*itv).uidGuild == m_vecGuildCombatJoin[gci].uidGuild )
				{
					bFind = TRUE;
					GuildCombatJoin = m_vecGuildCombatJoin[gci];
					break;
				}
			}

			if( bFind )
			{
				if( g_GuildCombatMng.m_nState == CGuildCombat::WAR_STATE )
				{
					if( GuildCombatJoin.nJoinSize == 0 )
						continue;
				}

				nY += (cSize.cy+10);

				char szBuf[MAX_NAME] = {0,};

				GetStrCut( GuildCombatJoin.szJoinGuildName, szBuf, 8 );
				
				if( 8 <= GetStrLen(GuildCombatJoin.szJoinGuildName) )
				{
					strcat( szBuf, "..." );
				}
				else
				{
					strcpy( szBuf, GuildCombatJoin.szJoinGuildName );
				}
				
				sprintf( szMsgGuild, "%s", szBuf );
				sprintf( szMsg, "%.2d/%.2d", GuildCombatJoin.nJoinSize, GuildCombatJoin.nJoinSize + GuildCombatJoin.nOutSize );

				crect = CRect(nX-10, nY-5, nX+160, nY+18);
				p2DRender->RenderFillRect(crect, D3DCOLOR_ARGB( 30, 0, 0, 200 ) );

				if( nCount < 1 )
				{
					p2DRender->TextOut( nX, nY, szMsgGuild, 0xFFFF0000, 0xFF000000 );
					p2DRender->TextOut( nX + 120, nY, szMsg, 0xFFFF0000, 0xFF000000 );
				}
				else if( nCount < 3 )
				{
					p2DRender->TextOut( nX, nY, szMsgGuild, 0xFF26F4F6, 0xFF000000 );
					p2DRender->TextOut( nX + 120, nY, szMsg, 0xFF26F4F6, 0xFF000000 );
				}
				else
				{
					p2DRender->TextOut( nX, nY, szMsgGuild, 0xFFFFFFFF, 0xFF000000 );
					p2DRender->TextOut( nX + 120, nY, szMsg, 0xFFFFFFFF, 0xFF000000 );
				}

				++nCount;
			}
#else // __S_BUG_GC
			map< u_long, __GuildCombatJoin >::iterator itw = m_GuildCombatJoin.find( ((__GuildCombatJoin)*itv).uidGuild );
			if( itw != m_GuildCombatJoin.end() )
			{
				__GuildCombatJoin GuildCombatJoin = itw->second;
				

				if( g_GuildCombatMng.m_nState == CGuildCombat::WAR_STATE )
				{
					if( GuildCombatJoin.nJoinSize == 0 )
						continue;
				}

				nY += (cSize.cy+10);

				char szBuf[MAX_NAME] = {0,};

				GetStrCut( GuildCombatJoin.szJoinGuildName, szBuf, 8 );
				
				if( 8 <= GetStrLen(GuildCombatJoin.szJoinGuildName) )
				{
					strcat( szBuf, "..." );
				}
				else
				{
					strcpy( szBuf, GuildCombatJoin.szJoinGuildName );
				}
				
				sprintf( szMsgGuild, "%s", szBuf );
				sprintf( szMsg, "%.2d/%.2d", GuildCombatJoin.nJoinSize, GuildCombatJoin.nJoinSize + GuildCombatJoin.nOutSize );

				crect = CRect(nX-10, nY-5, nX+160, nY+18);
				p2DRender->RenderFillRect(crect, D3DCOLOR_ARGB( 30, 0, 0, 200 ) );

				if( nCount < 1 )
				{
					p2DRender->TextOut( nX, nY, szMsgGuild, 0xFFFF0000, 0xFF000000 );
					p2DRender->TextOut( nX + 120, nY, szMsg, 0xFFFF0000, 0xFF000000 );
				}
				else if( nCount < 3 )
				{
					p2DRender->TextOut( nX, nY, szMsgGuild, 0xFF26F4F6, 0xFF000000 );
					p2DRender->TextOut( nX + 120, nY, szMsg, 0xFF26F4F6, 0xFF000000 );
				}
				else
				{
					p2DRender->TextOut( nX, nY, szMsgGuild, 0xFFFFFFFF, 0xFF000000 );
					p2DRender->TextOut( nX + 120, nY, szMsg, 0xFFFFFFFF, 0xFF000000 );
				}

				++nCount;
			}
#endif // __S_BUG_GC
		}
	}

#ifdef __CLIENT
#ifdef _DEBUG
	if( m_IsMailTexRender )
	{
		p2DRender->TextOut( 10, 300, "Mail Receive!!!", 0xFF26F4F6, 0xFF000000 );		
	}	
#endif //_DEBUG
#endif //__CLIENT

	return TRUE;
}

#if __VER >= 12 // __SECRET_ROOM
bool prKCountAsce(__SRGUILDINFO guild1, __SRGUILDINFO guild2)
{
	bool rtn_val = false;

	if(guild1.nWarState > guild2.nWarState)
		rtn_val = true;
	else if(guild1.nWarState == guild2.nWarState)
	{
		if(guild1.nKillCount > guild2.nKillCount)
			rtn_val = true;
	}
	
	return rtn_val;
}

void CWndWorld::DrawSecretRoomGuildInfo(C2DRender *p2DRender, BOOL bIsMyGuild, int nRank, __SRGUILDINFO stGuildInfo, CPoint ptRank, CPoint ptLogo, 
										CPoint ptGName, CPoint ptHypoon, CPoint ptState, float fLogoScaleX, float fLogoScaleY, CRect rectBg)
{
	CString strFormat;
	DWORD dwColor = 0xFFFFFFFF;
	// Draw Rank
	strFormat.Format("%d.", nRank+1);
	p2DRender->TextOut( ptRank.x, ptRank.y, strFormat, 0xFFFFFFFF );

	// Draw Logo
	if(g_GuildMng.GetGuild(stGuildInfo.dwGuildId)->m_dwLogo > 0)
		this->m_pTextureLogo[g_GuildMng.GetGuild(stGuildInfo.dwGuildId)->m_dwLogo-1].RenderScal( &g_Neuz.m_2DRender, ptLogo, 255, fLogoScaleX, fLogoScaleY );

	// Draw Guild Name
	strFormat = g_GuildMng.GetGuild(stGuildInfo.dwGuildId)->m_szGuild;
	if( strFormat.GetLength() > 14 )
	{
		int	nReduceCount = 0;

		for( nReduceCount=0; nReduceCount<14; )
		{
			if( IsDBCSLeadByte( strFormat[ nReduceCount ] ) )
				nReduceCount+=2;
			else
				nReduceCount++;
		}
		strFormat = strFormat.Left( nReduceCount );
		strFormat += "...";
	}
	p2DRender->TextOut( ptGName.x, ptGName.y, strFormat, 0xFFFEBB1B );

	// Draw Hypoon
	if(stGuildInfo.nWarState == MONSTER_MIDBOSS || stGuildInfo.nWarState == MONSTER_BOSS)
		p2DRender->TextOut( ptHypoon.x - 3, ptHypoon.y, "vs", 0xFFFFFFFF );
	else
		p2DRender->TextOut( ptHypoon.x, ptHypoon.y, "-", 0xFFFFFFFF );

	// Draw State
	int nMax = CSecretRoomMng::GetInstance()->m_mapMonsterNum.find(stGuildInfo.nWarState)->second;
	
	switch( stGuildInfo.nWarState )
	{
		case MONSTER_WIN:
			DrawOutLineLamp(p2DRender, rectBg, 0x00FFFF00, 0xBEFFFF00, stGuildInfo.nWarState, nRank, bIsMyGuild);
			strFormat.Format("%s", prj.GetText(TID_GAME_SECRETROOM_WIN));
			dwColor = 0xFFFFFF00;
			p2DRender->TextOut( ptState.x, ptState.y, strFormat, dwColor );
			break;
		case MONSTER_FAILED:
			strFormat.Format("%s", prj.GetText(TID_GAME_SECRETROOM_LOSS));
			dwColor = 0xFFFF0000;
			p2DRender->TextOut( ptState.x, ptState.y, strFormat, dwColor );
			break;
		case MONSTER_NORMAL:
			{
				if(bIsMyGuild)
				{
					DrawMyGuildKillCount(p2DRender, stGuildInfo, ptState, nMax);
					DrawOutLineFlash(p2DRender, rectBg, 0x00FFFFFF, 0xBEFFFFFF);
				}
				else
				{
					strFormat.Format("%03d", stGuildInfo.nKillCount);

					p2DRender->TextOut( ptState.x, ptState.y, strFormat, dwColor );

					ptState.x += 21;
					p2DRender->TextOut( ptState.x , ptState.y, "/", 0xFFC2D1FF );

					strFormat.Format("%03d", nMax);
					ptState.x += 7;
					p2DRender->TextOut( ptState.x, ptState.y, strFormat, dwColor );
				}
			}
			break;
		case MONSTER_MIDBOSS:
			DrawOutLineLamp(p2DRender, rectBg, 0x008BE3E2, 0xBE8BE3E2, stGuildInfo.nWarState, nRank, bIsMyGuild);
			strFormat.Format("%s", prj.GetText(TID_GAME_SECRETROOM_MID_BOSS));
			dwColor = 0xFF8BE3E2;
			p2DRender->TextOut( ptState.x, ptState.y, strFormat, dwColor );
			break;
		case MONSTER_BOSS:
			DrawOutLineLamp(p2DRender, rectBg, 0x00F67608, 0xBEF67608, stGuildInfo.nWarState, nRank, bIsMyGuild);
			strFormat.Format("%s", prj.GetText(TID_GAME_SECRETROOM_FIN_BOSS));
			dwColor = 0xFFF67608;
			p2DRender->TextOut( ptState.x, ptState.y, strFormat, dwColor );
			break;
	}
}

void CWndWorld::DrawMyGuildKillCount(C2DRender *p2DRender, __SRGUILDINFO stGuildInfo, CPoint ptState, int nMax)
{
	CString strFormat;
	int i;
	int nCipher = 0;
	char strTempKillCount[MAX_KILLCOUNT_CIPHERS+1];
	char strMyGuildKillCount[MAX_KILLCOUNT_CIPHERS+1];
	DWORD dwColor = 0xFFFFFFFF;

	sprintf(strTempKillCount, "%03d", stGuildInfo.nKillCount);

	for(i=0; i<MAX_KILLCOUNT_CIPHERS; i++)
	{
		strMyGuildKillCount[i] = m_stKillCountCiphers[i].szMyGuildKillCount;
		if(strTempKillCount[i] > '0' && nCipher == 0)
			nCipher = MAX_KILLCOUNT_CIPHERS - i;
	}
	
	strMyGuildKillCount[MAX_KILLCOUNT_CIPHERS] = NULL;
	int nMyGuildKillCount = atoi(strMyGuildKillCount);

	if(nMyGuildKillCount != stGuildInfo.nKillCount)
		m_bFlashBackground = TRUE;

	for(i=0; i<MAX_KILLCOUNT_CIPHERS; i++)
	{
		if(nMyGuildKillCount != stGuildInfo.nKillCount)
		{
			if(MAX_KILLCOUNT_CIPHERS - i <= nCipher)
			{
				m_stKillCountCiphers[i].bDrawMyGuildKillCount = FALSE;
				m_stKillCountCiphers[i].fScaleX = 2.5f;
				m_stKillCountCiphers[i].fScaleY = 2.5f;
			}

			m_stKillCountCiphers[i].szMyGuildKillCount = strTempKillCount[i];
		}

		m_stKillCountCiphers[i].ptPos = ptState;
		
		if(m_stKillCountCiphers[i].bDrawMyGuildKillCount)
		{
			strFormat.Format("%c", m_stKillCountCiphers[i].szMyGuildKillCount);
			p2DRender->TextOut( ptState.x, ptState.y, strFormat, dwColor );
		}

		ptState.x += 9;
	}

	p2DRender->TextOut( ptState.x, ptState.y, "/", 0xFFC2D1FF );

	ptState.x += 7;
	strFormat.Format("%03d", nMax);
	p2DRender->TextOut( ptState.x, ptState.y, strFormat, dwColor );

	// Kill Count Animation
	for(i=0; i<MAX_KILLCOUNT_CIPHERS; i++)
	{
		if(m_stKillCountCiphers[i].bDrawMyGuildKillCount == FALSE)
		{
			m_stKillCountCiphers[i].fScaleX -= 0.15f;
			m_stKillCountCiphers[i].fScaleY -= 0.15f;

			if(m_stKillCountCiphers[i].fScaleX <= 1.0f && m_stKillCountCiphers[i].fScaleY <= 1.0f)
			{
				m_stKillCountCiphers[i].fScaleX = 1.0f;
				m_stKillCountCiphers[i].fScaleY = 1.0f;
				m_stKillCountCiphers[i].bDrawMyGuildKillCount = TRUE;					
			}
			
			strFormat.Format("%c", m_stKillCountCiphers[i].szMyGuildKillCount);
			int nPosx = (int)( m_stKillCountCiphers[i].ptPos.x - (6*(m_stKillCountCiphers[i].fScaleX - 1.0f)) );
			int nPosy = (int)( m_stKillCountCiphers[i].ptPos.y - (8*(m_stKillCountCiphers[i].fScaleY - 1.0f)) );
			dwColor = D3DCOLOR_ARGB((m_stKillCountCiphers[i].nAlpha -= 10), 255, 255, 255);

			p2DRender->TextOut(nPosx, nPosy, m_stKillCountCiphers[i].fScaleX, 
				m_stKillCountCiphers[i].fScaleY, strFormat, dwColor);
		}
	}
}

void CWndWorld::DrawOutLineLamp(C2DRender *p2DRender, CRect rectBg, DWORD dwColorstart, DWORD dwColorend, int nState, int nRank, BOOL bIsMyGuild)
{
	CPoint Point = CPoint( rectBg.TopLeft().x, rectBg.TopLeft().y );
	LONG thick;
	float fVar = 0.01f;

	if(bIsMyGuild)
		thick = 4;
	else
		thick = 2;

	if(nState == MONSTER_BOSS || nState == MONSTER_MIDBOSS)
		fVar = 0.04f;
	else if(nState == MONSTER_WIN)
		fVar = 0.01f;

	D3DXCOLOR dwColorDest2 = dwColorstart;
	D3DXCOLOR dwColor = dwColorend;
	D3DXCOLOR dwColor1 = D3DCOLOR_ARGB( 0, 255, 255, 255 );
	D3DXCOLOR dwColor2 = D3DCOLOR_ARGB( 0, 255, 255, 255 );

	static BOOL  bReverse[8] = {FALSE, FALSE, FALSE, FALSE, FALSE, FALSE, FALSE, FALSE};
	static FLOAT fLerp[8] = {0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f};

	if( bReverse[nRank] )
		fLerp[nRank] -= fVar;
	else
		fLerp[nRank] += fVar;

	if( fLerp[nRank] > 1.0f )
	{
		bReverse[nRank] = TRUE;
		fLerp[nRank] = 1.0f;
	}
	else if( fLerp[nRank] < 0.0f )
	{
		bReverse[nRank] = FALSE;
		fLerp[nRank] = 0.0f;
	}
	
	D3DXColorLerp( &dwColor2, &dwColor, &dwColorDest2, fLerp[nRank]);
	
	CRect Rect = CRect( 0, 0, rectBg.right - rectBg.left, rectBg.bottom - rectBg.top );
	
	p2DRender->RenderFillRect( CRect( (Point.x+Rect.left)-thick-1, Point.y+Rect.top-(thick/2), (Point.x+Rect.left), Point.y+Rect.bottom+(thick/2) ),
		dwColor1, dwColor2, dwColor1, dwColor2 );
	
	p2DRender->RenderFillRect( CRect( (Point.x+Rect.left), (Point.y+Rect.top)-thick-1, (Point.x+Rect.right), Point.y+Rect.top ),
		dwColor1, dwColor1, dwColor2, dwColor2 );
	
	p2DRender->RenderFillRect( CRect( (Point.x+Rect.right), Point.y+Rect.top-(thick/2), (Point.x+Rect.right)+thick, Point.y+Rect.bottom+(thick/2) ),
		dwColor2, dwColor1, dwColor2, dwColor1 );
	
	p2DRender->RenderFillRect( CRect( (Point.x+Rect.left), (Point.y+Rect.bottom), (Point.x+Rect.right), (Point.y+Rect.bottom)+thick ),
		dwColor2, dwColor2, dwColor1, dwColor1 );
}

void CWndWorld::DrawOutLineFlash(C2DRender *p2DRender, CRect rectBg, DWORD dwColorstart, DWORD dwColorend)
{
	if(m_bFlashBackground)
	{
		CPoint Point = CPoint( rectBg.TopLeft().x, rectBg.TopLeft().y );
		LONG thick = 6;

		D3DXCOLOR dwColorDest2 = dwColorstart;
		D3DXCOLOR dwColor = dwColorend;
		D3DXCOLOR dwColor1 = D3DCOLOR_ARGB( 0, 255, 255, 255 );
		D3DXCOLOR dwColor2 = D3DCOLOR_ARGB( 0, 255, 255, 255 );

		static BOOL  bReverse = FALSE;
		static FLOAT fLerp = 0.0f;

		if( bReverse )
			fLerp -= 0.15f;
		else
			fLerp += 0.15f;

		if( fLerp > 1.0f )
		{
			bReverse = TRUE;
			fLerp = 1.0f;
			m_bFlashBackground = FALSE;
		}
		else if( fLerp < 0.0f )
		{
			bReverse = FALSE;
			fLerp = 0.0f;
		}
		
		D3DXColorLerp( &dwColor2, &dwColor, &dwColorDest2, fLerp);
		
		CRect Rect = CRect( 0, 0, rectBg.right - rectBg.left, rectBg.bottom - rectBg.top );
		
		p2DRender->RenderFillRect( CRect( (Point.x+Rect.left)-thick, Point.y+Rect.top-(thick/2), (Point.x+Rect.left), Point.y+Rect.bottom+(thick/2) ),
			dwColor1, dwColor2, dwColor1, dwColor2 );
		
		p2DRender->RenderFillRect( CRect( (Point.x+Rect.left), (Point.y+Rect.top)-thick, (Point.x+Rect.right), Point.y+Rect.top ),
			dwColor1, dwColor1, dwColor2, dwColor2 );
		
		p2DRender->RenderFillRect( CRect( (Point.x+Rect.right), Point.y+Rect.top-(thick/2), (Point.x+Rect.right)+thick, Point.y+Rect.bottom+(thick/2) ),
			dwColor2, dwColor1, dwColor2, dwColor1 );
		
		p2DRender->RenderFillRect( CRect( (Point.x+Rect.left), (Point.y+Rect.bottom), (Point.x+Rect.right), (Point.y+Rect.bottom)+thick ),
			dwColor2, dwColor2, dwColor1, dwColor1 );
	}
}

void CWndWorld::DrawSecretRoomInfo(C2DRender *p2DRender)
{
#ifdef __CLIENT
	CPoint cPoint;
	CRect crBoard, crMyGuildBoard;
	DWORD dwBgColor;

	// Background Board Setting
	crBoard.left = 20;
	crBoard.top  = 120;
	crBoard.right = crBoard.left + 270;
	crBoard.bottom = crBoard.top + 20;

	crMyGuildBoard.left = 10;
	crMyGuildBoard.top  = 120;
	crMyGuildBoard.right = crMyGuildBoard.left + 305;
	crMyGuildBoard.bottom = crMyGuildBoard.top;

	if( g_pPlayer && g_pPlayer->GetGuild() )
	{
		CString strFormat;
		__SRGUILDINFO stGuildInfo;
		CSecretRoomContinent* pSRCont = CSecretRoomMng::GetInstance()->m_pSRCont;
		
		CD3DFont* pOldFont = p2DRender->GetFont();

		if(pSRCont)
		{
			int size = pSRCont->m_vecSecretRoomTender.size();
			
			// Set Guild List & Sort by KillCount
			m_vecGuildList.clear();
			for(int i=0; i<size; i++)
			{
				stGuildInfo.dwGuildId = pSRCont->m_vecSecretRoomTender[i].dwGuildId;
				stGuildInfo.nWarState = pSRCont->m_vecSecretRoomTender[i].nWarState;
				stGuildInfo.nKillCount = pSRCont->m_vecSecretRoomTender[i].nKillCount;

				m_vecGuildList.push_back(stGuildInfo);
			}

			std::sort(m_vecGuildList.begin(), m_vecGuildList.end(), prKCountAsce);

			vector<__SRGUILDINFO>::iterator iter = m_vecGuildList.begin();

			for(int j=0; j<(int)( m_vecGuildList.size() ); j++)
			{
				if(iter != m_vecGuildList.end())
				{
					stGuildInfo = (*iter);
					// Darw Background

					if(g_GuildMng.GetGuild(stGuildInfo.dwGuildId) == NULL)
					{
						iter++;
						continue;
					}

					if(stGuildInfo.dwGuildId == g_pPlayer->GetGuild()->m_idGuild)
					{
						if(stGuildInfo.nWarState == MONSTER_FAILED)
							dwBgColor = D3DCOLOR_ARGB( 150, 255, 0, 0 );
						else
							dwBgColor = D3DCOLOR_ARGB( 100, 0, 100, 255 );

						p2DRender->SetFont( CWndBase::m_Theme.m_pFontSRMyGiuld );

						crMyGuildBoard.top = crBoard.top + 18;
						crMyGuildBoard.bottom = crMyGuildBoard.top + 25;

						crBoard.top += 15;
						crBoard.bottom += 15;

						cPoint.x = crMyGuildBoard.left + 6;
						cPoint.y = crMyGuildBoard.top + 4;

						p2DRender->RenderFillRect( crMyGuildBoard, dwBgColor );

						DrawSecretRoomGuildInfo(p2DRender, TRUE, j, stGuildInfo, CPoint(cPoint.x, cPoint.y), CPoint(crBoard.left + 16, crMyGuildBoard.top), 
							CPoint(cPoint.x + 50, cPoint.y), CPoint(cPoint.x + 210, cPoint.y), CPoint(cPoint.x + 230, cPoint.y), 1.0f, 1.0f, crMyGuildBoard);
					}
					else
					{
						if(stGuildInfo.nWarState == MONSTER_FAILED)
							dwBgColor = D3DCOLOR_ARGB( 150, 255, 0, 0 );
						else
							dwBgColor = D3DCOLOR_ARGB( 100, 245, 204, 176 );

						p2DRender->SetFont( CWndBase::m_Theme.m_pFontSRGiuld );

						crBoard.top += 25;
						crBoard.bottom += 25;

						cPoint.x = crBoard.left + 4;
						cPoint.y = crBoard.top + 4;
						
						p2DRender->RenderFillRect( crBoard, dwBgColor );

						DrawSecretRoomGuildInfo(p2DRender, FALSE, j, stGuildInfo, CPoint(cPoint.x, cPoint.y), CPoint(crBoard.left + 18, crBoard.top), 
							CPoint(cPoint.x + 36, cPoint.y), CPoint(cPoint.x + 180, cPoint.y), CPoint(cPoint.x + 200, cPoint.y), 0.8f, 0.8f, crBoard);
					}

					iter++;
				}
				p2DRender->SetFont( pOldFont );
			}
		}
	}
#endif //__CLIENT
}

#endif //__SECRET_ROOM

#if __VER >= 11 // __GUILD_COMBAT_1TO1
void CWndWorld::DrawGuildCombat1to1Info(C2DRender *p2DRender)
{
#ifdef __CLIENT
#endif //__CLIENT
}

void CWndWorld::DrawGuildCombat1to1PlayerInfo(C2DRender *p2DRender)
{
#ifdef __CLIENT
	if( g_pPlayer && g_pPlayer->GetGuild() )
	{
		CPoint cPoint;
		CRect crBoard;
		int nGap = 18;
		int nRate = 0;
		__GC1TO1_PLAYER_INFO stPlayerInfo;
		CString strTemp, strResult;
		char szBuf[MAX_NAME] = {0,};

		// Draw Background
		cPoint.x = 16;
		cPoint.y = 150;

		crBoard.left = cPoint.x - 5;
		crBoard.top  = cPoint.y - 30;

		switch( ::GetLanguage() )
		{
			case LANG_KOR:
			case LANG_TWN:
				crBoard.right = cPoint.x + 155;
				break;
			case LANG_FRE:
				crBoard.right = cPoint.x + 185;
				break;
#ifdef __NO_SUB_LANG
			case LANG_USA:
#else // __NO_SUB_LANG
			case LANG_ENG:
#endif // __NO_SUB_LANG
			case LANG_VTN:
				crBoard.right = cPoint.x + 195;
				break;
			case LANG_GER:
				crBoard.right = cPoint.x + 210;
				break;
			case LANG_JAP:
				crBoard.right = cPoint.x + 175;
				break;
			default:
				crBoard.right = cPoint.x + 200;
				break;
		}
		//crBoard.right = cPoint.x + 155;
		
		crBoard.bottom = crBoard.top + ((g_GuildCombat1to1Mng.m_vecGuildCombat1to1_Players.size()+2) * 18);
		p2DRender->RenderFillRect( crBoard, D3DCOLOR_ARGB( 60, 192, 217, 217 ) );

		// Draw Guild Name
		CString strFormat = g_pPlayer->GetGuild()->m_szGuild;
		if( strFormat.GetLength() > 16 ) 
		{
			int	nReduceCount = 0;

			for( nReduceCount=0; nReduceCount<16; )
			{
				if( IsDBCSLeadByte( strFormat[ nReduceCount ] ) )
					nReduceCount+=2;
				else
					nReduceCount++;
			}
			strFormat = strFormat.Left( nReduceCount );
			strFormat += "...";
		}
		p2DRender->TextOut( cPoint.x, cPoint.y-(nGap+5) ,strFormat, 0xFFEBAD18, 0xFF000000 );

		// Draw Player Info
		DWORD dwStatusColor, dwNameColor;

		for( int i=0; i < (int)( g_GuildCombat1to1Mng.m_vecGuildCombat1to1_Players.size() ); i++ )
		{
			dwNameColor = D3DCOLOR_ARGB( 255, 255, 255, 99 );
			stPlayerInfo = g_GuildCombat1to1Mng.m_vecGuildCombat1to1_Players[i];
			
			nRate++;
#if __VER >= 11 // __SYS_PLAYER_DATA
			strTemp		= CPlayerDataCenter::GetInstance()->GetPlayerString( stPlayerInfo.m_uidPlayer );
#else	// __SYS_PLAYER_DATA
			strTemp = prj.GetPlayerString( stPlayerInfo.m_uidPlayer );
#endif	// __SYS_PLAYER_DATA

			if( strTemp.GetLength() > 10 ) 
			{
				int	nReduceCount = 0;

				for( nReduceCount=0; nReduceCount<10; )
				{
					if( IsDBCSLeadByte( strTemp[ nReduceCount ] ) )
						nReduceCount+=2;
					else
						nReduceCount++;
				}

				strTemp = strTemp.Left( nReduceCount );
				strTemp += "...";
			}
			strcpy( szBuf, strTemp );

			CGuildMember* pMember = g_pPlayer->GetGuild()->GetMember(stPlayerInfo.m_uidPlayer);
			if(pMember)
			{
				switch(stPlayerInfo.m_nState)
				{
					case CGuildCombat1to1Mng::GC1TO1_PLAYER_READY:
						strResult = prj.GetText(TID_GAME_GUILDCOMBAT_1TO1_READY);
						dwStatusColor = D3DCOLOR_ARGB( 255, 200, 145, 200 );
						break;
					case CGuildCombat1to1Mng::GC1TO1_PLAYER_WAR:
						strResult = prj.GetText(TID_GAME_GUILDCOMBAT_1TO1_WAR);
						dwStatusColor = D3DCOLOR_ARGB( 255, 255, 127, 0 );
						break;
					case CGuildCombat1to1Mng::GC1TO1_PLAYER_WIN:
						strResult = prj.GetText(TID_GAME_GUILDCOMBAT_1TO1_WIN);
						dwStatusColor = D3DCOLOR_ARGB( 255, 147, 112, 219 );
						break;
					case CGuildCombat1to1Mng::GC1TO1_PLAYER_LOSE:
						strResult = prj.GetText(TID_GAME_GUILDCOMBAT_1TO1_LOSE);
						dwStatusColor = D3DCOLOR_ARGB( 255, 255, 0, 0 );
						break;
					case CGuildCombat1to1Mng::GC1TO1_PLAYER_DRAW:
						strResult = prj.GetText(TID_GAME_GUILDCOMBAT_1TO1_DRAW);
						dwStatusColor = D3DCOLOR_ARGB( 255, 105, 219, 147 );
						break;
					default:
						strResult = "....";
						dwStatusColor = D3DCOLOR_ARGB( 255, 255, 255, 255 );
						break;
				}

				CMover* pPlayer = pMember->GetMover();
				if(!pPlayer || !g_GuildCombat1to1Mng.IsPossibleMover(pPlayer))
					dwNameColor = D3DCOLOR_ARGB( 255, 168, 168, 168 );

				strTemp.Format( "%2d.", nRate );
				p2DRender->TextOut( cPoint.x, cPoint.y, strTemp, D3DCOLOR_ARGB( 255, 112, 147, 219 ), 0xFF000000 );
					
				strTemp.Format( "%s", szBuf );
				p2DRender->TextOut( cPoint.x+25, cPoint.y, strTemp, dwNameColor, 0xFF000000 );
				
				p2DRender->TextOut( cPoint.x+120, cPoint.y, strResult, dwStatusColor, 0xFF000000 );

				cPoint.y += nGap;
			}
		}

	}
#endif //__CLIENT
}

void CWndWorld::DrawGuildCombat1ot1GuildInfo(C2DRender *p2DRender)
{
#ifdef __CLIENT
	// Draw Background
	CRect crBoard;
	CPoint cPoint = CPoint(GetClientRect().Width() - 150, 200);

	crBoard.left = cPoint.x - 10;
	crBoard.top  = cPoint.y - 10;
	crBoard.right = cPoint.x + 140;
	crBoard.bottom = crBoard.top + 100;
	p2DRender->RenderFillRect( crBoard, D3DCOLOR_ARGB( 60, 192, 217, 217 ) );

	// Draw Title
	p2DRender->TextOut( cPoint.x+22, cPoint.y, prj.GetText(TID_GAME_GUILDCOMBAT_1TO1_WINCOUNT), 0xFFADEAEA, 0xFF000000 );

	// Draw Guild Info
	CString strFormat;

	strFormat.Format("%s", g_pPlayer->GetGuild()->m_szGuild);
	
	if( strFormat.GetLength() > 16 ) 
	{
		int	nReduceCount = 0;

		for( nReduceCount=0; nReduceCount<16; )
		{
			if( IsDBCSLeadByte( strFormat[ nReduceCount ] ) )
				nReduceCount+=2;
			else
				nReduceCount++;
		}
		strFormat = strFormat.Left( nReduceCount );
		strFormat += "...";
	}

	p2DRender->TextOut( cPoint.x, cPoint.y+30 ,strFormat, 0xFFEBAD18, 0xFF000000 );
	strFormat.Format("%d", g_GuildCombat1to1Mng.m_nMyGuildCount);
	p2DRender->TextOut( cPoint.x+120, cPoint.y+30 ,strFormat, 0xFFF5CCB0, 0xFF000000 );

	if(g_GuildCombat1to1Mng.m_nGuildCombat1to1Guild != 0)
	{
		CGuild* pGuild = g_GuildMng.GetGuild( g_GuildCombat1to1Mng.m_nGuildCombat1to1Guild );
		if(pGuild)
		{
			strFormat.Format("%s", pGuild->m_szGuild);

			if( strFormat.GetLength() > 16 ) 
			{
				int	nReduceCount = 0;

				for( nReduceCount=0; nReduceCount<16; )
				{
					if( IsDBCSLeadByte( strFormat[ nReduceCount ] ) )
						nReduceCount+=2;
					else
						nReduceCount++;
				}
				strFormat = strFormat.Left( nReduceCount );
				strFormat += "...";
			}
			
			p2DRender->TextOut( cPoint.x, cPoint.y+60 ,strFormat, 0xFFEBAD18, 0xFF000000 );

			strFormat.Format("%d", g_GuildCombat1to1Mng.m_nVsGuildCount);
			p2DRender->TextOut( cPoint.x+120, cPoint.y+60 ,strFormat, 0xFFF5CCB0, 0xFF000000 );
		}
	}
#endif //__CLIENT
}
#endif //__GUILD_COMBAT_1TO1

void CWndWorld::RenderArrow()
{
	// Å¸°ÙÀÇ ¹æÇâÀ» °¡¸®Å°´Â È­»ìÇ¥¸¦ ±×¸°´Ù.
	CWorld* pWorld = g_WorldMng();
	if( !g_pPlayer || !pWorld ) 
		return; // ÇÃ·¹ÀÌ¾î°¡ ¾øÀ¸¸é ·»´õ ¾ÈÇÑ´Ù
	D3DXVECTOR3 vSrc = g_pPlayer->GetPos();
#if __VER >= 15 // __IMPROVE_QUEST_INTERFACE
	D3DXVECTOR3 vDest( 0.0F, 0.0F, 0.0F );
#else // __IMPROVE_QUEST_INTERFACE
	D3DXVECTOR3 vDest;
#endif // __IMPROVE_QUEST_INTERFACE
	LPDIRECT3DDEVICE9 pd3dDevice = m_pApp->m_pd3dDevice;

#if __VER >= 15 // __IMPROVE_QUEST_INTERFACE
	int nBlend = 255;
	if (m_vDestinationArrow == D3DXVECTOR3(-1.0F, 0.0F, -1.0F)
#ifndef __V16_GOALDATA_FIX
		|| g_pPlayer->GetWorld()->GetID() != WI_WORLD_MADRIGAL
#endif
		)
		nBlend = 0;
	else
	{
		vDest = m_vDestinationArrow;
		vDest.y = g_pPlayer->GetPos().y;
	}
#ifdef __V16_GOALDATA_FIX
	if (nBlend == 0)
		return;
#endif
#else // __IMPROVE_QUEST_INTERFACE
#if __VER >= 13 // __QUEST_HELPER
	int nBlend;
	if(m_bSetQuestNPCDest)
	{
		nBlend = 255;
		vDest = m_vQuestNPCDest;
	}
	else
	{
		nBlend = 80;
		if( m_stnv.dwWorldId == pWorld->GetID() )
			vDest = m_stnv.vPos;
		else if( pWorld->GetObjFocus() ) 
			vDest = ((CMover*)( pWorld->GetObjFocus() ) )->GetPos();
		else 
			return; // Å¸°Ù ¾ÈÀâÇô ÀÖ¾îµµ ´ç±Ù ·»´õ ¾ÈÇÑ´Ù.
	}
#else //__QUEST_HELPER
	if( m_stnv.dwWorldId == pWorld->GetID() )
		vDest = m_stnv.vPos;
	else if( pWorld->GetObjFocus() ) 
		vDest = ((CMover*)( pWorld->GetObjFocus() ) )->GetPos();
	else 
		return; // Å¸°Ù ¾ÈÀâÇô ÀÖ¾îµµ ´ç±Ù ·»´õ ¾ÈÇÑ´Ù.
#endif //__QUEST_HELPER
#endif // __IMPROVE_QUEST_INTERFACE

#ifdef __AIO_BULK_FIX_001
	if (nBlend == 0)
		return;
#endif
	pd3dDevice->SetRenderState( D3DRS_ALPHABLENDENABLE,   FALSE );
	pd3dDevice->SetRenderState( D3DRS_ALPHATESTENABLE, FALSE );
	pd3dDevice->SetRenderState( D3DRS_CULLMODE,   D3DCULL_NONE );
	
	pd3dDevice->SetTextureStageState( 0, D3DTSS_COLORARG1, D3DTA_TEXTURE);
	pd3dDevice->SetTextureStageState( 0, D3DTSS_COLORARG2, D3DTA_DIFFUSE);
	pd3dDevice->SetTextureStageState( 0, D3DTSS_COLOROP,   D3DTOP_SELECTARG1);
	pd3dDevice->SetTextureStageState( 0, D3DTSS_ALPHAOP,   D3DTOP_DISABLE );
	pd3dDevice->SetTextureStageState( 0, D3DTSS_ALPHAOP,   D3DTOP_SELECTARG1);
	pd3dDevice->SetTextureStageState( 1, D3DTSS_COLOROP,   D3DTOP_DISABLE);
	pd3dDevice->SetTextureStageState( 1, D3DTSS_ALPHAOP,   D3DTOP_DISABLE);
/*
	pd3dDevice->SetRenderState(D3DRS_SRCBLEND,D3DBLEND_ONE);
	pd3dDevice->SetRenderState(D3DRS_DESTBLEND,D3DBLEND_ONE);
*/	
	pd3dDevice->SetRenderState( D3DRS_SRCBLEND, D3DBLEND_SRCALPHA );
	pd3dDevice->SetRenderState( D3DRS_DESTBLEND, D3DBLEND_INVSRCALPHA );

	D3DXMATRIX matWorld;
	D3DXMatrixIdentity( &matWorld );

	// È­»ìÇ¥ÀÇ À§Ä¡, È¸Àü°ªÀ» °áÁ¤ÇÑ´Ù.
	D3DXMatrixLookAtLH( &matWorld, &vDest, &vSrc, &D3DXVECTOR3(0.0f,1.0f,0.0f) );
	D3DXMatrixInverse (&matWorld,NULL,&matWorld);

	matWorld._41 = g_pPlayer->GetPos().x; 
	matWorld._42 = g_pPlayer->GetPos().y + 2.0f; 
	matWorld._43 = g_pPlayer->GetPos().z;

	/*D3DXVECTOR3 vDir = vDest - vSrc;
	vDir.y = 0.0f;
	D3DXVec3Normalize( &vDir, &vDir );

	D3DXMATRIX matRot;
	static float fAngle = 0.0f;
	fAngle += 0.01f;
	D3DXMatrixRotationAxis( &matRot, &vDir, fAngle );
	D3DXMatrixMultiply( &matWorld, &matRot, &matWorld ); */

	pd3dDevice->SetRenderState( D3DRS_ZENABLE, TRUE );
	pd3dDevice->SetRenderState( D3DRS_ZWRITEENABLE, TRUE );

#if __VER >= 13 // __QUEST_HELPER
	m_meshArrow.SetBlendFactor( nBlend );
	m_meshArrow.Render( pd3dDevice, &matWorld );

	if( m_bSetQuestNPCDest )
		RenderArrow_Text( pd3dDevice, vDest, matWorld);		//gmpbisgun : refactoring 2009_10_20

#else //__QUEST_HELPER
	m_meshArrow.SetBlendFactor( 80 );
	m_meshArrow.Render( pd3dDevice, &matWorld );
#endif //__QUEST_HELPER
}

void CWndWorld::RenderArrow_Text( LPDIRECT3DDEVICE9 pd3dDevice, const D3DXVECTOR3& vDest, const D3DXMATRIX& matWorld  )
{
	// ¿ùµå ÁÂÇ¥¸¦ ½ºÅ©¸° ÁÂÇ¥·Î ÇÁ·ÎÁ§¼Ç ÇÑ´Ù.
	D3DXVECTOR3 vOut, vPos, vPosHeight;
	D3DVIEWPORT9 vp;
	const BOUND_BOX* pBB = m_meshArrow.GetBBVector();

	pd3dDevice->GetViewport( &vp );

	vPosHeight = pBB->m_vPos[0];
	vPosHeight.x = 0;
	vPosHeight.z = 0;

 	CWorld* pWorld	= g_WorldMng.Get();
 	if(pWorld)
 	{
 		D3DXVec3Project( &vOut, &vPosHeight, &vp, &pWorld->m_matProj, &pWorld->m_pCamera->m_matView, &matWorld);
 	}

	CPoint point;
	point.x = (LONG)( vOut.x );
	point.y = (LONG)( vOut.y );

	D3DXVECTOR3 vSrc = g_pPlayer->GetPos( );
	D3DXVECTOR3 vDist = vDest - vSrc;
	float fDistSq = D3DXVec3Length( &vDist );
	CString strTemp;
	int nMeter = (int)fDistSq;

	strTemp.Format("%dm", nMeter);
	if(nMeter < 1000)
		strTemp.Format("%dm", nMeter);
	else
	{
		int nKMeter = nMeter / 1000;
		strTemp.Format("%dKm", nKMeter);
	}
	
	int nCount = 0;
	do 
	{
		nMeter = nMeter / 10;
		nCount++;
	} while(nMeter > 0);

#ifdef __BS_PUTNAME_QUESTARROW
	strTemp = m_strDestName + CString( "(" ) + strTemp + CString( ")" );
#endif
	
	CD3DFont* pFont = g_WndMng.m_Theme.m_pFontWorld;
	if( pFont )
	{
		CSize size = pFont->GetTextExtent( strTemp );
		pFont->DrawText( (FLOAT)( point.x - size.cx * 0.5f ), (FLOAT)( point.y - 30 ), D3DCOLOR_XRGB( 50, 150, 200 ), strTemp );
	}
}

BOOL CWndWorld::OnSetCursor( CWndBase* pWndBase, UINT nHitTest, UINT message )
{
	DWORD dwCursor = 0xffffffff;
#ifdef __VRCAMERA
	if( m_bRButtonDown &&/* m_bCameraMode &&*/ g_WorldMng()->GetObjFocus() != CObj::m_pObjHighlight )
#else
	if( m_bMButtonDown )
#endif
	{
		dwCursor = CUR_CAMERA;
	}
	else
	if( CObj::m_pObjHighlight )
	{
		if( CObj::m_pObjHighlight->IsDelete() == FALSE )
		{
			if( CObj::m_pObjHighlight->GetType() == OT_MOVER )
			{
				CMover* pMover = (CMover*) CObj::m_pObjHighlight;
				if( pMover->IsPeaceful() )
				{
					if( pMover->IsPlayer() == FALSE )
					{
						dwCursor = CUR_NPC;
					}
				}
				else
					dwCursor = CUR_ATTACK;
			}
			else
			if( CObj::m_pObjHighlight->GetType() == OT_ITEM )
				dwCursor = CUR_GETITEM;
			else if( CObj::m_pObjHighlight->GetType() == OT_CTRL )
			{
				ObjProp* pObjProp = CObj::m_pObjHighlight->GetProp();

				if( pObjProp )
				{
					CtrlProp* pCtrlProp;
					pCtrlProp = prj.GetCtrlProp(pObjProp->dwID);

					if( pCtrlProp )
					{
						switch(pCtrlProp->dwCtrlKind1) 
						{
							case CK1_HOUSING:
								break;

#if __VER >= 15 // __GUILD_HOUSE
							case CK1_GUILD_HOUSE:
								dwCursor = CUR_CONTROL;
							break;
#endif 
							case CK1_CHEST:
							default:
								dwCursor = CUR_CONTROL;
								break;
						}
					}
				}
			}
			else
				dwCursor = CUR_NPC;
		}
	}
	else
	{
		if( ( CMover::GetActiveMover() && CMover::GetActiveMover()->m_vtInfo.VendorIsVendor() ) || g_WndMng.GetWndBase(APP_WEBBOX) || g_WndMng.GetWndBase(APP_WEBBOX2) || g_WndMng.GetWndVendorBase() )
			dwCursor = CUR_NO;

#ifdef __EVE_MINIGAME
		if( g_WndMng.GetWndBase(APP_MINIGAME_KAWIBAWIBO) || g_WndMng.GetWndBase(APP_MINIGAME_DICE) )
			dwCursor = CUR_NO;
#endif //__EVE_MINIGAME

#if __VER >= 13 // __RAINBOW_RACE
		if( g_WndMng.GetWndBase(APP_RR_MINIGAME_KAWIBAWIBO) || g_WndMng.GetWndBase(APP_RR_MINIGAME_DICE) || g_WndMng.GetWndBase(APP_RR_MINIGAME_ARITHMETIC) 
			|| g_WndMng.GetWndBase(APP_RR_MINIGAME_STOPWATCH) || g_WndMng.GetWndBase(APP_RR_MINIGAME_TYPING) || g_WndMng.GetWndBase(APP_RR_MINIGAME_CARD)
			|| g_WndMng.GetWndBase(APP_RR_MINIGAME_LADDER) )
			dwCursor = CUR_NO;
#endif //__RAINBOW_RACE

#if __VER >= 9 // __CSC_VER9_1
		if( g_WndMng.GetWndBase(APP_SMELT_JEWEL) )
			dwCursor = CUR_NO;
#endif //__CSC_VER9_1

#ifdef __S_SERVER_UNIFY
		if( g_WndMng.m_bAllAction == FALSE )
			dwCursor = CUR_NO;
#endif // __S_SERVER_UNIFY
		
	}
	if( dwCursor == 0xffffffff )
		CWndNeuz::OnSetCursor( pWndBase, nHitTest, message );
	else
		SetMouseCursor( dwCursor );
	return TRUE;
}
void CWndWorld::GetBoundRect( CObj* pObj, CRect* pRect )
{
	CWorld* pWorld	= g_WorldMng.Get();
	LPDIRECT3DDEVICE9 pd3dDevice = g_Neuz.m_pd3dDevice;
	CModel* pModel = pObj->m_pModel;
	D3DXVECTOR3 vMin, vMax, vPos;

	//¼ÒÈ¯¼ö¸¸ GetScrPos·Î À§Ä¡¸¦ ±¸ÇÑ´Ù.
	if(pObj->GetType() == OT_ITEM)
		vPos = pObj->GetPos();
	else
	{
		MoverProp* pMoverProp = ((CMover*)pObj)->GetProp();
		if( pMoverProp && ( pMoverProp->dwAI == AII_PET || pMoverProp->dwAI == AII_EGG ) )
			vPos = pObj->GetScrPos();
		else
			vPos = pObj->GetPos();
	}

	D3DVIEWPORT9 vp;
	pd3dDevice->GetViewport( &vp );
	
	vp.X = 0;
	vp.Y = 0;

	D3DXMATRIX matTrans;
	D3DXMATRIX matWorld;
	D3DXMatrixIdentity(&matWorld);
	D3DXMatrixTranslation( &matTrans, vPos.x, vPos.y , vPos.z);
	D3DXMatrixMultiply( &matWorld, &matWorld, &pObj->GetMatrixScale() );
	D3DXMatrixMultiply( &matWorld, &matWorld, &pObj->GetMatrixRotation() );
	D3DXMatrixMultiply( &matWorld, &matWorld, &matTrans );

	const BOUND_BOX* pBB = pModel->GetBBVector();
	D3DXVECTOR3 vOut[ 8 ];
	for( int i = 0; i < 8; i++ )
		D3DXVec3Project( &vOut[ i ], &pBB->m_vPos[ i ], &vp, &pWorld->m_matProj, &pWorld->m_pCamera->m_matView, &matWorld );	

	CRect rectClient = GetClientRect();
	//m_rectBound.SetRect( rectClient.right, rectClient.bottom, rectClient.left, rectClient.top );
	pRect->SetRect( 65535, 65535, -65535, -65535 );
	for( int i = 0; i < 8; i++ )
	{
		vPos = vOut[ i ];
		if( vPos.x < pRect->left )
			pRect->left = (LONG)( vPos.x );
		if( vPos.x > pRect->right )
			pRect->right = (LONG)( vPos.x );
		if( vPos.y < pRect->top )
			pRect->top = (LONG)( vPos.y );
		if( vPos.y > pRect->bottom )
			pRect->bottom = (LONG)( vPos.y );
	}
}

void CWndWorld::RenderSelectObj( C2DRender* p2DRender, CObj* pObj )
{
	CWorld* pWorld	= g_WorldMng.Get();	

#ifndef __AIO_BULK_FIX_001
#if __VER >= 11 // __CSC_VER11_2
	if (m_pRenderTargetObj)
		pObj = m_pRenderTargetObj;
#endif //__CSC_VER11_2
#endif 


	if (pObj && pObj->GetType() == OT_MOVER)
	{
		CMover* pMover = (CMover*)pObj;
		if (IsValidObj(pMover) && (pMover->IsPeaceful() == FALSE || pMover->IsPlayer()))
		{
			BOOL bSkip = FALSE;

			// ¿î¿µÀÚÀÌ°í º¯½ÅÁßÀÌ¸é HP¹Ù ¾È±×¸°´Ù.
			 if( pMover->IsAuthHigher( AUTH_GAMEMASTER ) == TRUE 
#ifdef __AIO_BULK_FIX_001
				|| pMover->HasBuff( BUFF_SKILL, SI_ACR_SUP_DARKILLUSION ) || pMover->IsMode( TRANSPARENT_MODE ) 
#endif
			   )
			{
				bSkip = TRUE;
				
				if( pMover->HasBuffByIk3(IK3_TEXT_DISGUISE) )
					bSkip = TRUE;
			}

			// ÀÚ½ÅÀÌ ¿î¿µÀÚ ÀÌ¸é ¸ðµÎ ±×¸°´Ù.
			if( g_pPlayer->IsAuthHigher( AUTH_GAMEMASTER ) == TRUE )
				bSkip = FALSE;
				
			if( bSkip == FALSE )
			{
#ifndef __FL_CUSTOM_HP_BAR_V2 // OLD 
				// °????? ??·?
				CRect rect;// = GetClientRect();
				//	pMover->m_nHitPoint = 50;
				int nWidthClient = 200;
				//100 : rect = hp : x
				int nWidth;

				CString strTemp;
				
				// HP
				//nWidth = nWidthClient * ((float)pMover->GetHitPoint() / pMover->GetMaxHitPoint());
				nWidth = (int)( (__int64)nWidthClient * (__int64)pMover->GetHitPoint() / (__int64)pMover->GetMaxHitPoint() );

				if (nWidth > nWidthClient)
					nWidth = nWidthClient;

				//if( m_nHPWidth != nWidth ) 
				{
					//m_nHPWidth = nWidth;
					int nPos = (GetClientRect().Width() - nWidthClient) / 2;
					//if( )
					rect = CRect(nPos, 30, nPos + nWidthClient, 0);
					CPoint point = rect.TopLeft();
					CRect rectTemp = rect;
					rectTemp.right = rectTemp.left + nWidth;

					ClientToScreen(rect);
					ClientToScreen(rectTemp);
					m_Theme.MakeGaugeVertex(p2DRender->m_pd3dDevice, &rect, D3DCOLOR_ARGB(200, 255, 255, 255), m_pVBGauge, &m_texGauEmptyNormal);
					m_Theme.RenderGauge(p2DRender->m_pd3dDevice, m_pVBGauge, &m_texGauEmptyNormal);
					m_Theme.MakeGaugeVertex(p2DRender->m_pd3dDevice, &rectTemp, D3DCOLOR_ARGB(128, 255, 15, 15), m_pVBGauge, &m_texGauEmptyNormal);
					m_Theme.RenderGauge(p2DRender->m_pd3dDevice, m_pVBGauge, &m_texGauEmptyNormal);

					//p2DRender->RenderTexture( CPoint( nPos-60, 7 ), &m_texTargetGauge );

					//int nPos = ( GetClientRect().Width() - nWidthClient ) / 2;

					CD3DFont* pOldFont = p2DRender->GetFont();
					p2DRender->SetFont(m_Theme.m_pFontWorld);
					TCHAR	szText[128];
					if (pMover->IsPlayer())
					{
						/*#if __VER >= 8 // __CSC_VER8_1
						// 8?? GM?? °????¦ ?¦????°? »??????? ·??§?» ???? ????
						if( g_pPlayer->IsAuthHigher( AUTH_GAMEMASTER ) == TRUE )
						#if __VER >= 10 // __LEGEND
						{
						if(pMover->IsMaster())
						sprintf( szText, prj.GetText( TID_GAME_SELECT_OBJECT_LEVEL_PLAYER_MASTER ), pMover->GetName(), pMover->GetLevel() );
						else if(pMover->IsHero())
						#if __VER >= 15 // __HERO129_VER15				// 15?? ????·? ·??§?®??
						sprintf( szText, prj.GetText( TID_GAME_SELECT_OBJECT_LEVEL_PLAYER_HERO ), pMover->GetName(), pMover->GetLevel() );
						#else	// 15?? ????·? ·??§?®??
						sprintf( szText, "%s <HERO>", pMover->GetName() );
						#endif	// 15?? ????·? ·??§?®??
						else
						sprintf( szText, prj.GetText( TID_GAME_SELECT_OBJECT_LEVEL_PLAYER ), pMover->GetName(), pMover->GetLevel() );
						}
						#else //__LEGEND
						sprintf( szText, "%s<Lv.%d>", pMover->GetName(), pMover->GetLevel() );
						#endif //__LEGEND
						#if __VER >= 11 // __CSC_VER11_1
						else
						sprintf( szText, "%s", pMover->GetName() );
						#else //__CSC_VER11_1
						else
							sprintf( szText, "%s<Lv.\?\?>", pMover->GetName() );
#endif //__CSC_VER11_1
#else*/
						// ??°??? ???????? 10·??§ ?????? ·??§?» ???? ????.
						if (g_pPlayer->IsAuthHigher(AUTH_GAMEMASTER) == TRUE || g_pPlayer->GetLevel() + 20 > pMover->GetLevel())
						{
#ifdef __3RD_LEGEND16
							if (pMover->IsHero() || pMover->IsLegendHero())
#else // __3RD_LEGEND16
							if (pMover->IsHero())
#endif // __3RD_LEGEND16
							{
								sprintf(szText, "%s <Lvl %d-H>", pMover->GetName(), pMover->GetLevel());
							}
						else if (pMover->IsMaster())
								sprintf(szText, "%s <Lvl %d-M>", pMover->GetName(), pMover->GetLevel());
						else
								sprintf(szText, "%s <Lvl %d>", pMover->GetName(), pMover->GetLevel());
						}
						else
							sprintf(szText, "%s <Lvl \?\?>", pMover->GetName());
//#endif //__CSC_VER8_1
					}
					else
					{
						BOOL bViewLevel = TRUE;
						if (::GetLanguage() == LANG_THA && pMover->GetIndex() == MI_MRPUMPKIN5)	// ??±??? °???	// ±«?? ????????????
							bViewLevel = FALSE;

						if (pMover->GetProp()->dwHideLevel == 1)
							bViewLevel = FALSE;

						if (bViewLevel)
							sprintf(szText, "%s <Lvl %d>", pMover->GetName(), pMover->GetLevel());
						else
							sprintf(szText, "%s", pMover->GetName());
					}
					if (pMover->IsPlayer())
					{
#if __VER >= 11 // __CSC_VER11_1
						// Áß¾Ó Á¤·Ä
						int n = 0;
						int ntextlen = strlen(szText);
						if (ntextlen <= 16)
							n = (16 - ntextlen) * 3;

						p2DRender->TextOut(point.x + 50 + n, point.y - 18, szText, COLOR_PLAYER);
#else //__CSC_VER11_1
						p2DRender->TextOut(point.x + 50, point.y - 18, szText, COLOR_PLAYER);
#endif //__CSC_VER11_1
					}
					else
					{
						DWORD dwC = COLOR_MONSTER;
						if (pMover->m_bActiveAttack)
						{
							dwC = 0xffff0000;
						}

						p2DRender->TextOut(point.x + 50, point.y - 18, szText, dwC);
					}

					int nLevelIntv;
					if (pMover->IsPlayer())
						nLevelIntv = pMover->GetLevel() - g_pPlayer->GetLevel();
					else
						nLevelIntv = pMover->GetProp()->dwLevel - g_pPlayer->GetLevel();
					// ??°??? ??·?????°? ???? °??? ·??§ ?­???? ???? 
					if (pMover->IsPlayer() == FALSE)
					{
						BOOL bAble = TRUE;
						if (::GetLanguage() == LANG_THA && pMover->GetIndex() == MI_MRPUMPKIN5)	// ??±??? °???	// ±«?? ????????????
							bAble = FALSE;		// ?­»??? ???? ????.

						if (bAble)
						{
							if (nLevelIntv > 0)	// ???????? 1??¶?µµ ?????? ????
							{
								if (nLevelIntv > 5)
									p2DRender->RenderTexture(CPoint(point.x + 30, point.y - 20), &m_texLvUp2);
								else
									p2DRender->RenderTexture(CPoint(point.x + 30, point.y - 20), &m_texLvUp);
							}
							else
								if (nLevelIntv < -1)	// ?·?????? 2??°? ??»? ???????? ????
								{
									if (nLevelIntv < -5)
										p2DRender->RenderTexture(CPoint(point.x + 30, point.y - 20), &m_texLvDn2);
									else
										p2DRender->RenderTexture(CPoint(point.x + 30, point.y - 20), &m_texLvDn);
								}
						}

						if (pMover->GetProp())
						{
							if (pMover->GetProp()->eElementType)
							{
								point.y -= 25;
								
								m_texAttrIcon.Render( p2DRender, point, pMover->GetProp()->eElementType-1, 255, 1.5f, 1.5f );

#ifdef __FL_WEAK_STRONG
								CRect rectEle;;
								rectEle = CRect(point.x, point.y, point.x + 20, point.y + 20);
								CPoint ptMouse = GetMousePoint();
								if (rectEle.PtInRect(ptMouse))
								{
									g_toolTip.PutToolTip(m_nIdWnd, "                           ", rectEle, ptMouse, 4); // ?!
									g_toolTip.SetElementTooltip(m_nIdWnd, pMover->GetProp()->eElementType - 1);
								}
#endif
							}
						}
					}
					// ¿î¿µÀÚ¶ó¸é ¼±ÅÃµÈ Ä³¸¯ÅÍÀÇ ÃÖ´ëHP¿Í ÇöÀç ³²Àº HP¸¦ Ç¥½ÃÇØÁØ´Ù.
					if( g_pPlayer->IsAuthHigher( AUTH_GAMEMASTER ) )
					{
						CString string;
						if (pMover->IsPlayer())
#if __VER >= 8 // __S8_PK
							string.Format(prj.GetText(TID_GAME_SELECT_OBJECT_INFORMATION_PLAYER), pMover->GetHitPoint(), pMover->GetMaxHitPoint(), pMover->GetGold(), (float)pMover->GetExpPercent() / 100.0f, pMover->GetExp1(), pMover->GetMaxExp1());
#else // __VER >= 8 // __S8_PK
							string.Format("HP(%d/%d),Gold(%d),Karma(%d)", pMover->GetHitPoint(), pMover->GetMaxHitPoint(), pMover->GetGold(), pMover->GetKarma());
#endif // __VER >= 8 // __S8_PK
						else
							string.Format(prj.GetText(TID_GAME_SELECT_OBJECT_INFORMATION_MONSTER), pMover->GetHitPoint(), pMover->GetMaxHitPoint());
						strTemp += string;
					}
					RenderMoverBuff(pMover, p2DRender);
					p2DRender->TextOut(rect.left, rect.top + 12, strTemp);
					p2DRender->SetFont(pOldFont);
				}
#else // __FL_CUSTOM_HP_BAR_V2
				CRect rect;
				int nWidthClient = 200;
				int nWidth;

				nWidth = (int)((__int64)nWidthClient * (__int64)pMover->GetHitPoint() / (__int64)pMover->GetMaxHitPoint());
				if (nWidth > nWidthClient)
					nWidth = nWidthClient;

				if (nWidthOld > nWidthClient || nWidthOld < 0)
					nWidthOld = nWidthOld > nWidthClient ? nWidthClient : 0;

				if (nWidthOld < nWidth)
				{
					int nWidthMinusOld = nWidth - nWidthOld;
					nWidthMinusOld = nWidthMinusOld / 5;
					if (nWidthMinusOld <= 1)
					{
						nWidthMinusOld = 1;
					}

					nWidth = nWidthOld + (nWidth - nWidthOld > nWidthMinusOld ? nWidthMinusOld : nWidth - nWidthOld);
					nWidthOld = nWidth;
				}
				else if (nWidthOld > nWidth)
				{
					int nWidthMinusOld = nWidthOld - nWidth;
					nWidthMinusOld = nWidthMinusOld / 5;
					if (nWidthMinusOld <= 1)
					{
						nWidthMinusOld = 1;
					}

					nWidth = nWidthOld - (nWidthOld - nWidth > nWidthMinusOld ? nWidthMinusOld : nWidthOld - nWidth);
					nWidthOld = nWidth;
				}

				int nPos = (GetClientRect().Width() - nWidthClient) / 2;
#ifdef __MESSAGE_SYSTEM
				rect = CRect(nPos, lpMessage.GetLength() ? 50 : 30, nPos + nWidthClient, lpMessage.GetLength() ? 63 : 43);
#else
				rect = CRect(nPos, 30, nPos + nWidthClient, 43);
#endif
				CPoint point = rect.TopLeft();
				CPoint point2 = rect.BottomRight();
				CRect rectTemp = rect;
				rectTemp.right = rectTemp.left + nWidth;

				ClientToScreen(rect);
				ClientToScreen(rectTemp);

				p2DRender->RenderFillRect(CRect(rect.left, rect.top, rectTemp.right, rect.bottom), D3DCOLOR_ARGB(225, 215, 67, 67), D3DCOLOR_ARGB(225, 215, 67, 67), D3DCOLOR_ARGB(225, 71, 41, 39), D3DCOLOR_ARGB(225, 71, 41, 39));
				p2DRender->RenderFillRect(CRect(rectTemp.right, rect.top, rect.right, rect.bottom), D3DCOLOR_ARGB(90, 0, 0, 0));
				p2DRender->RenderRect(CRect(rect.left - 1, rect.top - 1, rect.right + 1, rect.bottom + 1), D3DCOLOR_ARGB(125, 0, 0, 0));

				CD3DFont* pOldFont = p2DRender->GetFont();
				p2DRender->SetFont(m_Theme.m_pFontWorld);
				TCHAR	szText[128];
				TCHAR	szText2[128];

				BOOL bViewLevel = TRUE;
				if (pMover->GetProp() && pMover->GetProp()->dwHideLevel == 1)
					bViewLevel = FALSE;

				if (pMover->GetLevel() && pMover->GetLevel() >= 1 && bViewLevel)
					sprintf(szText2, "%d", pMover->GetLevel());
				else
					sprintf(szText2, "1");


				SIZE sz = p2DRender->m_pFont->GetTextExtent(szText2);
				CString TargetName = pMover->GetName();

				if (pMover->IsPlayer())
				{
					if (TargetName && TargetName.IsEmpty() == FALSE)
					{
						if (TargetName.GetLength() > 18)
						{
							int	nReduceCount = 0;

							for (nReduceCount = 0; nReduceCount < 18;)
							{
								if (IsDBCSLeadByte(TargetName[nReduceCount]))
									nReduceCount += 1;
								else
									nReduceCount++;
							}
							TargetName = TargetName.Left(nReduceCount);
							TargetName += "...";
						}

						sprintf(szText, "%s", TargetName);
						p2DRender->TextOut(point.x + 25, point.y - 20, szText, COLOR_PLAYER);
					}

					p2DRender->TextOut(point2.x - sz.cx - 1, point.y - 21, szText2, COLOR_PLAYER);

#ifdef __FL_STAT_CHANGE_SYNC
					sprintf(szText2, "%d str %d sta %d dex %d int", pMover->m_nStr, pMover->m_nSta, pMover->m_nDex, pMover->m_nInt);
					p2DRender->TextOut(point.x, point.y + 90, szText2, COLOR_PLAYER);
					sprintf(szText2, "HP: %s / %s", Separator(pMover->GetHitPoint(), ','), Separator(pMover->GetMaxHitPoint(), ','));
					p2DRender->TextOut(point.x, point.y + 115, szText2, COLOR_PLAYER);
#endif

					point.y -= 22;
					point.x -= 1;
					int nJob = pMover->GetJob();
					if (prj.m_aJob[nJob].dwJobType == JTYPE_PRO)
						m_texPlayerDataIcon.Render(p2DRender, point, (19 + nJob - 6), 0xffffffff, 1.2f, 1.2f);
					else if (prj.m_aJob[nJob].dwJobType == JTYPE_MASTER)
					{
						int nMasterIndex = 27;
						if (pMover->GetLevel() < 70)
							nMasterIndex = 27;
						else if (pMover->GetLevel() >= 70 && pMover->GetLevel() < 80)
							nMasterIndex = 28;
						else if (pMover->GetLevel() >= 80 && pMover->GetLevel() < 90)
							nMasterIndex = 29;
						else if (pMover->GetLevel() >= 90 && pMover->GetLevel() < 100)
							nMasterIndex = 30;
						else if (pMover->GetLevel() >= 100 && pMover->GetLevel() < 110)
							nMasterIndex = 31;
						else if (pMover->GetLevel() >= 110 && pMover->GetLevel() <= 120)
							nMasterIndex = 32;
						m_texPlayerDataIcon.Render(p2DRender, point, nMasterIndex, 0xffffffff, 1.2f, 1.2f);
						m_texPlayerDataIcon.Render(p2DRender, point, (19 + nJob - 16), 0xffffffff, 1.2f, 1.2f);
					}
					else if (prj.m_aJob[nJob].dwJobType == JTYPE_HERO)
					{
						m_texPlayerDataIcon.Render(p2DRender, point, 33, 0xffffffff, 1.2f, 1.2f);
						m_texPlayerDataIcon.Render(p2DRender, point, (19 + nJob - 24), 0xffffffff, 1.2f, 1.2f);
					}
#ifdef __3RD_LEGEND16
					else if (prj.m_aJob[nJob].dwJobType == JTYPE_LEGEND_HERO)
					{
						m_texPlayerDataIcon.Render(p2DRender, point, 33, 0xffffffff, 1.2f, 1.2f);
						m_texPlayerDataIcon.Render(p2DRender, point, (19 + nJob - 32), 0xffffffff, 1.2f, 1.2f);
					}
#endif // __3RD_LEGEND16
					else
						m_texPlayerDataIcon.Render(p2DRender, point, 14 + nJob, 0xffffffff, 1.2f, 1.2f);
				}
				else
				{
					DWORD dwC = COLOR_MONSTER;
					if (pMover->m_bActiveAttack)
						dwC = 0xffff0000;

					if (TargetName && TargetName.IsEmpty() == FALSE)
					{
						if (TargetName.GetLength() > 18)
						{
							int	nReduceCount = 0;

							for (nReduceCount = 0; nReduceCount < 18;)
							{
								if (IsDBCSLeadByte(TargetName[nReduceCount]))
									nReduceCount += 1;
								else
									nReduceCount++;
							}
							TargetName = TargetName.Left(nReduceCount);
							TargetName += "...";
						}

						sprintf(szText, "%s", TargetName);
						if (pMover->GetProp())
						{
							if (pMover->GetProp()->eElementType)
								p2DRender->TextOut(point.x + 25, point.y - 20, szText, dwC);
							else
								p2DRender->TextOut(point.x, point.y - 20, szText, dwC);
						}
					}

					p2DRender->TextOut(point2.x - sz.cx - 1, point.y - 21, szText2, dwC);

					if (pMover->GetProp())
					{
						if (pMover->GetProp()->eElementType)
						{
							point.y -= 22;
							point.x -= 1;

							m_texAttrIcon.Render(p2DRender, point, pMover->GetProp()->eElementType - 1, 255, 1.2f, 1.2f);
#ifdef __FL_WEAK_STRONG
							CRect rectEle;;
							rectEle = CRect(point.x, point.y, point.x + 20, point.y + 20);
							CPoint ptMouse = GetMousePoint();
							if (rectEle.PtInRect(ptMouse))
							{
								g_toolTip.PutToolTip(m_nIdWnd, "                           ", rectEle, ptMouse, 4); // ?!
								g_toolTip.SetElementTooltip(m_nIdWnd, pMover->GetProp()->eElementType - 1);
							}
#endif
						}
					}
				}

				CString string;
				CPoint ptMouse = GetMousePoint();
				if (rect.PtInRect(ptMouse))
				{
					bOnSurface = TRUE;
					if (!pMover->IsPlayer())
					{
						string.Format("HP: %s/%s", Separator(pMover->GetHitPoint(), ','), Separator(pMover->GetMaxHitPoint(), ','));
						p2DRender->TextOut(rect.left - 2, rect.top + 15, string);
					}
				}
				else
				{
					bOnSurface = FALSE;
				}
				if (__FL_CUSTOM_HP_BAR_V2 == 0)
					string.Format(("%.0f%%"), (float)pMover->GetHitPointPercent(10000) / 100.0f);
				else
					string.Format(("%.0f%%"), (float)MulDiv(nWidth, 100, nWidthClient));

				sz = p2DRender->m_pFont->GetTextExtent(string);
				p2DRender->TextOut(rect.left + ((nWidthClient / 2) - (sz.cx / 2)), rect.top - 3, string);

				RenderMoverBuff(pMover, p2DRender);
				p2DRender->SetFont(pOldFont);

#endif // __FL_CUSTOM_HP_BAR_V2
			}
		}
	}
	
	if( pObj && pObj->GetType() == OT_CTRL )
	{
		CCommonCtrl* pCtrl = (CCommonCtrl*)pObj;
		
		if( pCtrl && m_bCtrlInfo == FALSE )
		{
			if( pCtrl->m_dwDelete == 0xffffffff )
			{
				g_DPlay.SendExpBoxInfo( pCtrl->GetId() );
			}
			
			m_bCtrlInfo = TRUE;
		}
		
		if( pCtrl && m_bCtrlInfo )
		{
			if( pCtrl->m_dwDelete != 0xffffffff )
			{
				CString str;
				CTimeSpan ct( (pCtrl->m_dwDelete - GetTickCount()) / 1000 );
				
				if( pCtrl->m_CtrlElem.m_dwSet & UA_PLAYER_ID )
				{
					CString strName;					
#if __VER >= 11 // __SYS_PLAYER_DATA
					strName		= CPlayerDataCenter::GetInstance()->GetPlayerString( pCtrl->m_idExpPlayer );
#else	// __SYS_PLAYER_DATA
					strName = prj.GetPlayerString( pCtrl->m_idExpPlayer );
					if( strName.IsEmpty() )
						g_DPlay.SendQueryPlayerString( pCtrl->m_idExpPlayer, QPS_GENERIC );		
#endif	// __SYS_PLAYER_DATA
					str.Format( prj.GetText(TID_GAME_EXPBOX_INFO), strName );
		
					// °ÔÀÌÁö Ãâ·Â
					CRect rect;
					int nWidthClient = 200;
					int nWidth;
					// HP
					nWidth = (int)( nWidthClient * ((float)200 / 200) );
					int nPos = ( GetClientRect().Width() - nWidthClient ) / 2;
					rect = CRect( nPos, 30, nPos + nWidthClient, 0 );
					CPoint point = rect.TopLeft();
					CRect rectTemp = rect; 
					rectTemp.right = rectTemp.left + nWidth;
					ClientToScreen( rect );
					ClientToScreen( rectTemp );
					m_Theme.MakeGaugeVertex( p2DRender->m_pd3dDevice, &rect, D3DCOLOR_ARGB( 200, 255, 255, 255 ), m_pVBGauge, &m_texGauEmptyNormal );
					m_Theme.RenderGauge( p2DRender->m_pd3dDevice, m_pVBGauge, &m_texGauEmptyNormal );
					m_Theme.MakeGaugeVertex( p2DRender->m_pd3dDevice, &rectTemp, D3DCOLOR_ARGB( 128, 255, 15, 15 ), m_pVBGauge, &m_texGauEmptyNormal );
					m_Theme.RenderGauge( p2DRender->m_pd3dDevice, m_pVBGauge, &m_texGauEmptyNormal );

					CD3DFont* pOldFont = p2DRender->GetFont();
					p2DRender->SetFont( m_Theme.m_pFontWorld );
					p2DRender->TextOut( point.x + 50, point.y - 18, str, COLOR_MONSTER );
					
					str.Format( "%s %.2d:%.2d:%.2d", prj.GetText(TID_GAME_EXP_COUTMSG0), ct.GetHours(), ct.GetMinutes(), ct.GetSeconds() );
					p2DRender->TextOut( rect.left, rect.top + 12, str );

					p2DRender->SetFont( pOldFont );						
				}
			}
		}
	}
	else
	{
		m_bCtrlInfo = FALSE;
	}

#if __VER >= 11 // __CSC_VER11_2
	pObj = pWorld->GetObjFocus();
#endif //__CSC_VER11_2
	if( pObj && pObj->GetType() != OT_CTRL )
	{
		if( pObj->IsCull() == TRUE )	// ÀçÁ¶Á¤ÇÒ°Íµµ ¾ø°í ÄÃ¸µµÇ¼­ ¾Èº¸ÀÌ¸é ¾ÈÂïÀ½.
		{
		} 
		else
		{
			if( pObj == pWorld->GetObjFocus() )
			{
				CRect rectBound;
				GetBoundRect( pObj, &rectBound );
#if __VER >= 11 // __CSC_VER11_2
				RenderFocusObj( pObj, rectBound, D3DCOLOR_ARGB( 100, 255,  0,  0 ), 0xffffff00 );
#else //__CSC_VER11_2
				RenderFocusObj( rectBound, D3DCOLOR_ARGB( 100, 255,  0,  0 ), 0xffffff00 );
#endif //__CSC_VER11_2
			}
		}
	}

#if __VER >= 15 // __GUILD_HOUSE
	//gmpbigsun: ±æµåÇÏ¿ì½º ¾È¿¡¼­´Â ¼±ÅÃµÈ °¡±¸¿¡ ´ëÇØ¼­ Ç¥½Ã¸¦ ÇØ¾ßÇÑ´Ù.
	if( IsValidObjID( GuildHouse->m_dwSelectedObjID ) )
	{
		CCtrl* pCtrl = prj.GetCtrl( GuildHouse->m_dwSelectedObjID );
		if( pCtrl )
		{
			CRect recBound;
			GetBoundRect( pCtrl, &recBound );
			RenderFocusObj( pCtrl, recBound, D3DCOLOR_ARGB( 100, 255,  0,  0 ), 0xffffff00 );
		}
	}
#endif 
	

#if __VER >= 11 // __CSC_VER11_2
	if( m_bAutoAttack && m_pNextTargetObj && m_pNextTargetObj->GetType() != OT_CTRL )
	{
		if( m_pNextTargetObj->IsCull() == TRUE )	// ÀçÁ¶Á¤ÇÒ°Íµµ ¾ø°í ÄÃ¸µµÇ¼­ ¾Èº¸ÀÌ¸é ¾ÈÂïÀ½.
		{
		} 
		else
		{
			if( m_pNextTargetObj )
			{
				CRect rectBound;
				GetBoundRect( m_pNextTargetObj, &rectBound );
				RenderFocusObj( m_pNextTargetObj, rectBound, D3DCOLOR_ARGB( 100, 255,  0,  0 ), 0xffffff00 );
			}
		}
	}
#endif //__CSC_VER11_2

/* chipi_090814 - ÇÎ Ãâ·ÂÀ» µð¹ö±× Ã¢À¸·Î ÀÌµ¿
	// ÇÎ(Ping) Ãâ·Â
	if( g_pPlayer && g_pPlayer->IsAuthHigher( AUTH_GAMEMASTER ) )
	{
		CD3DFont* pOldFont = p2DRender->GetFont();
		p2DRender->SetFont( m_Theme.m_pFontWorld );
		CRect rect;
		int nWidthClient = 200;
		int nPos = ( GetClientRect().Width() - nWidthClient ) / 2;
		rect = CRect( nPos, 30, nPos + nWidthClient, 0 );
		ClientToScreen( rect );
		CString string;
		string.Format( "Ping(%d ms)", g_Neuz.m_dwPingTime );
		p2DRender->TextOut( rect.left, rect.top + 24, string );
		p2DRender->SetFont( pOldFont );	
	}
*/
}

#if __VER >= 11 // __CSC_VER11_2
void CWndWorld::RenderFocusObj( CObj* pObj, CRect rect, DWORD dwColor1, DWORD dwColor2 )
#else //__CSC_VER11_2
void CWndWorld::RenderFocusObj( CRect rect, DWORD dwColor1, DWORD dwColor2 )
#endif //__CSC_VER11_2
{
	BOOL bFly = g_pPlayer->m_pActMover->IsFly();		

	CPoint pt1, pt2, pt3, pt4;
	if( bFly )
	{
		pt1 = CPoint( rect.left - 16, rect.top - 32   );
		pt2 = CPoint( rect.right - 16, rect.top - 32   );
		pt3 = CPoint( rect.left -16 , rect.bottom  );
		pt4 = CPoint( rect.right - 16, rect.bottom );
	} else
	{
		pt1 = CPoint( rect.left - 32, rect.top - 32   );
		pt2 = CPoint( rect.right, rect.top - 32   );
		pt3 = CPoint( rect.left -32 , rect.bottom );
		pt4 = CPoint( rect.right, rect.bottom );
	}
	
	CWorld* pWorld = g_WorldMng.Get();
#if __VER < 11 // __CSC_VER11_2
	CObj* pObj = pWorld->GetObjFocus();
#endif //__CSC_VER11_2

	// Å¸°ÙÇ¥½ÃÀÇ 4±ÍÅüÀÌ ±×¸².
#if __VER >= 11 // __CSC_VER11_2
	if( pObj && pObj != m_pNextTargetObj && (m_bSelectTarget || m_bAutoAttack || g_pPlayer->GetCmd() == OBJACT_USESKILL) && 
		 pObj->GetType() == OT_MOVER && (((CMover*)pObj)->IsPeaceful() == FALSE || ((CMover*)pObj)->IsPlayer()) ) // ÇÃ·¹ÀÌ¾î PK½Ã¿¡µµ ºÓÀº»ö Ç¥½Ã °¡´É
#else //__CSC_VER11_2
	if( (m_bSelectTarget || m_bAutoAttack || g_pPlayer->GetCmd() == OBJACT_USESKILL) && pObj->GetType() == OT_MOVER && ((CMover*)pObj)->IsPeaceful() == FALSE )
#endif //__CSC_VER11_2
	{
		if( bFly )
		{
			m_texTargetFly.GetAt( 8 )->Render( &g_Neuz.m_2DRender, pt1 );		// ºÓÀº»ö Ç¥½Ã.
			m_texTargetFly.GetAt( 9 )->Render( &g_Neuz.m_2DRender, pt2 );
			m_texTargetFly.GetAt( 10)->Render( &g_Neuz.m_2DRender, pt3 );
			m_texTargetFly.GetAt( 11)->Render( &g_Neuz.m_2DRender, pt4 );
		} else
		{
			m_texTarget.GetAt( 8 )->Render( &g_Neuz.m_2DRender, pt1 );		// ºÓÀº»ö Ç¥½Ã.
			m_texTarget.GetAt( 9 )->Render( &g_Neuz.m_2DRender, pt2 );
			m_texTarget.GetAt( 10)->Render( &g_Neuz.m_2DRender, pt3 );
			m_texTarget.GetAt( 11)->Render( &g_Neuz.m_2DRender, pt4 );
		}
	}
	else
	{
		if( g_pPlayer->m_pActMover->IsFly() )
		{
			m_texTargetFly.GetAt( 0 )->Render( &g_Neuz.m_2DRender, pt1 );		// Èò»öÇ¥½Ã
			m_texTargetFly.GetAt( 1 )->Render( &g_Neuz.m_2DRender, pt2 );
			m_texTargetFly.GetAt( 2 )->Render( &g_Neuz.m_2DRender, pt3 );
			m_texTargetFly.GetAt( 3 )->Render( &g_Neuz.m_2DRender, pt4 );
		} else
#if __VER >= 15 // __GUILD_HOUSE
		if( IsValidObjID( GuildHouse->m_dwSelectedObjID ) && pObj->GetType( ) == OT_CTRL )
		{
			if( GUILDHOUSE_PCKTTYPE_RESET == GuildHouse->m_iMode )
			{
				m_texTargetFly.GetAt( 8 )->Render( &g_Neuz.m_2DRender, pt1 );		// ºÓÀº»ö Ç¥½Ã.
				m_texTargetFly.GetAt( 9 )->Render( &g_Neuz.m_2DRender, pt2 );
				m_texTargetFly.GetAt( 10)->Render( &g_Neuz.m_2DRender, pt3 );
				m_texTargetFly.GetAt( 11)->Render( &g_Neuz.m_2DRender, pt4 );

			}else
			{
				m_texTargetFly.GetAt( 0 )->Render( &g_Neuz.m_2DRender, pt1 );		// Èò»öÇ¥½Ã
				m_texTargetFly.GetAt( 1 )->Render( &g_Neuz.m_2DRender, pt2 );
				m_texTargetFly.GetAt( 2 )->Render( &g_Neuz.m_2DRender, pt3 );
				m_texTargetFly.GetAt( 3 )->Render( &g_Neuz.m_2DRender, pt4 );	
			}
		}
		else 
#endif
		{
			m_texTarget.GetAt( 0 )->Render( &g_Neuz.m_2DRender, pt1 );		// Èò»öÇ¥½Ã
			m_texTarget.GetAt( 1 )->Render( &g_Neuz.m_2DRender, pt2 );
			m_texTarget.GetAt( 2 )->Render( &g_Neuz.m_2DRender, pt3 );
			m_texTarget.GetAt( 3 )->Render( &g_Neuz.m_2DRender, pt4 );
		}
	}
}

// È­¸éÁß½É¿¡¼­ pt¹æÇâÀ¸·Î È­»ìÇ¥ Ç¥½Ã.
void CWndWorld::RenderFocusArrow( CPoint pt )
{
	CWorld* pWorld	= g_WorldMng.Get();
	CObj*	pObj;
	
	pObj = pWorld->GetObjFocus();
	if( pObj == NULL )	return;

	BOOL bAdjust = FALSE;		// Å¸°Ù¹æÇâ È­»ìÇ¥ Ç¥½Ã°Ë»ç ´ë»óÀÌ´Ù.
	BOOL bAdjust2 = FALSE;		// ¹æÇâ È­»ìÇ¥¸¦ Ç¥½ÃÇØ¾ßÇÏ´Â »óÈ²ÀÌ³Ä.
	CPoint	ptOut;				// Å¸°ÙÀÌ È­¸éÀ» ¹þ¾î³µÀ»°æ¿ì È­¸éÅ×µÎ¸® ÁÂÇ¥.
	CRect rectBound;
	if( g_pPlayer->m_pActMover->IsFly() )	// ÁÖÀÎ°øÀÌ ºñÇàÁßÀÌ°í
	{
		if( pObj->GetType() == OT_MOVER || pObj->GetType() == OT_SHIP ) // ÀâÀº Å¸°ÙÀÌ ¹«¹ö¶ó¸é.
			bAdjust = TRUE;		// Å¸°ÙÀÌ È­¸éÀ» ¹þ¾î³ªÁö ¾Ê°Ô ÇÔ.
	}
	if( bAdjust )
	{
		GetBoundRect( pObj, &rectBound );
		int nWidth = (rectBound.right - rectBound.left);	// Å¸°Ù»ç°¢ÇüÀÇ °¡·Î¼¼·Î Æø.
		int nHeight = (rectBound.bottom - rectBound.top);
		// Å¸°ÙÀÇ Áß½ÉÁÂÇ¥.
		ptOut = CPoint( rectBound.left + nWidth / 2, rectBound.top + nHeight / 2 );	
		if( (int)ptOut.x > (int)g_Neuz.GetCreationWidth() )	// ¿À¸¥ÂÊÀ¸·Î ¹þ¾î³².
		{
			bAdjust2 = TRUE;		// È­¸éÀ» ¹þ¾î³µÀ¸¹Ç·Î È­»ìÇ¥·Î Ç¥½ÃÇÔ.
			ptOut.x = (LONG)g_Neuz.GetCreationWidth() - 32;		// °æ°èÁÂÇ¥¸¦ ¼³Á¤.
		}
		if( (int)ptOut.x < 0 )	// ¿ÞÂÊÀ¸·Î ¹þ¾î³µÀ»¶§.
		{
			bAdjust2 = TRUE;		// È­¸éÀ» ¹þ¾î³µÀ¸¹Ç·Î È­»ìÇ¥·Î Ç¥½ÃÇÔ.
			ptOut.x = 32;
		}
		if( (int)ptOut.y > (int)g_Neuz.GetCreationHeight() )
		{
			bAdjust2 = TRUE;		// È­¸éÀ» ¹þ¾î³µÀ¸¹Ç·Î È­»ìÇ¥·Î Ç¥½ÃÇÔ.
			ptOut.y = (int)g_Neuz.GetCreationHeight() - 32;
		}
		if( (int)rectBound.top < 0 )		// À§·Î ¹þ¾î³µÀ»¶§.
		{
			bAdjust2 = TRUE;		// È­¸éÀ» ¹þ¾î³µÀ¸¹Ç·Î È­»ìÇ¥·Î Ç¥½ÃÇÔ.
			ptOut.y = 32;
		}
	}
	
	if( bAdjust2 == FALSE)	// Å¸°ÙÀÌ È­¸é³»¿¡ ÀÖÀ¸¸é ¾ÈÂïÀ½.
		return;

	pt = ptOut;

	D3DXVECTOR2	vC;
	vC.x = (FLOAT)g_Neuz.GetCreationWidth() / 2;
	vC.y = (FLOAT)g_Neuz.GetCreationHeight() / 2;
	FLOAT xDist = pt.x - vC.x;
	FLOAT yDist = pt.y - vC.y;
	FLOAT fTheta = atan2( yDist, xDist );
#ifdef _DEBUG
	FLOAT fAng = D3DXToDegree( fTheta );
#endif
	
	// °¡ÀåÅ« È­»ìÇ¥
	m_texTargetArrow.GetAt( 0 )->RenderRotate( &g_Neuz.m_2DRender, pt, fTheta );

	D3DXVECTOR2 vOut, vPt;	// ½ÇÁ¦ È­»ìÇ¥°¡ ÂïÈú ÁÂÇ¥
//	CPoint	ptOut;			// ½ÇÁ¦ È­»ìÇ¥°¡ ÂïÈú ÁÂÇ¥ CPoint¹öÀü.
	vPt.x = (FLOAT)( pt.x );
	vPt.y = (FLOAT)( pt.y );

}

void CWndWorld::RenderGauFlight( C2DRender* p2DRender )
{
	if( g_pPlayer && !g_pPlayer->IsVisible() )
		return;
}


void CWndWorld::RenderAltimeter()
{
	return;
	// °íµµ°è
	CRect rect = GetClientRect();

	if( m_nWinSize == WSIZE_MAX )
	{
		int nHeight =  rect.Height() * 60 / 100;
		rect.left = rect.right - 30;
		rect.top += 130;
		rect.bottom -= 135;
	}
	else
	{
		//int nHeight =  rect.Height() * 60 / 100;
		rect.left = rect.right - 30;
		//rect.bottom = rect.top + nHeight;
	}
	g_Neuz.m_2DRender.RenderFillRect( rect, D3DCOLOR_ARGB( 0x30, 0, 0, 0 ) );
	rect.top += 10;
	rect.bottom -= 10;

	FLOAT fHigh1 = -1.0f, fLow1 = 999999.0f;
	FLOAT fHigh2 = -1.0f, fLow2 = 999999.0f;
	CObj* pObj;
	CLandscape* pLand;
//	FOR_LAND( &g_World, pLand, g_World.m_nVisibilityLand, FALSE )
	FOR_LAND( g_WorldMng.Get(), pLand, g_WorldMng.Get()->m_nVisibilityLand, FALSE )
	{
		FOR_OBJ( pLand, pObj, OT_MOVER )
		{
			D3DXVECTOR3 vPos = pObj->GetPos();
			if( fHigh1 < vPos.y ) fHigh1 = vPos.y;
			if( fLow1 > vPos.y ) fLow1 = vPos.y;
		}
		END_OBJ
	}
	END_LAND

	if( fHigh1 == -1.0f && fLow1 == 999999.0f )
		return;
	fHigh2 = fHigh1;
	fLow2  = fLow1;
	if( m_fHigh == -1.0f )
	{
		m_fHigh = fHigh2 = fHigh1;
		m_fLow = fLow2  = fLow1;
	}
	else
	{
		if( fHigh1 < m_fHigh )
		{
			fHigh2 = m_fHigh - 2;
			if( fHigh2 < fHigh1 )
				fHigh2 = fHigh1;
		}
		else
		if( fHigh1 > m_fHigh )
		{
			fHigh2 = m_fHigh + 2;
			if( fHigh2 > fHigh1 )
				fHigh2 = fHigh1;
		}
		if( fLow1 > m_fLow )
		{
			fLow2 = m_fLow + 2;
			if( fLow2 > fLow1 )
				fLow2 = fLow1;
		}
		else
		if( fLow1 < m_fLow )
		{
			fLow2 = m_fLow - 2;
			if( fLow2 < fLow1 )
				fLow2 = fLow1;
		}
	}
//	CWorld* pWorld = &g_World;
	CWorld* pWorld	= g_WorldMng.Get();

//	FOR_LAND( &g_World, pLand, g_World.m_nVisibilityLand, FALSE )
	FOR_LAND( g_WorldMng.Get(), pLand, g_WorldMng.Get()->m_nVisibilityLand, FALSE )
	{
		FOR_OBJ( pLand, pObj, OT_MOVER )
		{
			CMover* pMover = (CMover*) pObj;
			/*
			if( g_WndMng.m_nObjectFilter == OBJFILTER_PLAYER && pMover->IsPlayer() == FALSE )
				continue;
			if( g_WndMng.m_nObjectFilter == OBJFILTER_MONSTER && ( pMover->IsPlayer() == TRUE || pMover->IsPeaceful() ) )
				continue;
			if( g_WndMng.m_nObjectFilter == OBJFILTER_NPC && ( pMover->IsPlayer() == TRUE || pMover->IsPeaceful() ) )
				continue;
				*/
			if( pMover->IsMode( TRANSPARENT_MODE ) )	// ´ë»óÀÌ Åõ¸í¸ðµåÀÏ¶© Å¸°Ù ¾ÈµÊ.			
				continue;	
			DWORD dwColor = 0xffffffff;
			if( pObj == g_pPlayer )
				dwColor = 0xffffff00;

			D3DXVECTOR3 vPos = pObj->GetPos();
			vPos.y -= fLow2;
			// ( fHigh - fLow ) : vPos.z = rect.Height() : z
			int y = (int)( vPos.y * (FLOAT) rect.Height() / ( fHigh2 - fLow2 ) );
			g_Neuz.m_2DRender.RenderLine( CPoint( rect.left + 7, rect.bottom - y ), CPoint( rect.right, rect.bottom - y ), dwColor );
			int nFontMid = g_Neuz.m_2DRender.m_pFont->GetMaxHeight() / 2;
			CSize size = g_Neuz.m_2DRender.m_pFont->GetTextExtent( pMover->GetName() );
			size.cx += 5;
			g_Neuz.m_2DRender.TextOut( rect.left - size.cx + 1, rect.bottom - y + 1 - nFontMid, pMover->GetName(), 0xff000000 );
			g_Neuz.m_2DRender.TextOut( rect.left - size.cx , rect.bottom - y - nFontMid, pMover->GetName(), dwColor );
			g_Neuz.m_2DRender.RenderFillTriangle( 
				CPoint( rect.left, rect.bottom - y - 5 ), 
				CPoint( rect.left, rect.bottom - y + 5 ), 
				CPoint( rect.left + 5, rect.bottom - y ), 
				dwColor	);
		}
		END_OBJ
	}
	END_LAND

	pObj = pWorld->GetObjFocus();
	if( pObj )
	{
		DWORD dwColor = dwColor = 0xffff0000;
		CMover* pMover = (CMover*)pObj;
		D3DXVECTOR3 vPos = pObj->GetPos();
		vPos.y -= fLow2;
		// ( fHigh - fLow ) : vPos.z = rect.Height() : z
		int y = (int)( vPos.y * (FLOAT) rect.Height() / ( fHigh2 - fLow2 ) );
		g_Neuz.m_2DRender.RenderLine( CPoint( rect.left + 7, rect.bottom - y ), CPoint( rect.right, rect.bottom - y ), dwColor );
		int nFontMid = g_Neuz.m_2DRender.m_pFont->GetMaxHeight() / 2;
		CSize size = g_Neuz.m_2DRender.m_pFont->GetTextExtent( pMover->GetName() );
		size.cx += 5;
		g_Neuz.m_2DRender.TextOut( rect.left - size.cx + 1, rect.bottom - y + 1 - nFontMid, pMover->GetName(), 0xff000000 );
		g_Neuz.m_2DRender.TextOut( rect.left - size.cx , rect.bottom - y - nFontMid, pMover->GetName(), dwColor );
		g_Neuz.m_2DRender.RenderFillTriangle( 
			CPoint( rect.left, rect.bottom - y - 5 ), 
			CPoint( rect.left, rect.bottom - y + 5 ), 
			CPoint( rect.left + 5, rect.bottom - y ), 
			dwColor	);
	}
	FLOAT y = (FLOAT) rect.Height() / ( fHigh2 - fLow2 );
	for( FLOAT j = 0; j < rect.Height(); j += y )
	{
		g_Neuz.m_2DRender.RenderLine( CPoint( rect.left + 15, (int)( rect.bottom - j ) ), CPoint( rect.right, (int)( rect.bottom - j ) ), 0x80ffffff );
	}
	m_fHigh = fHigh2;
	m_fLow  = fLow2;
}
/*
#define MMI_DIALOG        0
#define MMI_TRADE         1
#define MMI_FIGHT         2
#define MMI_MESSAGE       3
#define MMI_ADD_MESSANGER 4
#define MMI_INVITE_PARTY    5

#define MAX_MOVER_MENU    6 
*/
/*
TCHAR g_aszMoverMenu[ MAX_MOVER_MENU ][ 32 ] =
{
	_T( "´ëÈ­" ),
	_T( "Äù½ºÆ®" ),
	_T( "°Å·¡" ),
	_T( "´ëÀü" ),
	_T( "¸Þ½ÃÁö" ),
	_T( "¸Þ½ÅÀú Ãß°¡" ),
	_T( "±Ø´Ü ÃÊÃ»" ),
	_T( "ÄÄÆÛ´Ï ÃÊÃ»" ),
	_T( "Àå¼Ò ÁöÁ¤" ),
	_T( "º¸°ü" ),
	_T( "µà¾ó½ÅÃ»" )

};
*/
#ifndef __LANG_1013
struct LANGFONT
{
	CHAR szFontFirst[ 32 ], szFontSecond[ 32 ],nDivTitle,nDivCaption;
} g_langFont[ LANG_MAX ] =
{ 
	"ÈÞ¸Õ¸ÅÁ÷Ã¼"   , "±¼¸²"            , 20,  50,
	"Arial"        , "Arial"           , 20,  50, //eng
	"MS Gothic"    , "‚l‚r ‚oƒSƒVƒbƒN" , 40, 100, // jap
	"MS Sans Serif", "MS Sans Serif"   , 20,  50, //tha
	"MingLiU"      , "MingLiU"         , 20,  50, // twn
	"SimSun"       , "SimSun"          , 20,  50  // chi
};
#endif	// __LANG_1013

void CWndWorld::OnInitialUpdate()
{
	CWndNeuz::OnInitialUpdate();
	AddWndStyle( WBS_THICKFRAME );  

	m_strTexture = "WndTile200.tga";

	SetSizeMax();
	CRect rectClient = GetClientRect();

#ifdef __FL_CUSTOM_HP_BAR_V2
	bOnSurface = FALSE;
#endif

	if( ::GetLanguage() != LANG_JAP )
	{
		CString strFont;
#ifdef __LANG_1013
		LANGFONT* plfCaption	= &CLangMan::GetInstance()->GetLangData( ::GetLanguage() )->font.lfCaption;
#endif	__LANG_1013

#ifdef __LANG_1013
		strFont = plfCaption->szFontFirst;
		if( IsFontInstalled( strFont ) == FALSE )
			strFont = plfCaption->szFontSecond;
#else	// __LANG_1013
		strFont = g_langFont[ ::GetLanguage() ].szFontFirst;
		if( IsFontInstalled( strFont ) == FALSE )
			strFont = g_langFont[ ::GetLanguage() ].szFontSecond;
#endif	// __LANG_1013
		if( g_osVersion > WINDOWS_ME )
		{
#ifdef __LANG_1013
			if(::GetLanguage() == LANG_VTN)
				m_pFontAPICaption = new CD3DFontAPIVTN( strFont, rectClient.Width() / plfCaption->nDivCaption );
			else
				m_pFontAPICaption = new CD3DFontAPI( strFont, rectClient.Width() / plfCaption->nDivCaption );
#else	// __LANG_1013
			m_pFontAPICaption = new CD3DFontAPI( strFont, rectClient.Width() / g_langFont[ ::GetLanguage() ].nDivCaption );//, D3DFONT_BOLD );
#endif	// __LANG_1013
			m_pFontAPICaption->m_nOutLine = 2;
			m_pFontAPICaption->m_dwColor = D3DCOLOR_ARGB( 255, 255, 255, 255);
			m_pFontAPICaption->m_dwBgColor = D3DCOLOR_ARGB( 255, 40, 100, 220 );
			m_pFontAPICaption->m_dwFlags = D3DFONT_FILTERED;
			m_pFontAPICaption->InitDeviceObjects( m_pApp->m_pd3dDevice );

#ifdef __LANG_1013
			if(::GetLanguage() == LANG_VTN)
				m_pFontAPITitle	= new CD3DFontAPIVTN( strFont, rectClient.Width() / plfCaption->nDivCaption );
			else
				m_pFontAPITitle	= new CD3DFontAPI( strFont, rectClient.Width() / plfCaption->nDivCaption );
#else	// __LANG_1013
			m_pFontAPITitle = new CD3DFontAPI( strFont, rectClient.Width() / g_langFont[ ::GetLanguage() ].nDivTitle );//, D3DFONT_BOLD );
#endif	// __LANG_1013
			m_pFontAPITitle->m_nOutLine = 2;
			m_pFontAPITitle->m_dwColor = D3DCOLOR_ARGB( 255, 255, 255, 255);
			m_pFontAPITitle->m_dwBgColor = D3DCOLOR_ARGB( 255, 40, 100, 220 );
			m_pFontAPITitle->m_dwFlags = D3DFONT_FILTERED;
			m_pFontAPITitle->InitDeviceObjects( m_pApp->m_pd3dDevice );
#ifdef __LANG_1013
			if(::GetLanguage() == LANG_VTN)
				m_pFontAPITime	= new CD3DFontAPIVTN( plfCaption->szFontSecond, rectClient.Width() / 40 );
			else
				m_pFontAPITime	= new CD3DFontAPI( plfCaption->szFontSecond, rectClient.Width() / 40 );
#else	// __LANG_1013
			m_pFontAPITime	= new CD3DFontAPI( g_langFont[ ::GetLanguage() ].szFontSecond, rectClient.Width() / 40 );//, D3DFONT_BOLD );
#endif	// __LANG_1013
			m_pFontAPITime->m_nOutLine = 2;
			m_pFontAPITime->m_dwColor = D3DCOLOR_ARGB( 255, 255, 255, 255);
			m_pFontAPITime->m_dwBgColor = D3DCOLOR_ARGB( 255, 220, 100, 40 );
			m_pFontAPITime->m_dwFlags = D3DFONT_FILTERED;
			m_pFontAPITime->InitDeviceObjects( m_pApp->m_pd3dDevice );
		}
	}

	m_wndMenuMover.CreateMenu( this );	

	m_texTarget.LoadScript( D3DDEVICE, MakePath( DIR_ICON, "icon_target.inc" ) );
	m_texTargetFly.LoadScript( D3DDEVICE, MakePath( DIR_ICON, "icon_FlightTargetB.inc" ) );			// ºñÇà¸ðµå½Ã Å¸°Ù 4±ÍÅüÀÌ.		sun!!
	m_texTargetArrow.LoadScript( D3DDEVICE, MakePath( DIR_ICON, "icon_FlightTargetArrow.inc" ) );	// ºñÇà¸ðµå½Ã Å¸°Ù¹æÇâÀ» °¡¸£Å°´Â È­»ìÇ¥
	m_texTargetArrow.GetAt(0)->m_ptCenter.x += 32;
	m_texTargetArrow.GetAt(0)->m_ptCenter.y += 32;
	m_texGauFlight.LoadScript( D3DDEVICE, MakePath( DIR_THEME, "Theme_GauFlight.inc" ) );		// ºñÇà¸ðµå½Ã °ÔÀÌÁö ÀÎÅÍÆäÀÌ½º
	m_texFontDigital.LoadScript( D3DDEVICE, MakePath( DIR_THEME, "Theme_FontDigital1.inc" ) );		// µðÁöÅ»¸ð¾çÀÇ ÆùÆ®.
	
	//m_texFlaris.LoadTexture( D3DDEVICE, MakePath( DIR_EFFECT, "WelcomeToFlaris.tga" ), 0xff000000 );
	//m_texFlaris.m_ptCenter = CPoint( m_texFlaris.m_size.cx / 2, m_texFlaris.m_size.cy / 2 );

	m_meshArrow.InitDeviceObjects( m_pApp->m_pd3dDevice );
	m_meshArrow.LoadModel( "etc_arrow.o3d" );

	m_meshArrowWanted.InitDeviceObjects( m_pApp->m_pd3dDevice );
	m_meshArrowWanted.LoadModel( "arrow.o3d" );
	m_bRenderArrowWanted = FALSE;
	m_dwRenderArrowTime  = 0;
	
	RestoreDeviceObjects();
	m_texGauEmptyNormal.LoadTexture( m_pApp->m_pd3dDevice, MakePath( DIR_THEME, "GauEmptyNormal.bmp" ), 0xffff00ff, TRUE );
	m_texGauFillNormal.LoadTexture( m_pApp->m_pd3dDevice, MakePath( DIR_THEME, "GauEmptyNormal.bmp" ), 0xffff00ff, TRUE );
	m_texLvUp.LoadTexture( m_pApp->m_pd3dDevice, MakePath( DIR_THEME, "LvUp.bmp" ), 0xffff00ff, TRUE );
	m_texLvDn.LoadTexture( m_pApp->m_pd3dDevice, MakePath( DIR_THEME, "LvDn.bmp" ), 0xffff00ff, TRUE );
	m_texLvUp2.LoadTexture( m_pApp->m_pd3dDevice, MakePath( DIR_THEME, "LvUp2.bmp" ), 0xffff00ff, TRUE );
	m_texLvDn2.LoadTexture( m_pApp->m_pd3dDevice, MakePath( DIR_THEME, "LvDn2.bmp" ), 0xffff00ff, TRUE );


	int i = 0;
	BUFFSKILL   buffskill;
	for( i=0; i<prj.m_aPropAddSkill.GetSize(); i++ )
	{
		AddSkillProp* pAddSkill = prj.m_aPropAddSkill.GetAt(i);

		if( pAddSkill )
		{
			if( pAddSkill->dwSkillTime != -1 )
			{
				ItemProp* pItem = prj.GetSkillProp(pAddSkill->dwName);

				if( pItem )
				{
					buffskill.m_bFlsh    = 0;
					buffskill.m_nAlpha  = 192;
					
					buffskill.m_pTexture = m_textureMng.AddTexture( m_pApp->m_pd3dDevice,  MakePath( DIR_ICON, pItem->szIcon ), 0xffff00ff );

					m_pBuffTexture[0].insert( make_pair(pItem->dwID, buffskill) );
				}
			}
		}
	}

	for( i=0; i<prj.m_aPartySkill.GetSize(); i++ )
	{
		ItemProp* pItemProp = prj.m_aPartySkill.GetAt(i);
		
		if( pItemProp )
		{
			if( pItemProp->dwSkillTime != -1 )
			{
				buffskill.m_bFlsh    = 0;
				buffskill.m_nAlpha  = 192;
				
				buffskill.m_pTexture = m_textureMng.AddTexture( m_pApp->m_pd3dDevice,  MakePath( DIR_ICON, pItemProp->szIcon ), 0xffff00ff );
				m_pBuffTexture[1].insert( make_pair(pItemProp->dwID, buffskill) );
			}
		}
	}

	for( i=0; i<prj.m_aPropItem.GetSize(); i++ )
	{
		ItemProp* pItemProp = (ItemProp*)prj.m_aPropItem.GetAt(i);
		
		if( pItemProp )
		{
			if( pItemProp->dwSkillTime != -1 
#ifdef __DST_GIFTBOX
				|| pItemProp->dwDestParam[0] == DST_GIFTBOX || pItemProp->dwDestParam[1] == DST_GIFTBOX || pItemProp->dwDestParam[2] == DST_GIFTBOX 
#endif // __DST_GIFTBOX
#if __VER >= 9	// __PET_0410
				|| pItemProp->dwItemKind3 == IK3_EGG
#endif	// __PET_0410
#if __VER >= 15 // __PETVIS
				|| pItemProp->dwItemKind3 == IK3_PET
#endif // __PETVIS
			)
			{
				buffskill.m_bFlsh    = 0;
				buffskill.m_nAlpha  = 192;

#if __VER >= 9	// __PET_0410
				CString strIcon	= pItemProp->szIcon;
				if( pItemProp->dwItemKind3 == IK3_EGG && pItemProp->dwID != II_PET_EGG )
				{
					strIcon.Replace( ".", "_00." );
					buffskill.m_pTexture = m_textureMng.AddTexture( m_pApp->m_pd3dDevice,  MakePath( DIR_ITEM, strIcon ), 0xffff00ff );
					m_pBuffTexture[2].insert( make_pair( MAKELONG( (WORD)pItemProp->dwID, 0 ), buffskill ) );
					strIcon.Replace( "0.", "1." );
					buffskill.m_pTexture = m_textureMng.AddTexture( m_pApp->m_pd3dDevice,  MakePath( DIR_ITEM, strIcon ), 0xffff00ff );
					m_pBuffTexture[2].insert( make_pair( MAKELONG( (WORD)pItemProp->dwID, 1 ), buffskill ) );
					strIcon.Replace( "1.", "2." );
					buffskill.m_pTexture = m_textureMng.AddTexture( m_pApp->m_pd3dDevice,  MakePath( DIR_ITEM, strIcon ), 0xffff00ff );
					m_pBuffTexture[2].insert( make_pair( MAKELONG( (WORD)pItemProp->dwID, 2 ), buffskill ) );
				}
				else
				{
#ifdef __DST_GIFTBOX
					if(pItemProp->dwDestParam[0] == DST_GIFTBOX || pItemProp->dwDestParam[1] == DST_GIFTBOX || pItemProp->dwDestParam[2] == DST_GIFTBOX)
						buffskill.m_pTexture = m_textureMng.AddTexture( m_pApp->m_pd3dDevice,  MakePath( DIR_ICON, "Skill_TroGiftbox02.dds" ), 0xffff00ff );
					else
						buffskill.m_pTexture = m_textureMng.AddTexture( m_pApp->m_pd3dDevice,  MakePath( DIR_ITEM, pItemProp->szIcon ), 0xffff00ff );
#else //__DST_GIFTBOX
					buffskill.m_pTexture = m_textureMng.AddTexture( m_pApp->m_pd3dDevice,  MakePath( DIR_ITEM, pItemProp->szIcon ), 0xffff00ff );
#endif //__DST_GIFTBOX
					m_pBuffTexture[2].insert( make_pair(pItemProp->dwID, buffskill) );
				}
#else	// __PET_0410
				buffskill.m_pTexture = m_textureMng.AddTexture( m_pApp->m_pd3dDevice,  MakePath( DIR_ITEM, pItemProp->szIcon ), 0xffff00ff );
				m_pBuffTexture[2].insert( make_pair(pItemProp->dwID, buffskill) );
#endif	// __PET_0410
			}
		}
	}

	switch( m_rectWindow.Width() )
	{
	default:
	case 800:
		m_nLimitBuffCount = 7;
		break;
	case 1024:
		m_nLimitBuffCount = 10;
		break;
	case 1280:
		m_nLimitBuffCount = 13;
		break;
#if __VER >= 9 // __CSC_VER9_RESOLUTION
	case 1360:
		m_nLimitBuffCount = 14;
		break;
	case 1400:
		m_nLimitBuffCount = 15;
		break;
	case 1440:
		m_nLimitBuffCount = 15;
		break;
	case 1600:
		m_nLimitBuffCount = 17;
		break;
	case 1680:
		m_nLimitBuffCount = 18;
		break;
#endif //__CSC_VER9_RESOLUTION
	}
	
	// ¾ÆÀÌÄÜ ÅØ½ºÃÄ ·Îµù
	CString str;
	for( i=0; i<CUSTOM_LOGO_MAX; i++ )
	{
		str.Format( "Icon_CloakSLogo%02d.jpg", i+1 );
		
		if( !m_pTextureLogo[i].LoadTexture( g_Neuz.GetDevice(), MakePath( DIR_ICON, str ), D3DCOLOR_XRGB(0,0,0), FALSE ) )
		{
			Error( "±æµå ·Î°í ÅØ½ºÃÄ ·Îµù ½ÇÆÐ : %s", str );
		}
	}

#ifdef __YCLOTH
	if( g_pPlayer )
	{
		D3DXMATRIX  mat1;
		
		mat1 = ((CModelObject*)g_pPlayer->m_pModel)->m_mUpdateBone[10];

		mat1 = mat1 * g_pPlayer->GetMatrixTrans();

		g_Cloth.DeleteDeviceObjects();
		g_Cloth.Init( 13, D3DXVECTOR3( 0.0f, -0.98f, 0.0f), 2.0f, 0.1f, 0.03f, 0.9f, 5, m_pTextureLogo[0].m_pTexture, &mat1 );
		
	}
#endif
	
	m_texMsgIcon.LoadScript( m_pApp->m_pd3dDevice, "icon\\icon_IconMessenger.inc" );
	
	m_texAttrIcon.LoadScript( m_pApp->m_pd3dDevice, "icon\\Icon_MonElemantkind.inc" );
	
#if __VER >= 11 // __CSC_VER11_4
	m_texPlayerDataIcon.LoadScript( m_pApp->m_pd3dDevice, "icon\\icon_PlayerData.inc" );
#endif //__CSC_VER11_4
	for( int j = 0 ; j < SM_MAX ; ++j )
	{
		if( j != SM_RESIST_ATTACK_LEFT && j != SM_RESIST_ATTACK_RIGHT && j != SM_RESIST_DEFENSE )
		{
			ItemProp* pItem = prj.GetItemProp( g_AddSMMode.dwSMItemID[j] );
			if( pItem )
				m_dwSMItemTexture[j] = m_textureMng.AddTexture( m_pApp->m_pd3dDevice,  MakePath( DIR_ITEM, pItem->szIcon ), 0xffff00ff );
		}
	}

	DWORD dwArry[10] = { II_CHR_SYS_SCR_FIREASTONE,
						II_CHR_SYS_SCR_WATEILSTONE,
						II_CHR_SYS_SCR_LIGHTINESTONE,
						II_CHR_SYS_SCR_WINDYOSTONE,
						II_CHR_SYS_SCR_EARTHYSTONE,
						II_CHR_SYS_SCR_DEFIREASTONE,
						II_CHR_SYS_SCR_DEWATEILSTONE,
						II_CHR_SYS_SCR_DELIGHTINESTONE,
						II_CHR_SYS_SCR_DEWINDYOSTONE,
						II_CHR_SYS_SCR_DEEARTHYSTONE
						};
	
	ItemProp* pItem = NULL;
	for( int kk = 0; kk < 10; kk++ )
	{
		pItem = prj.GetItemProp( dwArry[kk] );

		if( pItem )
			m_dwSMResistItemTexture[kk] = m_textureMng.AddTexture( m_pApp->m_pd3dDevice,  MakePath( DIR_ITEM, pItem->szIcon ), 0xffff00ff );	
	}
	
	m_wndTitleBar.SetVisible( FALSE );

	g_DialogMsg.ClearVendorObjMsg();
	
	Projection( D3DDEVICE );
	
	g_WndMng.m_ChatString = "";

	

#ifndef __NO_GUIDESYSTEM
	SAFE_DELETE(m_pWndGuideSystem);
	m_pWndGuideSystem = new CWndGuideSystem;
#ifdef __FIX_WND_1109
	m_pWndGuideSystem->Initialize( this );
#else	// __FIX_WND_1109
	m_pWndGuideSystem->Initialize();
#endif	// __FIX_WND_1109

	{
		m_pWndGuideSystem->m_dwGuideLevel = *g_Option.m_pGuide;

		if( m_pWndGuideSystem->m_dwGuideLevel == 2 )
			m_pWndGuideSystem->m_bVisible = FALSE;
								
		if(g_pPlayer->m_nLevel <= 5) m_pWndGuideSystem->GuideStart(FALSE);
	}
#endif //__NO_GUIDESYSTEM

#if __VER < 10 // __CSC_VER9_1
	g_nSkillCurSelect = -1;
#endif // __CSC_VER9_1

	if( g_pPlayer && g_pPlayer->m_nSkillPoint > 0 )
#if __VER >= 10 // __CSC_VER9_1
	{
#ifdef __NEW_SKILL_TREE
		CWndBase* pWndBase = (CWndBase*)g_WndMng.GetWndBase( APP_SKILL4 );
#else // __NEW_SKILL_TREE
		CWndBase* pWndBase = (CWndBase*)g_WndMng.GetWndBase( APP_SKILL3 );
#endif // __NEW_SKILL_TREE
		if(!pWndBase)
		{
			g_nSkillCurSelect = -1;
			//g_WndMng.ObjectExecutor( SHORTCUT_APPLET, APP_SKILL3 );
		}
	}
#else
		g_WndMng.ObjectExecutor( SHORTCUT_APPLET, APP_SKILL1 );
#endif //__CSC_VER9_1


	g_Neuz.m_NeuzEnemy.Clear();

	if( g_pPlayer->IsMode( MODE_MAILBOX ) )
	{
		CWndInstantMsg* pWndInstantMsg = g_WndMng.OpenInstantMsg( "Mail" );
		if( pWndInstantMsg )
		{
			pWndInstantMsg->AddPostMessage(prj.GetText(TID_MAIL_RECEIVE));
			pWndInstantMsg->m_timer.Set( MIN(1) );		//chipi_080808 - ¿ìÆí ¸Þ¼¼Áö Ã¢ À¯Áö 1ºÐÀ¸·Î º¯°æ
		}

	}

	m_AdvMgr.Init( this );
	m_mmapGuildCombat_GuildPrecedence.clear();
	m_mmapGuildCombat_PlayerPrecedence.clear();
	m_vecGuildCombat_GuildStatus.clear();
	// ÀÏ´Ü ³ë°¡´Ù´Ù...ÃßÈÄ ºñ½ºÆ® °íÃÄ¼­ ÇØ¾ßÇÔ...-_-
	m_bViewMap = FALSE;	
	CWorldMap* pWorldMap = CWorldMap::GetInstance();
	pWorldMap->Init(); 
	m_TexGuildWinner.LoadTexture( m_pApp->m_pd3dDevice, MakePath( DIR_THEME, "TexGuildCombatWinner.bmp" ), 0xffff00ff );
	m_TexGuildBest.LoadTexture( m_pApp->m_pd3dDevice, MakePath( DIR_THEME, "TexGuildCombatBest.bmp" ), 0xffff00ff );
	
#ifdef __COLOSSEUM
	dwColosseumStartSplashTick = 0;
	m_TexColosseumStart.LoadTexture( m_pApp->m_pd3dDevice, MakePath( DIR_THEME, "WndColoCountDesign.tga" ), D3DCOLOR_ARGB( 0, 0, 0, 0 ) );
#endif //__COLOSSEUM
	
	InitEyeFlash();

#ifdef __Y_CAMERA_SLOW_8
	g_Neuz.m_camera.m_fCurRotx = -g_pPlayer->GetAngle();
#endif //__Y_CAMERA_SLOW_8
#ifdef __StayConnected
	texConExp = m_textureMng.AddTexture(m_pApp->m_pd3dDevice, MakePath(DIR_ICON, "Community.png"), 0xffff00ff);
#endif
}

void CWndWorld::AddGuildPrecedence( int nRate, CString str)
{
	m_mmapGuildCombat_GuildPrecedence.insert( make_pair( nRate, str ) );
}

void CWndWorld::AddPlayerPrecedence( int nRate, u_long uiPlayer)
{
	m_mmapGuildCombat_PlayerPrecedence.insert( make_pair( nRate, uiPlayer ) );
}

void CWndWorld::AddGuildStatus( u_long uidPlayer, int nLife, BOOL bJoinReady )
{
	__GUILDRATE GuildRate;
	GuildRate.m_uidPlayer = uidPlayer;
	GuildRate.nLife		  = nLife;
	GuildRate.bJoinReady  = bJoinReady;
	m_vecGuildCombat_GuildStatus.push_back( GuildRate );
}

void CWndWorld::AddGCStatus( u_long uidDefender, u_long uidPlayer, BOOL bWar )
{
	map< u_long, vector<__GCWARSTATE> >:: iterator it = m_mapGC_GuildStatus.find( uidDefender );
	
	__GCWARSTATE gcTemp;

	if( it != m_mapGC_GuildStatus.end() )
	{
		gcTemp.m_uidPlayer = uidPlayer;
		gcTemp.m_bWar	   = bWar;
		it->second.push_back( gcTemp );
	}
	else
	{
		vector<__GCWARSTATE> vecTemp;
		gcTemp.m_uidPlayer = uidPlayer;
		gcTemp.m_bWar	   = bWar;
		vecTemp.push_back( gcTemp );		
		m_mapGC_GuildStatus.insert( map< u_long, vector<__GCWARSTATE> >::value_type( uidDefender, vecTemp ) );
	}
}

u_long CWndWorld::GetGCStatusDefender( u_long uidDefender )
{
	map< u_long, vector<__GCWARSTATE> >:: iterator it = m_mapGC_GuildStatus.find( uidDefender );
	
	if( it != m_mapGC_GuildStatus.end() )
	{
		return it->first;
	}

	return -1;
}

int CWndWorld::IsGCStatusPlayerWar( u_long uidPlayer )
{
	// ¾Æ¹«°Íµµ ¾øÀ»½Ã..-2 ¸®ÅÏ
	if( m_mapGC_GuildStatus.size() == 0 )
		return -2;

	__GCWARSTATE gcTemp;
	map< u_long, vector<__GCWARSTATE> >::iterator i	= m_mapGC_GuildStatus.begin();

	while( i != m_mapGC_GuildStatus.end() )
	{
		for( int j=0; j < (int)( i->second.size() ); j++ )
		{
			gcTemp = i->second[j];

			if( gcTemp.m_uidPlayer == uidPlayer )
			{
				// 1ÀÌ¸é ÀüÀïÁß, 0ÀÌ¸é ´ë±âÀÚ
				return gcTemp.m_bWar;
			}
		}

		++i;
	}
	// ÀÏ¹ÝÀ¯Àú´Ù...	
	return -1;
}

BOOL CWndWorld::Initialize( CWndBase* pWndParent, DWORD dwWndId )
{
	CRect rectWindow = m_pWndRoot->GetWindowRect();
	CRect rect( 100,100,500,400 );
	SetTitle( _T( "World" ) );
	return CWndNeuz::Create(WBS_MOVE|WBS_SOUND|WBS_CAPTION|WBS_THICKFRAME|WBS_MANAGER|WBS_MAXIMIZEBOX,rect,pWndParent,dwWndId);
}
BOOL CWndWorld::OnChildNotify(UINT message,UINT nID,LRESULT* pLResult)
{ 
	if( message == WNM_CLICKED )
	{
		m_AdvMgr.RunButton( nID );
	}
	return FALSE;

	if( message == WNM_CLICKED )
	{
		switch(nID)
		{
			case WTBID_CLOSE:
				return FALSE;
		}
	}
	return CWndNeuz::OnChildNotify( message, nID, pLResult );
}
BOOL CWndWorld::OnCommand( UINT nID, DWORD dwMessage, CWndBase* pWndBase )
{
	CCtrl* pFocusObj = (CCtrl*)g_WorldMng()->GetObjFocus();
	CMover* pFocusMover = (CMover*)pFocusObj;
	if( pWndBase == &m_wndMenuMover && pFocusObj )
	{
		switch( nID )
		{
#ifdef __ENH_PETTAMER_MISTAKE
			case MMI_TAMER_MISTAKE:
			{
				if (!g_WndMng.m_pWndPetMistake)
				{
					g_WndMng.m_pWndPetMistake = new CWndPetMistake();
					g_WndMng.m_pWndPetMistake->Initialize();
				}
			}
			break;
#endif
#ifdef __COLOSSEUM
		case MMI_COLOSSEUM_COLOENTER01:
			{
				SAFE_DELETE( g_WndMng.m_pColosseumEnter );
				g_WndMng.m_pColosseumEnter = new CWndColosseumEnter;
				if( g_WndMng.m_pColosseumEnter )
					g_WndMng.m_pColosseumEnter->Initialize();
			}
			break;
#endif //__COLOSSEUM
		// ±æµå´ëÀü ½ÅÃ»
		case MMI_GUILDWAR_APP:
			{
				g_DPlay.SendGuildCombatWindow();
			}
			break;
		// ½ÅÃ»ÇöÈ²
		case  MMI_GUILDWAR_STATE:
			{
				g_DPlay.SendGCRequestStatusWindow();
			}
			break;
		// Ãë¼ÒÇÏ±â
		case MMI_GUILDWAR_CANCEL:
			{
#if __VER >= 11 // __GUILD_COMBAT_1TO1
				CWndGuildWarCancelConfirm* pWndGuildCombat = new CWndGuildWarCancelConfirm(0);
#else //__GUILD_COMBAT_1TO1
				CWndGuildWarCancelConfirm* pWndGuildCombat = new CWndGuildWarCancelConfirm;
#endif //__GUILD_COMBAT_1TO1

				if(pWndGuildCombat)
					pWndGuildCombat->Initialize( NULL );
			}
			break;
		// ÀÔÀåÇÏ±â
		case MMI_GUILDWAR_JOIN:
			{
#if __VER >= 11 // __GUILD_COMBAT_1TO1
				CWndGuildWarJoinConfirm* pWndGuildCombat = new CWndGuildWarJoinConfirm(0);
#else //__GUILD_COMBAT_1TO1
				CWndGuildWarJoinConfirm* pWndGuildCombat = new CWndGuildWarJoinConfirm;
#endif //__GUILD_COMBAT_1TO1
				
				if(pWndGuildCombat)
					pWndGuildCombat->Initialize( NULL );
			}
			break;
		// ·©Å·
		case MMI_GUILDCOMBAT_RANKING:
			{
				g_DPlay.SendGCPlayerPoint();
				//g_WndMng.OpenMessageBox( prj.GetText(TID_GAME_GUILDCOMBAT_RANKING_TEST) );
				//g_DPlay.SendGuildCombatRanking( g_pPlayer->GetId() );
			}
			break;
		// ÃâÀüÀÚ ±¸¼º
		case MMI_GUILDCOMBAT_SELECTION:
			{
				g_DPlay.SendGCSelectPlayerWindow();				
			}
			break;
		// ¼ö¼ö·á ¾È³»
		case MMI_GUILDCOMBAT_INFO_TEX:
			{
				SAFE_DELETE(g_WndMng.m_pWndGuildCombatBoard);
#if __VER >= 11 // __GUILD_COMBAT_1TO1
				g_WndMng.m_pWndGuildCombatBoard = new CWndGuildCombatBoard(0);
#else //__GUILD_COMBAT_1TO1
				g_WndMng.m_pWndGuildCombatBoard = new CWndGuildCombatBoard;
#endif //__GUILD_COMBAT_1TO1
				
				if( g_WndMng.m_pWndGuildCombatBoard )
				{
					g_WndMng.m_pWndGuildCombatBoard->Initialize();
					
					CString strnotice;
					strnotice = GetLangFileName( ::GetLanguage(), FILE_GUILDCOMBAT_TEXT_6 );
					
					CScript scanner;
					if( scanner.Load( "Client\\"+strnotice ) == FALSE )
					{
						SAFE_DELETE(g_WndMng.m_pWndGuildCombatBoard);
						break;
					}
					
					g_WndMng.m_pWndGuildCombatBoard->SetString( scanner.m_pProg  );					
				}								
			}
			break;
		// ½ÅÃ»±Ý ¹ÝÈ¯
		case MMI_GUILDCOMBAT_PENYA_RETURN:
			{
			}
			break;
		// »ó±Ý¹Þ±â
		case MMI_GUILDCOMBAT_JACKPOT:
			{
				CGuild* pGuild = g_pPlayer->GetGuild();

				if( pGuild )
				{
					if( pGuild->IsMaster( g_pPlayer->m_idPlayer ) )
						g_DPlay.SendGCGetPenyaGuild();				
				}
			}
			break;
		// »ó±Ý&»óÇ° ¾È³»
		case MMI_GUILDCOMBAT_JACKPOT2:
			{
				SAFE_DELETE(g_WndMng.m_pWndGuildCombatBoard);

#if __VER >= 11 // __GUILD_COMBAT_1TO1
				g_WndMng.m_pWndGuildCombatBoard = new CWndGuildCombatBoard(0);
#else //__GUILD_COMBAT_1TO1
				g_WndMng.m_pWndGuildCombatBoard = new CWndGuildCombatBoard;
#endif //__GUILD_COMBAT_1TO1

				if( g_WndMng.m_pWndGuildCombatBoard )
				{
					g_WndMng.m_pWndGuildCombatBoard->Initialize();

					CString strnotice;
					strnotice = GetLangFileName( ::GetLanguage(), FILE_GUILDCOMBAT_TEXT_5 );
					
					CScript scanner;
					if( scanner.Load( "Client\\"+strnotice ) == FALSE )
					{
						SAFE_DELETE(g_WndMng.m_pWndGuildCombatBoard);
						break;
					}
					
					g_WndMng.m_pWndGuildCombatBoard->SetString( scanner.m_pProg  );					
				}
			}
			break;
		// º£½ºÆ® ÇÃ·¹ÀÌ¾î »ó±Ý¹Þ±â
		case MMI_GUILDCOMBAT_BESTPLAYER:
			{
				g_DPlay.SendGCGetPenyaPlayer();
			}
			break;
		// Âü°¡¾È³»
		case MMI_GUILDCOMBAT_INFO_BOARD1:
			{
				SAFE_DELETE(g_WndMng.m_pWndGuildCombatBoard);
				
#if __VER >= 11 // __GUILD_COMBAT_1TO1
				g_WndMng.m_pWndGuildCombatBoard = new CWndGuildCombatBoard(0);
#else //__GUILD_COMBAT_1TO1
				g_WndMng.m_pWndGuildCombatBoard = new CWndGuildCombatBoard;
#endif //__GUILD_COMBAT_1TO1
				
				if( g_WndMng.m_pWndGuildCombatBoard )
				{
					g_WndMng.m_pWndGuildCombatBoard->Initialize();
					
					CString strnotice;
					strnotice = GetLangFileName( ::GetLanguage(), FILE_GUILDCOMBAT_TEXT_1 );
					
					CScript scanner;
					if( scanner.Load( "Client\\"+strnotice ) == FALSE )
					{
						SAFE_DELETE(g_WndMng.m_pWndGuildCombatBoard);
						break;
					}
					
					g_WndMng.m_pWndGuildCombatBoard->SetString( scanner.m_pProg  );					
				}
			}
			break;
		// ±âº»±ÔÄ¢
		case MMI_GUILDCOMBAT_INFO_BOARD2:
			{
				SAFE_DELETE(g_WndMng.m_pWndGuildCombatBoard);
				
#if __VER >= 11 // __GUILD_COMBAT_1TO1
				g_WndMng.m_pWndGuildCombatBoard = new CWndGuildCombatBoard(0);
#else //__GUILD_COMBAT_1TO1
				g_WndMng.m_pWndGuildCombatBoard = new CWndGuildCombatBoard;
#endif //__GUILD_COMBAT_1TO1
				
				if( g_WndMng.m_pWndGuildCombatBoard )
				{
					g_WndMng.m_pWndGuildCombatBoard->Initialize();
					
					CString strnotice;
					strnotice = GetLangFileName( ::GetLanguage(), FILE_GUILDCOMBAT_TEXT_2 );
					
					CScript scanner;
					if( scanner.Load( "Client\\"+strnotice ) == FALSE )
					{
						SAFE_DELETE(g_WndMng.m_pWndGuildCombatBoard);
						break;
					}
					
					g_WndMng.m_pWndGuildCombatBoard->SetString( scanner.m_pProg  );					
				}
			}
			break;
		// ½Â¸®Á¶°Ç
		case MMI_GUILDCOMBAT_INFO_BOARD3:
			{
				SAFE_DELETE(g_WndMng.m_pWndGuildCombatBoard);
				
#if __VER >= 11 // __GUILD_COMBAT_1TO1
				g_WndMng.m_pWndGuildCombatBoard = new CWndGuildCombatBoard(0);
#else //__GUILD_COMBAT_1TO1
				g_WndMng.m_pWndGuildCombatBoard = new CWndGuildCombatBoard;
#endif //__GUILD_COMBAT_1TO1
				
				if( g_WndMng.m_pWndGuildCombatBoard )
				{
					g_WndMng.m_pWndGuildCombatBoard->Initialize();
					
					CString strnotice;
					strnotice = GetLangFileName( ::GetLanguage(), FILE_GUILDCOMBAT_TEXT_3 );
					
					CScript scanner;
					if( scanner.Load( "Client\\"+strnotice ) == FALSE )
					{
						SAFE_DELETE(g_WndMng.m_pWndGuildCombatBoard);
						break;
					}
					
					g_WndMng.m_pWndGuildCombatBoard->SetString( scanner.m_pProg  );					
				}
			}
			break;
#if __VER >= 11 // __GUILD_COMBAT_1TO1
		case MMI_GUILDCOMBAT_1TO1_OFFER:
			g_DPlay.SendGC1to1TenderOpenWnd();
			break;
		case MMI_GUILDCOMBAT_1TO1_CANCEL:
			{
				CWndGuildWarCancelConfirm* pWndGuildCombat = new CWndGuildWarCancelConfirm(1);

				if(pWndGuildCombat)
					pWndGuildCombat->Initialize( NULL );
			}
			break;
		case MMI_GUILDCOMBAT_1TO1_OFFERSTATE:
			g_DPlay.SendGC1to1TenderView();
			break;
		case MMI_GUILDCOMBAT_1TO1_SELECTION:
			g_DPlay.SendGC1to1MemberLienUpOpenWnd();
			break;
		case MMI_GUILDCOMBAT_1TO1_ENTRANCE:
			{
				CWndGuildWarJoinConfirm* pWndGuildCombat = new CWndGuildWarJoinConfirm(1);
				
				if(pWndGuildCombat)
					pWndGuildCombat->Initialize( NULL );
			}
			break;
		case MMI_GUILDCOMBAT_1TO1_GUIDE_TEX:
			{
				SAFE_DELETE(g_WndMng.m_pWndGuildCombatBoard);
				g_WndMng.m_pWndGuildCombatBoard = new CWndGuildCombatBoard(1);
				
				if( g_WndMng.m_pWndGuildCombatBoard )
				{
					g_WndMng.m_pWndGuildCombatBoard->Initialize();
					
					CString strnotice;
					strnotice = GetLangFileName( ::GetLanguage(), FILE_GUILDCOMBAT_1TO1_TEXT_4 );
					
					CScript scanner;
					if( scanner.Load( "Client\\"+strnotice ) == FALSE )
					{
						SAFE_DELETE(g_WndMng.m_pWndGuildCombatBoard);
						break;
					}
					
					g_WndMng.m_pWndGuildCombatBoard->SetString( scanner.m_pProg  );					
				}
			}
			break;
		case MMI_GUILDCOMBAT_1TO1_GUIDE_PRIZE:
			{
				SAFE_DELETE(g_WndMng.m_pWndGuildCombatBoard);
				g_WndMng.m_pWndGuildCombatBoard = new CWndGuildCombatBoard(1);
				
				if( g_WndMng.m_pWndGuildCombatBoard )
				{
					g_WndMng.m_pWndGuildCombatBoard->Initialize();
					
					CString strnotice;
					strnotice = GetLangFileName( ::GetLanguage(), FILE_GUILDCOMBAT_1TO1_TEXT_5 );
					
					CScript scanner;
					if( scanner.Load( "Client\\"+strnotice ) == FALSE )
					{
						SAFE_DELETE(g_WndMng.m_pWndGuildCombatBoard);
						break;
					}
					
					g_WndMng.m_pWndGuildCombatBoard->SetString( scanner.m_pProg  );					
				}
			}
			break;
		case MMI_GUILDCOMBAT_1TO1_GUIDE_ENTRY:
			{
				SAFE_DELETE(g_WndMng.m_pWndGuildCombatBoard);
				g_WndMng.m_pWndGuildCombatBoard = new CWndGuildCombatBoard(1);
				
				if( g_WndMng.m_pWndGuildCombatBoard )
				{
					g_WndMng.m_pWndGuildCombatBoard->Initialize();
					
					CString strnotice;
					strnotice = GetLangFileName( ::GetLanguage(), FILE_GUILDCOMBAT_1TO1_TEXT_1 );
					
					CScript scanner;
					if( scanner.Load( "Client\\"+strnotice ) == FALSE )
					{
						SAFE_DELETE(g_WndMng.m_pWndGuildCombatBoard);
						break;
					}
					
					g_WndMng.m_pWndGuildCombatBoard->SetString( scanner.m_pProg  );					
				}
			}
			break;
		case MMI_GUILDCOMBAT_1TO1_GUIDE_RULE:
			{
				SAFE_DELETE(g_WndMng.m_pWndGuildCombatBoard);
				g_WndMng.m_pWndGuildCombatBoard = new CWndGuildCombatBoard(1);
				
				if( g_WndMng.m_pWndGuildCombatBoard )
				{
					g_WndMng.m_pWndGuildCombatBoard->Initialize();
					
					CString strnotice;
					strnotice = GetLangFileName( ::GetLanguage(), FILE_GUILDCOMBAT_1TO1_TEXT_2 );
					
					CScript scanner;
					if( scanner.Load( "Client\\"+strnotice ) == FALSE )
					{
						SAFE_DELETE(g_WndMng.m_pWndGuildCombatBoard);
						break;
					}
					
					g_WndMng.m_pWndGuildCombatBoard->SetString( scanner.m_pProg  );					
				}
			}
			break;
		case MMI_GUILDCOMBAT_1TO1_GUIDE_WIN:
			{
				SAFE_DELETE(g_WndMng.m_pWndGuildCombatBoard);
				g_WndMng.m_pWndGuildCombatBoard = new CWndGuildCombatBoard(1);
				
				if( g_WndMng.m_pWndGuildCombatBoard )
				{
					g_WndMng.m_pWndGuildCombatBoard->Initialize();
					
					CString strnotice;
					strnotice = GetLangFileName( ::GetLanguage(), FILE_GUILDCOMBAT_1TO1_TEXT_3 );
					
					CScript scanner;
					if( scanner.Load( "Client\\"+strnotice ) == FALSE )
					{
						SAFE_DELETE(g_WndMng.m_pWndGuildCombatBoard);
						break;
					}
					
					g_WndMng.m_pWndGuildCombatBoard->SetString( scanner.m_pProg  );					
				}
			}
			break;
		case MMI_GUILDCOMBAT_1TO1_REPAYMENT:
			{
				g_DPlay.SendGC1to1TenderFailed();
			}
			break;
#endif //__GUILD_COMBAT_1TO1
#if __VER >= 12 // __SECRET_ROOM
		case MMI_SECRET_OFFER:
			{
				g_DPlay.SendSecretRoomTenderOpenWnd();
			}
			break;
		case MMI_SECRET_CANCEL:
			{
				CWndSecretRoomCancelConfirm* pWndSecretRoomCancelConfirm = new CWndSecretRoomCancelConfirm;

				if(pWndSecretRoomCancelConfirm)
					pWndSecretRoomCancelConfirm->Initialize( NULL );
			}
			break;
		case MMI_SECRET_OFFERSTATE:
			{
				g_DPlay.SendSecretRoomTenderView();
			}
			break;
		case MMI_SECRET_SELECTION:
			{
				g_DPlay.SendSecretRoomLineUpOpenWnd();
			}
			break;
		case MMI_SECRET_BOARD:
			{
				SAFE_DELETE(g_WndMng.m_pWndSecretRoomBoard);
				g_WndMng.m_pWndSecretRoomBoard = new CWndSecretRoomBoard;
				
				if( g_WndMng.m_pWndSecretRoomBoard )
				{
					g_WndMng.m_pWndSecretRoomBoard->Initialize();			
					g_WndMng.m_pWndSecretRoomBoard->SetString();					
				}								
				
			}
			break;
		case MMI_SECRET_ENTRANCE:
			{
				for(int i=0; i<MAX_KILLCOUNT_CIPHERS; i++)
				{
					m_stKillCountCiphers[i].bDrawMyGuildKillCount = TRUE;
					m_stKillCountCiphers[i].szMyGuildKillCount = '0';
					m_stKillCountCiphers[i].ptPos = CPoint(0,0);
					m_stKillCountCiphers[i].fScaleX = 1.0f;
					m_stKillCountCiphers[i].fScaleY = 1.0f;
					m_stKillCountCiphers[i].nAlpha = 255;
				}

				if(g_WndMng.m_pWndSecretRoomMsg)
					SAFE_DELETE( g_WndMng.m_pWndSecretRoomMsg );

				g_DPlay.SendSecretRoomEntrance();
			}
			break;
		case MMI_SECRET_TAXRATES_CHECK:
			{
				SAFE_DELETE(g_WndMng.m_pWndSecretRoomCheckTaxRate);
				g_WndMng.m_pWndSecretRoomCheckTaxRate = new CWndSecretRoomCheckTaxRate;

				if(g_WndMng.m_pWndSecretRoomCheckTaxRate)
					g_WndMng.m_pWndSecretRoomCheckTaxRate->Initialize(NULL);
			}
			break;
#if __VER >= 12 // __TAX
		case MMI_SECRET_ENTRANCE_1:
			{
				g_DPlay.SendTeleportToSecretRoomDungeon();
			}
			break;
#endif // __TAX

#endif //__SECRET_ROOM
#if __VER >= 11 // __SYS_IDENTIFY
		case MMI_LVREQDOWN_CANCEL:
			{
				CWndBase* pWndBaseBuf = g_WndMng.GetWndBase( APP_LVREQDOWN );
				if( pWndBaseBuf )
				{
					g_WndMng.PutString( prj.GetText(TID_GAME_WND_OVERLAPED), NULL, prj.GetTextColor(TID_GAME_WND_OVERLAPED) );
					break;
				}
				
				SAFE_DELETE( g_WndMng.m_pWndLvReqDown );
				g_WndMng.m_pWndLvReqDown = new CWndLvReqDown;
				//g_WndMng.m_pWndLvReqDown->Initialize();
				g_WndMng.m_pWndLvReqDown->Initialize( &g_WndMng, APP_LVREQDOWN );
			}
			break;

		case MMI_ITEM_AWAKENING:
			{
				CWndBase* pWndBaseBuf = g_WndMng.GetWndBase( APP_AWAKENING );
				if( pWndBaseBuf )
				{
					g_WndMng.PutString( prj.GetText(TID_GAME_WND_OVERLAPED), NULL, prj.GetTextColor(TID_GAME_WND_OVERLAPED) );
					break;
				}
				
				SAFE_DELETE( g_WndMng.m_pWndAwakening );
				g_WndMng.m_pWndAwakening = new CWndAwakening;
				//g_WndMng.m_pWndAwakening->Initialize();	
				g_WndMng.m_pWndAwakening->Initialize( &g_WndMng, APP_AWAKENING );
			}
			break;

		case MMI_BLESSING_CANCEL:
			{
				CWndBase* pWndBaseBuf = g_WndMng.GetWndBase( APP_CANCEL_BLESSING );
				if( pWndBaseBuf )
				{
					g_WndMng.PutString( prj.GetText(TID_GAME_WND_OVERLAPED), NULL, prj.GetTextColor(TID_GAME_WND_OVERLAPED) );
					break;
				}
				
				SAFE_DELETE( g_WndMng.m_pWndBlessingCancel );
				g_WndMng.m_pWndBlessingCancel = new CWndBlessingCancel;
				//g_WndMng.m_pWndAwakening->Initialize();	
				g_WndMng.m_pWndBlessingCancel->Initialize( &g_WndMng, APP_CANCEL_BLESSING );
			}
			break;
#endif	// __SYS_IDENTIFY
#ifdef __JEFF_11
		case MMI_PET_RES:
			{
				CWndBase* pWndBaseBuf = g_WndMng.GetWndBase(APP_PET_RES);
				if( pWndBaseBuf )
				{
					g_WndMng.PutString( prj.GetText(TID_GAME_WND_OVERLAPED), NULL, prj.GetTextColor(TID_GAME_WND_OVERLAPED) );
					break;
				}
				
				SAFE_DELETE(g_WndMng.m_pPetRes);
				g_WndMng.m_pPetRes = new CWndPetRes;
				//g_WndMng.m_pPetRes->Initialize();
				g_WndMng.m_pPetRes->Initialize( &g_WndMng, APP_PET_RES );
			}
			break;
#endif
#if __VER >= 13 // __RAINBOW_RACE
		case MMI_LORD_RAINBOWAPPLICATION:
			{
				g_DPlay.SendRainbowRaceApplicationOpenWnd();
			}
			break;
		case MMI_LORD_RAINBOWWAIT:
			{
				if(g_WndMng.m_pWndRainbowRaceInfo)
					SAFE_DELETE(g_WndMng.m_pWndRainbowRaceInfo);

				g_WndMng.m_pWndRainbowRaceInfo = new CWndRainbowRaceInfo;

				if(g_WndMng.m_pWndRainbowRaceInfo)
					g_WndMng.m_pWndRainbowRaceInfo->Initialize(NULL);
			}
			break;
		case MMI_LORD_RAINBOWRULE:
			{
				if(g_WndMng.m_pWndRainbowRaceRule)
					SAFE_DELETE(g_WndMng.m_pWndRainbowRaceRule);

				g_WndMng.m_pWndRainbowRaceRule = new CWndRainbowRaceRule;

				if(g_WndMng.m_pWndRainbowRaceRule)
					g_WndMng.m_pWndRainbowRaceRule->Initialize(NULL);
			}
			break;
		case MMI_LORD_RAINBOWTOPTEN:
			{
				g_DPlay.SendRainbowRacePrevRankingOpenWnd();
			}
			break;
		case MMI_LORD_RAINBOWWIN:
			{
				if(g_WndMng.m_pWndRainbowRacePrize)
					SAFE_DELETE(g_WndMng.m_pWndRainbowRacePrize);

				g_WndMng.m_pWndRainbowRacePrize = new CWndRainbowRacePrize;

				if(g_WndMng.m_pWndRainbowRacePrize)
					g_WndMng.m_pWndRainbowRacePrize->Initialize(NULL);
			}
			break;
		case MMI_LORD_RAINBOWEND:
			{
				g_DPlay.SendRainbowRaceReqFinish();
			}
			break;
		case MMI_LORD_RAINBOW_KAWIBAWIBO:
			{
				CRainbowRace::GetInstance()->SendMinigamePacket( RMG_GAWIBAWIBO, MP_OPENWND );
			}
			break;
		case MMI_LORD_RAINBOW_DICE:
			{
				CRainbowRace::GetInstance()->SendMinigamePacket( RMG_DICEPLAY, MP_OPENWND );
			}
			break;
		case MMI_LORD_RAINBOW_ARITHMETIC:
			{
				CRainbowRace::GetInstance()->SendMinigamePacket( RMG_ARITHMATIC, MP_OPENWND );
			}
			break;		
		case MMI_LORD_RAINBOW_STOPWATCH:
			{
				CRainbowRace::GetInstance()->SendMinigamePacket( RMG_STOPWATCH, MP_OPENWND );
			}
			break;
		case MMI_LORD_RAINBOW_TYPING:
			{
				CRainbowRace::GetInstance()->SendMinigamePacket( RMG_TYPING, MP_OPENWND );
			}
			break;
		case MMI_LORD_RAINBOW_CARD:
			{
				CRainbowRace::GetInstance()->SendMinigamePacket( RMG_PAIRGAME, MP_OPENWND );
			}
			break;
		case MMI_LORD_RAINBOW_LADDER:
			{
				CRainbowRace::GetInstance()->SendMinigamePacket( RMG_LADDER, MP_OPENWND );
			}
			break;
#endif //__RAINBOW_RACE
		case MMI_POST:
			{
				CWndBase* pWndBaseBuf = g_WndMng.GetWndBase( APP_TRADE );
				
				if( pWndBaseBuf )
				{
					g_WndMng.PutString( prj.GetText( TID_GAME_TRADENOTPOST ), NULL, prj.GetTextColor(TID_GAME_TRADENOTPOST ) );
					break;
				}
				pWndBaseBuf = g_WndMng.GetWndBase( APP_POST );
				if( pWndBaseBuf )
				{
					g_WndMng.PutString( prj.GetText( TID_MAIL_OTHERWORK ), NULL, prj.GetTextColor(TID_MAIL_OTHERWORK ) );
					break;
				}		
				pWndBaseBuf = g_WndMng.GetWndBase( APP_COMMON_BANK );
				if( pWndBaseBuf )
				{
					g_WndMng.PutString( prj.GetText( TID_GAME_BANKTRADESELF ), NULL, prj.GetTextColor(TID_GAME_BANKTRADESELF ) );
					break;
				}
				pWndBaseBuf = g_WndMng.GetWndBase( APP_CONFIRM_BANK );
				if( pWndBaseBuf )
				{
					g_WndMng.PutString( prj.GetText(TID_GAME_BANKSTILLUSING ), NULL, prj.GetTextColor(TID_GAME_BANKSTILLUSING ) );
					break;
				}
				pWndBaseBuf = g_WndMng.GetWndBase( APP_GUILD_BANK );
				if( pWndBaseBuf )
				{
					g_WndMng.PutString( prj.GetText( TID_GAME_BANKSTILLUSING ), NULL, prj.GetTextColor(TID_GAME_BANKSTILLUSING ) );
					break;
				}
				pWndBaseBuf = g_WndMng.GetWndBase( APP_BANK_PASSWORD );
				if( pWndBaseBuf )
				{
					//g_WndMng.PutString( "ÀÌ¹Ì ÀºÇàÀ» ÀÌ¿ëÁßÀÔ´Ï´Ù", NULL, 0xffffff00 );
					g_WndMng.PutString( prj.GetText( TID_GAME_BANKSTILLUSING ), NULL, prj.GetTextColor(TID_GAME_BANKSTILLUSING ) );
					break;
				}				
				pWndBaseBuf = g_WndMng.GetWndBase( APP_REPAIR );
				if( pWndBaseBuf )
				{
					//g_WndMng.PutString( "¾ÆÀÌÅÛ ¼ö¸®ÁßÀÌ¹Ç·Î ÀÌ¿ëÇÒ¼ö°¡ ¾ø½À´Ï´Ù", NULL, 0xffffff00 );
					g_WndMng.PutString( prj.GetText( TID_GAME_REPAIR_NOACTION ), NULL, prj.GetTextColor(TID_GAME_REPAIR_NOACTION  ) );
					break;
				}
				pWndBaseBuf = g_WndMng.GetWndBase( APP_SHOP_ );
				if( pWndBaseBuf )
				{
					//g_WndMng.PutString( "»ó°Å·¡ÁßÀÌ¹Ç·Î Çì¾î¼¥À» ÀÌ¿ëÇÒ¼ö°¡ ¾ø½À´Ï´Ù", NULL, 0xffffff00 );
					g_WndMng.PutString( prj.GetText( TID_GAME_TRADENOTBEAUTYSHOP ), NULL, prj.GetTextColor(TID_GAME_TRADENOTBEAUTYSHOP ) );
					break;
				}
#if __VER >= 8 // __CSC_VER8_4
				pWndBaseBuf = g_WndMng.GetWndBase( APP_BEAUTY_SHOP_SKIN );
				if( pWndBaseBuf )
				{
					//g_WndMng.PutString( "ÀÌ¹Ì ¸ÞÀÌÅ©¾÷À» ÀÌ¿ëÁßÀÔ´Ï´Ù", NULL, 0xffffff00 );
					g_WndMng.PutString( prj.GetText(TID_GAME_FACESHOPUSING), NULL, prj.GetTextColor(TID_GAME_FACESHOPUSING) );
					break;
				}
				pWndBaseBuf = g_WndMng.GetWndBase( APP_BEAUTY_SHOP_EX );
#else
				pWndBaseBuf = g_WndMng.GetWndBase( APP_BEAUTY_SHOP );
#endif //__CSC_VER8_4
				if( pWndBaseBuf )
				{
					//g_WndMng.PutString( "ÀÌ¹Ì Çì¾î¼¥À» ÀÌ¿ëÁßÀÔ´Ï´Ù", NULL, 0xffffff00 );
					g_WndMng.PutString( prj.GetText(TID_GAME_BEAUTYSHOPUSING), NULL, prj.GetTextColor(TID_GAME_BEAUTYSHOPUSING) );
					break;
				}
#if __VER >= 8 //__CSC_VER8_5
				pWndBaseBuf = g_WndMng.GetWndBase( APP_SUMMON_ANGEL );
				if( pWndBaseBuf )
				{
					//Summon Angel Using
					g_WndMng.PutString( prj.GetText(TID_GAME_SUMMONANGELUSING), NULL, prj.GetTextColor(TID_GAME_SUMMONANGELUSING) );
					break;
				}
#endif //__CSC_VER8_4			
				g_WndMng.CreateApplet( APP_INVENTORY );
				
				SAFE_DELETE( g_WndMng.m_pWndPost );
				g_WndMng.m_pWndPost = new CWndPost;
				g_WndMng.m_pWndPost->Initialize( NULL, APP_POST );	
			}
			break;
		case MMI_BEAUTYSHOP:
			{
				CWndBase* pWndBaseBuf = g_WndMng.GetWndBase( APP_TRADE );
				if( pWndBaseBuf )
				{
					g_WndMng.PutString( prj.GetText( TID_GAME_TRADENOTBEAUTYSHOP ), NULL, prj.GetTextColor(TID_GAME_TRADENOTBEAUTYSHOP ) );
					break;
				}
				pWndBaseBuf = g_WndMng.GetWndBase( APP_REPAIR );
				if( pWndBaseBuf )
				{
					g_WndMng.PutString( prj.GetText( TID_GAME_REPAIR_NOACTION ), NULL, prj.GetTextColor(TID_GAME_REPAIR_NOACTION  ) );
					break;
				}
				pWndBaseBuf = g_WndMng.GetWndBase( APP_SHOP_ );
				if( pWndBaseBuf )
				{
					g_WndMng.PutString( prj.GetText( TID_GAME_TRADENOTBEAUTYSHOP ), NULL, prj.GetTextColor(TID_GAME_TRADENOTBEAUTYSHOP ) );
					break;
				}
#if __VER >= 8 // __CSC_VER8_4
				pWndBaseBuf = g_WndMng.GetWndBase( APP_BEAUTY_SHOP_SKIN );
				if( pWndBaseBuf )
				{
					g_WndMng.PutString( prj.GetText(TID_GAME_FACESHOPUSING), NULL, prj.GetTextColor(TID_GAME_FACESHOPUSING) );
					break;
				}
				pWndBaseBuf = g_WndMng.GetWndBase( APP_BEAUTY_SHOP_EX );
#else
				pWndBaseBuf = g_WndMng.GetWndBase( APP_BEAUTY_SHOP );
#endif //__CSC_VER8_4
				if( pWndBaseBuf )
				{
					g_WndMng.PutString( prj.GetText(TID_GAME_BEAUTYSHOPUSING), NULL, prj.GetTextColor(TID_GAME_BEAUTYSHOPUSING) );
					break;
				}
#if __VER >= 8 // __CSC_VER8_5
				pWndBaseBuf = g_WndMng.GetWndBase( APP_SUMMON_ANGEL );
				if( pWndBaseBuf )
				{
					//Summon Angel Using
					g_WndMng.PutString( prj.GetText(TID_GAME_SUMMONANGELUSING), NULL, prj.GetTextColor(TID_GAME_SUMMONANGELUSING) );
					break;
				}
#endif //__CSC_VER8_5
#if __VER >= 8 // __CSC_VER8_4
				BYTE pbyFlag;
				if(g_pPlayer->GetEquipFlag(PARTS_HAT, &pbyFlag) || g_pPlayer->GetEquipFlag(PARTS_CAP, &pbyFlag))
				{
					//°¡¹ß ¹× ±âÅ¸ ¸Ó¸®¿¡ ¾²´Â ¾ÆÀÌÅÛ Âø¿ë ½Ã ÁøÀÔÀÌ ¾ÈµÊ.
					g_WndMng.PutString( prj.GetText(TID_GAME_NOTREADY_USESHOP), NULL, prj.GetTextColor(TID_GAME_NOTREADY_USESHOP) );
					break;					
				}
#endif //__CSC_VER8_4

#if __VER >= 8 // __CSC_VER8_4
#ifdef __NEWYEARDAY_EVENT_COUPON
				/*
				//Çì¾î Ã¼ÀÎÁö ±³È¯±ÇÀ» ¼ÒÁöÇÏ¿´À» °æ¿ì.
				if(g_pPlayer->m_Inventory.GetAtItemId( II_SYS_SYS_SCR_HAIRCHANGE ))
				{
					if(g_WndMng.m_pWndUseCouponConfirm == NULL)
					{
						g_WndMng.m_pWndUseCouponConfirm = new CWndUseCouponConfirm;
						g_WndMng.m_pWndUseCouponConfirm->SetInfo(APP_BEAUTY_SHOP_EX, 0);
						g_WndMng.m_pWndUseCouponConfirm->Initialize(this);
					}
				}
				else
				*/
				{
					g_WndMng.CreateApplet( APP_INVENTORY );			
					SAFE_DELETE( g_WndMng.m_pWndBeautyShop );
					g_WndMng.m_pWndBeautyShop = new CWndBeautyShop;
					g_WndMng.m_pWndBeautyShop->Initialize( NULL, APP_BEAUTY_SHOP_EX );
				}
#else //__NEWYEARDAY_EVENT_COUPON
				g_WndMng.CreateApplet( APP_INVENTORY );				
				SAFE_DELETE( g_WndMng.m_pWndBeautyShop );				
				g_WndMng.m_pWndBeautyShop = new CWndBeautyShop;
				g_WndMng.m_pWndBeautyShop->Initialize( NULL, APP_BEAUTY_SHOP_EX );
#endif //__NEWYEARDAY_EVENT_COUPON
#else //__CSC_VER8_4
				g_WndMng.CreateApplet( APP_INVENTORY );				
				SAFE_DELETE( g_WndMng.m_pWndBeautyShop );				
				g_WndMng.m_pWndBeautyShop = new CWndBeautyShop;
				g_WndMng.m_pWndBeautyShop->Initialize( NULL, APP_BEAUTY_SHOP );
#endif //__CSC_VER8_4
			}
			break;
#if __VER >= 8 // __CSC_VER8_4
		case MMI_BEAUTYSHOP_SKIN:
			{
				CWndBase* pWndBaseBuf = g_WndMng.GetWndBase( APP_TRADE );
				if( pWndBaseBuf )
				{
					g_WndMng.PutString( prj.GetText( TID_GAME_TRADENOTFACESHOP ), NULL, prj.GetTextColor(TID_GAME_TRADENOTFACESHOP ) );
					break;
				}
				pWndBaseBuf = g_WndMng.GetWndBase( APP_REPAIR );
				if( pWndBaseBuf )
				{
					g_WndMng.PutString( prj.GetText( TID_GAME_TRADENOTFACESHOP ), NULL, prj.GetTextColor(TID_GAME_TRADENOTFACESHOP  ) );
					break;
				}
				pWndBaseBuf = g_WndMng.GetWndBase( APP_SHOP_ );
				if( pWndBaseBuf )
				{
					g_WndMng.PutString( prj.GetText( TID_GAME_TRADENOTFACESHOP ), NULL, prj.GetTextColor(TID_GAME_TRADENOTFACESHOP ) );
					break;
				}
				pWndBaseBuf = g_WndMng.GetWndBase( APP_BEAUTY_SHOP_EX );
				if( pWndBaseBuf )
				{
					g_WndMng.PutString( prj.GetText(TID_GAME_BEAUTYSHOPUSING), NULL, prj.GetTextColor(TID_GAME_FACESHOPUSING) );
					break;
				}
				pWndBaseBuf = g_WndMng.GetWndBase( APP_BEAUTY_SHOP_SKIN );
				if( pWndBaseBuf )
				{
					g_WndMng.PutString( prj.GetText(TID_GAME_FACESHOPUSING), NULL, prj.GetTextColor(TID_GAME_FACESHOPUSING) );
					break;
				}
#if __VER >= 8 // __CSC_VER8_5
				pWndBaseBuf = g_WndMng.GetWndBase( APP_SUMMON_ANGEL );
				if( pWndBaseBuf )
				{
					//Summon Angel Using
					g_WndMng.PutString( prj.GetText(TID_GAME_FACESHOPUSING), NULL, prj.GetTextColor(TID_GAME_FACESHOPUSING) );
					break;
				}
#endif //__CSC_VER8_5
				BYTE pbyFlag;
				if(g_pPlayer->GetEquipFlag(PARTS_HAT, &pbyFlag) || g_pPlayer->GetEquipFlag(PARTS_CAP, &pbyFlag))				
				{
					//°¡¹ß ¹× ±âÅ¸ ¸Ó¸®¿¡ ¾²´Â ¾ÆÀÌÅÛ Âø¿ë ½Ã ÁøÀÔÀÌ ¾ÈµÊ.
					g_WndMng.PutString( prj.GetText(TID_GAME_NOTREADY_USESHOP), NULL, prj.GetTextColor(TID_GAME_NOTREADY_USESHOP) );
					break;					
				}

#ifdef __NEWYEARDAY_EVENT_COUPON
				/*
				//¸ÞÀÌÅ©¾÷ ¹«·á ÀÌ¿ë±ÇÀ» ¼ÒÁöÇÏ¿´À» °æ¿ì.
				if(g_pPlayer->m_Inventory.GetAtItemId( II_SYS_SYS_SCR_FACEOFFFREE ))
				{
					if(g_WndMng.m_pWndUseCouponConfirm == NULL)
					{
						g_WndMng.m_pWndUseCouponConfirm = new CWndUseCouponConfirm;
						g_WndMng.m_pWndUseCouponConfirm->SetInfo(APP_BEAUTY_SHOP_SKIN, 0);
						g_WndMng.m_pWndUseCouponConfirm->Initialize(this);
					}
				}
				else
				*/
				{
					g_WndMng.CreateApplet( APP_INVENTORY );
					SAFE_DELETE( g_WndMng.m_pWndFaceShop );
					g_WndMng.m_pWndFaceShop = new CWndFaceShop;
					g_WndMng.m_pWndFaceShop->Initialize( NULL, APP_BEAUTY_SHOP_SKIN );
				}
#else //__NEWYEARDAY_EVENT_COUPON
				g_WndMng.CreateApplet( APP_INVENTORY );				
				SAFE_DELETE( g_WndMng.m_pWndFaceShop );
				g_WndMng.m_pWndFaceShop = new CWndFaceShop;
				g_WndMng.m_pWndFaceShop->Initialize( NULL, APP_BEAUTY_SHOP_SKIN );
#endif //__NEWYEARDAY_EVENT_COUPON
			}
			break;
#endif //__CSC_VER8_4
#if __VER >= 8 // __CSC_VER8_5
		case MMI_SUMMON_ANGEL:
			{
				CWndBase* pWndBaseBuf = g_WndMng.GetWndBase( APP_TRADE );
				if( pWndBaseBuf )
				{
					g_WndMng.PutString( prj.GetText( TID_GAME_TRADENOTSUMMONANGEL ), NULL, prj.GetTextColor(TID_GAME_TRADENOTSUMMONANGEL ) );
					break;
				}
				pWndBaseBuf = g_WndMng.GetWndBase( APP_REPAIR );
				if( pWndBaseBuf )
				{
					g_WndMng.PutString( prj.GetText( TID_GAME_TRADENOTSUMMONANGEL ), NULL, prj.GetTextColor(TID_GAME_TRADENOTSUMMONANGEL  ) );
					break;
				}
				pWndBaseBuf = g_WndMng.GetWndBase( APP_SHOP_ );
				if( pWndBaseBuf )
				{
					g_WndMng.PutString( prj.GetText( TID_GAME_TRADENOTSUMMONANGEL ), NULL, prj.GetTextColor(TID_GAME_TRADENOTSUMMONANGEL ) );
					break;
				}
				pWndBaseBuf = g_WndMng.GetWndBase( APP_BEAUTY_SHOP_EX );
				if( pWndBaseBuf )
				{
					g_WndMng.PutString( prj.GetText(TID_GAME_TRADENOTSUMMONANGEL), NULL, prj.GetTextColor(TID_GAME_TRADENOTSUMMONANGEL) );
					break;
				}
				pWndBaseBuf = g_WndMng.GetWndBase( APP_BEAUTY_SHOP_SKIN );
				if( pWndBaseBuf )
				{
					g_WndMng.PutString( prj.GetText(TID_GAME_TRADENOTSUMMONANGEL), NULL, prj.GetTextColor(TID_GAME_TRADENOTSUMMONANGEL) );
					break;
				}
				pWndBaseBuf = g_WndMng.GetWndBase( APP_COMMON_BANK );
				
				if( pWndBaseBuf )
				{
					g_WndMng.PutString( prj.GetText(TID_GAME_TRADENOTSUMMONANGEL ), NULL, prj.GetTextColor(TID_GAME_TRADENOTSUMMONANGEL ) );
					break;
				}

				pWndBaseBuf = g_WndMng.GetWndBase( APP_POST );
				if( pWndBaseBuf )
				{
					g_WndMng.PutString( prj.GetText(TID_GAME_TRADENOTSUMMONANGEL ), NULL, prj.GetTextColor(TID_GAME_TRADENOTSUMMONANGEL ) );
					break;
				}		
				
				pWndBaseBuf = g_WndMng.GetWndBase( APP_CONFIRM_BANK );
				if( pWndBaseBuf )
				{
					g_WndMng.PutString( prj.GetText(TID_GAME_TRADENOTSUMMONANGEL ), NULL, prj.GetTextColor(TID_GAME_TRADENOTSUMMONANGEL ) );
					break;
				}
				pWndBaseBuf = g_WndMng.GetWndBase( APP_GUILD_BANK );
				if( pWndBaseBuf )
				{
					g_WndMng.PutString( prj.GetText(TID_GAME_TRADENOTSUMMONANGEL ), NULL, prj.GetTextColor(TID_GAME_TRADENOTSUMMONANGEL ) );
					break;
				}
				pWndBaseBuf = g_WndMng.GetWndBase( APP_BANK_PASSWORD );
				if( pWndBaseBuf )
				{
					g_WndMng.PutString( prj.GetText(TID_GAME_TRADENOTSUMMONANGEL ), NULL, prj.GetTextColor(TID_GAME_TRADENOTSUMMONANGEL ) );
					break;
				}
				pWndBaseBuf = g_WndMng.GetWndBase( APP_SUMMON_ANGEL );
				if( pWndBaseBuf )
				{
					g_WndMng.PutString( prj.GetText(TID_GAME_SUMMONANGELUSING ), NULL, prj.GetTextColor(TID_GAME_SUMMONANGELUSING ) );
					break;
				}
				
				g_WndMng.CreateApplet( APP_INVENTORY );
				SAFE_DELETE( g_WndMng.m_pWndSummonAngel );
				g_WndMng.m_pWndSummonAngel = new CWndSummonAngel;

				if( g_WndMng.m_pWndSummonAngel )
				{
					CScript scanner;
				
					g_WndMng.m_pWndSummonAngel->Initialize();
					if( scanner.Load( MakePath( DIR_CLIENT,  _T( "summonAngelQuest.inc" ) ) ) == FALSE )
					{
						SAFE_DELETE(g_WndMng.m_pWndGuildCombatBoard);
						break;
					}
					g_WndMng.m_pWndSummonAngel->SetQuestText( scanner.m_pProg  );
				}
			}
			break;
#endif // __CSC_VER8_5
#ifdef __EVE_MINIGAME
		case MMI_KAWIBAWIBO:
			{
				CWndBase* pWndBaseBuf = g_WndMng.GetWndBase( APP_MINIGAME_KAWIBAWIBO );
				if( pWndBaseBuf )
				{
					g_WndMng.PutString( prj.GetText(TID_GAME_MINIGAMEUSING), NULL, prj.GetTextColor(TID_GAME_MINIGAMEUSING) );
					break;
				}

				if(g_pPlayer->m_Inventory.GetAtItemId( II_SYS_SYS_EVE_KAWIBAWIBO ))
				{
					if(g_WndMng.m_pWndKawiBawiBoGameConfirm == NULL)
					{
						g_WndMng.m_pWndKawiBawiBoGameConfirm = new CWndKawiBawiBoGameConfirm;
						g_WndMng.m_pWndKawiBawiBoGameConfirm->Initialize();
					}
				}
				else
					g_WndMng.OpenMessageBox( _T( prj.GetText(TID_GAME_KAWIBAWIBO_STARTGUID1) ) );				
			}
			break;
		case MMI_FINDWORD:
			{
				CWndBase* pWndBaseBuf = g_WndMng.GetWndBase( APP_MINIGAME_WORD );
				if( pWndBaseBuf )
				{
					g_WndMng.PutString( prj.GetText(TID_GAME_MINIGAMEUSING), NULL, prj.GetTextColor(TID_GAME_MINIGAMEUSING) );
					break;
				}
				
				g_WndMng.CreateApplet( APP_INVENTORY );
				
				SAFE_DELETE( g_WndMng.m_pWndFindWordGame );
				g_WndMng.m_pWndFindWordGame = new CWndFindWordGame;
				g_WndMng.m_pWndFindWordGame->Initialize();					
			}
			break;
		case MMI_FIVESYSTEM:
			{
				CWndBase* pWndBaseBuf = g_WndMng.GetWndBase( APP_MINIGAME_DICE );
				if( pWndBaseBuf )
				{
					g_WndMng.PutString( prj.GetText(TID_GAME_MINIGAMEUSING), NULL, prj.GetTextColor(TID_GAME_MINIGAMEUSING) );
					break;
				}
				
				SAFE_DELETE( g_WndMng.m_pWndDiceGame );
				g_WndMng.m_pWndDiceGame = new CWndDiceGame;
				g_WndMng.m_pWndDiceGame->Initialize();					
			}
			break;
		case MMI_REASSEMBLE:
			{
				CWndBase* pWndBaseBuf = g_WndMng.GetWndBase( APP_MINIGAME_PUZZLE );
				if( pWndBaseBuf )
				{
					g_WndMng.PutString( prj.GetText(TID_GAME_MINIGAMEUSING), NULL, prj.GetTextColor(TID_GAME_MINIGAMEUSING) );
					break;
				}
				
				SAFE_DELETE( g_WndMng.m_pWndPuzzleGame );
				g_WndMng.m_pWndPuzzleGame = new CWndPuzzleGame;
				g_WndMng.m_pWndPuzzleGame->Initialize();					
			}
			break;
#endif //__EVE_MINIGAME
#if __VER >= 9 // __CSC_VER9_1
		case MMI_SMELT_MIXJEWEL:
			{
				CWndBase* pWndBaseBuf = g_WndMng.GetWndBase( APP_SMELT_MIXJEWEL );
				if( pWndBaseBuf )
				{
					g_WndMng.PutString( prj.GetText(TID_GAME_WND_OVERLAPED), NULL, prj.GetTextColor(TID_GAME_WND_OVERLAPED) );
					break;
				}

				g_WndMng.CreateApplet( APP_INVENTORY );
				
				SAFE_DELETE( g_WndMng.m_pWndSmeltMixJewel );
				g_WndMng.m_pWndSmeltMixJewel = new CWndMixJewel;
				g_WndMng.m_pWndSmeltMixJewel->Initialize();					
			}
			break;
		case MMI_SMELT_JEWEL:
			{
				CWndBase* pWndBaseBuf = g_WndMng.GetWndBase( APP_SMELT_JEWEL );
				if( pWndBaseBuf )
				{
					g_WndMng.PutString( prj.GetText(TID_GAME_WND_OVERLAPED), NULL, prj.GetTextColor(TID_GAME_WND_OVERLAPED) );
					break;
				}
				
				SAFE_DELETE( g_WndMng.m_pWndSmeltJewel );
				g_WndMng.m_pWndSmeltJewel = new CWndSmeltJewel;
				g_WndMng.m_pWndSmeltJewel->Initialize();					
			}
			break;
		case MMI_SMELT_EXTRACTION:
			{
				CWndBase* pWndBaseBuf = g_WndMng.GetWndBase( APP_SMELT_EXTRACTION );
				if( pWndBaseBuf )
				{
					g_WndMng.PutString( prj.GetText(TID_GAME_WND_OVERLAPED), NULL, prj.GetTextColor(TID_GAME_WND_OVERLAPED) );
					break;
				}
				
				SAFE_DELETE( g_WndMng.m_pWndExtraction );
				g_WndMng.m_pWndExtraction = new CWndExtraction;
				g_WndMng.m_pWndExtraction->Initialize();					
			}
			break;
		case MMI_SMELT_CHANGEGWEAPON:
			{
				CWndBase* pWndBaseBuf = g_WndMng.GetWndBase( APP_SMELT_CHANGEWEAPON );
				if( pWndBaseBuf )
				{
					g_WndMng.PutString( prj.GetText(TID_GAME_CHANGE_NOWUSING), NULL, prj.GetTextColor(TID_GAME_CHANGE_NOWUSING) );
					break;
				}	

				pWndBaseBuf = g_WndMng.GetWndBase( APP_SMELT_CHANGEWEAPON );
				if( pWndBaseBuf )
				{
					g_WndMng.PutString( prj.GetText(TID_GAME_WND_OVERLAPED), NULL, prj.GetTextColor(TID_GAME_WND_OVERLAPED) );
					break;
				}
				
				SAFE_DELETE( g_WndMng.m_pWndChangeWeapon );
				g_WndMng.m_pWndChangeWeapon = new CWndChangeWeapon(WEAPON_GENERAL);
				g_WndMng.m_pWndChangeWeapon->Initialize();					
			}
			break;
		case MMI_SMELT_CHANGEUWEAPON:
			{
				CWndBase* pWndBaseBuf = g_WndMng.GetWndBase( APP_SMELT_CHANGEWEAPON );
				if( pWndBaseBuf )
				{
					g_WndMng.PutString( prj.GetText(TID_GAME_CHANGE_NOWUSING), NULL, prj.GetTextColor(TID_GAME_CHANGE_NOWUSING) );
					break;
				}

				pWndBaseBuf = g_WndMng.GetWndBase( APP_SMELT_CHANGEWEAPON );
				if( pWndBaseBuf )
				{
					g_WndMng.PutString( prj.GetText(TID_GAME_WND_OVERLAPED), NULL, prj.GetTextColor(TID_GAME_WND_OVERLAPED) );
					break;
				}	
				
				SAFE_DELETE( g_WndMng.m_pWndChangeWeapon );
				g_WndMng.m_pWndChangeWeapon = new CWndChangeWeapon(WEAPON_UNIQUE);
				g_WndMng.m_pWndChangeWeapon->Initialize();					
			}
			break;
#if __VER >= 10 //__CSC_VER9_1 -> __LEGEND
		case MMI_LEGEND_SKILLUP:
			{
				CWndBase* pWndBaseBuf = g_WndMng.GetWndBase( APP_HERO_SKILLUP );
				if( pWndBaseBuf )
				{
					g_WndMng.PutString( prj.GetText(TID_GAME_WND_OVERLAPED), NULL, prj.GetTextColor(TID_GAME_WND_OVERLAPED) );
					break;
				}
				
				SAFE_DELETE( g_WndMng.m_pWndHeroSkillUp );
				g_WndMng.m_pWndHeroSkillUp = new CWndHeroSkillUp;
				g_WndMng.m_pWndHeroSkillUp->Initialize();					
			}
			break;
#endif //__CSC_VER9_1 -> __LEGEND
#endif //__CSC_VER9_1
#if __VER >= 10 // __REMOVE_ATTRIBUTE
			case MMI_ATTRIBUTE:
			{
				CWndBase* pWndBase = g_WndMng.GetWndBase( APP_REMOVE_ATTRIBUTE );
				if( pWndBase )
				{
					g_WndMng.PutString( prj.GetText(TID_GAME_WND_OVERLAPED), NULL, prj.GetTextColor(TID_GAME_WND_OVERLAPED) );
					break;
				}
				
				SAFE_DELETE( g_WndMng.m_pWndRemoveAttribute );
				g_WndMng.m_pWndRemoveAttribute = new CWndRemoveAttribute;
				g_WndMng.m_pWndRemoveAttribute->Initialize();					
			}
			break;
#endif //__REMOVE_ATTRIBUTE
#if __VER >= 11 // __PIERCING_REMOVE
			case MMI_SMELT_REMOVE_PIERCING:
			{
#if __VER >= 12 // __CSC_VER12_4
				CWndBase* pWndBaseBuf = g_WndMng.GetWndBase( APP_SMELT_REMOVE_PIERCING_EX );
#else //__CSC_VER12_4
				CWndBase* pWndBaseBuf = g_WndMng.GetWndBase( APP_SMELT_REMOVE_PIERCING );
#endif //__CSC_VER12_4
				if( pWndBaseBuf )
				{
					g_WndMng.PutString( prj.GetText(TID_GAME_WND_OVERLAPED), NULL, prj.GetTextColor(TID_GAME_WND_OVERLAPED) );
					break;
				}
				
				SAFE_DELETE( g_WndMng.m_pWndRemovePiercing );
				g_WndMng.m_pWndRemovePiercing = new CWndRemovePiercing;
				g_WndMng.m_pWndRemovePiercing->Initialize();
			}
			break;
#endif //__PIERCING_REMOVE
#if __VER >= 12 // __CSC_VER12_4
			case MMI_SMELT_REMOVE_JEWEL:
			{
				CWndBase* pWndBaseBuf = g_WndMng.GetWndBase( APP_SMELT_REMOVE_JEWEL );
				if( pWndBaseBuf )
				{
					g_WndMng.PutString( prj.GetText(TID_GAME_WND_OVERLAPED), NULL, prj.GetTextColor(TID_GAME_WND_OVERLAPED) );
					break;
				}

				SAFE_DELETE( g_WndMng.m_pWndRemoveJewel );
				g_WndMng.m_pWndRemoveJewel = new CWndRemoveJewel;
				g_WndMng.m_pWndRemoveJewel->Initialize();
			}
			break;
#endif //__CSC_VER12_4
#if __VER >= 12 // __CSC_VER12_5
			case MMI_PET_EGG01:
			{
				CWndBase* pWndBaseBuf = g_WndMng.GetWndBase( APP_PET_TRANS_EGGS );
				if( pWndBaseBuf )
				{
					g_WndMng.PutString( prj.GetText(TID_GAME_WND_OVERLAPED), NULL, prj.GetTextColor(TID_GAME_WND_OVERLAPED) );
					break;
				}

				g_WndMng.CreateApplet( APP_INVENTORY );
				
				SAFE_DELETE( g_WndMng.m_pWndPetTransEggs );
				g_WndMng.m_pWndPetTransEggs = new CWndPetTransEggs;
				g_WndMng.m_pWndPetTransEggs->Initialize();
			}
			break;
#endif //__CSC_VER12_5
#if __VER >= 12 // __HEAVEN_TOWER
			case MMI_HEAVEN_TOWER:
			{
				CWndBase* pWndBaseBuf = g_WndMng.GetWndBase( APP_HEAVEN_TOWER );
				if( pWndBaseBuf )
				{
					g_WndMng.PutString( prj.GetText(TID_GAME_WND_OVERLAPED), NULL, prj.GetTextColor(TID_GAME_WND_OVERLAPED) );
					break;
				}

				SAFE_DELETE( g_WndMng.m_pWndHeavenTower );
				g_WndMng.m_pWndHeavenTower = new CWndHeavenTower;
				g_WndMng.m_pWndHeavenTower->Initialize();
			}
			break;
#endif //__HEAVEN_TOWER
#ifdef __NPC_BUFF
			case MMI_NPC_BUFF:
			{
				g_DPlay.SendNPCBuff(pFocusMover->m_szCharacterKey);
			}
			break;
#endif //__NPC_BUFF
		case MMI_MESSAGE:
			g_WndMng.OpenMessage( pFocusMover->GetName() );
			break;
		case MMI_ADD_MESSENGER:
			{
#ifdef __RT_1025
				if( g_WndMng.m_RTMessenger.GetFriend( pFocusMover->m_idPlayer ) )
#else	// __RT_1025
				if( g_WndMng.m_Messenger.IsFriend( pFocusMover->m_idPlayer ) )
#endif	// __RT_1025
				{
					g_WndMng.OpenMessageBox( _T( prj.GetText(TID_DIAG_0051) ) );
				}
				else
				{
					g_DPlay.SendAddFriendReqest( pFocusMover->m_idPlayer );
					CString str;
					str.Format( prj.GetText(TID_GAME_MSGINVATE), pFocusMover->GetName() );
					g_WndMng.PutString( str, NULL, prj.GetTextColor(TID_GAME_MSGINVATE) );
				}
			}
			break;
		case MMI_MARKING: // Àå¼Ò ¸¶Å· 
			g_DPlay.SendHdr( PACKETTYPE_SETLODELIGHT );
			break;
		case MMI_DIALOG: // dialog
			if( GetTickCount() - m_dwDropTime < 3000 )
				break;

			{
				CWndBase* pWndBase	= g_WndMng.GetWndVendorBase();
				if( pWndBase )
					break;
			}
			g_DPlay.SendScriptDialogReq( ( (CMover*)pFocusObj )->GetId(), NULL, 0, 0, 0, 0 );
			SAFE_DELETE( g_WndMng.m_pWndDialog );
			g_WndMng.m_pWndDialog = new CWndDialog;
			g_WndMng.m_pWndDialog->m_idMover = ((CMover*)pFocusObj)->GetId();
#if __VER >= 15 // __IMPROVE_QUEST_INTERFACE
			g_WndMng.m_pWndDialog->Initialize( &g_WndMng, APP_DIALOG_EX );
#else // __IMPROVE_QUEST_INTERFACE
			g_WndMng.m_pWndDialog->Initialize( &g_WndMng, APP_DIALOG );
#endif // __IMPROVE_QUEST_INTERFACE
			break;
#if __VER >= 12 // __LORD
	case MMI_LORD_STATE:
		SAFE_DELETE( g_WndMng.m_pWndLordState );
		g_WndMng.m_pWndLordState = new CWndLordState;
		g_WndMng.m_pWndLordState->Initialize(&g_WndMng);
		break;
	case MMI_LORD_TENDER:
		SAFE_DELETE( g_WndMng.m_pWndLordTender );
		g_WndMng.m_pWndLordTender = new CWndLordTender;
		g_WndMng.m_pWndLordTender->Initialize(&g_WndMng);
		break;
	case MMI_LORD_VOTE:
		SAFE_DELETE( g_WndMng.m_pWndLordVote );
		g_WndMng.m_pWndLordVote = new CWndLordVote;
		g_WndMng.m_pWndLordVote->Initialize(&g_WndMng);
		break;
	case MMI_LORD_EVENT:
		SAFE_DELETE( g_WndMng.m_pWndLordEvent );
		g_WndMng.m_pWndLordEvent = new CWndLordEvent;
		g_WndMng.m_pWndLordEvent->Initialize(&g_WndMng);
		break;
	case MMI_LORD_INFO:
		SAFE_DELETE( g_WndMng.m_pWndLordInfo );
		g_WndMng.m_pWndLordInfo = new CWndLordInfo;
		g_WndMng.m_pWndLordInfo->Initialize(&g_WndMng);
		break;
	case MMI_LORD_RPINFO:
		SAFE_DELETE( g_WndMng.m_pWndLordRPInfo );
		g_WndMng.m_pWndLordRPInfo = new CWndLordRPInfo;
		g_WndMng.m_pWndLordRPInfo->Initialize(&g_WndMng);
		break;
#endif
#if __VER >= 13 // __HOUSING
	case MMI_VISIT_FRIEND:
		SAFE_DELETE( g_WndMng.m_pWndRoomList );
		g_WndMng.m_pWndRoomList = new CWndRoomList;
		g_WndMng.m_pWndRoomList->Initialize(&g_WndMng);
		break;
	case MMI_RETURNTO_WORLD:
		SAFE_DELETE( g_WndMng.m_pWndQuitRoom );
		g_WndMng.m_pWndQuitRoom = new CWndQuitRoom;
		g_WndMng.m_pWndQuitRoom->Initialize(&g_WndMng);
		break;
	case MMI_VISIT_MYROOM:
		if(g_pPlayer)
			g_DPlay.SendHousingVisitRoom(g_pPlayer->m_idPlayer);
		break;
#endif // __HOUSING
#if __VER >= 12 // __PET_0519
	case MMI_PET_AWAK_CANCEL:
		SAFE_DELETE( g_WndMng.m_pWndPetAwakCancel );
		g_WndMng.m_pWndPetAwakCancel = new CWndPetAwakCancel;
		g_WndMng.m_pWndPetAwakCancel->Initialize(&g_WndMng);
		break;
#endif
#ifdef __PET_1024
	case MMI_RENAME_CANCEL:
		g_DPlay.SendClearPetName();
		break;
#endif
		case MMI_QUERYEQUIP: // »ìÆìº¸±â
			{
				if( pFocusMover && pFocusMover->IsPlayer() )
				{					
					g_DPlay.SendQueryEquip( pFocusMover->GetId() );
				}
			}
			break;

		case MMI_TRADE: //  °Å·¡ 
			{
				CWndBase* pWndBaseBuf = g_WndMng.GetWndBase( APP_COMMON_BANK );
								
				if( pWndBaseBuf )
				{
					g_WndMng.PutString( prj.GetText(TID_GAME_BANKTRADESELF ), NULL, prj.GetTextColor(TID_GAME_BANKTRADESELF ) );
					break;
				}
				pWndBaseBuf = g_WndMng.GetWndBase( APP_POST );
				if( pWndBaseBuf )
				{
					g_WndMng.PutString( prj.GetText(TID_MAIL_OTHERWORK ), NULL, prj.GetTextColor(TID_MAIL_OTHERWORK ) );
					break;
				}		
				pWndBaseBuf = g_WndMng.GetWndBase( APP_CONFIRM_BANK );
				if( pWndBaseBuf )
				{
					g_WndMng.PutString( prj.GetText(TID_GAME_BANKSTILLUSING ), NULL, prj.GetTextColor(TID_GAME_BANKSTILLUSING ) );
					break;
				}
				pWndBaseBuf = g_WndMng.GetWndBase( APP_GUILD_BANK );
				if( pWndBaseBuf )
				{
					g_WndMng.PutString( prj.GetText(TID_GAME_BANKSTILLUSING ), NULL, prj.GetTextColor(TID_GAME_BANKSTILLUSING ) );
					break;
				}
				pWndBaseBuf = g_WndMng.GetWndBase( APP_BANK_PASSWORD );
				if( pWndBaseBuf )
				{
					//g_WndMng.PutString( "ÀÌ¹Ì ÀºÇàÀ» ÀÌ¿ëÁßÀÔ´Ï´Ù", NULL, 0xffffff00 );
					g_WndMng.PutString( prj.GetText(TID_GAME_BANKSTILLUSING ), NULL, prj.GetTextColor(TID_GAME_BANKSTILLUSING ) );
					break;
				}

#if __VER >= 8 // __CSC_VER8_4
				pWndBaseBuf = g_WndMng.GetWndBase( APP_BEAUTY_SHOP_SKIN );
				if( pWndBaseBuf )
				{
					//g_WndMng.PutString( "ÀÌ¹Ì ¸ÞÀÌÅ©¾÷À» ÀÌ¿ëÁßÀÔ´Ï´Ù", NULL, 0xffffff00 );
					g_WndMng.PutString( prj.GetText(TID_GAME_FACESHOPUSING), NULL, prj.GetTextColor(TID_GAME_FACESHOPUSING) );
					break;
				}
				
				pWndBaseBuf = g_WndMng.GetWndBase( APP_BEAUTY_SHOP_EX );
#else
				pWndBaseBuf = g_WndMng.GetWndBase( APP_BEAUTY_SHOP );
#endif //__CSC_VER8_4
				if( pWndBaseBuf )
				{
					//g_WndMng.PutString( "ÀÌ¹Ì Çì¾î¼¥À» ÀÌ¿ëÁßÀÔ´Ï´Ù", NULL, 0xffffff00 );
					g_WndMng.PutString( prj.GetText(TID_GAME_BEAUTYSHOPUSING ), NULL, prj.GetTextColor(TID_GAME_BEAUTYSHOPUSING ) );
					break;
				}
#if __VER >= 8 // __CSC_VER8_5
				pWndBaseBuf = g_WndMng.GetWndBase( APP_SUMMON_ANGEL );
				if( pWndBaseBuf )
				{
					//Summon Angel Using
					g_WndMng.PutString( prj.GetText(TID_GAME_SUMMONANGELUSING), NULL, prj.GetTextColor(TID_GAME_SUMMONANGELUSING) );
					break;
				}
#endif //__CSC_VER8_5
				pWndBaseBuf = g_WndMng.GetWndBase( APP_REPAIR );
				
				if( pWndBaseBuf )
				{
					//g_WndMng.PutString( "¾ÆÀÌÅÛ ¼ö¸®ÁßÀÌ¹Ç·Î ÀÌ¿ëÇÒ¼ö°¡ ¾ø½À´Ï´Ù", NULL, 0xffffff00 );
					g_WndMng.PutString( prj.GetText( TID_GAME_REPAIR_NOACTION ), NULL, prj.GetTextColor( TID_GAME_REPAIR_NOACTION ) );
					break;
				}
				
				pWndBaseBuf = g_WndMng.GetWndBase( APP_CONFIRM_TRADE );
				if( pWndBaseBuf )
				{
			#ifndef __THAI_0525VER
					g_WndMng.PutString( prj.GetText( TID_GAME_YETTRADE ), NULL, prj.GetTextColor( TID_GAME_YETTRADE ) );
			#endif//__THAI_0525VER
					break;
				}

				pWndBaseBuf = g_WndMng.GetWndBase( APP_TRADE );	
				if( pWndBaseBuf )
				{
			#ifndef __THAI_0525VER
					g_WndMng.PutString( prj.GetText( TID_GAME_YETTRADE ), NULL, prj.GetTextColor( TID_GAME_YETTRADE ) );
			#endif//__THAI_0525VER
					break;
				}
#if __VER < 8 // __S8_PK
				KarmaProp* pProp = prj.GetKarmaProp( g_pPlayer->m_nSlaughter );
				if( pProp )
				{
					if( pProp->nGrade == -6 )					
					{
						g_WndMng.PutString( "You wont be able to use the store", NULL, prj.GetTextColor( TID_GAME_REPAIR_NOACTION ) );
						break;
					}
				}
#endif // __VER < 8 // __S8_PK
				
				if( pFocusMover->IsPlayer() )
				{
					g_DPlay.SendConfirmTrade( pFocusMover );
					CString sMessageBuf;
					sMessageBuf.Format( prj.GetText(TID_GAME_TRADEREQUEST ), pFocusMover->GetName() );
					g_WndMng.PutString( sMessageBuf, NULL, prj.GetTextColor(TID_GAME_TRADEREQUEST) );
				}
				else
				{
					if( g_pPlayer->m_vtInfo.GetOther() == NULL )
					{
#if __VER >= 8 // __S8_PK
						if( g_pPlayer->IsChaotic() )
						{
							CHAO_PROPENSITY Propensity = prj.GetPropensityPenalty( g_pPlayer->GetPKPropensity() );
							if( !Propensity.nShop )
							{
								g_WndMng.PutString( prj.GetText( TID_GMAE_CHAOTIC_NOT_SHOP ), NULL, prj.GetTextColor( TID_GMAE_CHAOTIC_NOT_SHOP ) );
								break;
							}
						}
						g_DPlay.SendOpenShopWnd( pFocusMover->GetId() );						
#else // __VER >= 8 // __S8_PK
						KarmaProp* pProp = prj.GetKarmaProp( g_pPlayer->m_nSlaughter );
						if( pProp )
						{
							if( pProp->fDiscountRate != -1.0f )
								g_DPlay.SendOpenShopWnd( pFocusMover->GetId() );
							else
								g_WndMng.PutString( prj.GetText( TID_PK_MARKETNOUSE ), NULL, prj.GetTextColor( TID_PK_MARKETNOUSE ) );
						}
#endif // __VER >= 8 // __S8_PK
					}
				}
				break;
			}
		case MMI_REPAIR:
			{
				CWndBase* pWndBaseBuf = g_WndMng.GetWndBase( APP_COMMON_BANK );
				if( pWndBaseBuf )
				{
					g_WndMng.PutString( prj.GetText(TID_GAME_REPAIR_TAKEBANK ), NULL, prj.GetTextColor(TID_GAME_REPAIR_TAKEBANK ) );
					break;
				}
				pWndBaseBuf = g_WndMng.GetWndBase( APP_TRADE );
				if( pWndBaseBuf )
				{
					g_WndMng.PutString( prj.GetText(TID_GAME_REPAIR_TAKETRADE ), NULL, prj.GetTextColor(TID_GAME_REPAIR_TAKETRADE ) );
					break;
				}
				pWndBaseBuf = g_WndMng.GetWndBase( APP_SHOP_ );
				if( pWndBaseBuf )
				{
					g_WndMng.PutString( prj.GetText(TID_GAME_REPAIR_TAKESHOP  ), NULL, prj.GetTextColor(TID_GAME_REPAIR_TAKESHOP  ) );
					break;
				}
#if __VER >= 8 // __CSC_VER8_4
				pWndBaseBuf = g_WndMng.GetWndBase( APP_BEAUTY_SHOP_SKIN );
				if( pWndBaseBuf )
				{
					g_WndMng.PutString( prj.GetText(TID_GAME_FACESHOPUSING), NULL, prj.GetTextColor(TID_GAME_FACESHOPUSING) );
					break;
				}
				
				pWndBaseBuf = g_WndMng.GetWndBase( APP_BEAUTY_SHOP_EX );
#else
				pWndBaseBuf = g_WndMng.GetWndBase( APP_BEAUTY_SHOP );
#endif //__CSC_VER8_4
				if( pWndBaseBuf )
				{
					g_WndMng.PutString( prj.GetText(TID_GAME_REPAIR_TAKEBEAUTY ), NULL, prj.GetTextColor(TID_GAME_REPAIR_TAKEBEAUTY ) );
					break;
				}
#if __VER >= 8 //__CSC_VER8_5
				pWndBaseBuf = g_WndMng.GetWndBase( APP_SUMMON_ANGEL );
				if( pWndBaseBuf )
				{
					//Summon Angel Using
					g_WndMng.PutString( prj.GetText(TID_GAME_SUMMONANGELUSING), NULL, prj.GetTextColor(TID_GAME_SUMMONANGELUSING) );
					break;
				}
#endif //__CSC_VER8_5

				pWndBaseBuf = g_WndMng.GetWndVendorBase();
				if( pWndBaseBuf )
				{
					g_WndMng.PutString( prj.GetText(TID_GAME_REPAIR_TRADEING ), NULL, prj.GetTextColor(TID_GAME_REPAIR_TRADEING ) );
					break;
				}
				pWndBaseBuf = g_WndMng.GetWndBase( APP_REPAIR );
				if( pWndBaseBuf )
				{
					g_WndMng.PutString( prj.GetText(TID_GAME_REPAIR_STILL ), NULL, prj.GetTextColor(TID_GAME_REPAIR_STILL ) );
					break;
				}
				g_WndMng.m_pWndRepairItem = new CWndRepairItem;
				g_WndMng.m_pWndRepairItem->Initialize( &g_WndMng, APP_REPAIR );
				break;
			}
		case MMI_BANKING:
			{
				CWndBase* pWndBaseBuf = g_WndMng.GetWndBase( APP_TRADE );
				if( pWndBaseBuf )
				{
					g_WndMng.PutString( prj.GetText(TID_GAME_TRADENOBANK ), NULL, prj.GetTextColor(TID_GAME_TRADENOBANK ) );
					break;
				}
				pWndBaseBuf = g_WndMng.GetWndBase( APP_REPAIR );
				if( pWndBaseBuf )
				{
					g_WndMng.PutString( prj.GetText( TID_GAME_REPAIR_NOACTION ), NULL, prj.GetTextColor( TID_GAME_REPAIR_NOACTION ) );
					break;
				}
				pWndBaseBuf = g_WndMng.GetWndBase( APP_SHOP_ );
				if( pWndBaseBuf )
				{
					g_WndMng.PutString( prj.GetText(TID_GAME_BANKNOTRADE  ), NULL, prj.GetTextColor(TID_GAME_BANKNOTRADE  ) );
					break;
				}
				pWndBaseBuf = g_WndMng.GetWndBase( APP_COMMON_BANK );
				if( pWndBaseBuf )
				{
					g_WndMng.PutString( prj.GetText(TID_GAME_BANKSTILLUSING ), NULL, prj.GetTextColor(TID_GAME_BANKSTILLUSING   ) );
					break;
				}
				pWndBaseBuf = g_WndMng.GetWndBase( APP_CONFIRM_BANK );
				if( pWndBaseBuf )
				{
					g_WndMng.PutString( prj.GetText(TID_GAME_BANKSTILLUSING   ), NULL, prj.GetTextColor(TID_GAME_BANKSTILLUSING   ) );
					break;
				}
				pWndBaseBuf = g_WndMng.GetWndBase( APP_BANK_PASSWORD );
				if( pWndBaseBuf )
				{
					g_WndMng.PutString( prj.GetText(TID_GAME_BANKSTILLUSING   ), NULL, prj.GetTextColor(TID_GAME_BANKSTILLUSING   ) );
					break;
				}
				pWndBaseBuf = g_WndMng.GetWndBase( APP_DROP_ITEM );
				if( pWndBaseBuf )
					break;
				pWndBaseBuf = g_WndMng.GetWndBase( APP_GUILD_BANK );
				if( pWndBaseBuf )
				{
					g_WndMng.PutString( prj.GetText(TID_GAME_BANKSTILLUSING ), NULL, prj.GetTextColor(TID_GAME_BANKSTILLUSING   ) );
					break;
				}
#if __VER >= 8 //__CSC_VER8_4
				pWndBaseBuf = g_WndMng.GetWndBase( APP_BEAUTY_SHOP_SKIN );
				if( pWndBaseBuf )
				{
					g_WndMng.PutString( prj.GetText(TID_GAME_BEAUTYSHOPUSING   ), NULL, prj.GetTextColor(TID_GAME_BEAUTYSHOPUSING  ) );
					break;
				}
				pWndBaseBuf = g_WndMng.GetWndBase( APP_BEAUTY_SHOP_EX );
#else
				pWndBaseBuf = g_WndMng.GetWndBase( APP_BEAUTY_SHOP );
#endif //__CSC_VER8_4
				if( pWndBaseBuf )
				{
					g_WndMng.PutString( prj.GetText(TID_GAME_BEAUTYSHOPUSING   ), NULL, prj.GetTextColor(TID_GAME_BEAUTYSHOPUSING  ) );
					break;
				}
#if __VER >= 8 //__CSC_VER8_5
				pWndBaseBuf = g_WndMng.GetWndBase( APP_SUMMON_ANGEL );
				if( pWndBaseBuf )
				{
					//Summon Angel Using
					g_WndMng.PutString( prj.GetText(TID_GAME_SUMMONANGELUSING), NULL, prj.GetTextColor(TID_GAME_SUMMONANGELUSING) );
					break;
				}
#endif //__CSC_VER8_5
#if __VER >= 8 // __S8_PK
				if( g_pPlayer->IsChaotic() )
				{
					CHAO_PROPENSITY Propensity = prj.GetPropensityPenalty( g_pPlayer->GetPKPropensity() );
					if( !Propensity.nBank )
					{
						g_WndMng.PutString( prj.GetText(TID_GMAE_CHAOTIC_NOT_BANK) , NULL, prj.GetTextColor(TID_GMAE_CHAOTIC_NOT_BANK) );
						break;
					}
				}
#endif // __VER >= 8 // __S8_PK
				g_DPlay.SendOpenBankWnd( NULL_ID, 0 );
				break;
			}
		case	MMI_GUILDBANKING:
			{
				CWndBase* pWndBaseBuf = g_WndMng.GetWndBase( APP_TRADE );
				if( pWndBaseBuf )
				{
					g_WndMng.PutString( prj.GetText(TID_GAME_TRADENOBANK ), NULL, prj.GetTextColor(TID_GAME_TRADENOBANK ) );
					break;
				}
				pWndBaseBuf = g_WndMng.GetWndBase( APP_REPAIR );
				if( pWndBaseBuf )
				{
					g_WndMng.PutString( prj.GetText( TID_GAME_REPAIR_NOACTION ), NULL, prj.GetTextColor( TID_GAME_REPAIR_NOACTION ) );
					break;
				}
				pWndBaseBuf = g_WndMng.GetWndBase( APP_SHOP_ );
				if( pWndBaseBuf )
				{
					g_WndMng.PutString( prj.GetText(TID_GAME_BANKNOTRADE  ), NULL, prj.GetTextColor(TID_GAME_BANKNOTRADE  ) );
					break;
				}
				pWndBaseBuf = g_WndMng.GetWndBase( APP_GUILD_BANK );
				if( pWndBaseBuf )
				{
					g_WndMng.PutString( prj.GetText(TID_GAME_BANKSTILLUSING ), NULL, prj.GetTextColor(TID_GAME_BANKSTILLUSING   ) );
					break;
				}
				pWndBaseBuf = g_WndMng.GetWndBase( APP_CONFIRM_BANK );
				if( pWndBaseBuf )
				{
					g_WndMng.PutString( prj.GetText(TID_GAME_BANKSTILLUSING   ), NULL, prj.GetTextColor(TID_GAME_BANKSTILLUSING   ) );
					break;
				}
				pWndBaseBuf = g_WndMng.GetWndBase( APP_BANK_PASSWORD );
				if( pWndBaseBuf )
				{
					g_WndMng.PutString( prj.GetText(TID_GAME_BANKSTILLUSING   ), NULL, prj.GetTextColor(TID_GAME_BANKSTILLUSING   ) );
					break;
				}
				pWndBaseBuf = g_WndMng.GetWndBase( APP_COMMON_BANK );
				if( pWndBaseBuf )
				{
					g_WndMng.PutString( prj.GetText(TID_GAME_BANKSTILLUSING   ), NULL, prj.GetTextColor(TID_GAME_BANKSTILLUSING   ) );
					break;
				}
#if __VER >= 8 //__CSC_VER8_4
				pWndBaseBuf = g_WndMng.GetWndBase( APP_BEAUTY_SHOP_SKIN );
				if( pWndBaseBuf )
				{
					//g_WndMng.PutString( "ÀÌ¹Ì ¸ÞÀÌÅ©¾÷À» ÀÌ¿ëÁßÀÔ´Ï´Ù", NULL, 0xffffff00 );
					g_WndMng.PutString( prj.GetText(TID_GAME_FACESHOPUSING), NULL, prj.GetTextColor(TID_GAME_FACESHOPUSING) );
					break;
				}
				
				pWndBaseBuf = g_WndMng.GetWndBase( APP_BEAUTY_SHOP_EX );
#else
				pWndBaseBuf = g_WndMng.GetWndBase( APP_BEAUTY_SHOP );
#endif //__CSC_VER8_4
				if( pWndBaseBuf )
				{
					g_WndMng.PutString( prj.GetText(TID_GAME_BEAUTYSHOPUSING   ), NULL, prj.GetTextColor(TID_GAME_BEAUTYSHOPUSING  ) );
					break;
				}
#if __VER >= 8 //__CSC_VER8_5
				pWndBaseBuf = g_WndMng.GetWndBase( APP_SUMMON_ANGEL );
				if( pWndBaseBuf )
				{
					//Summon Angel Using
					g_WndMng.PutString( prj.GetText(TID_GAME_SUMMONANGELUSING), NULL, prj.GetTextColor(TID_GAME_SUMMONANGELUSING) );
					break;
				}
#endif //__CSC_VER8_5
				pWndBaseBuf = g_WndMng.GetWndBase( APP_DROP_ITEM );
				if( pWndBaseBuf )
					break;
				g_DPlay.SendOpenGuildBankWnd();
				break;
			}
#ifdef __GUILDRANK
		case MMI_RANK_GUILD:
			{
				SAFE_DELETE( g_WndMng.m_pWndRankGuild );
				g_WndMng.m_pWndRankGuild = new CWndRankGuild;
				g_WndMng.m_pWndRankGuild->Initialize( &g_WndMng, APP_RANK_GUILD );
				
				g_DPlay.SendGuildRank( CGuildRank::Instance()->m_Version );
				break;
			}
		case MMI_RANK_WAR:
			{
				SAFE_DELETE( g_WndMng.m_pWndRankWar );
				g_WndMng.m_pWndRankWar = new CWndRankWar;
				g_WndMng.m_pWndRankWar->Initialize( &g_WndMng, APP_RANK_WAR );
				g_DPlay.SendGuildRank( CGuildRank::Instance()->m_Version );
				break;
			}
		case MMI_RANK_INFO:
			{
				SAFE_DELETE( g_WndMng.m_pWndRankInfo );
				g_WndMng.m_pWndRankInfo = new CWndRankInfo;
				g_WndMng.m_pWndRankInfo->Initialize( &g_WndMng, APP_RANK_INFO );
				g_DPlay.SendGuildRank( CGuildRank::Instance()->m_Version );
				break;
			}
#endif
		case MMI_INVITE_PARTY: // ÆÄÆ¼Âü¿©
			{ 
				if( pFocusMover->IsPlayer() )
					InviteParty( pFocusMover->m_idPlayer );
				break;
			}
		case MMI_INVITE_COMPANY:
			{
				if( pFocusMover->IsPlayer() )
					InviteCompany( pFocusMover->GetId() );
				break;
			}
		case MMI_DUEL:
			if( pFocusMover->IsPlayer() )
			{
				if( pFocusMover->IsDie() )
					break;
				g_DPlay.SendDuelRequest( g_pPlayer, pFocusMover );		// »ó´ë¿¡°Ô ¸ÂÂ¯¶ßÀÚ°í ¸Þ½ÃÁö ³¯¸².
			}
			break;
		case MMI_DUEL_PARTY:
			if( pFocusMover->IsPlayer() )
			{
				if( pFocusMover->IsDie() )
					break;
				g_DPlay.SendDuelPartyRequest( g_pPlayer, pFocusMover );		// »ó´ë¿¡°Ô ÇÑÆÇ¶ßÀÚ°í ¸Þ½ÃÁö ³¯¸².
			}
			break;
		case MMI_TRACE:
			if( g_pPlayer->m_pActMover->IsFly() == FALSE )
			{
				m_objidTracking	= pFocusMover->GetId();
				g_pPlayer->SetDestObj( pFocusMover );
			}
			break;
		case MMI_CHEER:
			if( g_pPlayer->m_pActMover->IsFly() == FALSE )
			{
				if( pFocusMover->IsPlayer() )
					g_DPlay.SendCheering( pFocusMover->GetId() );				
			}
			break;
		case MMI_PIERCING:
			{
				CWndBase* pWndBaseBuf = g_WndMng.GetWndBase( APP_TRADE );
				if( pWndBaseBuf )
					break;
				pWndBaseBuf = g_WndMng.GetWndBase( APP_REPAIR );
				if( pWndBaseBuf )
					break;
				pWndBaseBuf = g_WndMng.GetWndBase( APP_SHOP_ );
				if( pWndBaseBuf )
					break;
				pWndBaseBuf = g_WndMng.GetWndBase( APP_COMMON_BANK );
				if( pWndBaseBuf )
					break;
				pWndBaseBuf = g_WndMng.GetWndBase( APP_CONFIRM_BANK );
				if( pWndBaseBuf )
					break;
				pWndBaseBuf = g_WndMng.GetWndBase( APP_BANK_PASSWORD );
				if( pWndBaseBuf )
					break;
				pWndBaseBuf = g_WndMng.GetWndBase( APP_DROP_ITEM );
				if( pWndBaseBuf )
					break;
				pWndBaseBuf = g_WndMng.GetWndBase( APP_GUILD_BANK );
				if( pWndBaseBuf )
					break;
#if __VER >= 8 //__CSC_VER8_4
				pWndBaseBuf = g_WndMng.GetWndBase( APP_BEAUTY_SHOP_SKIN );
				if( pWndBaseBuf )
					break;
				pWndBaseBuf = g_WndMng.GetWndBase( APP_BEAUTY_SHOP_EX );
#else
				pWndBaseBuf = g_WndMng.GetWndBase( APP_BEAUTY_SHOP );
#endif //__CSC_VER8_4
				if( pWndBaseBuf )
					break;
				pWndBaseBuf = g_WndMng.GetWndBase( APP_TEST );
				if( pWndBaseBuf )
					break;
				pWndBaseBuf = g_WndMng.GetWndBase( APP_COMMERCIAL_ELEM );
				if( pWndBaseBuf )
					break;
				pWndBaseBuf = g_WndMng.GetWndBase( APP_REMOVE_ELEM );
				if( pWndBaseBuf )
					break;
				pWndBaseBuf = g_WndMng.GetWndBase( APP_PIERCING );
				if( pWndBaseBuf )
					break;
				SAFE_DELETE( g_WndMng.m_pWndPiercing );
				g_WndMng.m_pWndPiercing = new CWndPiercing;
				g_WndMng.m_pWndPiercing->Initialize( &g_WndMng, APP_PIERCING );
			}
			break;
		case MMI_UPGRADE:
			{
				CWndBase* pWndBaseBuf = g_WndMng.GetWndBase( APP_TRADE );
				if( pWndBaseBuf )
					break;
				pWndBaseBuf = g_WndMng.GetWndBase( APP_REPAIR );
				if( pWndBaseBuf )
					break;
				pWndBaseBuf = g_WndMng.GetWndBase( APP_SHOP_ );
				if( pWndBaseBuf )
					break;
				pWndBaseBuf = g_WndMng.GetWndBase( APP_COMMON_BANK );
				if( pWndBaseBuf )
					break;
				pWndBaseBuf = g_WndMng.GetWndBase( APP_CONFIRM_BANK );
				if( pWndBaseBuf )
					break;
				pWndBaseBuf = g_WndMng.GetWndBase( APP_BANK_PASSWORD );
				if( pWndBaseBuf )
					break;
				pWndBaseBuf = g_WndMng.GetWndBase( APP_DROP_ITEM );
				if( pWndBaseBuf )
					break;
				pWndBaseBuf = g_WndMng.GetWndBase( APP_GUILD_BANK );
				if( pWndBaseBuf )
					break;
#if __VER >= 8 //__CSC_VER8_4
				pWndBaseBuf = g_WndMng.GetWndBase( APP_BEAUTY_SHOP_SKIN );
				if( pWndBaseBuf )
					break;
				pWndBaseBuf = g_WndMng.GetWndBase( APP_BEAUTY_SHOP_EX );
#else
				pWndBaseBuf = g_WndMng.GetWndBase( APP_BEAUTY_SHOP );
#endif //__CSC_VER8_4
				if( pWndBaseBuf )
					break;
				pWndBaseBuf = g_WndMng.GetWndBase( APP_TEST );
				if( pWndBaseBuf )
					break;
				pWndBaseBuf = g_WndMng.GetWndBase( APP_COMMERCIAL_ELEM );
				if( pWndBaseBuf )
					break;
				pWndBaseBuf = g_WndMng.GetWndBase( APP_REMOVE_ELEM );
				if( pWndBaseBuf )
					break;
				SAFE_DELETE( g_WndMng.m_pWndUpgradeBase );
				g_WndMng.m_pWndUpgradeBase = new CWndUpgradeBase;
				g_WndMng.m_pWndUpgradeBase->Initialize( &g_WndMng, APP_TEST );
			}
			break;
		case MMI_CHANGEELEM:
			{
				CWndBase* pWndBaseBuf = g_WndMng.GetWndBase( APP_TRADE );
				
				if( pWndBaseBuf )
					break;
				
				pWndBaseBuf = g_WndMng.GetWndBase( APP_REPAIR );
				if( pWndBaseBuf )
					break;
				
				pWndBaseBuf = g_WndMng.GetWndBase( APP_SHOP_ );
				if( pWndBaseBuf )
					break;
				
				pWndBaseBuf = g_WndMng.GetWndBase( APP_COMMON_BANK );
				if( pWndBaseBuf )
					break;
				
				pWndBaseBuf = g_WndMng.GetWndBase( APP_CONFIRM_BANK );
				if( pWndBaseBuf )
					break;
				
				pWndBaseBuf = g_WndMng.GetWndBase( APP_BANK_PASSWORD );
				if( pWndBaseBuf )
					break;
				
				pWndBaseBuf = g_WndMng.GetWndBase( APP_DROP_ITEM );
				if( pWndBaseBuf )
					break;
				
				pWndBaseBuf = g_WndMng.GetWndBase( APP_GUILD_BANK );
				if( pWndBaseBuf )
					break;
				
#if __VER >= 8 //__CSC_VER8_4
				pWndBaseBuf = g_WndMng.GetWndBase( APP_BEAUTY_SHOP_SKIN );
				if( pWndBaseBuf )
					break;
				pWndBaseBuf = g_WndMng.GetWndBase( APP_BEAUTY_SHOP_EX );
#else
				pWndBaseBuf = g_WndMng.GetWndBase( APP_BEAUTY_SHOP );
#endif //__CSC_VER8_4
				if( pWndBaseBuf )
					break;
				
				pWndBaseBuf = g_WndMng.GetWndBase( APP_TEST );
				if( pWndBaseBuf )
					break;
				
				pWndBaseBuf = g_WndMng.GetWndBase( APP_COMMERCIAL_ELEM );
				if( pWndBaseBuf )
					break;

				pWndBaseBuf = g_WndMng.GetWndBase( APP_REMOVE_ELEM );
				if( pWndBaseBuf )
					break;

				SAFE_DELETE( g_WndMng.m_pWndCommerialElem );
				g_WndMng.m_pWndCommerialElem = new CWndCommercialElem;
				g_WndMng.m_pWndCommerialElem->Initialize( &g_WndMng, APP_COMMERCIAL_ELEM );
				
			}
			break;

		case MMI_INPUT_REWARD: // Çö»ó±Ý °É±â
			{
			// Çö»ó¹ü ¸®½ºÆ® ¿äÃ» ÆÐÅ¶
				g_DPlay.SendWantedName();
			}
			break;
		case MMI_SHOW_REWARD:  // Çö»ó¹ü ¸ñ·Ïº¸±â
			{
				SAFE_DELETE( g_WndMng.m_pWanted );
			// Çö»ó¹ü ¸®½ºÆ® ¿äÃ» ÆÐÅ¶
				g_DPlay.SendWantedList();
			}
			break;
#if __VER >= 9	// __PET_0410
		case MMI_PET_FOODMILL:	//¸ÔÀÌ Á¦Á¶±â
			{
				CWndBase* pWndBaseBuf = g_WndMng.GetWndBase( APP_PET_FOODMILL );
				if( pWndBaseBuf )
				{
					g_WndMng.PutString( prj.GetText(TID_GAME_NOWUSING), NULL, prj.GetTextColor(TID_GAME_NOWUSING) );
					break;
				}
				
				SAFE_DELETE( g_WndMng.m_pWndPetFoodMill );
				g_WndMng.m_pWndPetFoodMill = new CWndPetFoodMill;
				g_WndMng.m_pWndPetFoodMill->Initialize();
			}
			break;
		case MMI_PET_STATUS:
			{
				CWndBase* pWndBaseBuf = g_WndMng.GetWndBase( APP_PET_STATUS );
				if( pWndBaseBuf )
				{
					g_WndMng.m_pWndPetStatus->Destroy();
					break;
				}
				
				SAFE_DELETE( g_WndMng.m_pWndPetStatus );
				g_WndMng.m_pWndPetStatus = new CWndPetStatus;
				g_WndMng.m_pWndPetStatus->Initialize();				
			}
			break;
		case MMI_PET_RELEASE:
			{
				g_DPlay.SendPetRelease();
				CWndBase* pWndBaseBuf = g_WndMng.GetWndBase( APP_PET_STATUS );
				if( pWndBaseBuf )
					g_WndMng.m_pWndPetStatus->Destroy();
			}
			break;
		case MMI_BUFFPET_STATUS:
			{
#if __VER >= 15 // __PETVIS
				CWndBase* pWndBaseBuf = g_WndMng.GetWndBase( APP_BUFFPET_STATUS );
				if( pWndBaseBuf )
				{
					g_WndMng.m_pWndBuffPetStatus->Destroy();
					break;
				}
				
				SAFE_DELETE( g_WndMng.m_pWndBuffPetStatus );
				g_WndMng.m_pWndBuffPetStatus = new CWndBuffPetStatus;
				g_WndMng.m_pWndBuffPetStatus->Initialize();	
#endif
			}

			break;

		case MMI_BUFFPET_RELEASE:
			{
#if __VER >= 15 // __PETVIS
				CItemElem* pItem = g_pPlayer->GetVisPetItem( );
				if( pItem )
					g_DPlay.SendDoUseItem( MAKELONG( ITYPE_ITEM, pItem->m_dwObjId ), g_pPlayer->GetId() );
#endif
			}
			break;
#endif	// __PET_0410
#ifdef __JEFF_11_4
		case MMI_ARENA_ENTER:
				g_DPlay.SendHdr( PACKETTYPE_ARENA_ENTER );
				break;
		case MMI_ARENA_EXIT:
				g_DPlay.SendHdr( PACKETTYPE_ARENA_EXIT );
				break;
#endif	// __JEFF_11_4

#ifdef __V19_RHISIS_TRAIL
		case MMI_RHISIS_DUNGEON:
			g_DPlay.SendHdr(PACKETTYPE_RDUNGY_ENTER);
			break;
#endif

#ifdef __SYS_ITEMTRANSY
		case MMI_ITEM_TRANSY:
			{
				CWndItemTransy* pWndItemTransy = (CWndItemTransy*)g_WndMng.GetWndBase( APP_ITEM_TRANSY );
				if( !pWndItemTransy )
				{
					pWndItemTransy = new CWndItemTransy;
					pWndItemTransy->Initialize( &g_WndMng );
					pWndItemTransy->Init( NULL, TRUE );
				}
			}
			break;
#endif //__SYS_ITEMTRANSY
#if __VER >= 15 // __TELEPORTER
		case MMI_TELEPORTER:
			{
#ifdef __IMPROVE_MAP_SYSTEM
				CWndMapEx* pWndMapEx = ( CWndMapEx* )g_WndMng.CreateApplet( APP_MAP_EX );
				if( pWndMapEx == NULL )
				{
					break;
				}

				pWndMapEx->SetConstructionMode( CWndMapEx::TELEPORTATION );
				pWndMapEx->InitializeTeleportationInformation( pFocusMover );
#else // __IMPROVE_MAP_SYSTEM
				//sun!! DO: ÀüÃ¼¸ÊÀ» ¶ç¿ì°í ¿øÇÏ´Â Áö¿ªÀ» Å¬¸¯ -> ÇØ´ç ÀÎµ¦½º Àü¼Û 
				CWorldMap::GetInstance()->SetTelMode( TRUE );
				CWorldMap::GetInstance()->LoadWorldMap();
				CWorldMap::GetInstance()->ProcessingTeleporter( pFocusMover );

				//g_DPlay.SendTeleporterReq( pFocusMover->m_szCharacterKey, 0 );
#endif // __IMPROVE_MAP_SYSTEM
			}
			break;
#endif // __TELEPORTER
#ifdef __TRADESYS
		default:
			{
				CWndBase* pWndBaseBuf = g_WndMng.GetWndBase( APP_DIALOG_EVENT );
				if( pWndBaseBuf )
				{
					g_WndMng.PutString( prj.GetText(TID_GAME_NOWUSING), NULL, prj.GetTextColor(TID_GAME_NOWUSING) );
					break;
				}
				
				SAFE_DELETE( g_WndMng.m_pWndDialogEvent );
				g_WndMng.m_pWndDialogEvent = new CWndDialogEvent;
				g_WndMng.m_pWndDialogEvent->SetMMI(nID);
				g_WndMng.m_pWndDialogEvent->Initialize();			
			}
			break;
#endif //__TRADESYS

#if __VER >= 14 // __SMELT_SAFETY
#ifdef __SmeltSafety2
		case MMI_SMELT_SAFETY_ACCESSORY:
		case MMI_SMELT_SAFETY_PIERCING:
		case MMI_SMELT_SAFETY_ELEMENT:
#endif
		case MMI_SMELT_SAFETY_GENERAL:
			{
				if( CMover::GetActiveMover()->m_vtInfo.GetOther() || CMover::GetActiveMover()->m_vtInfo.VendorIsVendor() )
				{
					g_WndMng.PutString( prj.GetText(TID_GAME_SMELT_SAFETY_ERROR16), NULL, prj.GetTextColor(TID_GAME_SMELT_SAFETY_ERROR16) );
					break;
				}

				if(g_WndMng.m_pWndSmeltSafety != NULL)
					SAFE_DELETE(g_WndMng.m_pWndSmeltSafety);
#ifdef __SmeltSafety2
				g_WndMng.m_pWndSmeltSafety = new Kia::CWndNewUpgrade;
#else
				g_WndMng.m_pWndSmeltSafety = new CWndSmeltSafety(CWndSmeltSafety::WND_NORMAL);
#endif
				if(g_WndMng.m_pWndSmeltSafety != NULL)
					g_WndMng.m_pWndSmeltSafety->Initialize(NULL);
				break;
			}
#ifndef __SmeltSafety2
		case MMI_SMELT_SAFETY_ACCESSORY:
			{
				if( CMover::GetActiveMover()->m_vtInfo.GetOther() || CMover::GetActiveMover()->m_vtInfo.VendorIsVendor() )
				{
					g_WndMng.PutString( prj.GetText(TID_GAME_SMELT_SAFETY_ERROR16), NULL, prj.GetTextColor(TID_GAME_SMELT_SAFETY_ERROR16) );
					break;
				}

				if(g_WndMng.m_pWndSmeltSafety != NULL)
					SAFE_DELETE(g_WndMng.m_pWndSmeltSafety);
				g_WndMng.m_pWndSmeltSafety = new CWndSmeltSafety(CWndSmeltSafety::WND_ACCESSARY);
				if(g_WndMng.m_pWndSmeltSafety != NULL)
					g_WndMng.m_pWndSmeltSafety->Initialize(NULL);
				break;
			}
		case MMI_SMELT_SAFETY_PIERCING:
			{
				if( CMover::GetActiveMover()->m_vtInfo.GetOther() || CMover::GetActiveMover()->m_vtInfo.VendorIsVendor() )
				{
					g_WndMng.PutString( prj.GetText(TID_GAME_SMELT_SAFETY_ERROR16), NULL, prj.GetTextColor(TID_GAME_SMELT_SAFETY_ERROR16) );
					break;
				}

				if(g_WndMng.m_pWndSmeltSafety != NULL)
					SAFE_DELETE(g_WndMng.m_pWndSmeltSafety);
				g_WndMng.m_pWndSmeltSafety = new CWndSmeltSafety(CWndSmeltSafety::WND_PIERCING);
				if(g_WndMng.m_pWndSmeltSafety != NULL)
					g_WndMng.m_pWndSmeltSafety->Initialize(NULL);
				break;
			}
#if __VER >= 15 // __15_5TH_ELEMENTAL_SMELT_SAFETY
		case MMI_SMELT_SAFETY_ELEMENT:
		{
			if (CMover::GetActiveMover()->m_vtInfo.GetOther() || CMover::GetActiveMover()->m_vtInfo.VendorIsVendor())
			{
				g_WndMng.PutString(prj.GetText(TID_GAME_SMELT_SAFETY_ERROR16), NULL, prj.GetTextColor(TID_GAME_SMELT_SAFETY_ERROR16));
				break;
			}
			if (g_WndMng.m_pWndSmeltSafety)
				SAFE_DELETE(g_WndMng.m_pWndSmeltSafety);
			g_WndMng.m_pWndSmeltSafety = new CWndSmeltSafety(CWndSmeltSafety::WND_ELEMENT);
			if (g_WndMng.m_pWndSmeltSafety)
				g_WndMng.m_pWndSmeltSafety->Initialize(NULL);
			break;
		}
#endif // __15_5TH_ELEMENTAL_SMELT_SAFETY
#endif
#endif

#ifdef __QUIZ
		case MMI_QUIZ_ENTRANCE:
			{
				SAFE_DELETE( g_WndMng.m_pWndQuizEventConfirm );
				g_WndMng.m_pWndQuizEventConfirm = new CWndQuizEventConfirm( TRUE );
				if( g_WndMng.m_pWndQuizEventConfirm )
				{
					g_WndMng.m_pWndQuizEventConfirm->Initialize(&g_WndMng);
					g_WndMng.m_pWndQuizEventConfirm->SetString( _T( prj.GetText( TID_GAME_QUIZ_TELEPORT_QUIZ_IN ) ) );
				}
				break;
			}
		case MMI_QUIZ_TELE_QUIZZONE:
			{
				if( CQuiz::GetInstance()->GetState() == CQuiz::QE_OPEN || CQuiz::GetInstance()->GetState() == CQuiz::QE_WATCHINGZONE_OPEN )
					g_DPlay.SendQuizEventTeleport( CQuiz::ZONE_QUIZ );
				else
					g_WndMng.PutString( prj.GetText( TID_GAME_QUIZ_DO_NOT_TELEPORT ), NULL, prj.GetTextColor( TID_GAME_QUIZ_DO_NOT_TELEPORT ) );
				break;
			}
		case MMI_QUIZ_EXIT:
			{
				SAFE_DELETE( g_WndMng.m_pWndQuizEventConfirm );
				g_WndMng.m_pWndQuizEventConfirm = new CWndQuizEventConfirm( FALSE );
				if( g_WndMng.m_pWndQuizEventConfirm )
				{
					g_WndMng.m_pWndQuizEventConfirm->Initialize(&g_WndMng);
					g_WndMng.m_pWndQuizEventConfirm->SetString( _T( prj.GetText( TID_GAME_QUIZ_TELEPORT_QUIZ_OUT ) ) );
				}
				break;
			}
#endif // __QUIZ

#if __VER >= 15 // __GUILD_HOUSE
		case MMI_GUILDHOUSE_CHARGE:	//À¯Áöºñ 
			{
				BOOL bAuthority = FALSE;
				CGuild* pGuild = g_pPlayer->GetGuild( );
				if( pGuild )
					bAuthority = pGuild->IsAuthority( g_pPlayer->m_idPlayer, PF_GUILDHOUSE_UPKEEP );

				if( !bAuthority )		//À¯Áöºñ ±ÇÇÑÀÌ ¾øÀ¸¸é 
				{
					g_WndMng.PutString( GETTEXT( TID_GAME_GUILDHOUSE_TAX_LEVEL ) );
					break;
				}

				//±âÁ¸Ã¢ ÀÖÀ¸¸é ³¯·Á¹ö¸®°í 
				if( g_WndMng.m_pWndUpkeep )
					SAFE_DELETE( g_WndMng.m_pWndUpkeep );

				if( !g_WndMng.m_pWndUpkeep )
				{
					g_WndMng.m_pWndUpkeep = new CWndGHUpkeep;
					g_WndMng.m_pWndUpkeep->Initialize( &g_WndMng, APP_CONFIRM_BUY_);	//gmpbigsun( 2010_05_12 ) : Á¾·á¹ö±×¼öÁ¤ , ÀÌ³à¼®ÀÇ ºÎ¸ð°¡ ¿ùµåmng¿©¼­ Á¢¼ÓÁ¾·áÇÏ´Ù »¸À½.
					
				}
			}
			break;

 		case MMI_GUILDHOUSE_ENTER:  
 			{
 				g_DPlay.SendGuildHouseEnter();
 			}
 			break;

		case MMI_GUILDHOUSE_OUT :
			{
				g_DPlay.SendGuildHouseGoOut();
			}
			break;

		case MMI_GUILDHOUSE_SALE:		//±æµåÇÏ¿ì½º ±¸ÀÔ
			{
				g_DPlay.SendBuyGuildHouse();
			}
			break;
#ifdef __GUILD_HOUSE_MIDDLE
		case MMI_GUILDHOUSE_AUCTION01:	//ÁßÇü ±æµåÇÏ¿ì½º ÀÔÂû
			{
				if( g_WndMng.m_pWndGHBid )
					SAFE_DELETE( g_WndMng.m_pWndGHBid );

				g_WndMng.m_pWndGHBid = new CWndGuildHouseBid;
				g_WndMng.m_pWndGHBid->Initialize( );
			}
			break;
#endif //__GUILD_HOUSE_MIDDLE
	
#endif  //__GUILD_HOUSE
#if __VER >= 15 // __CAMPUS
		case MMI_INVITE_CAMPUS:			// »çÁ¦ ¸Î±â
			{
				g_DPlay.SendInviteCampusMember( pFocusMover->m_idPlayer );
				g_DPlay.SendQueryPlayerData( pFocusMover->m_idPlayer );
				break;
			}
		case MMI_REMOVE_CAMPUS:
			{
				if( g_WndMng.m_pWndCampusSeveranceConfirm )
					SAFE_DELETE( g_WndMng.m_pWndCampusSeveranceConfirm );
				g_WndMng.m_pWndCampusSeveranceConfirm = new CWndCampusSeveranceConfirm( pFocusMover->m_idPlayer, pFocusMover->GetName() );
				g_WndMng.m_pWndCampusSeveranceConfirm->Initialize( NULL );
				break;
			}
#endif // __CAMPUS
#ifdef __NEW_ITEM_VARUNA
		case MMI_SUMMON_SMELT:
			{
				SAFE_DELETE( g_WndMng.m_pWndBarunaEnchant );
				g_WndMng.m_pWndBarunaEnchant = new CWndBarunaEnchant;
				g_WndMng.m_pWndBarunaEnchant->Initialize();
				break;
			}
		case MMI_SUMMON_EXTRACTOPER:
			{
				SAFE_DELETE( g_WndMng.m_pWndBarunaExtractOffer );
				g_WndMng.m_pWndBarunaExtractOffer = new CWndBarunaExtractOffer;
				g_WndMng.m_pWndBarunaExtractOffer->Initialize();
				break;
			}
		case MMI_SUMMON_MAKEOPER:
			{
				SAFE_DELETE( g_WndMng.m_pWndBarunaOffer );
				g_WndMng.m_pWndBarunaOffer = new CWndBarunaOffer;
				g_WndMng.m_pWndBarunaOffer->Initialize();
				break;
			}
		case MMI_SUMMON_UPGRADECID:
			{
				SAFE_DELETE( g_WndMng.m_pWndBarunaSeed );
				g_WndMng.m_pWndBarunaSeed = new CWndBarunaSeed;
				g_WndMng.m_pWndBarunaSeed->Initialize();
				break;
			}
		//case MMI_SUMMON_MAKECID:
		case MMI_SUMMON_MAKEOPERCID:
			{
				SAFE_DELETE( g_WndMng.m_pWndBarunaOfferSeed );
				g_WndMng.m_pWndBarunaOfferSeed = new CWndBarunaOfferSeed;
				g_WndMng.m_pWndBarunaOfferSeed->Initialize();
				break;
			}
#ifdef __BARUNA_PIERCING
		case MMI_SUMMON_PEARCING:
			{
				SAFE_DELETE( g_WndMng.m_pWndBarunaPiercing );
				g_WndMng.m_pWndBarunaPiercing = new CWndBarunaPiercing;
				g_WndMng.m_pWndBarunaPiercing->Initialize();
			}
			break;
#endif // __BARUNA_PIERCING
#endif // __NEW_ITEM_VARUNA

#ifdef __LOOKCHANGE
		case MMI_LOOKCHANGE:
		{
			SAFE_DELETE(g_WndMng.m_pWndLookChange);
			g_WndMng.m_pWndLookChange = new CWndLookChange;
			g_WndMng.m_pWndLookChange->Initialize();
		}
		break;
#endif

#ifdef __FASHION_COMBINE
		case MMI_COSTUMEMIX01:
			{
				SAFE_DELETE( g_WndMng.m_pWndFashionCombine );
				g_WndMng.m_pWndFashionCombine = new CWndFashionCombine;
				g_WndMng.m_pWndFashionCombine->Initialize();
			}
			break;
#endif // __FASHION_COMBINE

#ifdef __BUYBACK
		case MMI_BUYBACK:
			{
				if( !g_WndMng.GetWndBase( APP_BUYBACK ) )
				{
					CWndBuyBack *pBuyBack = new CWndBuyBack();
					pBuyBack->Initialize();
				}
			}
			break;
#endif
		} // switch
		// Æ÷Ä¿½º¸¦ À©µµ·Î µ¹·ÁÁÖ¾î¾ß ¸Å´º°¡ ´ÝÈù´Ù.
		SetFocus();
	}

	return CWndNeuz::OnCommand( nID, dwMessage, pWndBase );
}
void CWndWorld::SetWndRect( CRect rectWnd, BOOL bOnSize )
{
	CWndNeuz::SetWndRect( rectWnd, bOnSize );

}
void CWndWorld::OnSize( UINT nType, int cx, int cy )
{
	if( m_nWinSize != WSIZE_MAX )
	{
		CRect rectWnd = GetWndRect();
		CSize size2( rectWnd.Width(), rectWnd.Height() );
		CSize sizeDiv = size2;
		sizeDiv.cx %= 16;
		sizeDiv.cy %= 16;
		size2.cx /= 16; size2.cx *= 16;
		size2.cy /= 16; size2.cy *= 16;
		if( sizeDiv.cx ) size2.cx += 16;
		if( sizeDiv.cy ) size2.cy += 16;
		rectWnd.bottom = rectWnd.top + size2.cy;
		rectWnd.right = rectWnd.left + size2.cx;
		SetWndRect( rectWnd, FALSE );
	}
	AdjustWndBase();
	m_wndTitleBar.Replace(); 

	CWndBase::OnSize( nType, cx, cy );
}
LRESULT CWndWorld::WndMsgProc(UINT message, WPARAM wParam, LPARAM lParam)
{
	return 1;
}

BOOL CWndWorld::UseFocusObj( CCtrl* pFocusObj )
{
	if( g_pPlayer->m_pActMover->IsFly() )	return FALSE;	// ³¯°íÀÖ´ÂÁßÀÌ¾úÀ¸¸é Ãë¼Ò
	if( g_pPlayer->m_pActMover->IsActJump() )	return FALSE;	// Á¡ÇÁÁßÀÌ¸é Ãë¼Ò
	if( g_pPlayer->m_pActMover->IsActAttack() )	return FALSE;	// ¾îÅÃ µ¿ÀÛÁßÀÌ¸é Ãë¼Ò.
	if( g_pPlayer->m_pActMover->IsDie() )		return FALSE;	// ÇÃ·¹ÀÌ¾î°¡ Á×Àº»óÅÂ¸é Ãë¼Ò.
	if( IsInvalidObj(pFocusObj) )			return FALSE;	// Å¸°ÙÀÌ °Å½Ã±âÇÑ »óÅÂ¸é Ãë¼Ò
	if( pFocusObj->GetType() == OT_OBJ )	return FALSE;	// Å¸°ÙÀÌ OT_OBJ¸é Ãë¼Ò
	if( g_pPlayer->m_dwMode & DONMOVE_MODE )	return FALSE;	// µ·¹«ºê ¸ðµå¸é ¾Ï°Íµµ ¸øÇÔ.
#if __VER >= 10 // __LEGEND	//	10Â÷ Àü½Â½Ã½ºÅÛ	Neuz, World, Trans
//	if( g_pPlayer->GetAdjParam( DST_CHRSTATE ) & CHS_LOOT)	return FALSE;
	if( g_pPlayer->GetAdjParam( DST_CHRSTATE ) & CHS_SETSTONE)	return FALSE;
#endif	//__LEGEND	//	10Â÷ Àü½Â½Ã½ºÅÛ	Neuz, World, Trans

//	DEBUG_CHATMSG( "Å¸°Ù»ç¿ë", NULL, 0xffffffff );
	
	CWorld* pWorld = g_WorldMng();
	CRect rect = GetClientRect();

	if( pFocusObj->GetType() == OT_ITEM || pFocusObj->GetType() == OT_CTRL )
	{
		if( m_bLButtonDown && !m_bLButtonDowned )
			g_pPlayer->CMD_SetUseItem( (CCtrl*)pFocusObj );	// ¸ñÇ¥°¡ ÁÖ¾îÁö¸é ÀÚµ¿ ÀÌµ¿ 
		m_bLButtonDowned = m_bLButtonDown;
	}
	else if( pFocusObj->GetType() == OT_MOVER )
	{
		CMover* pMover = (CMover*)pFocusObj;
		MoverProp* pMoverProp = pMover->GetProp();

		CItemElem* pItemElem = g_pPlayer->GetWeaponItem();
		if( g_pPlayer->m_pActMover->IsSit() )	// ¾É¾ÆÀÖ´Â »óÅÂ¿´À¸¸é ÇØÁ¦
		{
			if( FALSE == g_pPlayer->m_pActMover->IsActJump() &&
				FALSE == g_pPlayer->m_pActMover->IsActAttack() && 
				FALSE == g_pPlayer->m_pActMover->IsActDamage() &&
				FALSE == g_pPlayer->m_pActMover->IsAction() &&
				!( g_pPlayer->m_dwReqFlag & REQ_USESKILL ) )
			{
				g_DPlay.SendMotion( OBJMSG_STANDUP );
			}
			return false;
		} 
		else
		{
			if (pItemElem && pItemElem->GetProp()->dwItemKind3 == IK3_WAND)
			{
#ifndef __RemoveGaugePower
				if (!m_bLButtonDown)
#endif
#ifdef __RangeHackFixes
					g_pPlayer->CMD_SetMagicAttack(pFocusObj->GetId(), 0, g_pPlayer->m_fArrivalRange);
#else
					g_pPlayer->CMD_SetMagicAttack(pFocusObj->GetId(), 0);
#endif
			}
			else if (pItemElem && ( pItemElem->GetProp()->dwItemKind3 == IK3_BOW 
#ifdef __CROSSBOW
				|| pItemElem->GetProp()->dwItemKind3 == IK3_CROSSBOW )
#endif		
				)
			{
#ifndef __RemoveGaugePower
				if( !m_bLButtonDown )
#endif
#ifdef __RangeHackFixes
					g_pPlayer->CMD_SetRangeAttack(pFocusObj->GetId(), 0, g_pPlayer->m_fArrivalRange);
#else
					g_pPlayer->CMD_SetRangeAttack(pFocusObj->GetId(), 0);
#endif
			}
			else
#ifdef __RangeHackFixes
					g_pPlayer->CMD_SetMeleeAttack(pFocusObj->GetId(), g_pPlayer->m_fArrivalRange);		// ±ÙÁ¢ÆÐÅÏ°ø°Ý µé¾î°¨.
#else
					g_pPlayer->CMD_SetMeleeAttack(pFocusObj->GetId());		// ±ÙÁ¢ÆÐÅÏ°ø°Ý µé¾î°¨.
#endif
		}
	}

	return TRUE;
}

BOOL CWndWorld::UseSkillToFocusObj( CCtrl* pFocusObj )
{
//	if( pFocusObj && IsValidObj( pFocusObj ) && pFocusObj->GetType() != OT_OBJ )
//	if( pFocusObj && pFocusObj->GetType() != OT_OBJ )
	{
		CWndTaskBar* pTaskBar = g_WndMng.m_pWndTaskBar;
		BOOL bRet = pTaskBar->UseSkillQueue( (CCtrl*)pFocusObj );
		LPSKILL pSkill = pTaskBar->GetCurrentSkillQueue();
		if( bRet )
		{
			ItemProp *pItemProp = g_pPlayer->GetActiveHandItemProp();
			if( pItemProp )
			{   
				ItemProp* pSkillProp;
				if(pSkill != NULL)				
					pSkillProp = prj.GetSkillProp( pSkill->dwSkill );

				// ¼Õ¿¡ µé°í ÀÖ´Â°Ô ½ºÅÂÇÁ³ª Ä¡¾î½ºÆ½ÀÌ ¾Æ´Ò¶§¸¸ ÀÚµ¿°ø°Ý.
				if( pItemProp->dwItemKind3 != IK3_STAFF && pItemProp->dwItemKind3 != IK3_CHEERSTICK && 
					pSkillProp != NULL && pSkillProp->dwExeTarget != EXT_SELFCHGPARAMET )
				{
					if( g_Option.m_bAutoAttack )		// ¿©±â¾ß¿©±â - ÀÚµ¿°ø°Ý ON
						m_bAutoAttack = TRUE;		// ½ºÅ³°ø°Ý ½ÃÀÛµÇ¸é ÀÚµ¿°ø°Ýµµ ½ÃÀÛ.
				}
			}
		}
		return bRet;
	}
	
	return FALSE;
}
CObj* CWndWorld::PickObj( POINT point, BOOL bOnlyNPC )
{
	CWorld* pWorld = g_WorldMng();
	CRect rectClient = GetClientRect();
	CObj* pObj;

	// ¹Ú½º ÇÇÅ·¸ÕÀú.
	pObj = pWorld->PickObject_Fast( rectClient, point, &pWorld->m_matProj, &g_Neuz.m_camera.m_matView, 
									OF_MOVER|OF_ITEM|OF_CTRL,  CMover::GetActiveMover(), TRUE, bOnlyNPC );
	if( pObj )
	{
		if( pObj->GetType() == OT_CTRL )
		{
			if( !pWorld->GetObjFocus() )
				m_pSelectRenderObj = pObj;
			else
				m_pSelectRenderObj = NULL;
		}
		else if( pObj->GetType() == OT_MOVER )
		{
			DWORD dwClass = ((CMover *)pObj)->GetProp()->dwClass;
			switch( dwClass )
			{
			case RANK_MIDBOSS:
			case RANK_SUPER:
			case RANK_BOSS:
			case RANK_MATERIAL:
				// ´ëÇü¸÷ÀÇ °æ¿ì¿£ Á¤¹ÐÇÇÅ·À» ÇÑ¹ø´õ ÇÑ´Ù
				pObj = pWorld->PickObject( rectClient, point, &pWorld->m_matProj, &g_Neuz.m_camera.m_matView, OF_MOVER|OF_ITEM, CMover::GetActiveMover(), NULL, FALSE, bOnlyNPC );
				break;
			}

	#if defined(__CLIENT)
			if( pObj && pObj->GetType() == OT_MOVER )
			{
				// ±æµåÄÄ¹î ÇÇÅ· ¿É¼Ç...
				CMover* pSelectMover = (CMover *)pObj;
				
				if( pSelectMover->IsMode( GCWAR_NOT_CLICK_MODE ) )
				{
					return NULL;
				}
			}
	#endif //defined(__CLIENT)
			
			if( !pWorld->GetObjFocus() )
				m_pSelectRenderObj = pObj;
			else
				m_pSelectRenderObj = NULL;
		}
 	}
	return pObj;
}

CObj* CWndWorld::SelectObj( POINT point )
{
	CWorld* pWorld = g_WorldMng();

	BOOL bOnlyNPC = FALSE;
	if( GetAsyncKeyState( VK_TAB ) & 0x8000 )	// ÅÇÅ°¸¦ ´©¸£°í ÀÖÀ¸¸é NPC¸¸ ¼¿·ºÆ® µÈ´Ù.
		bOnlyNPC = TRUE;
	
	CObj* pObj = PickObj( point, bOnlyNPC );
	if( pObj )
	{
		if( pObj->GetType() == OT_MOVER )
		{
			// ±æµåÄÄ¹îÁß¿¡´Â Á×ÀºÄÉ¸¯À» ÇÇÅ· ±ÝÁö
			if( pWorld->GetID() == WI_WORLD_GUILDWAR )
			{
				if( ((CMover*)pObj)->IsDie() )
					return NULL;
			}
			if( ((CMover*)pObj)->IsMode( TRANSPARENT_MODE )	) // ´ë»óÀÌ Åõ¸í¸ðµåÀÏ¶© Å¸°Ù ¾ÈµÊ.
			{
				return NULL;
			}			
		}

#if __VER >= 11 // __CSC_VER11_2
		if(!m_bAutoAttack)
			pWorld->SetObjFocus( pObj );
#else //__CSC_VER11_2
		pWorld->SetObjFocus( pObj );
#endif //__CSC_VER11_2
	}
	return pObj;
}

#if __VER >= 11 // __CSC_VER11_2
void CWndWorld::SetNextTarget()
{
	CWorld* pWorld = g_WorldMng();

	if(m_pNextTargetObj && pWorld)
	{
		if( m_pNextTargetObj->GetType() == OT_MOVER )
		{
			// ±æµåÄÄ¹îÁß¿¡´Â Á×ÀºÄÉ¸¯À» ÇÇÅ· ±ÝÁö
			if( pWorld->GetID() == WI_WORLD_GUILDWAR )
			{
				if( ((CMover*)m_pNextTargetObj)->IsDie() )
					return;
			}
			if( ((CMover*)m_pNextTargetObj)->IsMode( TRANSPARENT_MODE )	) // ´ë»óÀÌ Åõ¸í¸ðµåÀÏ¶© Å¸°Ù ¾ÈµÊ.
			{
				return;
			}			
		}
		pWorld->SetObjFocus( m_pNextTargetObj );
		if(m_pNextTargetObj)
		{
			CObj* pObj = pWorld->GetObjFocus();
#ifdef __AIO_BULK_FIX_001
			if (!pObj)
				return;
#endif
			m_pNextTargetObj = NULL;
#ifdef __AIO_BULK_FIX_001
			CMover* pMover = dynamic_cast<CMover*>(pObj);
			if(pMover && pMover->IsPeaceful() == FALSE)
#else
			CMover* pMover = static_cast<CMover*>(pObj);
			if(pMover->IsPeaceful() == FALSE)
#endif
				m_pRenderTargetObj = pObj;
		}
	}
	m_bAutoAttack = FALSE;
}
#endif //__CSC_VER11_2

CObj* CWndWorld::HighlightObj( POINT point )
{
	/*
	CWorld* pWorld = g_WorldMng();
	CRect rectClient = GetClientRect();
	CObj* pObj = pWorld->PickObject_Fast( rectClient, point, &pWorld->m_matProj, &g_Neuz.m_camera.m_matView, OF_MOVER|OF_ITEM,  CMover::GetActiveMover(), TRUE );
	if( pObj && pObj->GetType() == OT_MOVER && ((CMover*)pObj)->IsDie() )
		pObj = NULL;
		*/
	BOOL bOnlyNPC = FALSE;
	if( GetAsyncKeyState( VK_TAB ) & 0x8000 )	// ÅÇÅ°¸¦ ´©¸£°í ÀÖÀ¸¸é NPC¸¸ ¼¿·ºÆ® µÈ´Ù.
		bOnlyNPC = TRUE;
	CObj* pObj = PickObj( point, bOnlyNPC );	
	CObj::m_pObjHighlight = pObj;
	if( pObj && pObj->GetType() == OT_ITEM )
	{
		CRect rect;
		GetBoundRect( pObj, &rect );
		ClientToScreen( &point );
		ClientToScreen( &rect );
		g_WndMng.PutToolTip_Item( ((CItem*)pObj)->m_pItemBase, point, &rect );
	}
	
#if __VER >= 11 // __CSC_VER11_2
	if(pObj == NULL)
		m_pSelectRenderObj = NULL;
#endif //__CSC_VER11_2
	return pObj;
}

// ´©ÀûµÈ °ø°Ý°ÔÀÌÁö¸¦ ±¸ÇÑ´Ù. ( °ÔÀÌÁö ´Ü°è:0, 1, 2, 3, 4)
// ¿¹¿Ü:  0  - ¸ðÀ¸Áö ¾ÊÀº »óÅÂ, -1 - 3´Ü°è ¹ß»çÈÄ µô·¹ÀÌ »óÅÂ
#ifndef __RemoveGaugePower
int CWndWorld::GetGaugePower( int* pnValue )
{
	int nTime = GetTickCount() - m_dwPowerTick;
	if( nTime < 0 )
	{
		if( pnValue )
			*pnValue = 0;
		return -1;
	}

	nTime = min( nTime, MAX_POWER_GAUGE );
	if( pnValue )
		*pnValue = nTime;

	return MulDiv( nTime, 4, MAX_POWER_GAUGE );		
}
#endif
void CWndWorld::OnLButtonUp(UINT nFlags, CPoint point)
{
	if( g_pPlayer == NULL || g_pPlayer->IsDie() ) 
		return;

	if( m_nMouseMode == 0 && m_bRButtonDown == FALSE )
 		ReleaseCapture();

	CWorld* pWorld = g_WorldMng.Get();
	m_bFlyMove = FALSE;

	// ¿Ïµå,È° ¾îÅÃ 
	CObj* pFocusObj = pWorld->GetObjFocus();
#ifdef __RemoveGuagePower
	if( pFocusObj && m_bSelectTarget && m_timerFocusAttack.IsTimeOut() == TRUE )
	{
		if( g_pPlayer->IsAttackAble(pFocusObj) )	// pFocusObj¸¦ °ø°ÝÇÒ¼öÀÖ´ÂÁö °Ë»ç.
		{
			if( pFocusObj->GetType() == OT_MOVER )
			{
				OBJID idTarget = ((CCtrl*)pFocusObj)->GetId();		
				int nPower = GetGaugePower( NULL );	
				if( nPower >= 0 )
				{
					m_dwPowerTick = GetTickCount();
					ItemProp *pItemProp = g_pPlayer->GetActiveHandItemProp();
#ifdef __RangeHackFixes
					if (pItemProp->dwItemKind3 == IK3_WAND)
						g_pPlayer->CMD_SetMagicAttack(idTarget, nPower, g_pPlayer->m_fArrivalRange != 0.0f ? g_pPlayer->m_fArrivalRange : g_pPlayer->GetAttackRange(pItemProp->dwAttackRange));
					else if (pItemProp->dwItemKind3 == IK3_BOW
#ifdef __CROSSBOW
						|| pItemProp->dwItemKind3 == IK3_CROSSBOW
#endif
						)
						g_pPlayer->CMD_SetRangeAttack(idTarget, nPower, g_pPlayer->m_fArrivalRange != 0.0f ? g_pPlayer->m_fArrivalRange : g_pPlayer->GetAttackRange(pItemProp->dwAttackRange));
#else
					if (pItemProp->dwItemKind3 == IK3_WAND)
						g_pPlayer->CMD_SetMagicAttack(idTarget, nPower);
					else if (pItemProp->dwItemKind3 == IK3_BOW)
						g_pPlayer->CMD_SetRangeAttack(idTarget, nPower);
#ifdef __CROSSBOW
					else if (pItemProp->dwItemKind3 == IK3_CROSSBOW)
						g_pPlayer->CMD_SetRangeAttack(idTarget, nPower);
#endif // __CROSSBOW
#endif

				}	
			}
		}
	}
#endif

#if __VER >= 13 // __HOUSING
	if(!CDeployManager::GetInstance()->IsReady())
#endif // __HOUSING
	ControlPlayer( WM_LBUTTONUP, point );

	m_bSelectTarget = FALSE;
}


// pTarget¿¡ ¸Â´Â ¸Þ´º¸¦ ¶ç¿î´Ù.
void CWndWorld::ShowMoverMenu( CMover* pTarget )
{
	// ¸Þ´º¸¦ ¶ç¿ì±â¿¡ Àû´çÇÑ °Å¸®ÀÎÁö È®ÀÎ.
	D3DXVECTOR3 vDist = pTarget->GetPos() - g_pPlayer->GetPos();
	FLOAT fDistSq = D3DXVec3LengthSq( &vDist );
#if __VER >= 15 // __IMPROVE_SYSTEM_VER15
	if( (fDistSq < 20.0f * 20.0f) && ( m_bRButtonDown == FALSE || ( pTarget->IsPlayer() && m_bRButtonDown == TRUE ) ) )
#else // __IMPROVE_SYSTEM_VER15
	if( (fDistSq < 20.0f * 20.0f) && m_bRButtonDown == FALSE )
#endif // __IMPROVE_SYSTEM_VER15
	{
#ifdef __AIO_BULK_FIX_001
		if (!g_pPlayer->IsAuthHigher(AUTH_GAMEMASTER) && (pTarget->HasBuff(BUFF_SKILL, SI_ACR_SUP_DARKILLUSION) || pTarget->IsMode(TRANSPARENT_MODE)))
			return;
#endif
		g_pPlayer->ClearDest();
		m_wndMenuMover.DeleteAllMenu();
		m_wndMenuMover.SetLargeWidth( 0 );

		// ÀÌ°É ¾ÈÇØÁÖ¸é ÀÌ¹Ì SetCapture°¡ µÈ »óÅÂ¶ó¼­ ¸Å½ÃÁö°¡ ¸Å´º¿¡ ¾È°£´Ù.
		// Ã³À½ ´­·¶À» ¶§ ±×³É ´ÝÇô¹ö¸®°Ô µÈ´Ù.
		ReleaseCapture();
		BOOL bView = FALSE;

		if( pTarget->IsPlayer() )
		{
#if __VER < 12 // __CSC_VER12_1
			if( pTarget->m_vtInfo.IsVendorOpen() )
				return;
#endif //__CSC_VER12_1

#if __VER >= 12 // __CSC_VER12_1
			if( pTarget->m_vtInfo.IsVendorOpen() )
			{
				m_wndMenuMover.AppendMenu( 0,  MMI_QUERYEQUIP , prj.GetText(TID_MMI_QUERYEQUIP) );
			}
			else
			{
#endif //__CSC_VER12_1
			m_wndMenuMover.AppendMenu( 0,  MMI_TRADE        , prj.GetText( TID_MMI_TRADE ) );
			m_wndMenuMover.AppendMenu( 0,  MMI_ADD_MESSENGER, prj.GetText( TID_MMI_ADD_MESSENGER ) );
			m_wndMenuMover.AppendMenu( 0,  MMI_INVITE_PARTY , prj.GetText( TID_MMI_INVITE_PARTY ) );

			CGuild* pGuild	= g_pPlayer->GetGuild();
			if( pGuild )
			{
				CGuildMember* pMember	= pGuild->GetMember( g_pPlayer->m_idPlayer );
				if( pMember )
				{
					if( pGuild->m_adwPower[pMember->m_nMemberLv] & PF_INVITATION )
						m_wndMenuMover.AppendMenu( 0, MMI_INVITE_COMPANY, prj.GetText( TID_MMI_INVITE_COMPANY ) );
				}
			}


#if __VER >= 8     // 8Â÷ µà¾óÁ¸¿¡ °ü°è¾øÀÌ PVP°¡´ÉÇÏ°ÔÇÔ   Neuz, World
			if( !g_pPlayer->IsBaseJob() && pTarget->IsDie() == FALSE )	// ·¹º§ÀÌ 15ÀÌ»óÀÏ¶§¸¸ ¸Þ´º°¡ ³ªÅ¸³².
			{
				BOOL bInsert = TRUE;
				if(g_pPlayer && g_pPlayer->GetWorld() && g_pPlayer->GetWorld()->GetID() == WI_WORLD_GUILDWAR)
					bInsert = FALSE;
				if(fDistSq < 10.0f)
					bInsert = FALSE;

				if( bInsert )
				{
					m_wndMenuMover.AppendMenu( 0,  MMI_DUEL, prj.GetText( TID_MMI_DUEL ) );
				}
			}
#else	// __VER >= 8  
			if( g_eLocal.GetState( EVE_18 ) == 1 )
			{
				if( pTarget->IsDie() == FALSE )	// ·¹º§ÀÌ 15ÀÌ»óÀÏ¶§¸¸ ¸Þ´º°¡ ³ªÅ¸³².
				{
					BOOL bInsert = FALSE;

					//if( ::GetLanguage() == LANG_KOR )	
					//	bInsert = ( g_pPlayer->IsRegionAttr( RA_SAFETY ) == FALSE );
					//else						
						bInsert = ( g_pPlayer->IsRegionAttr( RA_FIGHT ) && pTarget->IsRegionAttr( RA_FIGHT ) );	// __JAPAN_PVP


					if( bInsert )
					{
						m_wndMenuMover.AppendMenu( 0,  MMI_DUEL, "Duel - 1 vs 1" );
						if( g_Party.IsLeader( g_pPlayer->m_idPlayer ) == TRUE )
							m_wndMenuMover.AppendMenu( 0,  MMI_DUEL_PARTY, "Duel - Party vs Party" );
					}
				}
			}
#endif	// __VER >= 8

			m_wndMenuMover.AppendMenu( 0, MMI_TRACE, prj.GetText( TID_MMI_TRACE ) );	
			m_wndMenuMover.AppendMenu( 0, MMI_QUERYEQUIP , prj.GetText(TID_MMI_QUERYEQUIP) );
			m_wndMenuMover.AppendMenu( 0, MMI_CHEER , prj.GetText( TID_MMI_CHEER ) );
#if __VER >= 15 // __CAMPUS
			CCampus* pCampus = CCampusHelper::GetInstance()->GetCampus();
			if( pCampus == NULL )
				m_wndMenuMover.AppendMenu( 0, MMI_INVITE_CAMPUS , prj.GetText(TID_GAME_MENU_CAMPUS_INVITATION) );
			else
			{
				if( pCampus->IsMember( pTarget->m_idPlayer ) )
					m_wndMenuMover.AppendMenu( 0, MMI_REMOVE_CAMPUS , prj.GetText(TID_GAME_MENU_CAMPUS_SEVERANCE) );
				else
					m_wndMenuMover.AppendMenu( 0, MMI_INVITE_CAMPUS , prj.GetText(TID_GAME_MENU_CAMPUS_INVITATION) );
			}
#endif // __CAMPUS
#if __VER >= 12 // __CSC_VER12_1
			}
#endif //__CSC_VER12_1
			bView = TRUE;
		}
		else
		{
			LPCHARACTER lpCharacter = pTarget->GetCharacter();
			if( lpCharacter )
			{
				int nCount = 0;
				UINT nMenu = 0; 
				for( int j = 0; j < MAX_MOVER_MENU ; ++j )
				{
					if( lpCharacter->m_abMoverMenu[ j ] )
					{
						if( nCount == 0 )
							nMenu = j;

						++nCount;
						if( 1 < nCount )
						{
							break;
						}
					}
				}

				if( 1 < nCount )
				{
					for( int i = 0; i < MAX_MOVER_MENU; i++ )
					{
						if( i == MMI_QUEST )
						{
							// ÀÌ Ä³¸¯ÅÍ¿¡°Ô Äù½ºÆ®°¡ ÀÖ³ª?
							// Äù½ºÆ®prop¸¦ µÚÁ®¼­ µ¿ÀÏ ÀÌ¸§ÀÇ propÀÌ ÀÖ´ÂÁö È®ÀÎ.
							// È®ÀÎ µÇ¾úÀ¸¸é ÀÏ´Ü Äù½ºÆ®´Â Á¸ÀçÇÏ´Â °Í.
							// prop¿¡¼­ ÇØ´ç Ä³¸¯ÅÍ¿¡ ÇØ´çÇÏ´Â Äù½ºÆ®¸¦ ¼öÁýÇÑ´Ù.
							// ¼öÁýÀÌ ¿Ï·áµÇ¸é, ³»±â¼öÇàÇÑ Äù½ºÆ® °¹¼ö¿Í ºñ±³ÇÑ´Ù.
							// ³»°¡ ÇØ´ç Ä³¸¯ÅÍ¿¡ ÇØ´çÇÏ´Â Äù½ºÆ®º¸´Ù ÀûÀº °¹¼öÀÌ¸é ´õ ÇÒ ¼ö ÀÖÀ¸¹Ç·Î
							// Äù½ºÆ® ¸Þ´º È°¼ºÈ­. 
						}
						if( lpCharacter->m_abMoverMenu[ i ] )
						{
#ifdef __ADDMENU2
							if (lpCharacter->m_abMoverMenu2[i] == FALSE)
#endif
							{
								if (i == MMI_GUILDBANKING)
								{
									CGuild* pGuild = g_pPlayer->GetGuild();
									if (pGuild && g_eLocal.GetState(ENABLE_GUILD_INVENTORY))
										m_wndMenuMover.AppendMenu(0, i, prj.GetText(TID_MMI_DIALOG + i));
									bView = TRUE;
								}
#ifdef __JEFF_11_4
								else if (i == MMI_ARENA_ENTER)
								{
									if (g_pPlayer && !g_pPlayer->IsBaseJob())
										m_wndMenuMover.AppendMenu(0, i, prj.GetText(TID_MMI_DIALOG + i));
									bView = TRUE;
								}
#endif
								else
								{
									{
										m_wndMenuMover.AppendMenu(0, i, prj.GetText(TID_MMI_DIALOG + i));
										bView = TRUE;
									}
								}
							}
#ifdef __ADDMENU2
							else
							{
								m_wndMenuMover.AppendMenu(0, i, lpCharacter->m_abMoverMenuText[i]);
								bView = TRUE;
							}
#endif
						}
					}
				}
				else
				{
					OnCommand( nMenu, 0, &m_wndMenuMover );
				}
			}
		}

		if( bView )
		{
			CRect rectBound;
			GetBoundRect( pTarget, &rectBound );
			m_wndMenuMover.Move( CPoint( rectBound.right, rectBound.top ) );
			m_wndMenuMover.SetVisible( TRUE );
			m_wndMenuMover.SetFocus();
		} else
		{
			m_wndMenuMover.SetVisible( FALSE );
		}
	}
	else
	{
		if( g_pPlayer->m_pActMover->IsFly() == FALSE )
			g_pPlayer->SetDestObj( pTarget );	// ¸ñÇ¥°¡ ÁÖ¾îÁö¸é ÀÚµ¿ ÀÌµ¿ 
	}
}

void CWndWorld::OnLButtonDown(UINT nFlags, CPoint point)
{
	if( m_bViewMap )
		return;
	
	m_objidTracking	= NULL_ID;

	if( g_pPlayer == NULL || g_pPlayer->IsDie() ) 
		return;
	if( g_pPlayer->m_vtInfo.VendorIsVendor() )
		return;
#ifdef __S_SERVER_UNIFY
	if( g_WndMng.m_bAllAction == FALSE )
		return;
#endif // __S_SERVER_UNIFY
	if( g_WndMng.GetWndVendorBase() )
		return;
	if( g_pPlayer->m_dwMode & DONMOVE_MODE )	// µ·¹«ºê ¸ðµå¸é ¾Ï°Íµµ ¸øÇÔ.
		return;
#if __VER >= 10 // __LEGEND	//	10Â÷ Àü½Â½Ã½ºÅÛ	Neuz, World, Trans
//	if( g_pPlayer->GetAdjParam( DST_CHRSTATE ) & CHS_LOOT)			return;
	if( g_pPlayer->GetAdjParam( DST_CHRSTATE ) & CHS_SETSTONE)		return;
#endif	//__LEGEND	//	10Â÷ Àü½Â½Ã½ºÅÛ	Neuz, World, Trans

#ifdef __EVE_MINIGAME
	if( g_WndMng.GetWndBase(APP_MINIGAME_KAWIBAWIBO) )
		return;
	if( g_WndMng.GetWndBase(APP_MINIGAME_DICE) )
		return;
#endif

#if __VER >= 13 // __RAINBOW_RACE
	if( g_WndMng.GetWndBase(APP_RR_MINIGAME_KAWIBAWIBO) )
		return;
	if( g_WndMng.GetWndBase(APP_RR_MINIGAME_DICE) )
		return;
	if( g_WndMng.GetWndBase(APP_RR_MINIGAME_ARITHMETIC) )
		return;
	if( g_WndMng.GetWndBase(APP_RR_MINIGAME_STOPWATCH) )
		return;
	if( g_WndMng.GetWndBase(APP_RR_MINIGAME_TYPING) )
		return;
	if( g_WndMng.GetWndBase(APP_RR_MINIGAME_CARD) )
		return;
	if( g_WndMng.GetWndBase(APP_RR_MINIGAME_LADDER) )
		return;	
#endif //__RAINBOW_RACE

#if __VER >= 9 // __CSC_VER9_1
	if( g_WndMng.GetWndBase(APP_SMELT_JEWEL) )
		return;
#endif //__CSC_VER9_1

	if( GetBuffIconRect( II_SYS_SYS_SCR_RETURN, point ) )	// ±ÍÈ¯ÀÇ µÎ·ç¸¶¸® ¾ÆÀÌÄÜÀ» Å¬¸¯ÇÏ¸é ´õºíÅ¬¸¯±îÁö °Ë»ç 
		return;
	if( GetBuffIconRect( II_SYS_SYS_SCR_PARTYSUMMON, point ) )	// ±ÍÈ¯ÀÇ µÎ·ç¸¶¸® ¾ÆÀÌÄÜÀ» Å¬¸¯ÇÏ¸é ´õºíÅ¬¸¯±îÁö °Ë»ç 
		return;
#if __VER >= 8 //__CSC_VER8_5
#ifdef __PKSERVER_USE_ANGEL
	if(g_eLocal.GetState( EVE_PK ))
	{
		if( GetBuffIconRect(II_SYS_SYS_QUE_ANGEL_RED, point) ||
			GetBuffIconRect(II_SYS_SYS_QUE_ANGEL_GREEN, point) ||
			GetBuffIconRect(II_SYS_SYS_QUE_ANGEL_BLUE, point) ||
			GetBuffIconRect(II_SYS_SYS_QUE_ANGEL_WHITE, point) )
		{
			//Create 100 % Angel Item.
			g_DPlay.SendAngelBuff();
			return;
		}
	}
#else //__PKSERVER_USE_ANGEL
	if( GetBuffIconRect(II_SYS_SYS_QUE_ANGEL_RED, point) ||
		GetBuffIconRect(II_SYS_SYS_QUE_ANGEL_GREEN, point) ||
		GetBuffIconRect(II_SYS_SYS_QUE_ANGEL_BLUE, point) ||
		GetBuffIconRect(II_SYS_SYS_QUE_ANGEL_WHITE, point) )
	{
		//Create 100 % Angel Item.
		g_DPlay.SendAngelBuff();
		return;
	}
#endif //__PKSERVER_USE_ANGEL
#endif //__CSC_VER8_5

#if __VER >= 9	// __PET_0410
	if( GetBuffIconRect(II_SYS_SYS_SCR_PET_FEED_POCKET, point) )
		return;		
#endif //__PET_0410

	if( g_WndMng.GetWndBase(APP_WEBBOX) || g_WndMng.GetWndBase(APP_WEBBOX2) )
		return;

#ifdef __ITEM_SEARCH
	if (g_WndMng.GetWndBase(APP_INVENTORY))
	{
		CWndInventory* pWndInventory = (CWndInventory*)GetWndBase(APP_INVENTORY);
		CWndEdit* pSearchBox = (CWndEdit*)pWndInventory->GetDlgItem(WIDC_EDIT1);
		pWndInventory->KillFocus(pSearchBox, NULL);
		pSearchBox->Empty();
	}
#endif

	m_timerLButtonDown.Set( 0 );
	// R¹öÆ°Å¬¸¯ 200msÀÌ³»¶ó¸é µ¿½Ã¿¡ ´­·¯Áø °ÍÀ¸·Î ÆÇ´Ü -> ½ºÅ³ »ç¿ë ¶Ç´Â Æ÷Ä¿½ÌÀ» ½ºÅµÇÔ.
	if( m_timerRButtonDown.GetLeftTime() < 200 )
		return;
#if __VER >= 13 // __HOUSING
	if(CDeployManager::GetInstance()->IsReady())	
	{
		if(CDeployManager::GetInstance()->IsCollide())
		{
			g_WndMng.PutString( prj.GetText( TID_GAME_HOUSING_INSTALL_FAIL01 ), NULL, prj.GetTextColor( TID_GAME_HOUSING_INSTALL_FAIL01 ) );
				return;
		}
		HOUSINGINFO *phousingInfo;
		phousingInfo = CDeployManager::GetInstance()->EndDeploy();
		g_DPlay.SendHousingReqSetupFurniture( *phousingInfo );
		return;
	}
#endif // __HOUSING

#if __VER >= 15 // __GUILD_HOUSE
	if( GuildDeploy()->IsReady( ) )
	{
		if( GuildDeploy()->IsCollide( ) )
		{
			g_WndMng.PutString( prj.GetText( TID_GAME_HOUSING_INSTALL_FAIL01 ), NULL, prj.GetTextColor( TID_GAME_HOUSING_INSTALL_FAIL01 ) );
				return;
		}
		
		HOUSING_ITEM* pItem = GuildDeploy()->EndDeploy();
		if( GUILDHOUSE_PCKTTYPE_SETUP == GuildHouse->GetMode( ) )
			GuildHouse->Setup( *pItem );
		else 
		if( GUILDHOUSE_PCKTTYPE_RESET == GuildHouse->GetMode( ) )
			GuildHouse->Reset( *pItem );
		return;
	}
#endif
	
	SetCapture();
	m_ptMouseOld = point;
	CWorld* pWorld = g_WorldMng.Get();

	CObj* pSelectOld = pWorld->GetObjFocus();
	CObj* pSelectObj = CObj::m_pObjHighlight;	// ÇöÀç Ä¿¼­ ´ë°í ÀÖ´Â ¿ÀºêÁ§Æ®.
#if __VER < 11 // __CSC_VER11_2
	m_bAutoAttack = FALSE;
#else //__CSC_VER11_2
	if(m_pNextTargetObj == NULL && pSelectOld == NULL)
		m_bAutoAttack = FALSE;
#endif //__CSC_VER11_2
	g_pPlayer->ClearCmd();
	if( pSelectObj && pSelectObj->GetType() == OT_MOVER )
	{
		CMover* pSelectMover = (CMover *)pSelectObj;
		if( m_bRButtonDown || m_nMouseMode == 1 )	// ¿ì¹öÆ° ´©¸£°í ÀÖ°Å³ª / ¸¶¿ì½º Ä¿¼­ »ç¶óÁø ¸ðµåÀÏ¶© ¹«Á¶°Ç ¾ÈÀâÈù´Ù.
#if __VER >= 11 // __CSC_VER11_2
		{
			m_bAutoAttack = FALSE;
			pSelectObj = NULL;
		}
#else //__CSC_VER11_2
			pSelectObj = NULL;
#endif //__CSC_VER11_2
		else
		{
			if( g_pPlayer->m_pActMover->IsFly() )
			{
#if __VER >= 11 // __CSC_VER11_2
				m_bAutoAttack = FALSE;
#endif //__CSC_VER11_2
				if( pSelectMover->IsNPC() )
				{
					if( pSelectMover->IsPeaceful() == FALSE && pSelectMover->IsFlyingNPC() == FALSE )	
						pSelectObj = NULL;			// ºñÇà¸øÇÏ´Â ¸ó½ºÅÍ´Â ¼¿·ºÆ® ¾ÈµÊ.
				}
				else if( pSelectMover->IsPlayer() )		
					pSelectObj = NULL;			// ÇÃ·¹ÀÌ¾îµµ ¼¿·ºÆ® ¾ÈµÊ.
				else
					pSelectObj = SelectObj( point ); 
			} 
			else
			{
				pSelectObj = SelectObj( point );
#if __VER >= 11 // __CSC_VER11_2
				CMover* pMover = (CMover*)pSelectObj;
				if(pMover && (pMover->IsPlayer() || pMover->IsPeaceful() == FALSE)) //NPC¸¦ Á¦¿ÜÇÑ ¸ó½ºÅÍ or ÇÃ·¹ÀÌ¾î¸¸ ´ÙÀ½ Å¸°ÙÀ¸·Î ÁöÁ¤
					m_pRenderTargetObj = pSelectObj;
#endif //__CSC_VER11_2
				if( pSelectOld && pSelectOld == pSelectObj )  // ÀÌ¹Ì ¼¿·ºÆ® µÇ¾î ÀÖ°í »õ·Î ¼¿·ºÆ®ÇÑ°Ô ±×³ÑÀÌ¸é
				{
#if __VER >= 11 // __CSC_VER11_2
					m_bAutoAttack = FALSE;
					if(m_pNextTargetObj != NULL) //´ÙÀ½ Å¸°ÙÀÌ ÀÖÀ» °æ¿ì °ø°ÝÇÏ´Â ³ðÀ» ´Ù½Ã ¼±ÅÃÇÏ¸é ´ÙÀ½ Å¸°Ù Á¦°Å
						m_pNextTargetObj = NULL;
#endif //__CSC_VER11_2
					//if( g_Option.m_bAutoAttack )		// ¿©±â¾ß¿©±â - ÀÚµ¿°ø°Ý ON
					//	m_bAutoAttack = TRUE;					  // ÀÚµ¿ °ø°Ý.
#ifndef __RemoveGaugePower // Wands can auto attack
					ItemProp *pItemProp = g_pPlayer->GetActiveHandItemProp();
					if( pItemProp )
					{   
						if( pItemProp->dwItemKind3 != IK3_WAND ) //WandÀÏ °æ¿ì AutoAttackÀ» ÇÏÁö ¾ÊÀ½.
						{
							if( g_Option.m_bAutoAttack )		// ¿©±â¾ß¿©±â - ÀÚµ¿°ø°Ý ON
								m_bAutoAttack = TRUE;		// ½ºÅ³°ø°Ý ½ÃÀÛµÇ¸é ÀÚµ¿°ø°Ýµµ ½ÃÀÛ.
						}
					}	
#else
					if (g_Option.m_bAutoAttack)
						m_bAutoAttack = TRUE;
#endif
				}
#if __VER >= 11 // __CSC_VER11_2
				else if( pSelectOld != NULL && m_bAutoAttack && pSelectOld != pSelectObj ) //ÀÌ¹Ì Å¸°ÙÀÌ ÀâÇô °ø°Ý»óÅÂ¿¡¼­ ´Ù¸¥ Å¸°ÙÀ» ÀâÀ» °æ¿ì
				{
					m_pNextTargetObj = pSelectObj;
				}
				else 
					m_bAutoAttack = FALSE;
#endif //__CSC_VER11_2
			}
		}
	} 
	else
#if __VER >= 11 // __CSC_VER11_2
	{
		pSelectObj = SelectObj( point );
		m_bAutoAttack = FALSE;
		m_pNextTargetObj = NULL;
		m_pRenderTargetObj = NULL;
	}
#else //__CSC_VER11_2
		pSelectObj = SelectObj( point );
#endif //__CSC_VER11_2
	

#if __VER < 8     // 8Â÷ ctrl ÀÚµ¿°ø°Ý±â´É »èÁ¦

	if( (nFlags & MK_CONTROL) == MK_CONTROL )	// ÄÁÆ®·Ñ ´©¸£¸é¼­ Å¬¸¯Çß´Ù.
		if( pSelectObj && pSelectObj->GetType() == OT_MOVER )
			m_bAutoAttack = TRUE;

#endif	// __VER < 8  
		

//#ifdef __YAUTOATTACK
#if 0
	m_bAutoAttack = FALSE;
/*
	if( m_bAttackDbk && pSelectObj && pSelectObj->GetType() == OT_MOVER )
		m_bAutoAttack = TRUE;
	
	if( m_bAutoAttack == FALSE && pSelectObj && pSelectObj->GetType() == OT_MOVER )
		m_bAttackDbk = TRUE;
	else
		m_bAttackDbk  = FALSE;
*/
	if( m_bAttackDbk && pSelectObj && pSelectObj->GetType() == OT_MOVER )
		m_bAutoAttack = TRUE;
	
	if( m_bAutoAttack == FALSE && pSelectObj && pSelectObj->GetType() == OT_MOVER )
		m_bAttackDbk = TRUE;
	else
		m_bAttackDbk = FALSE;
	
	if( pSelectObj == NULL )
	{
		m_bAutoAttack = FALSE;
	}
#else //__YAUTOATTACK

//	m_bAutoAttack = FALSE;
//	if( (nFlags & MK_CONTROL) == MK_CONTROL )	// ÄÁÆ®·Ñ ´©¸£¸é¼­ Å¬¸¯Çß´Ù.
//		if( pSelectObj && pSelectObj->GetType() == OT_MOVER )
//			m_bAutoAttack = TRUE;
#endif //__YAUTOATTACK

	m_dwNextSkill = NEXTSKILL_NONE;	// ¿ÞÂÊ¹öÆ° ´©¸£¸é ½ºÅ³¿¹¾à Ãë¼Ò.

#ifdef __CLIENT
	// ½ºÅ³¹Ù ½ÇÇàÁß¿¡ ¿ÞÂÊ¹öÆ° Å¬¸¯Çß´Ù¸é ½ºÅ³¹Ù ½ÇÇà Ãë¼Ò
	CWndTaskBar* pTaskBar = (CWndTaskBar*)g_WndMng.m_pWndTaskBar;
	if( pTaskBar->m_nExecute )
		g_DPlay.SendEndSkillQueue();		// ½ºÅ³Å¥ ½ÇÇà Áß´ÜÇÏ¶ó°í ¼­¹ö·Î º¸³¿.
#endif // Client

	// ½ºÅ³¹Ù »ç¿ëÁß¿¡ ÀÌµ¿ÇÏ¸é Ãë¼ÒµÈ´Ù.
	if( g_pPlayer->m_dwFlag & MVRF_SKILL )		
		g_pPlayer->m_dwFlag &= (~MVRF_SKILL);

	if( pSelectObj == NULL ) 
	{
		m_bFreeMove = TRUE;
		if( g_pPlayer->m_pActMover->IsFly() )
		{
			s_bAccKeyed	= FALSE;
			m_bFlyMove	= TRUE;
		}
	}
	else 
	{
		if( pSelectObj->GetType() == OT_MOVER )
		{
			CMover* pMover = (CMover*)pSelectObj;
#if __VER >= 11 // __ADD_ZOOMOPT
			float	fDistant;

			if(g_Option.m_bZoomLimit)
				fDistant = 20.0f;
			else
				fDistant = 40.0f;

#if __VER >= 12 // __CSC_VER12_1
			if( pMover->IsPlayer() &&
				!pMover->IsActiveMover() &&
				pMover->m_vtInfo.IsVendorOpen() &&
				CMover::GetActiveMover()->m_vtInfo.GetOther() == NULL &&
				pMover->m_fDistCamera < fDistant &&
				!(GetAsyncKeyState(VK_MENU) & 0x8000) ) //Alt Key ¾È ´­·¶À» °æ¿ì¿¡¸¸ ÁøÀÔ
#else //__CSC_VER12_1
			if( pMover->IsPlayer() &&
				!pMover->IsActiveMover() &&
				pMover->m_vtInfo.IsVendorOpen() &&
				CMover::GetActiveMover()->m_vtInfo.GetOther() == NULL &&
				pMover->m_fDistCamera < fDistant)
#endif //__CSC_VER12_1
#else
			if( pMover->IsPlayer() &&
				!pMover->IsActiveMover() &&
				pMover->m_vtInfo.IsVendorOpen() &&
				CMover::GetActiveMover()->m_vtInfo.GetOther() == NULL &&
				pMover->m_fDistCamera < 20.0f)
#endif
			{
				if( pMover->IsRegionAttr( RA_SAFETY ) )
				{
					g_DPlay.SendQueryPVendorItem( pMover->GetId() );				
				}
				else if( ( GetAsyncKeyState(VK_CONTROL) & 0x8000 ) == FALSE )
				{
					g_DPlay.SendQueryPVendorItem( pMover->GetId() );
				}
			}
			else if( pMover->IsPlayer() && FALSE == pMover->IsActiveMover() && g_bKeyTable[g_Neuz.Key.chTrace] )
			{
				if( g_pPlayer->m_pActMover->IsFly() == FALSE )		// ºñÇàÁßÀÌ ¾Æ´Ò¶§¸¸ µû¶ó°¡±â µÈ´Ù.
				{	
					m_objidTracking	= pMover->GetId();
					g_pPlayer->SetDestObj( pMover );
				} 
			}	
			else
			{
				PLAYSND( pMover->GetProp()->dwSndIdle1 );
				// ¸Þ´º¸¦ ¶ç¿ì±â
				if( pMover->IsPeaceful() && !g_pPlayer->IsFly() &&
				   ( pMover->IsPlayer() == FALSE || ( pMover->IsPlayer() && (GetAsyncKeyState(VK_MENU) & 0x8000) ) ) ) 
				{
#if __VER >= 11 // __GUILD_COMBAT_1TO1
					// 1:1±æµå ´ëÀüÀå ¾È¿¡¼­´Â ÇÃ·¹ÀÌ¾î ¸Þ´º »ç¿ë ºÒ°¡
					if(g_GuildCombat1to1Mng.IsPossibleMover(g_pPlayer) && g_GuildCombat1to1Mng.IsPossibleMover(pMover))
					{
						if(!pMover->IsPlayer())
							ShowMoverMenu( pMover );
					}
					else
					{
						m_bAutoAttack = FALSE;
						ShowMoverMenu( pMover );

// 						Acmd_Test* pNewAcmd = new Acmd_Test;
// 						pNewAcmd->_pModel = &m_meshArrow;
// 						InsertAcmd( pNewAcmd );
					}
#else //__GUILD_COMBAT_1TO1
					ShowMoverMenu( pMover );
#endif //__GUILD_COMBAT_1TO1
				} 
			}

			m_bSelectTarget = TRUE;
			if( pSelectObj != pSelectOld )
			{
				m_timerFocusAttack.Reset();
				//static int a; a++;
				//TRACE( "fuck %d \n", a );
			}
			m_dwPowerTick = ::GetTickCount();
		}
		else if( pSelectObj->GetType() == OT_ITEM )
		{
			m_bSelectTarget = TRUE;
		}
		else if( pSelectObj->GetType() == OT_CTRL )
		{
			m_bSelectTarget = TRUE;
#if __VER >= 15 // __GUILD_HOUSE
			ShowCCtrlMenu( (CCtrl*)pSelectObj );	
#endif
		}
	}

	ControlPlayer( WM_LBUTTONDOWN, point );
}

void CWndWorld::OnRButtonUp(UINT nFlags, CPoint point)
{
	if( m_nMouseMode == 0 )	// ¸ðµå1ÀÏ¶© ¸±¸®Áî ÇØ¼± ¾ÈµÈ´Ù.
		ReleaseCapture();
	ControlPlayer( WM_RBUTTONUP, point );
#if __VER >= 15 // __IMPROVE_SYSTEM_VER15
	if( point == m_ptMouseSpot && MenuException( point ) == TRUE )
	{
		CObj* pSelectObj = CObj::m_pObjHighlight;	// ÇöÀç Ä¿¼­ ´ë°í ÀÖ´Â ¿ÀºêÁ§Æ®
		CMover* pMover = ( CMover* )pSelectObj;
		if( IsValidObj( pSelectObj ) && pSelectObj->GetType() == OT_MOVER && pMover->IsPlayer() )
		{
			m_bAutoAttack = FALSE;
			m_bSelectTarget = TRUE;
			g_WorldMng()->SetObjFocus( pSelectObj );
			ShowMoverMenu( pMover );
		}
	}
#endif // __IMPROVE_SYSTEM_VER15
	CMover* pMover = CMover::GetActiveMover();
//	pMover->SendActMsg( OBJMSG_ACC_STOP );	// °¡¼ÓÁßÁö
#ifndef __VRCAMERA
	if( g_pPlayer && g_pPlayer->m_pActMover->IsFly() && !g_Neuz.m_camera.IsLock() )
		g_Neuz.m_camera.Unlock();
#endif
#ifdef __VRCAMERA
	if( m_bCameraMode == TRUE )
	{
		if( g_pPlayer && g_pPlayer->m_pActMover->IsFly() && !g_Neuz.m_camera.IsLock() )
			g_Neuz.m_camera.Unlock();
		m_bCameraMode = FALSE;
	}
#endif
#ifdef __FL_CUSTOM_HP_BAR_V2
	if (g_pPlayer && g_pPlayer->m_pActMover->IsActJump() == FALSE)
	{
		CWorld* pWorld = g_WorldMng.Get();
		if (pWorld && pWorld->GetObjFocus() && pWorld->GetObjFocus()->GetType() == OT_MOVER)
		{
			CMover* pMover = (CMover*)pWorld->GetObjFocus();
			if (pMover && pMover->IsPlayer())
			{
				if (bOnSurface)
				{
					if (g_pPlayer->m_pActMover->IsFly() == FALSE)
					{
						m_objidTracking = pMover->GetId();
						g_pPlayer->SetDestObj(pMover);
						if (pMover->GetName())
						{
							CString str1;
							str1.Format("Following the %s", pMover->GetName());
							g_WndMng.PutString(str1, NULL, prj.GetTextColor(TID_GAME_NAME_PET_S00));
						}
					}
				}
			}

		}
	}
#endif
}
void CWndWorld::OnRButtonDown(UINT nFlags, CPoint point)
{
	if( g_Option.m_nInterface == 0 )	// ±¸¹öÀüÀÏ¶§¸¸
		m_objidTracking		= NULL_ID;	// ¿À¸¥¹öÆ° ´©¸£¸é µû¶ó°¡±â ÇØÁ¦µÈ´Ù.
	if( IsFullMax() && m_wndTitleBar.GetWindowRect( TRUE ).PtInRect( point ) )
		return;
	if( g_pPlayer == NULL ) 
		return;
	if( CMover::GetActiveMover()->m_vtInfo.VendorIsVendor() )
		return;
	if( g_WndMng.GetWndBase(APP_WEBBOX) || g_WndMng.GetWndBase(APP_WEBBOX2) )
		return;
#ifdef __S_SERVER_UNIFY
	if( g_WndMng.m_bAllAction == FALSE )
		return;
#endif // __S_SERVER_UNIFY
	

#ifdef __VRCAMERA
	if( CObj::m_pObjHighlight == NULL )
	{
		SetCapture();
		m_ptMouseOld = point;
		m_bCameraMode = TRUE;
	}
#endif
//	m_bAutoAttack = FALSE;
	m_ptMouseSpot = point;
	SetCapture();
	m_timerRButtonDown.Set( 0 );;
	// ÁÂÃø ¹öÆ°ÀÌ ´­·¯ÁøÁö 1000ºÐÀÇ 200ÃÊ ³»¶ó¸é µ¿½Ã¿¡ ´­·¯Áø °ÍÀ¸·Î ÆÇ´Ü, µ¿½Ã ´­·¯Áø °ÍÀº Á¡ÇÁ, 
	// µû¶ó¼­ ½ºÅ³ »ç¿ë ¶Ç´Â Æ÷Ä¿½ÌÀ» ½ºÅµÇÔ.
	if( m_timerLButtonDown.GetLeftTime() < 200 )
		return;
//	CRect rect = GetClientRect();
	if( g_Option.m_nInterface == 0 )	// ±¸¹öÀüÀÎÅÍÆäÀÌ½º ¹æ½Ä¿¡¼­¸¸ ¿ìÅ¬¸¯ÀÌ ½ºÅ³.
	{
		CWorld* pWorld = g_WorldMng();
		CObj* pTargetObj = CObj::m_pObjHighlight;		// Ä¿¼­¸¦ ´ë°í ÀÖ´ø ¿ÀºêÁ§Æ®°¡ ÇÏÀÌ¶óÀÌÆ® ¿ÀºêÁ§ÀÌ´Ù.
		if( g_pPlayer->m_pActMover->IsFly() == FALSE )
		{
			if( pTargetObj )
			{
				pWorld->SetObjFocus( pTargetObj );

				CMover* pMover = (CMover*)pTargetObj;
				if( pMover->GetType() == OT_MOVER )
					m_dwNextSkill = NEXTSKILL_ACTIONSLOT;	// ½ºÅ³ »ç¿ë ¿¹¾à.
			} else
				m_dwNextSkill = NEXTSKILL_ACTIONSLOT;	// ½ºÅ³ »ç¿ë ¿¹¾à.
		}
	}
}	

//
//
void CWndWorld::OnMButtonUp(UINT nFlags, CPoint point)
{
	if( m_nMouseMode == 0 )
		ReleaseCapture();
#ifndef __VRCAMERA
	if( g_pPlayer->m_pActMover->IsFly() && !g_Neuz.m_camera.IsLock() )
		g_Neuz.m_camera.Unlock();
#endif
}
void CWndWorld::OnMButtonDown(UINT nFlags, CPoint point)
{
	if( IsFullMax() && m_wndTitleBar.GetWindowRect( TRUE ).PtInRect( point ) )
		return;
#ifndef __VRCAMERA
	SetCapture();
	m_ptMouseOld = point;
#endif
}

BOOL CWndWorld::GetBuffIconRect( DWORD dwID, const CPoint& point )
{
	vector <BUFFICONRECT_INFO>::iterator it = m_rcCheck.begin();
	for( ; it != m_rcCheck.end(); ++it )
	{
		BUFFICONRECT_INFO &info = *it;
		if( PtInRect( &info.rc, point ) == TRUE && info.dwID == dwID )
		{
			return TRUE;
		}
	}

	return FALSE;
}

void CWndWorld::OnLButtonDblClk( UINT nFlags, CPoint point)
{
	m_objidTracking		= NULL_ID;
#if __VER >= 13 // __HOUSING
	if(!CDeployManager::GetInstance()->IsReady())
#endif // __HOUSING
	ControlPlayer( WM_LBUTTONDBLCLK, point );
	CRect rect = GetClientRect();
	CWorld* pWorld = g_WorldMng.Get();
	CObj* pFocusObj	= g_WorldMng.Get()->GetObjFocus();
	if( pFocusObj && CObj::m_pObjHighlight == pFocusObj )

#ifdef __RemoveGaugePower
		m_bAutoAttack = TRUE;
#else
#if __VER >= 11 // __CSC_VER11_2
	{
		ItemProp *pItemProp = g_pPlayer->GetActiveHandItemProp();
		if( pItemProp )
		{   
			if( pItemProp->dwItemKind3 != IK3_WAND ) //WandÀÏ °æ¿ì AutoAttackÀ» ÇÏÁö ¾ÊÀ½.
			{
				m_bAutoAttack = TRUE;
			}
		}
	}
#else //__CSC_VER11_2
		m_bAutoAttack = TRUE;
#endif //__CSC_VER11_2
#endif

	if( GetBuffIconRect( II_SYS_SYS_SCR_RETURN, point ) )
		g_DPlay.SendReturnScroll( -1 );

	if( GetBuffIconRect( II_SYS_SYS_SCR_PARTYSUMMON, point ) ) // "´ÜÀåÀÇ ºÎ¸§" ¹öÇÁ ´õºíÅ¬¸¯
	{
		if( g_Neuz.m_dwSummonPartyObjid == 0 || g_pPlayer->GetId() == g_Neuz.m_dwSummonPartyObjid )
			return;

		CWndSummonPartyUse* pWndSummonPartyUse = (CWndSummonPartyUse*)g_WndMng.GetWndBase( APP_SUMMON_PARTY_USE );
		if( !pWndSummonPartyUse )
		{
			pWndSummonPartyUse = new CWndSummonPartyUse;
			pWndSummonPartyUse->Initialize( &g_WndMng );
		}
	}		
#if __VER >= 9	// __PET_0410
	if( GetBuffIconRect( II_SYS_SYS_SCR_PET_FEED_POCKET, point ) )	// II_SYS_SYS_SCR_PET_FEED_POCKET ¹öÇÁ ´õºí Å¬¸¯
		g_DPlay.SendFeedPocketInactive();
#endif	// __PET_0410
}

void CWndWorld::OnMButtonDblClk( UINT nFlags, CPoint point)
{
	if( g_Option.m_nInterface == 0 )
	{
		if( g_pPlayer->m_pActMover->IsFly() )
		{
			if( g_Neuz.m_camera.IsLock() ) 
				g_Neuz.m_camera.Unlock();
			else 
				g_Neuz.m_camera.Lock();
		}
		else
		{
			g_Neuz.m_camera.m_fRotx=-g_pPlayer->GetAngle();
		}
	}
}
void CWndWorld::OnRButtonDblClk( UINT nFlags, CPoint point)
{
	CMover* pMover = CMover::GetActiveMover();
//	CRect rect = GetClientRect();
	CWorld* pWorld = g_WorldMng.Get();
	// Æ÷Ä¿½º Å¸°Ù ÇØÁ¦
	CObj* pTargetObj = CObj::m_pObjHighlight;

	if( g_pPlayer->m_pActMover->IsFly() )
	{
		m_nMouseMode ^= 1;		// ºñÇàÁß ¸¶¿ì½º ÀÌµ¿¸ðµå Åä±Û.
		if( m_nMouseMode == 0 )
		{
			ReleaseCapture();
			ClipCursor( NULL ); // À©µµ¿ì¸¦ rcWindow¸¦ ¹þ¾î³ªÁö ¾Ê°Ô ÇÑ´Ù.
		}
		else
		{
			SetCapture();
			RECT rcWindow;
			::GetWindowRect( g_Neuz.GetSafeHwnd(), &rcWindow );
			ClipCursor( &rcWindow ); // À©µµ¿ì¸¦ rcWindow¸¦ ¹þ¾î³ªÁö ¾Ê°Ô ÇÑ´Ù.
		}
	}
	else
	{
		
		if( g_Option.m_nInterface == 1 )	
		{
			g_Neuz.m_camera.m_fRotx = -g_pPlayer->GetAngle();
		}
	}
	
}
BOOL CWndWorld::OnMouseWheel( UINT nFlags, short zDelta, CPoint pt )
{
	if( CWorld::m_nZoomLevel != 0 )
		return FALSE;
#if __VER >= 13 // __HOUSING
	if(CDeployManager::GetInstance()->IsReady())
		return FALSE;
#endif // __HOUSING
	// zoom
#ifdef __KiaOptions
	if ((g_Option.Camera_InvertScroll ? zDelta < 0 : zDelta > 0))
#else
	if (zDelta < 0)
#endif
	{
#ifdef __KiaOptions
		g_Neuz.m_camera.m_fZoom -= g_Option.Camera_ZoomSpeed;
		if (g_Neuz.m_camera.m_fZoom < -1.3f)
			g_Neuz.m_camera.m_fZoom = -1.3f;
#else
		g_Neuz.m_camera.m_fZoom -= 0.5f;

		if (g_Neuz.m_camera.m_fZoom < -1.5f)
			g_Neuz.m_camera.m_fZoom = -1.5f;
#endif

		if(g_Neuz.m_camera.m_fZoom < -1.5f )
			g_Neuz.m_camera.m_fZoom = -1.5f;
	}
	else
	{
#ifdef __KiaOptions
		g_Neuz.m_camera.m_fZoom += g_Option.Camera_ZoomSpeed;
#else
		g_Neuz.m_camera.m_fZoom += 0.5f;
#endif


#if defined(_DEBUG) || defined(__INTERNALSERVER)
	if(g_Neuz.m_camera.m_fZoom > 15)
		g_Neuz.m_camera.m_fZoom = 15;
#else //_DEBUG
	#if __VER >= 11 // __ADD_ZOOMOPT
	if(g_Option.m_bZoomLimit)
	{
		if(g_Neuz.m_camera.m_fZoom > 7)
			g_Neuz.m_camera.m_fZoom = 7;	
	}
	else
	{
		if(g_Neuz.m_camera.m_fZoom > 15)
			g_Neuz.m_camera.m_fZoom = 15;
	}
	#else
	if(g_Neuz.m_camera.m_fZoom > 7)
		g_Neuz.m_camera.m_fZoom = 7;				
	#endif
#endif //_DEBUG
	}

	return TRUE;
}
void CWndWorld::OnMouseMove(UINT nFlags, CPoint point)
{
	if( g_pPlayer == NULL )
		return;

#ifdef __VRCAMERA
	if( m_bRButtonDown ) //&& m_bCameraMode )
	{
		g_Neuz.m_camera.m_fRotx += point.x - m_ptMouseOld.x;
		if(g_Neuz.m_camera.m_fRotx > 360 ) g_Neuz.m_camera.m_fRotx = g_Neuz.m_camera.m_fRotx - 360;
		if(g_Neuz.m_camera.m_fRotx < 0) g_Neuz.m_camera.m_fRotx = 360 + g_Neuz.m_camera.m_fRotx;

		//if(g_Neuz.m_camera.m_fRotx>180) g_Neuz.m_camera.m_fRotx=-180;
		//if(g_Neuz.m_camera.m_fRotx<-180) g_Neuz.m_camera.m_fRotx=180;

		g_Neuz.m_camera.m_fRoty += point.y - m_ptMouseOld.y;
		if(g_Neuz.m_camera.m_fRoty>80-g_Neuz.m_camera.m_fZoom*4) g_Neuz.m_camera.m_fRoty=80-g_Neuz.m_camera.m_fZoom*4;
		if(g_Neuz.m_camera.m_fRoty<-80) g_Neuz.m_camera.m_fRoty=-80;
	}
	else
	if( m_bLButtonDown )
	{
		if( g_pPlayer->m_pActMover->IsFly() )
		{
			CRect rect= GetClientRect();
			// rect.Height() : 100 = point.y : x
			int a = 100 * point.y / rect.Height();
			g_Neuz.m_camera.m_fRoty = a - 60;
			TRACE( "%f \n",g_Neuz.m_camera.m_fRoty );

		}
		else
		{

		}
	}	

#else // VRCAMERA
	CPoint pt2 = point;
	// m_nMouseMove==0 ÀÌ¸é ¿ì¹öÆ° ´©¸£°í ÀÖ¾î¾ß ÇÏ°í
	// m_nMouseMove==1 ÀÌ¸é ¾È´©¸£°í ÀÖÀ¸µµ ¿òÁ÷ÀÎ´Ù.
	// ½Å/±¸ ¹öÀü¿¡ °ü°è ¾ø´Ù.
#ifdef __Y_INTERFACE_VER3

	bool* bpButtonDown;

	if( g_Option.m_nInterface == 2 )
		bpButtonDown = &m_bLButtonDown;
	else
		bpButtonDown = &m_bRButtonDown;
	
	if( (m_nMouseMode == 0 && (*bpButtonDown)) || (m_nMouseMode == 1) )
#else //__Y_INTERFACE_VER3
	if( (m_nMouseMode == 0 && m_bRButtonDown) || (m_nMouseMode == 1) )			
#endif //__Y_INTERFACE_VER3
	{
		SetCapture();
		CMover *pPlayer = CMover::GetActiveMover();
		if( pPlayer->m_pActMover->IsFly() /*&& m_bMButtonDown == FALSE*/ )
		{
			int nWidth = (int)g_Neuz.GetCreationWidth();
			int nHeight = (int)g_Neuz.GetCreationHeight();
			int nLeft = 0, nTop = 0;
			if( g_Neuz.IsWindow() )	// À©µµ¿ì ¸ðµå·Î ½ÇÇàÁßÀÌ¸é.
			{
				RECT rrr;
				::GetWindowRect( g_Neuz.GetSafeHwnd(), &rrr ); 
				nLeft = rrr.left;		nTop = rrr.top;

			}
#ifndef __XUZHU			
			g_Neuz.m_pd3dDevice->ShowCursor( FALSE );
#endif
			ControlFlying( WM_MOUSEMOVE, point );
			if( (int)point.x > nWidth - 10 || point.x < 10 )
			{
				g_Neuz.m_pd3dDevice->SetCursorPosition( nLeft + nWidth / 2, nTop + point.y, 0 );
				point.x = nWidth / 2;
			}
			if( point.y < 10 || point.y > nHeight - 10 )
			{
				g_Neuz.m_pd3dDevice->SetCursorPosition( nLeft + point.x, nTop + nHeight / 2, 0 );
				point.y = nHeight / 2;
			}
		}
		else
			g_Neuz.m_pd3dDevice->ShowCursor( TRUE );
	
	}
	else
		g_Neuz.m_pd3dDevice->ShowCursor( TRUE );

//	if( pt2.x > 800 )
//		g_Neuz.m_pd3dDevice->ShowCursor( TRUE );
	
	
	
	
	BOOL bCamera     = FALSE;
	BOOL bLockCamera = FALSE;
	// ÈÙ¹öÆ°µå·¡±×´Â Ä«¸Þ¶ó¸¸ È¸Àü.
	if( g_pPlayer->m_pActMover->IsFly() )
	{
		if( m_bMButtonDown )	// ºñÇàÁß¿£ ¹«Á¶°Ç ÈÙÀÌ Ä«¸Þ¶óÈ¸ÀüÀÌ´Ù.
			bCamera = TRUE;
	} else
	{	// Áö»ó¿¡¼­¸¸.
		if( g_Option.m_nInterface == 0 )	// ±¸ ¹öÀü.
		{
			if( m_bMButtonDown )		// ÈÙ·Î Ä«¸Þ¶ó¸¦ µ¹¸².
				bCamera = TRUE;
		} 
		else
		if( g_Option.m_nInterface == 1 )	// ±¸ ¹öÀü.
		{		
			if( m_bRButtonDown )		// ¿ìÅ¬¸¯À¸·Î Ä«¸Þ¶ó¸¦ µ¹¸².
				bCamera = TRUE;
		} 
		// ½Å¹öÀü.
#ifdef __Y_INTERFACE_VER3
		else
		if( g_Option.m_nInterface == 2 )
		{		
			if( m_bLButtonDown )		// ÁÂÅ¬¸¯À¸·Î Ä«¸Þ¶ó¸¦ µ¹¸².
			{
				bCamera = TRUE;
			}
			
			if( m_bRButtonDown )
			{
				bCamera = TRUE;
				bLockCamera = TRUE;
			}
		}
#endif //__Y_INTERFACE_VER3
	}
	if( bCamera )
	{
#ifdef __KiaOptions
		const float fRotSpeed = g_Option.Camera_RotateSpeed_Mouse;
#else
		FLOAT fRotSpeed = 1.0f;
		switch (g_Option.m_MouseSpeed)
		{
			case 0:
				fRotSpeed = 1.0f; break;
			case 1:
				fRotSpeed = 0.2f; break;
			case 2:
				fRotSpeed = 0.1f; break;
			default:
				fRotSpeed = 0.2f; break;
		}
#endif		
#ifdef __KiaOptions
		if (g_Option.Camera_RotateInvert_Mouse)
			g_Neuz.m_camera.m_fRotx -= ((point.x - m_ptMouseOld.x) * fRotSpeed);
		else
#endif		
			g_Neuz.m_camera.m_fRotx += ((point.x - m_ptMouseOld.x) * fRotSpeed );

#ifdef __Y_CAMERA_SLOW_8
		if(g_Neuz.m_camera.m_fRotx < -360.0f ) 
			g_Neuz.m_camera.m_fRotx = (g_Neuz.m_camera.m_fRotx + 360);

		if(g_Neuz.m_camera.m_fRotx > 0.0f ) 
			g_Neuz.m_camera.m_fRotx = (g_Neuz.m_camera.m_fRotx - 360);
#else //__Y_CAMERA_SLOW_8
		if(g_Neuz.m_camera.m_fRotx > 360 ) g_Neuz.m_camera.m_fRotx = g_Neuz.m_camera.m_fRotx - 360;
		if(g_Neuz.m_camera.m_fRotx < 0) g_Neuz.m_camera.m_fRotx = 360 + g_Neuz.m_camera.m_fRotx;
#endif //__Y_CAMERA_SLOW_8		

		//if(g_Neuz.m_camera.m_fRotx>180) g_Neuz.m_camera.m_fRotx=-180;
		//if(g_Neuz.m_camera.m_fRotx<-180) g_Neuz.m_camera.m_fRotx=180;
//		g_Neuz.m_camera.m_fRotx = -g_Neuz.m_camera.m_fRotx;
		
#ifdef __KiaOptions
		if (g_Option.Camera_RotateInvert_Mouse)
			g_Neuz.m_camera.m_fRoty -= ((point.y - m_ptMouseOld.y) * fRotSpeed);
		else
#endif
			g_Neuz.m_camera.m_fRoty += ((point.y - m_ptMouseOld.y) * fRotSpeed);

#ifdef __KiaOptions
		if (g_Option.Camera_AngleScroll)
		{
			if (g_Neuz.m_camera.m_fRoty > 80 - g_Neuz.m_camera.m_fZoom * 4)
				g_Neuz.m_camera.m_fRoty = 80 - g_Neuz.m_camera.m_fZoom * 4;
		}
		else if (g_Neuz.m_camera.m_fRoty > 80)
			g_Neuz.m_camera.m_fRoty = 80;
#else
		if (g_Neuz.m_camera.m_fRoty > 80 - g_Neuz.m_camera.m_fZoom * 4)
			g_Neuz.m_camera.m_fRoty = 80 - g_Neuz.m_camera.m_fZoom * 4;
#endif
		if(g_Neuz.m_camera.m_fRoty<-80) 
			g_Neuz.m_camera.m_fRoty=-80;

#ifdef __Y_INTERFACE_VER3
		if( bLockCamera )
		{
			g_pPlayer->SetAngle( -g_Neuz.m_camera.m_fRotx );
			g_DPlay.SendPlayerAngle();
		}
#endif //__Y_INTERFACE_VER3

	}
	else
	if( m_bMButtonDown || m_bLButtonDown )
	{
		if( g_pPlayer->m_pActMover->IsFly() )
		{
		}
		else
		{
		}
	}	
#endif // not VRCAMERA
	m_ptMouseOld = point;
}

void CWndWorld::OnMouseWndSurface( CPoint point )
{
	
}


void CWndWorld::OnKeyUp(UINT nChar, UINT nRepCnt, UINT nFlags)
{
#ifdef __CLIENT
	CMover* pMover = CMover::GetActiveMover();

	if( m_bCtrlPushed && nChar == 'F' )
		m_bRenderFPS  = !m_bRenderFPS;
	
#ifdef __IMPROVE_MAP_SYSTEM
	if( nChar == VK_CONTROL && m_bCtrlPushed == TRUE )
	{
		m_bCtrlPushed = FALSE;
	}
#else // __IMPROVE_MAP_SYSTEM
	m_bCtrlPushed = FALSE;
#endif // __IMPROVE_MAP_SYSTEM
#if __VER >= 8 //__CSC_VER8_5
#if __VER >= 14 // __SHIFT_KEY_CORRECTION
	if(nChar == VK_SHIFT && m_bShiftPushed != FALSE)
	{
		m_bShiftPushed = FALSE;
	}
#else // __SHIFT_KEY_CORRECTION
	m_bShiftPushed = FALSE;
#endif // __SHIFT_KEY_CORRECTION
#endif //__CSC_VER8_5
	if( nChar == VK_SCROLL )
	{
		CWorld::m_nZoomLevel++;

		if( CWorld::m_nZoomLevel > 3 )
		{
			CWorld::m_nZoomLevel = 0;
		}

		if( CWorld::m_nZoomLevel != 0 )
		{
			g_Neuz.m_camera.m_fZoom = 0.0f;
			CString strCameraZoomText = _T( "" );
			strCameraZoomText.Format( prj.GetText( TID_GAME_CAMERA_ZOOM_LEVEL ), CWorld::m_nZoomLevel ); // %dX Zoom
			g_WndMng.PutString( strCameraZoomText, NULL, 0xff00ff00 );
		}
	}
	else if( nChar == VK_TAB )
	{		
		CWorld* pWorld = g_WorldMng.Get();
		CMover* pMover = NULL;

		if( n_nMoverSelectCount > MAX_MOVERSELECT )
			n_nMoverSelectCount = 0;

		int i = NULL;
		for( ; i<MAX_MOVERSELECT; i++ )
		{
			if( n_nMoverSelectCount == i )
				continue;

			pMover = CWorld::m_amvrSelect[i];

			if( pMover )
				break;
		}

		if( pMover )
		{
			if( !pMover->IsMode( TRANSPARENT_MODE )	&& !pMover->IsDie() ) // ´ë»óÀÌ Åõ¸í¸ðµåÀÏ¶© Å¸°Ù ¾ÈµÊ.
				pWorld->SetObjFocus( pMover );
		}
		
		n_nMoverSelectCount = i;
	}
#if __VER >= 9  // __INSERT_MAP
	if( nChar == VK_ESCAPE )	
	{
		CWorldMap* pWorldMap = CWorldMap::GetInstance();

		if(pWorldMap->IsRender()) pWorldMap->DeleteWorldMap();
	}
#else
	if( nChar == 'M' )	
	{
		CWorldMap* pWorldMap = CWorldMap::GetInstance();
		m_bViewMap = !m_bViewMap;
		
		if( m_bViewMap )
		{
			m_bViewMap = pWorldMap->LoadWorldMap();
		}
		else
		{
			pWorldMap->DeleteWorldMap();
		}
	}
#endif
	
	CWorld* pWorld = g_WorldMng.Get();

	if( g_Option.m_nInterface == 1 )		// ½Å¹öÀü ÀÎÅÍÆäÀÌ½º ¹æ½ÄÀº X °¡ ½ºÅ³»ç¿ëÀÌ´Ù.
	{
		if( nChar == 'C' )	
		{
			//			CObj* pTargetObj = CObj::m_pObjHighlight;		// Ä¿¼­¸¦ ´ë°í ÀÖ´ø ¿ÀºêÁ§Æ®°¡ ÇÏÀÌ¶óÀÌÆ® ¿ÀºêÁ§ÀÌ´Ù.
			CObj* pTargetObj = pWorld->GetObjFocus();		// ¼±ÅÃµÈ ¿ÀºêÁ§Æ®.
			if( g_pPlayer->m_pActMover->IsFly() == FALSE )
			{
				if( pTargetObj )	// Ä¿¼­¸¦ ´ë°í ÀÖ´ø ¿ÀºêÁ§Æ®°¡ ÀÖÀ¸¸é
				{
					CMover* pMover = (CMover*)pTargetObj;
					if( pMover->GetType() == OT_MOVER )
						m_dwNextSkill = NEXTSKILL_ACTIONSLOT;	// ½ºÅ³ »ç¿ë ¿¹¾à.
				} else
					m_dwNextSkill = NEXTSKILL_ACTIONSLOT;	// ½ºÅ³ »ç¿ë ¿¹¾à.
			}
		}
	}

#endif //__CLIENT	
	
	if( g_pPlayer )
		g_pPlayer->m_SkillTimerStop = TRUE;
}
void CWndWorld::OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags)
{
	// Å° ÀÌµ¿½Ã ¿ÀÅä¾îÅÃ»óÅÂ Ç®¸²
	if(nChar == 'A' || nChar == 'S' || nChar == 'D' || nChar == 'W') 
		m_bAutoAttack = FALSE;
	if( nChar == VK_CONTROL )
		m_bCtrlPushed = TRUE;

/*
#ifdef __IMPROVE_MAP_SYSTEM
	if( nChar == 'C' ) // ÀÏ´Ü ÀÓ½ÃÀûÀ¸·Î ÀÌ°É·Î ÇÔ
	{
		prj.m_bMapTransparent = !prj.m_bMapTransparent;
	}
#endif // __IMPROVE_MAP_SYSTEM
*/

#if __VER >= 8 //__CSC_VER8_5
	if( nChar == VK_SHIFT )
		m_bShiftPushed = TRUE;	
#endif //__CSC_VER8_5
	if( g_pPlayer )
		g_pPlayer->m_SkillTimerStop = FALSE;
}

BOOL CWndWorld::OnDropIcon( LPSHORTCUT pShortcut, CPoint point )
{
	CWndBase* pWndFrame = pShortcut->m_pFromWnd->GetFrameWnd();

	if( pWndFrame == NULL )
	{
		Error( "CWndWorld::OnDropIcon : pWndFrame==NULL" );
	}

	if( g_WndMng.GetWndBase( APP_TEST ) )
	{
		g_WndMng.PutString( prj.GetText(TID_GAME_TRADELIMITITEM), NULL, prj.GetTextColor(TID_GAME_TRADELIMITITEM) );
		SetForbid( TRUE );
		return FALSE;
	}		
	
	if( g_WndMng.GetWndBase( APP_SHOP_ ) ||
		g_WndMng.GetWndBase( APP_GUILD_MERIT1 ) ||
		g_WndMng.GetWndBase( APP_GUILD_BANK ) ||
		g_WndMng.GetWndBase( APP_COMMON_BANK ) ||
#if __VER >= 8 //__CSC_VER8_4
		g_WndMng.GetWndBase( APP_BEAUTY_SHOP_EX ) ||
		g_WndMng.GetWndBase( APP_BEAUTY_SHOP_SKIN ) ||
#else
		g_WndMng.GetWndBase( APP_BEAUTY_SHOP ) ||
#endif //__CSC_VER8_4
#if __VER >= 8 //__CSC_VER8_5
		g_WndMng.GetWndBase( APP_SUMMON_ANGEL ) ||
#endif //__CSC_VER8_5
		g_WndMng.GetWndBase( APP_TRADE ) )
	{
		if( pWndFrame && pWndFrame->GetWndId() == APP_INVENTORY )
		{
			g_WndMng.PutString( prj.GetText(TID_GAME_TRADELIMITITEM), NULL, prj.GetTextColor(TID_GAME_TRADELIMITITEM) );
			//g_WndMng.PutString( "°Å·¡Áß¿¡ ¾ÆÀÌÅÛÀ» ¹ö¸±¼ö ¾ø¾î¿ä.", NULL, 0xffff0000 );
			SetForbid( TRUE );
			return FALSE;
		}
	}
	else
	if( g_WndMng.GetWndBase( APP_REPAIR ) )
	{
		if( pWndFrame && pWndFrame->GetWndId() == APP_INVENTORY )
		{
			g_WndMng.PutString( prj.GetText(TID_GAME_REPAIR_NOTDROP), NULL, prj.GetTextColor(TID_GAME_REPAIR_NOTDROP) );
			//g_WndMng.PutString( "¼ö¸®Áß¿¡ ¾ÆÀÌÅÛÀ» ¹ö¸±¼ö ¾ø¾î¿ä.", NULL, 0xffff0000 );
			SetForbid( TRUE );
			return FALSE;
		}
	}

	
	if( pShortcut->m_dwShortcut == SHORTCUT_ITEM ) //&& pWndFrame->GetWndId() == APP_INVENTORY )
	{
		CRect rect = GetClientRect();
		CWorld* pWorld	= g_WorldMng.Get();
		D3DXVECTOR3 vPos, vOut;
		pWorld->ClientPointToVector( NULL, rect, point, &pWorld->m_matProj, &pWorld->m_pCamera->m_matView, &vPos, FALSE );
		vOut = vPos - g_pPlayer->GetPos();	// ÇÃ·¹ÀÌ¾î¿¡¼­ ÂïÀº°÷À» ÇâÇÏ´Â º¤ÅÍ
		D3DXVec3Normalize( &vPos, &vOut );	// ±× °ÍÀ» ³ë¸»¶óÀÌÁî.
		vPos += g_pPlayer->GetPos();			// Àý´ëÁÂÇ¥·Î º¯È¯.
		vPos.y += 1000.0f;		// ÃÖ»óÀ§ ³ôÀÌ¸¦ °Ë»çÇÏ±â À§ÇØ.
		FLOAT fHeight	= pWorld->GetFullHeight( vPos );	// Àý´ëÁÂÇ¥ÀÇ y³ôÀÌ ±¸ÇÔ.
		if( fabs(fHeight - g_pPlayer->GetPos().y) > 1.0f )	// ¾ÆÀÌÅÛ³õÀ»°÷°ú ÇÃ·¹ÀÌ¾îÀÇ ÁÂÇ¥°¡ 1¹ÌÅÍ ÀÌ»óÂ÷ÀÌ°¡ ³ª¸é
			vPos = g_pPlayer->GetPos();		// °Á Á¦ÀÚ¸®¿¡ ³õÀ½.
		else
			vPos.y	= fHeight + 0.2f;	// °æ»ç¸é¿¡¼± ¶¥¿¡ ÆÄ¹¯È÷´Â Çö»óÀÌ ¾à°£ ÀÖ¾î¼­ Á» ¿Ã·Á ³õÀÌ°Ô Çß´Ù.
		
		if( pWndFrame && pWndFrame->GetWndId() == APP_INVENTORY )
		{
			PLAYSND( SND_INF_GROUNDDROP );
			if( pShortcut->m_dwData == 0 )
			{
				g_WndMng.PutString( prj.GetText(TID_GAME_CANNOT_DROPMONEY), NULL, prj.GetTextColor(TID_GAME_CANNOT_DROPMONEY) );
				SetForbid( TRUE );
				return FALSE;
			}
			else
			{
				CItemBase* pItemBase = g_pPlayer->GetItemId( pShortcut->m_dwId );
				if( pItemBase == NULL )
					return FALSE;

				if( pItemBase->GetProp()->dwItemKind3 == IK3_CLOAK && ( (CItemElem*)pItemBase )->m_idGuild != 0 )
					return FALSE;
				
				if( ((CItemElem*)pItemBase)->IsCharged() )
				{
					g_WndMng.PutString( prj.GetText( TID_GAME_NOTDROP ), NULL, prj.GetTextColor( TID_GAME_NOTDROP ) );
					return FALSE;
				}

				if( IsUsingItem( pItemBase ) )
				{
					SetForbid( TRUE );
					return FALSE;
				}

				CItemElem* pItemElem = (CItemElem*)pShortcut->m_dwData;
				if( pItemElem->IsUndestructable() == TRUE )
				{
					g_WndMng.PutString( prj.GetText( TID_GAME_ERROR_UNDESTRUCTABLE_ITEM ), NULL, prj.GetTextColor( TID_GAME_ERROR_UNDESTRUCTABLE_ITEM ) );
					return FALSE;
				}
				
				if( pItemElem->IsQuest() )
				{
					g_WndMng.m_pWndQuestItemWarning = new CWndQuestItemWarning;
					g_WndMng.m_pWndQuestItemWarning->m_pItemElem = pItemElem;
					g_WndMng.m_pWndQuestItemWarning->m_vPos = vPos;
					g_WndMng.m_pWndQuestItemWarning->Initialize( NULL, APP_QUEITMWARNING );
				}
				else
				{
					if( pItemElem->m_nItemNum == 1 )	// °¹¼ö°¡ ÇÏ³ª¶ó¸é ±×³É ¶³±º´Ù.
					{
						g_WndMng.m_pWndDropConfirm = new CWndDropConfirm;
						g_WndMng.m_pWndDropConfirm->m_pItemElem = pItemElem;
						g_WndMng.m_pWndDropConfirm->m_vPos = vPos;
						g_WndMng.m_pWndDropConfirm->Initialize( NULL, APP_DROP_CONFIRM );
						
						if( g_eLocal.GetState( EVE_DROPITEMREMOVE ) )
						{
							CWndStatic* pWndStatic = (CWndStatic*)(g_WndMng.m_pWndDropConfirm->GetDlgItem( WIDC_STATIC1 ));
							pWndStatic->SetTitle( prj.GetText(TID_GAME_DROPITEMREMOVE) );
						}
					}
					else
					{
						//SAFE_DELETE( g_WndMng.m_pWndDropItem );
						g_WndMng.m_pWndDropItem = new CWndDropItem;
						g_WndMng.m_pWndDropItem->m_pItemElem = pItemElem;
						g_WndMng.m_pWndDropItem->m_vPos = vPos;
						g_WndMng.m_pWndDropItem->Initialize( NULL, APP_DROP_ITEM );

						if( g_eLocal.GetState( EVE_DROPITEMREMOVE ) )
						{
							CWndStatic* pWndStatic = (CWndStatic*)(g_WndMng.m_pWndDropItem->GetDlgItem( WIDC_STATIC1 ));
							pWndStatic->SetTitle( prj.GetText(TID_GAME_DROPITEMREMOVE2) );
						}
					}
				}
				
				return TRUE;
			}
		}
		else
		{
			// ÀÌ°÷ºÎÅÍ´Â µå¶øµÈ °÷ÀÌ ÀÎº¥ÀÌ ¾Æ´Ï´Ù 
#if __VER >= 15 // __PETVIS
			if( pWndFrame && APP_BUFFPET_STATUS == pWndFrame->GetWndId( ) ) // ¹öÇÁÆê À©µµ¿ì·Î µå¶øµÊ.
			{
				CWndBuffPetStatus* pWnd = (CWndBuffPetStatus*)pWndFrame;
				pWnd->DoModal_ConfirmQuestion( 0, 0, pShortcut->m_dwIndex, pShortcut->m_dwData, CWndConfirmVis::CVS_UNEQUIP_VIS );

				return FALSE;
			}
#endif

		}
	}
	SetForbid( TRUE );
	return FALSE;
}

int CWndWorld::GetGMLogoIndex()
{
	int nrtn_val = -1;
	switch(::GetLanguage())
	{
		case LANG_SPA:
			nrtn_val = GM_LOGO_CH;
			break;
		case LANG_GER:
		case LANG_FRE:
			nrtn_val = GM_LOGO_EU;
			break;
		case LANG_JAP:
			nrtn_val = GM_LOGO_JP;
			break;
#ifdef __NO_SUB_LANG
		case LANG_USA:
			nrtn_val = GM_LOGO_US;
		case LANG_PHP:
			nrtn_val = GM_LOGO_PH;
#else // __NO_SUB_LANG
		case LANG_ENG:
			if(::GetSubLanguage() == LANG_SUB_USA)
				nrtn_val = GM_LOGO_US;
			else if(::GetSubLanguage() == LANG_SUB_PHP)
				nrtn_val = GM_LOGO_PH;
#endif // __NO_SUB_LANG
			break;
		case LANG_THA:
			nrtn_val = GM_LOGO_TH;
			break;
		case LANG_TWN:
			nrtn_val = GM_LOGO_TW;
			break;
//		case LANG_POR:
		default:
			nrtn_val = -1;
			break;
	}

	return nrtn_val;
}

void ProcessQuestEmoticon()
{
	// Äù½ºÆ® ¾ÆÀÌÄÜ È®Ãà ÇÁ·Î¼¼½º 
	if( CMover::m_bQuestEmoticonAdd )
	{
		CMover::m_fQuestEmoticonScale += 0.01f;
		if( CMover::m_fQuestEmoticonScale >= 1.2f )
			CMover::m_bQuestEmoticonAdd = FALSE;
	}
	else
	if( CMover::m_bQuestEmoticonAdd == FALSE )
	{
		CMover::m_fQuestEmoticonScale -= 0.01f;
		if( CMover::m_fQuestEmoticonScale <= 1.0f )
			CMover::m_bQuestEmoticonAdd = TRUE;
	}
}

BOOL CWndWorld::Process()
{
	_PROFILE("CWndWorld::Process()");

	if( g_pPlayer )
	{
		if( g_Option.m_bCameraLock && !m_bRButtonDown && 
			( g_bKeyTable[g_Neuz.Key.chUp] || g_bKeyTable['S'] || g_bKeyTable[g_Neuz.Key.chLeft] || g_bKeyTable['D'] ) && g_pPlayer->IsFly() == FALSE )
		{
			g_Neuz.m_camera.m_fRotx = -g_pPlayer->GetAngle();
		}
		// Äù½ºÆ® Á¦ÇÑ ½Ã°£ Ã¼Å© ¹× ½Ã°£ Ãâ·Â ¼¼ÆÃ 
		::ProcessQuestEmoticon();

		if( m_dwIdBgmMusic )
		{
			if( IsStopMusic() == TRUE )
			{
				PlayBGM( m_dwIdBgmMusic );
				if( m_bBGM == FALSE )
				{
					m_dwIdBgmMusic = 0;
//#if __VER >= 9
//					if( m_dwIdBgmMusicOld )
//						m_dwIdBgmMusic	= m_dwIdBgmMusicOld;
//#endif	//
				}
			}
		}
		else
		{
			m_dwIdBgmMusic	= g_WorldMng()->m_dwIdMusic;
#if __VER >= 9
			if( m_dwIdBgmMusic == 0 )
				m_dwIdBgmMusic	= BGM_TH_GENERAL;
			/*
			if( m_dwIdBgmMusic )
			{
				m_dwIdBgmMusicOld	= m_dwIdBgmMusic;
			}
			else
			{
				if( m_dwIdBgmMusicOld )
					m_dwIdBgmMusic	= m_dwIdBgmMusicOld;
				else
					m_dwIdBgmMusic	= m_dwIdBgmMusicOld	= BGM_TH_GENERAL;				
			}
			*/
#endif	//
		}

		CWorld* pWorld = g_WorldMng();
		// Ä³¸¯ÅÍ°¡ ¿òÁ÷ÀÌ¸é ´ëÈ­, »óÀÎ, °Å·¡ Ã¢À» ¹«Á¶°Ç ´Ý´Â´Ù.
		if( g_pPlayer->m_pActMover->IsState( OBJSTA_STAND ) == FALSE || g_pPlayer->m_pActMover->GetMoveState() == OBJSTA_BMOVE )
		{
			if(CWndBase::m_GlobalShortcut.IsEmpty() == FALSE)
			{
				CWndBase* pWndFrame = CWndBase::m_GlobalShortcut.m_pFromWnd->GetFrameWnd();

				if(pWndFrame && pWndFrame->GetWndId() != APP_INVENTORY) // ÀÎº¥Åä¸® Á¦¿Ü ´Ù¸¥ Ã¢¿¡¼­ µå·¡±×µÈ ¾ÆÀÌÅÛÀÌ ÀÖ´Ù¸é Áö¿öÁØ´Ù.
					CWndBase::m_GlobalShortcut.Empty();
			}

			if( g_pPlayer->m_dwCtrlReadyTime != 0xffffffff )
			{
				g_pPlayer->m_dwCtrlReadyTime = 0xffffffff;
				g_pPlayer->m_dwCtrlReadyId   = NULL_ID;
				g_DPlay.SendCtrlCoolTimeCancel();
			}
			m_wndMenuMover.SetVisible(FALSE);

#if __VER >= 15 // __IMPROVE_QUEST_INTERFACE
			CWndBase* pWndBase = g_WndMng.GetWndBase( APP_DIALOG_EX );
#else // __IMPROVE_QUEST_INTERFACE
			CWndBase* pWndBase = g_WndMng.GetWndBase( APP_DIALOG );
#endif // __IMPROVE_QUEST_INTERFACE
			if( pWndBase ) 
				pWndBase->Destroy();

			if( g_pPlayer->m_vtInfo.GetOther() )
			{
				if( g_pPlayer->m_vtInfo.GetOther()->IsPlayer() )	
					g_DPlay.SendTradeCancel();

				g_DPlay.SendCloseShopWnd();
				g_pPlayer->m_vtInfo.SetOther( NULL );
			}
			
			pWndBase	= g_WndMng.GetWndBase( APP_INVENTORY );
			if( pWndBase )
			{
				((CWndInventory*)pWndBase)->BaseMouseCursor();
#if __VER >= 14 // __SMELT_SAFETY
				if(g_WndMng.m_pWndSmeltSafetyConfirm != NULL)
					SAFE_DELETE(g_WndMng.m_pWndSmeltSafetyConfirm)
#endif // __SMELT_SAFETY
			}

			pWndBase	= g_WndMng.GetWndVendorBase();
			if( pWndBase )
			{
				pWndBase->Destroy();
				pWndBase	= g_WndMng.GetWndBase( APP_INVENTORY );
				if( pWndBase )
					pWndBase->Destroy();
			}

			pWndBase	= g_WndMng.GetWndBase( APP_SHOP_ );
			if( pWndBase )
			{
				pWndBase->Destroy();
				pWndBase = g_WndMng.GetWndBase( APP_TRADE_GOLD );
				if( pWndBase )	
					pWndBase->Destroy();
				pWndBase = g_WndMng.GetWndBase( APP_INVENTORY );
				if( pWndBase ) 
					pWndBase->Destroy();
			}
#if __VER >= 8 //__CSC_VER8_4
			pWndBase	= g_WndMng.GetWndBase( APP_BEAUTY_SHOP_SKIN );
			if( pWndBase )
			{
				pWndBase->Destroy();
				
				pWndBase	= g_WndMng.GetWndBase( APP_INVENTORY );
				
				if( pWndBase )
					pWndBase->Destroy();
			}
			pWndBase	= g_WndMng.GetWndBase( APP_BEAUTY_SHOP_EX );
			if( pWndBase )
			{
				pWndBase->Destroy();
				
				pWndBase	= g_WndMng.GetWndBase( APP_INVENTORY );
				
				if( pWndBase )
					pWndBase->Destroy();
			}
#else
			pWndBase	= g_WndMng.GetWndBase( APP_BEAUTY_SHOP );
			if( pWndBase )
			{
				pWndBase->Destroy();
				
				pWndBase	= g_WndMng.GetWndBase( APP_INVENTORY );
				
				if( pWndBase )
					pWndBase->Destroy();
			}
#endif //__CSC_VER8_4
#if __VER >= 8 //__CSC_VER8_5
			pWndBase	= g_WndMng.GetWndBase( APP_SUMMON_ANGEL );
			if( pWndBase )
			{
				pWndBase->Destroy();

				pWndBase	= g_WndMng.GetWndBase( APP_INVENTORY );
				
				if( pWndBase )
					pWndBase->Destroy();
			}	
#endif //__CSC_VER8_5
#ifdef __EVE_MINIGAME
			if(g_WndMng.m_pWndKawiBawiBoGameConfirm != NULL)
			{
				g_WndMng.m_pWndKawiBawiBoGameConfirm->Destroy();
			}
			pWndBase	= g_WndMng.GetWndBase( APP_MINIGAME_KAWIBAWIBO );
			if( pWndBase )
			{
				pWndBase->Destroy();
			}
			pWndBase	= g_WndMng.GetWndBase( APP_MINIGAME_WORD );
			if( pWndBase )
			{
				pWndBase->Destroy();

				pWndBase	= g_WndMng.GetWndBase( APP_INVENTORY );
				
				if( pWndBase )
					pWndBase->Destroy();
			}
			pWndBase	= g_WndMng.GetWndBase( APP_MINIGAME_DICE );
			if( pWndBase )
			{
				pWndBase->Destroy();
			}
			pWndBase	= g_WndMng.GetWndBase( APP_MINIGAME_PUZZLE );
			if( pWndBase )
			{
				pWndBase->Destroy();
			}
#endif //__EVE_MINIGAME
#if __VER >= 9 // __CSC_VER9_1
			pWndBase	= g_WndMng.GetWndBase( APP_SMELT_MIXJEWEL );
			if( pWndBase )
			{
				pWndBase->Destroy();

				pWndBase	= g_WndMng.GetWndBase( APP_INVENTORY );
				
				if( pWndBase )
					pWndBase->Destroy();
			}
			pWndBase	= g_WndMng.GetWndBase( APP_SMELT_JEWEL );
			if( pWndBase )
			{
				pWndBase->Destroy();
			}
			pWndBase	= g_WndMng.GetWndBase( APP_SMELT_EXTRACTION);
			if( pWndBase )
			{
				pWndBase->Destroy();
			}
			pWndBase	= g_WndMng.GetWndBase( APP_SMELT_CHANGEWEAPON );
			if( pWndBase )
			{
				pWndBase->Destroy();
			}
			pWndBase	= g_WndMng.GetWndBase( APP_PET_FOODMILL );
			if( pWndBase )
			{
				pWndBase->Destroy();
			}
#if __VER >= 12 // __CSC_VER12_4
			pWndBase = g_WndMng.GetWndBase( APP_SMELT_REMOVE_PIERCING_EX );
#else //__CSC_VER12_4
			pWndBase = g_WndMng.GetWndBase( APP_SMELT_REMOVE_PIERCING );
#endif //__CSC_VER12_4
			if(pWndBase)
			{
				pWndBase->Destroy();
			}
#if __VER >= 12 // __CSC_VER12_4
			pWndBase	= g_WndMng.GetWndBase( APP_SMELT_REMOVE_JEWEL );
			if( pWndBase )
			{
				pWndBase->Destroy();
			}
#endif //__CSC_VER12_4
#if __VER >= 12 // __CSC_VER12_5
			pWndBase	= g_WndMng.GetWndBase( APP_PET_TRANS_EGGS );
			if( pWndBase )
			{
				pWndBase->Destroy();
			}
#endif //__CSC_VER12_5
#ifdef __JEFF_11
			pWndBase	= g_WndMng.GetWndBase( APP_PET_RES );
			if( pWndBase )
			{
				pWndBase->Destroy();
			}
#endif
#if __VER >= 11 // __SYS_IDENTIFY
			pWndBase	= g_WndMng.GetWndBase( APP_AWAKENING );
			if( pWndBase )
			{
				pWndBase->Destroy();
			}
			pWndBase	= g_WndMng.GetWndBase( APP_LVREQDOWN );
			if( pWndBase )
			{
				pWndBase->Destroy();
			}
			pWndBase	= g_WndMng.GetWndBase( APP_CANCEL_BLESSING );
			if( pWndBase )
			{
				pWndBase->Destroy();
			}
#endif
#if __VER >= 10 // __CSC_VER9_1 -> __LEGEND
			pWndBase	= g_WndMng.GetWndBase( APP_HERO_SKILLUP );
			if( pWndBase )
			{
				pWndBase->Destroy();
			}
#endif //__CSC_VER9_1 -> __LEGEND
#endif //__CSC_VER9_1
#ifdef __TRADESYS
			pWndBase	= g_WndMng.GetWndBase( APP_DIALOG_EVENT );
			if( pWndBase )
			{
				pWndBase->Destroy();
			}
#endif //__TRADESYS
#if __VER >= 12 // __HEAVEN_TOWER
			pWndBase	= g_WndMng.GetWndBase( APP_HEAVEN_TOWER );
			if( pWndBase )
			{
				pWndBase->Destroy();
			}
#endif //__HEAVEN_TOWER
#if __VER >= 10 // __REMOVE_ATTRIBUTE
			pWndBase	= g_WndMng.GetWndBase( APP_REMOVE_ATTRIBUTE );
			if( pWndBase )
			{
				pWndBase->Destroy();
			}
#endif //__REMOVE_ATTRIBUTE
			if( pWndBase )
			{
				pWndBase->Destroy();

				pWndBase	= g_WndMng.GetWndBase( APP_INVENTORY );

				if( pWndBase )
					pWndBase->Destroy();
			}
			pWndBase	= g_WndMng.GetWndBase( APP_COMMON_BANK );
			if( pWndBase )
			{
				g_DPlay.SendCloseBankWnd();
				pWndBase->Destroy();
				pWndBase = g_WndMng.GetWndBase( APP_TRADE_GOLD );
				if( pWndBase )	
					pWndBase->Destroy();
				pWndBase = g_WndMng.GetWndBase( APP_INVENTORY );
				if( pWndBase )	
					pWndBase->Destroy();
			}
			pWndBase	= g_WndMng.GetWndBase( APP_REPAIR );
			if( pWndBase )
			{
				pWndBase->Destroy();
				pWndBase = g_WndMng.GetWndBase( APP_INVENTORY );
				if( pWndBase )	pWndBase->Destroy();
			}
			pWndBase	= g_WndMng.GetWndBase( APP_BANK_PASSWORD );
			if( pWndBase )
				pWndBase->Destroy();
			pWndBase	= g_WndMng.GetWndBase( APP_CONFIRM_BANK );
			if( pWndBase )
				pWndBase->Destroy();
			pWndBase	= g_WndMng.GetWndBase( APP_DROP_CONFIRM );
			if( pWndBase )
				pWndBase->Destroy();
			pWndBase	= g_WndMng.GetWndBase( APP_DROP_ITEM );
			if( pWndBase )
				pWndBase->Destroy();

			pWndBase	= g_WndMng.GetWndBase( APP_GUILD_BANK );
			if( pWndBase )
			{
				g_DPlay.SendCloseGuildBankWnd();
				pWndBase->Destroy();
			}
			pWndBase	= g_WndMng.GetWndBase( APP_RANK_WAR );
			if( pWndBase )
				pWndBase->Destroy();
			pWndBase	= g_WndMng.GetWndBase( APP_RANK_INFO );
			if( pWndBase )
				pWndBase->Destroy();
			pWndBase	= g_WndMng.GetWndBase( APP_RANK_GUILD );
			if( pWndBase )
				pWndBase->Destroy();
			pWndBase	= g_WndMng.GetWndBase( APP_PIERCING );
			if( pWndBase )
				pWndBase->Destroy();
			pWndBase	= g_WndMng.GetWndBase( APP_TEST );
			if( pWndBase )
				pWndBase->Destroy();
			pWndBase	= g_WndMng.GetWndBase( APP_COMMERCIAL_ELEM );
			if( pWndBase )
				pWndBase->Destroy();
			pWndBase	= g_WndMng.GetWndBase( APP_REMOVE_ELEM );
			if( pWndBase )
				pWndBase->Destroy();
			pWndBase	= g_WndMng.GetWndBase( APP_CHANGECLASS_1 );
			if( pWndBase )
				pWndBase->Destroy();
			pWndBase	= g_WndMng.GetWndBase( APP_CHANGECLASS_2 );
			if( pWndBase )
				pWndBase->Destroy();
#if __VER < 12 // __CSC_VER12_1
			pWndBase	= g_WndMng.GetWndBase( APP_QUERYEQUIP );
			if( pWndBase )
				pWndBase->Destroy();
#endif //__CSC_VER12_1
			pWndBase	= g_WndMng.GetWndBase( APP_POST );
			if( pWndBase )
				pWndBase->Destroy();
			pWndBase	= g_WndMng.GetWndBase( APP_POST_SEND );
			if( pWndBase )
				pWndBase->Destroy();
			pWndBase	= g_WndMng.GetWndBase( APP_POST_RECEIVE );
			if( pWndBase )
				pWndBase->Destroy();
			pWndBase	= g_WndMng.GetWndBase( APP_POST_READ );
			if( pWndBase )
				pWndBase->Destroy();
			
			pWndBase	= g_WndMng.GetWndBase( APP_GUILDCOMBAT_RANK_P );
			if( pWndBase )
				pWndBase->Destroy();			
			pWndBase	= g_WndMng.GetWndBase( APP_GUILDCOMBAT_RANKING );
			if( pWndBase )
				pWndBase->Destroy();
			pWndBase	= g_WndMng.GetWndBase( APP_GUILD_WAR_STATE );
			if( pWndBase )
				pWndBase->Destroy();
			pWndBase	= g_WndMng.GetWndBase( APP_CLOSE_EXISTING_CONNECTION );
			if( pWndBase )
				pWndBase->Destroy();
#if __VER < 11 // __GUILD_COMBAT_1TO1
			pWndBase	= g_WndMng.GetWndBase( APP_GUILDCOMBAT_OFFER );
			if( pWndBase )
				pWndBase->Destroy();
#endif //__GUILD_COMBAT_1TO1
			pWndBase	= g_WndMng.GetWndBase( APP_GUILDCOMBAT_SELECTION );
			if( pWndBase )
				pWndBase->Destroy();
#if __VER < 11 // __GUILD_COMBAT_1TO1
			pWndBase	= g_WndMng.GetWndBase( APP_GUILDCOMBAT_OFFERSTATE );
			if( pWndBase )
				pWndBase->Destroy();
#endif //__GUILD_COMBAT_1TO1
#if __VER >= 11 // __GUILD_COMBAT_1TO1
			pWndBase	= g_WndMng.GetWndBase( APP_GUILDCOMBAT_1TO1_SELECTION );
			if( pWndBase )
				pWndBase->Destroy();
			pWndBase	= g_WndMng.GetWndBase( APP_GUILDCOMBAT_1TO1_OFFERSTATE );
			if( pWndBase )
				pWndBase->Destroy();
			pWndBase	= g_WndMng.GetWndBase( APP_GUILDCOMBAT_1TO1_OFFER );
			if( pWndBase )
				pWndBase->Destroy();
#endif //__GUILD_COMBAT_1TO1
#if __VER >= 12 // __SECRET_ROOM
			pWndBase	= g_WndMng.GetWndBase( APP_SECRETROOM_SELECTION );
			if( pWndBase )
				pWndBase->Destroy();
			pWndBase	= g_WndMng.GetWndBase( APP_SECRETROOM_OFFER );
			if( pWndBase )
				pWndBase->Destroy();
			pWndBase	= g_WndMng.GetWndBase( APP_SECRETROOM_OFFERSTATE );
			if( pWndBase )
				pWndBase->Destroy();
			pWndBase	= g_WndMng.GetWndBase( APP_SECRETROOM_TEXRATE_CHECK );
			if( pWndBase )
				pWndBase->Destroy();
			pWndBase	= g_WndMng.GetWndBase( APP_SECRETROOM_BOARD );
			if( pWndBase )
				pWndBase->Destroy();
#endif //__SECRET_ROOM
#if __VER >= 13 // __RAINBOW_RACE
			pWndBase	= g_WndMng.GetWndBase( APP_RAINBOWRACE_OFFER );
			if( pWndBase )
				pWndBase->Destroy();
			pWndBase	= g_WndMng.GetWndBase( APP_RAINBOWRACE_INFO );
			if( pWndBase )
				pWndBase->Destroy();
			pWndBase	= g_WndMng.GetWndBase( APP_RAINBOWRACE_RULE );
			if( pWndBase )
				pWndBase->Destroy();
			pWndBase	= g_WndMng.GetWndBase( APP_RAINBOWRACE_RANKING );
			if( pWndBase )
				pWndBase->Destroy();
			pWndBase	= g_WndMng.GetWndBase( APP_RAINBOWRACE_PRIZE );
			if( pWndBase )
				pWndBase->Destroy();
			pWndBase	= g_WndMng.GetWndBase( APP_RR_MINIGAME_KAWIBAWIBO );
			if( pWndBase )
				pWndBase->Destroy();
			pWndBase	= g_WndMng.GetWndBase( APP_RR_MINIGAME_DICE );
			if( pWndBase )
				pWndBase->Destroy();
			pWndBase	= g_WndMng.GetWndBase( APP_RR_MINIGAME_ARITHMETIC );
			if( pWndBase )
				pWndBase->Destroy();
			pWndBase	= g_WndMng.GetWndBase( APP_RR_MINIGAME_STOPWATCH );
			if( pWndBase )
				pWndBase->Destroy();
			pWndBase	= g_WndMng.GetWndBase( APP_RR_MINIGAME_TYPING );
			if( pWndBase )
				pWndBase->Destroy();
			pWndBase	= g_WndMng.GetWndBase( APP_RR_MINIGAME_CARD );
			if( pWndBase )
				pWndBase->Destroy();
			pWndBase	= g_WndMng.GetWndBase( APP_RR_MINIGAME_LADDER );
			if( pWndBase )
				pWndBase->Destroy();
#endif //__RAINBOW_RACE
#if __VER >= 13 // __EXT_ENCHANT
			pWndBase	= g_WndMng.GetWndBase( APP_CHANGE_ATTRIBUTE );
			if( pWndBase )
				pWndBase->Destroy();
#endif //__EXT_ENCHANT
#if __VER >= 14 // __SMELT_SAFETY
			pWndBase	= g_WndMng.GetWndBase( APP_SMELT_SAFETY );
			if( pWndBase )
				pWndBase->Destroy();
#endif // __SMELT_SAFETY
#ifdef __LOOKCHANGE
			pWndBase = g_WndMng.GetWndBase( APP_LOOKCHANGE );
			if( pWndBase )
				pWndBase->Destroy();
#endif

#ifdef __BUYBACK
			pWndBase	= g_WndMng.GetWndBase( APP_BUYBACK );
			if( pWndBase )
				pWndBase->Destroy();
#endif // __BUYBACK
		}
		g_SoundMng.SetListener( g_pPlayer->GetPos(), g_Neuz.m_camera.m_fCurRotx );
		g_WorldMng()->SetCamera( &g_Neuz.m_camera );
		g_WorldMng()->Process(); // ¿ùµå¸¦ Ã³¸®ÇÔ (¿ÀºêÁ§Æ®, ±âÅ¸ µîµî )

		// Áö»ó¿¡¼­ »ó´ë¸¦ °ø°ÝÇÏ°Å³ª ÇØ´ç ¿ÀºêÁ§Æ® »ç¿ëÇÏ±â.
		if( g_pPlayer->m_pActMover && g_pPlayer->m_pActMover->IsFly() == FALSE )
		{
			CObj* pObj = pWorld->GetObjFocus();
			if( m_dwNextSkill == NEXTSKILL_ACTIONSLOT )	// °Á 1ÀÌ¸é ¾×¼Ç½½·Ô »ç¿ë 
			{
				UseSkillToFocusObj( (CCtrl*)pObj );		// ½ºÅ³À» »ç¿ëÇÔ.
			} else
			if( m_dwNextSkill != NEXTSKILL_NONE )		// ±×¿Ü´Â ¿¹¾àµÈ ½ºÅ³À» ½ÇÇà.
			{
				g_WndMng.UseSkillShortCut( 0, m_dwNextSkill );
			} else
			{	// ÀÏ¹Ý °ø°Ý.
				if( (m_bLButtonDown || m_bAutoAttack) && (g_pPlayer->GetCmd() != OBJACT_USESKILL) )	// ´©¸¥ ¼ø°£¿¡¸¸ Ã³¸®ÇÏ±â À§ÇØ¼­...
				{
					if( m_bAutoAttack || (m_bSelectTarget && m_timerFocusAttack.IsTimeOut() == TRUE ) )
					{
						if( pObj )
						{
							// ÄÁÆ®·Ñ/¹«¹ö/¾ÆÀÌÅÛ ÀÏ °æ¿ì¸¸...
							if( pObj->GetType() == OT_CTRL || pObj->GetType() == OT_MOVER || pObj->GetType() == OT_ITEM )
							{	// °Á ÀÏ¹Ý °ø°Ý/»ç¿ë µé¾î°¨.  ½ºÅ³ÀÀ´äÁßÀÏ¶© ½ÇÇàÇÏÁö ¸»ÀÚ.
								if( g_pPlayer->IsAttackAble(pObj) && (g_pPlayer->m_dwReqFlag & REQ_USESKILL) == 0 )	
								{					
									UseFocusObj( (CCtrl*) pObj );	// ´ë»óÀ» UseÇÑ´Ù.
								}
							}
						} else
							ControlPlayer( 0, GetMousePoint() );
					}
				} 
				else
				{
					// ÇÃ·¹ÀÌ¾î ¸¶¿ì½º ¹× Å°º¸µå Á¶ÀÛ Ã³¸® 
					ControlPlayer( 0, GetMousePoint() );
					m_bSelectTarget = FALSE;
				}
			}
		} else
		{
			CObj* pObj = pWorld->GetObjFocus();
			if( m_bLButtonDown && m_bSelectTarget )
			{
				if( pObj )
				{
					if( pObj->GetType() == OT_ITEM || pObj->GetType() == OT_CTRL )
					{
						if( m_bLButtonDown && !m_bLButtonDowned )
							g_pPlayer->CMD_SetUseItem( (CCtrl*)pObj );	// ¸ñÇ¥°¡ ÁÖ¾îÁö¸é ÀÚµ¿ ÀÌµ¿ 
						m_bLButtonDowned = m_bLButtonDown;
					}
				}
			} else
			{
				// ÇÃ·¹ÀÌ¾î ¸¶¿ì½º ¹× Å°º¸µå Á¶ÀÛ Ã³¸® 
				ControlPlayer( 0, GetMousePoint() );
				m_bSelectTarget = FALSE;
			}
		}
		m_bLButtonDowned = m_bLButtonDown;
		int nSize = pWorld->m_aRegion.GetSize();
		D3DXVECTOR3 vPos = g_pPlayer->GetPos();
		for( int i = 0; i < nSize; i++ )
		{
			LPREGIONELEM lpRegionElem = pWorld->m_aRegion.GetAt( i );
			if( lpRegionElem->m_rect.PtInRect( CPoint( (int)( vPos.x ), (int)( vPos.z ) ) ) )
			{
				if( lpRegionElem->m_bInside == FALSE )
				{
					CWndNavigator* pWndNavigator = (CWndNavigator*)g_WndMng.GetWndBase( APP_NAVIGATOR );
					if( pWndNavigator && lpRegionElem->m_szTitle[0] == 0 )
					{
						pWndNavigator->SetRegionName("");
#ifdef __DISCORD_RPC
						g_disc.setLocationString("", pWorld->GetID());
#endif
					}

					//if( lpRegionElem->m_bDirectMusic )
					//	lpRegionElem->m_bPlayDirectMusic = TRUE;

					m_dwIdBgmMusic = lpRegionElem->m_dwIdMusic;
					if( lpRegionElem->m_bDirectMusic == TRUE )
					{
//#if __VER >= 9
//						m_dwIdBgmMusicOld	= m_dwIdBgmMusic;
//#endif	//
						m_bBGM = TRUE;
					}
					else
					{
						m_bBGM = FALSE;
					}
//					if( IsStopMusic()  ) //|| lpRegionElem->m_bDirectMusic ) ) //&& !lpRegionElem->m_bPlayDirectMusic )
					{
						PlayMusic( lpRegionElem->m_dwIdMusic );
						if( m_bBGM == FALSE )
						{
							m_dwIdBgmMusic = 0;
//#if __VER >= 9
//							if( m_dwIdBgmMusicOld )
//								m_dwIdBgmMusic	= m_dwIdBgmMusicOld;
//#endif	//
						}
					}
					lpRegionElem->m_bInside = TRUE;

					//if( lpRegionElem->m_szDesc[ 0 ] )
					{
						BOOL bResult = TRUE;
						if( lpRegionElem->m_dwAttribute & RA_INN )
						{
							if( (int)g_pPlayer->GetPos().y != (int)g_WorldMng()->GetLandHeight( g_pPlayer->GetPos() ) )
								bResult = FALSE;
						}
						if( bResult )
						{
							CHAR szDesc[ MAX_REGIONDESC ];
							CHAR* pDescSrc = lpRegionElem->m_szDesc;
							CHAR* pDescDsc = szDesc;
							int nNumCaption = 0;
							while( 1 )
							{
								if( ( *pDescSrc == '\r' && *(pDescSrc + 1 ) == '\n' ) || *pDescSrc == 0 )
								{
									*pDescDsc = 0;
									if( szDesc[ 0 ] )
										g_ClientMsg.AddMessage( szDesc, 0xffffffff );//.AddCaption( szDesc, m_pFontAPICaption );// CWndBase::m_Theme.m_pFontCaption );
									nNumCaption++;
									pDescDsc = szDesc;
									pDescSrc+=2;
									if( *pDescSrc == 0 )
										break;
								}
								else
								{
									*pDescDsc++ = *pDescSrc++;
									if( IsDBCSLeadByte( *pDescSrc ) )
										*pDescDsc++ = *pDescSrc++;
								}
							}
							pDescSrc = lpRegionElem->m_szTitle;
							pDescDsc = szDesc;
							int nCnt = 0;
							while( 1 )
							{
								if( ( *pDescSrc == '\r' && *(pDescSrc + 1 ) == '\n' ) || *pDescSrc == 0 )
								{
									*pDescDsc = 0;
									if( szDesc[ 0 ] )
									{
										if( nCnt == 0 )
										{
											CWndNavigator* pWndNavigator = (CWndNavigator*)g_WndMng.GetWndBase( APP_NAVIGATOR );
#ifndef __ZONE_AFFICHAGE
											if( pWndNavigator )
												pWndNavigator->SetRegionName( szDesc );
											if( ::GetLanguage() != LANG_JAP )
												g_Caption1.AddCaption( szDesc, m_pFontAPITitle );// CWndBase::m_Theme.m_pFontCaption );
											else
												g_Caption1.AddCaption( szDesc, NULL );// CWndBase::m_Theme.m_pFontCaption );
#else											
											g_ZoneText.Add(szDesc);
#endif	
#ifdef __DISCORD_RPC
											g_disc.setLocationString(szDesc, pWorld->GetID());
#endif
										}
										else
										{
#ifndef __ZONE_AFFICHAGE						
											if( ::GetLanguage() != LANG_JAP )
												g_Caption1.AddCaption( szDesc, m_pFontAPICaption );// CWndBase::m_Theme.m_pFontCaption );
											else
												g_Caption1.AddCaption( szDesc, NULL );// CWndBase::m_Theme.m_pFontCaption );
#else											
											g_ZoneDesc.Add(szDesc);
#endif	
										}
									}
									pDescDsc = szDesc;
									pDescSrc+=2;
									nCnt++;
									if( *pDescSrc == 0 )
										break;
								}
								else
								{
									*pDescDsc++ = *pDescSrc++;
									if( IsDBCSLeadByte( *pDescSrc ) )
										*pDescDsc++ = *pDescSrc++;
								}
							}
						}
						lpRegionElem->m_bInside = (bResult == TRUE);
#if __VER >= 9
						break;
#endif	//
					}
				}
			}
			else
				lpRegionElem->m_bInside = FALSE;
		}
		if( g_bKeyTable[ VK_LEFT ] )
		{
#ifdef __KiaOptions
			if (g_Option.Camera_RotateInvert_KeysXZ)
				g_Neuz.m_camera.m_fRotx += g_Option.Camera_RotateSpeed_Keys;
			else
				g_Neuz.m_camera.m_fRotx -= g_Option.Camera_RotateSpeed_Keys;
#else
			g_Neuz.m_camera.m_fRotx -= 4;
#endif
#ifdef __Y_CAMERA_SLOW_8
			if(g_Neuz.m_camera.m_fRotx < -360.0f ) 
				g_Neuz.m_camera.m_fRotx = (g_Neuz.m_camera.m_fRotx + 360);
			
			if(g_Neuz.m_camera.m_fRotx > 0.0f ) 
				g_Neuz.m_camera.m_fRotx = (g_Neuz.m_camera.m_fRotx - 360);			
#else //__Y_CAMERA_SLOW_8
			if(g_Neuz.m_camera.m_fRotx > 360 ) g_Neuz.m_camera.m_fRotx = g_Neuz.m_camera.m_fRotx - 360;
			if(g_Neuz.m_camera.m_fRotx < 0) g_Neuz.m_camera.m_fRotx = 360 + g_Neuz.m_camera.m_fRotx;
#endif //__Y_CAMERA_SLOW_8
		}	
		if( g_bKeyTable[ VK_RIGHT ] )
		{
#ifdef __KiaOptions
			if (g_Option.Camera_RotateInvert_KeysXZ)
				g_Neuz.m_camera.m_fRotx -= g_Option.Camera_RotateSpeed_Keys;
			else
				g_Neuz.m_camera.m_fRotx += g_Option.Camera_RotateSpeed_Keys;
#else
			g_Neuz.m_camera.m_fRotx += 4;
#endif
#ifdef __Y_CAMERA_SLOW_8
			if(g_Neuz.m_camera.m_fRotx < -360.0f ) 
				g_Neuz.m_camera.m_fRotx = (g_Neuz.m_camera.m_fRotx + 360);
			
			if(g_Neuz.m_camera.m_fRotx > 0.0f ) 
				g_Neuz.m_camera.m_fRotx = (g_Neuz.m_camera.m_fRotx - 360);
#else //__Y_CAMERA_SLOW_8
			if(g_Neuz.m_camera.m_fRotx > 360 ) g_Neuz.m_camera.m_fRotx = g_Neuz.m_camera.m_fRotx - 360;
			if(g_Neuz.m_camera.m_fRotx < 0) g_Neuz.m_camera.m_fRotx = 360 + g_Neuz.m_camera.m_fRotx;
#endif //__Y_CAMERA_SLOW_8
		}	
		if( g_bKeyTable[ VK_UP ] )
		{
#ifdef __KiaOptions
			if (g_Option.Camera_RotateInvert_KeysY)
				g_Neuz.m_camera.m_fRoty -= 2;
			else
				g_Neuz.m_camera.m_fRoty += 2;

			if (g_Option.Camera_AngleScroll)
			{
				if (g_Neuz.m_camera.m_fRoty > 80 - g_Neuz.m_camera.m_fZoom * 4)
					g_Neuz.m_camera.m_fRoty = 80 - g_Neuz.m_camera.m_fZoom * 4;
			}
#else
			g_Neuz.m_camera.m_fRoty += 2;
			if (g_Neuz.m_camera.m_fRoty > 80 - g_Neuz.m_camera.m_fZoom * 4)
				g_Neuz.m_camera.m_fRoty = 80 - g_Neuz.m_camera.m_fZoom * 4;

#endif
			if(g_Neuz.m_camera.m_fRoty<-80) 
				g_Neuz.m_camera.m_fRoty=-80;
		}
		if( g_bKeyTable[ VK_DOWN ] )
		{
#ifdef __KiaOptions
			if (g_Option.Camera_RotateInvert_KeysY)
				g_Neuz.m_camera.m_fRoty += 2;
			else
				g_Neuz.m_camera.m_fRoty -= 2;

			if (g_Option.Camera_AngleScroll)
			{
				if (g_Neuz.m_camera.m_fRoty > 80 - g_Neuz.m_camera.m_fZoom * 4)
					g_Neuz.m_camera.m_fRoty = 80 - g_Neuz.m_camera.m_fZoom * 4;
			}
#else
			g_Neuz.m_camera.m_fRoty -= 2;
			if (g_Neuz.m_camera.m_fRoty > 80 - g_Neuz.m_camera.m_fZoom * 4)
				g_Neuz.m_camera.m_fRoty = 80 - g_Neuz.m_camera.m_fZoom * 4;
#endif

			if(g_Neuz.m_camera.m_fRoty<-80) 
				g_Neuz.m_camera.m_fRoty=-80;
		}	

		if( g_bKeyTable[ VK_PRIOR ])
		{
#if __VER >= 13 // __HOUSING
			if(!CDeployManager::GetInstance()->IsReady())
#if __VER >= 15 // __GUILD_HOUSE
			if( !GuildDeploy()->IsReady( ) )
#endif
#endif // __HOUSING
			g_Neuz.m_camera.m_fZoom-=0.6f;
			if(g_Neuz.m_camera.m_fZoom < 0)
				g_Neuz.m_camera.m_fZoom = 0;
		}
		if( g_bKeyTable[ VK_NEXT ])
		{
#if __VER >= 13 // __HOUSING
			if(!CDeployManager::GetInstance()->IsReady())
#if __VER >= 15 // __GUILD_HOUSE
			if( !GuildDeploy()->IsReady( ) )
#endif
#endif // __HOUSING
			g_Neuz.m_camera.m_fZoom+=0.6f;
			if(g_Neuz.m_camera.m_fZoom > 7)
				g_Neuz.m_camera.m_fZoom = 7;
		}

		if( g_pPlayer->GetWorld() && g_pPlayer->GetWorld()->m_bIsIndoor == 1 )
			SetLODDetail( 0 );

#ifdef __YAUTOATTACK
/*
		if( CObj::m_pObjHighlight == NULL )
		{
			m_bAttackDbk  = FALSE;
		}
*/
#endif //__YAUTOATTACK

	}
	if( nColor > 0 )
	{
		g_fAddScale += 0.002f;
		g_fXScale += g_fAddScale;
		g_fYScale += g_fAddScale;
		if( g_fXScale > 1.0f ) g_fXScale = 1.0f;
		if( g_fYScale > 1.0f ) g_fYScale = 1.0f;

		/*
		if( g_bAlpha == FALSE ) nColor++;
		if( g_bAlpha == TRUE ) nColor--;
		if( nColor > 255 ) { g_bAlpha = TRUE; }
		*/
	}

#ifdef __EVE_NEWYEAR
	//	c.12/31ÀÏ 11½Ã59ºÐ ºÎÅÍ ÇÁ¸®ÇÁ ÀÎÅÍÆäÀÌ½º¿¡ °øÁöÃ³·³ ½Ã°£ÀÌ ³ª¿À´Â°Í.
	//	¿¹)23½Ã59ºÐ¶§ °ÔÀÓÃ¢¿¡ 59ÃÊ 58ÃÊ 57ÃÊ 56ÃÊ 55ÃÊ 54ÃÊ........01ÃÊ happy new year
	if( g_DPlay.m_nCountdown > 0 && ( g_nProcessCnt & 63 ) == 0 )
	{
		g_DPlay.m_nCountdown--;
		if( g_DPlay.m_nCountdown == 0 )
		{
			//			°ÔÀÓÃ¢¿¡ happy new year
			g_Caption1.RemoveAll();
			g_Caption1.AddCaption( "Happy New Year", m_pFontAPITitle );
			D3DXVECTOR3	vPos	= g_pPlayer->GetPos();
			vPos.y	+= 2.0f;
			CreateSfx( g_Neuz.m_pd3dDevice, XI_NAT_MAGICBOMB01, vPos, NULL_ID );	// g_pPlayer->GetId() );
		}
		else
		{
			//			°ÔÀÓÃ¢¿¡ 59ÃÊ 58ÃÊ 57ÃÊ 56ÃÊ 55ÃÊ 54ÃÊ........01ÃÊ
			
			char buffer[64];
			_itoa( g_DPlay.m_nCountdown, buffer, 10 );
			
			g_Caption1.RemoveAll();
			g_Caption1.AddCaption( buffer, m_pFontAPITitle );
		}
	}
#endif	// __EVE_NEWYEAR

#ifdef __ZONE_AFFICHAGE
	g_ZoneText.Process();
	g_ZoneDesc.Process();
#endif // __ZONE_AFFICHAGE	

	g_Caption1.Process();
	g_CapTime.Process();

	if( g_pPlayer )
#ifdef __BUFF_1107
		m_buffs.Process();
#else	// __BUFF_1107
		m_partySkillState.Process();
#endif	// __BUFF_1107

	DWORD dwBufCount = GetTickCount();
	if( g_pPlayer && dwBufCount >= m_dwOneSecCount + 1000 )
	{
		int Mod = ( dwBufCount - m_dwOneSecCount ) % 1000;
		m_dwOneSecCount = GetTickCount() - Mod;
		for( int j = 0 ; j < SM_MAX ; ++j )
		{
			if( 0 < g_pPlayer->m_dwSMTime[j] && g_pPlayer->m_dwSMTime[j] != 1 )
			{
				--g_pPlayer->m_dwSMTime[j];
			}
		}
	}

#ifdef __YCLOTH
	if( g_pPlayer )
	{
		D3DXMATRIX  mat1, mat2;
		D3DXVECTOR3 Pos1, Pos2;

		mat1 = ((CModelObject*)g_pPlayer->m_pModel)->m_mUpdateBone[10];
		mat2 = ((CModelObject*)g_pPlayer->m_pModel)->m_mUpdateBone[14];

		mat1 = mat1 * g_pPlayer->GetMatrixWorld();
		mat2 = mat2 * g_pPlayer->GetMatrixWorld();
		
		Pos1 = D3DXVECTOR3( mat1._41, mat1._42, mat1._43 );
		Pos2 = D3DXVECTOR3( mat2._41, mat2._42, mat2._43 );

		g_Cloth.Process(0,Pos2, Pos1);
	}
#endif

#if __VER >= 8 //__CSC_VER8_3
	BOOL buffstatus = FALSE;
	if( g_pPlayer )
	{
#ifdef __BUFF_1107
		for( MAPBUFF::iterator i = g_pPlayer->m_buffs.m_mapBuffs.begin(); i != g_pPlayer->m_buffs.m_mapBuffs.end(); ++i )
		{
			IBuff* pBuff	= i->second;
			if( pBuff->GetType() == BUFF_SKILL )
			{
				buffstatus	= TRUE;
				break;
			}
		}
#else	// __BUFF_1107
		//{{AFX
		for( int i=0; i<MAX_SKILLINFLUENCE; i++)
		{
			SKILLINFLUENCE* pSkill = g_pPlayer->m_SkillState.Get(i);
			if( pSkill->wType == BUFF_SKILL )	
			{
				buffstatus = TRUE;
				i = MAX_SKILLINFLUENCE;
			}
		}
		//}}AFX
#endif	// __BUFF_1107
	}
	
	if(buffstatus)
	{
		if(m_pWndBuffStatus == NULL)
			m_pWndBuffStatus = (CWndBuffStatus*)g_WndMng.CreateApplet( APP_BUFF_STATUS );
	}
	else
	{
		if(m_pWndBuffStatus != NULL)
		{
			m_pWndBuffStatus ->Destroy();
			m_pWndBuffStatus = NULL;
			CWndBase* pWndBaseFocus = (CWndBase*) g_WndMng.GetFocusWnd();
			if(pWndBaseFocus && pWndBaseFocus->GetWndApplet() && pWndBaseFocus->GetWndApplet()->dwWndId != APP_COMMUNICATION_CHAT)
				SetFocus();
		}	
	}
#endif //__CSC_VER8_3
	
#if __VER >= 13 // __RAINBOW_RACE
	if( g_pPlayer && CRainbowRace::GetInstance()->m_dwRemainTime != 0 )
	{
		if(g_WndMng.m_pWndRainbowRaceMiniGameButton == NULL)
		{
			CRainbowRace::GetInstance()->m_bRRFinishMsg = FALSE;
			CRainbowRace::GetInstance()->m_bCheckEnd = FALSE;

			g_WndMng.m_pWndRainbowRaceMiniGameButton = new CWndRainbowRaceMiniGameButton;
			
			if(g_WndMng.m_pWndRainbowRaceMiniGameButton)
				g_WndMng.m_pWndRainbowRaceMiniGameButton->Initialize(NULL);
		}
		else
		{			
			if(CRainbowRace::GetInstance()->IsAllCompleted())
			{
				if(!CRainbowRace::GetInstance()->m_bRRFinishMsg && CRainbowRace::GetInstance()->m_bCheckEnd)
				{
					CRainbowRace::GetInstance()->m_bRRFinishMsg = TRUE;
					g_WndMng.OpenMessageBox( _T( prj.GetText(TID_GAME_RAINBOWRACE_MINIGAMEFINISH) ) );
				}
			}
			else
				CRainbowRace::GetInstance()->m_bCheckEnd = FALSE;
		}
	}
	else
	{
		if(g_WndMng.m_pWndRainbowRaceMiniGameButton)
			SAFE_DELETE(g_WndMng.m_pWndRainbowRaceMiniGameButton);
		if(g_WndMng.m_pWndRainbowRaceMiniGame)
			SAFE_DELETE(g_WndMng.m_pWndRainbowRaceMiniGame);
	}
#endif //__RAINBOW_RACE
#ifdef __QUIZ
	if( g_pPlayer && g_pPlayer->GetWorld() && g_pPlayer->GetWorld()->GetID() == WI_WORLD_QUIZ )
	{
		if( CQuiz::GetInstance()->GetState() == CQuiz::QE_QUESTION )
		{
			if( g_WndMng.m_pWndQuizEventButton == NULL )
			{
				g_WndMng.m_pWndQuizEventButton = new CWndQuizEventButton;
				if( g_WndMng.m_pWndQuizEventButton )
					g_WndMng.m_pWndQuizEventButton->Initialize();
			}
		}
		else
		{
			if( g_WndMng.m_pWndQuizEventButton )
				SAFE_DELETE( g_WndMng.m_pWndQuizEventButton );
			if( g_WndMng.m_pWndQuizEventQuestionOX )
				SAFE_DELETE( g_WndMng.m_pWndQuizEventQuestionOX );
			if( g_WndMng.m_pWndQuizEventQuestion4C )
				SAFE_DELETE( g_WndMng.m_pWndQuizEventQuestion4C );
		}
		if( CQuiz::GetInstance()->m_nQCount > 0 && ( g_nProcessCnt & 63 ) == 0 && CQuiz::GetInstance()->GetState() == CQuiz::QE_QUESTION )
		{
			--CQuiz::GetInstance()->m_nQCount;
			
			char buffer[64];
			_itoa( CQuiz::GetInstance()->m_nQCount, buffer, 10 );
			
			g_Caption1.RemoveAll();
			g_Caption1.AddCaption( buffer, m_pFontAPITitle, FALSE );
			if( CQuiz::GetInstance()->m_nQCount == 0 )
				g_Caption1.RemoveAll();
		}
	}
	else
	{
		if( g_WndMng.m_pWndQuizEventButton )
			SAFE_DELETE( g_WndMng.m_pWndQuizEventButton );
		if( g_WndMng.m_pWndQuizEventQuestionOX )
			SAFE_DELETE( g_WndMng.m_pWndQuizEventQuestionOX );
		if( g_WndMng.m_pWndQuizEventQuestion4C )
			SAFE_DELETE( g_WndMng.m_pWndQuizEventQuestion4C );
	}
	
#endif // __QUIZ

	return CWndNeuz::Process();
}
HRESULT CWndWorld::RestoreDeviceObjects()
{
	CWndBase::RestoreDeviceObjects();
	if( m_pVBGauge == NULL )
		return m_pApp->m_pd3dDevice->CreateVertexBuffer( sizeof( TEXTUREVERTEX2 ) * 3 * 6, D3DUSAGE_WRITEONLY | D3DUSAGE_DYNAMIC, D3DFVF_TEXTUREVERTEX2, D3DPOOL_DEFAULT, &m_pVBGauge, NULL );
	m_meshArrow.RestoreDeviceObjects();

	m_meshArrowWanted.RestoreDeviceObjects();
	if( m_pFontAPICaption )
		m_pFontAPICaption->RestoreDeviceObjects();
	if( m_pFontAPITitle )
		m_pFontAPITitle->RestoreDeviceObjects();
	if( m_pFontAPITime )
		m_pFontAPITime->RestoreDeviceObjects();
	
#ifdef __YDEBUG
	m_texTarget.RestoreDeviceObjects(m_pApp->m_pd3dDevice);		// Áö»ó¿¡¼­ÀÇ 4±ÍÅüÀÌ Å¸°Ù±×¸²
	m_texTargetFly.RestoreDeviceObjects(m_pApp->m_pd3dDevice);	// ºñÇàÁß¿¡¼­ÀÇ 4±ÍÅüÀÌ Å¸°Ù±×¸².
	m_texTargetArrow.RestoreDeviceObjects(m_pApp->m_pd3dDevice);	// Å¸°ÙÀÌ È­¸éÀ» ¹þ¾î³µÀ»¶§ È­»ìÇ¥¹æÇâÇ¥½Ã.
	m_texGauFlight.RestoreDeviceObjects(m_pApp->m_pd3dDevice);	// ºñÇà °ÔÀÌÁö ÀÎÅÍÆäÀÌ½º.

	m_texMsgIcon.RestoreDeviceObjects(m_pApp->m_pd3dDevice);	// ºñÇà °ÔÀÌÁö ÀÎÅÍÆäÀÌ½º.
	m_texAttrIcon.RestoreDeviceObjects(m_pApp->m_pd3dDevice);	// ºñÇà °ÔÀÌÁö ÀÎÅÍÆäÀÌ½º.
	m_texFontDigital.RestoreDeviceObjects(m_pApp->m_pd3dDevice);	// ºñÇà °ÔÀÌÁö ÀÎÅÍÆäÀÌ½º.
#endif //__YDEBUG	

	return S_OK;
}
HRESULT CWndWorld::InvalidateDeviceObjects()
{
	CWndBase::InvalidateDeviceObjects();
	m_meshArrow.InvalidateDeviceObjects();
	m_meshArrowWanted.InvalidateDeviceObjects();
	
//	m_texTarget.InvalidateDeviceObjects();
    SAFE_RELEASE( m_pVBGauge );

	if( m_pFontAPICaption )
		m_pFontAPICaption->InvalidateDeviceObjects();
	if( m_pFontAPITitle )
		m_pFontAPITitle->InvalidateDeviceObjects();
	if( m_pFontAPITime )
		m_pFontAPITime->InvalidateDeviceObjects();
	g_CapTime.InvalidateDeviceObjects();
	g_Caption1.InvalidateDeviceObjects();

#ifdef __YDEBUG
	m_texTarget.InvalidateDeviceObjects();		// Áö»ó¿¡¼­ÀÇ 4±ÍÅüÀÌ Å¸°Ù±×¸²
	m_texTargetFly.InvalidateDeviceObjects();	// ºñÇàÁß¿¡¼­ÀÇ 4±ÍÅüÀÌ Å¸°Ù±×¸².
	m_texTargetArrow.InvalidateDeviceObjects();	// Å¸°ÙÀÌ È­¸éÀ» ¹þ¾î³µÀ»¶§ È­»ìÇ¥¹æÇâÇ¥½Ã.
	m_texGauFlight.InvalidateDeviceObjects();	// ºñÇà °ÔÀÌÁö ÀÎÅÍÆäÀÌ½º.


	m_texMsgIcon.InvalidateDeviceObjects();	// ºñÇà °ÔÀÌÁö ÀÎÅÍÆäÀÌ½º.
	m_texAttrIcon.InvalidateDeviceObjects();	// ºñÇà °ÔÀÌÁö ÀÎÅÍÆäÀÌ½º.
	m_texFontDigital.InvalidateDeviceObjects();	// ºñÇà °ÔÀÌÁö ÀÎÅÍÆäÀÌ½º.
#endif //__YDEBUG	
	m_TexGuildWinner.Invalidate();
	m_TexGuildBest.Invalidate();
	
#ifdef __COLOSSEUM
	m_TexColosseumStart.Invalidate();
#endif //__COLOSSEUM

	return S_OK;
}
HRESULT CWndWorld::DeleteDeviceObjects()
{
//	m_AdvMgr.RemoveButton();

	CWndBase::DeleteDeviceObjects();
	
	m_meshArrow.DeleteDeviceObjects();
	m_meshArrowWanted.DeleteDeviceObjects();
	
	m_texTarget.DeleteDeviceObjects();
	m_texTargetFly.DeleteDeviceObjects();
	m_texLvUp.DeleteDeviceObjects();
	m_texLvDn.DeleteDeviceObjects();
	m_texLvUp2.DeleteDeviceObjects();
	m_texLvDn2.DeleteDeviceObjects();
	m_texGauEmptyNormal.DeleteDeviceObjects();
	m_texGauFillNormal.DeleteDeviceObjects();
	if( m_pFontAPICaption )
		m_pFontAPICaption->DeleteDeviceObjects();
	SAFE_DELETE( m_pFontAPICaption );
	if( m_pFontAPITitle )
		m_pFontAPITitle->DeleteDeviceObjects();
	SAFE_DELETE( m_pFontAPITitle );
	if( m_pFontAPITime )
		m_pFontAPITime->DeleteDeviceObjects();
	SAFE_DELETE( m_pFontAPITime );
	g_CapTime.DeleteDeviceObjects();

	g_Caption1.DeleteDeviceObjects();
    SAFE_RELEASE( m_pVBGauge );
	
	for(int i=0; i<CUSTOM_LOGO_MAX; i++)
	{
		m_pTextureLogo[i].DeleteDeviceObjects();
	}

#ifndef __NO_GUIDESYSTEM
	SAFE_DELETE(m_pWndGuideSystem);
#endif
#ifdef __YDEBUG
	m_texTargetArrow.DeleteDeviceObjects();	// Å¸°ÙÀÌ È­¸éÀ» ¹þ¾î³µÀ»¶§ È­»ìÇ¥¹æÇâÇ¥½Ã.
	m_texGauFlight.DeleteDeviceObjects();	// ºñÇà °ÔÀÌÁö ÀÎÅÍÆäÀÌ½º.		
	m_texMsgIcon.DeleteDeviceObjects();	// ºñÇà °ÔÀÌÁö ÀÎÅÍÆäÀÌ½º.
	m_texAttrIcon.DeleteDeviceObjects();	// ºñÇà °ÔÀÌÁö ÀÎÅÍÆäÀÌ½º.
	m_texFontDigital.DeleteDeviceObjects();	// ºñÇà °ÔÀÌÁö ÀÎÅÍÆäÀÌ½º.
#endif //__YDEBUG	
	m_TexGuildWinner.DeleteDeviceObjects();
	m_TexGuildBest.DeleteDeviceObjects();
	
#ifdef __COLOSSEUM
	m_TexColosseumStart.DeleteDeviceObjects();
#endif //__COLOSSEUM

	return S_OK;
}

void CWndWorld::UseSkill()
{
	CWorld* pWorld = g_WorldMng.Get();
	
//	CObj* pTargetObj = CObj::m_pObjHighlight;		// Ä¿¼­¸¦ ´ë°í ÀÖ´ø ¿ÀºêÁ§Æ®°¡ ÇÏÀÌ¶óÀÌÆ® ¿ÀºêÁ§ÀÌ´Ù.
	CObj* pTargetObj = pWorld->GetObjFocus();		// ¼±ÅÃµÇ¾î ÀÖ´ÂÅ¸°Ù¿¡°Ô »ç¿ë
	if( g_pPlayer->m_pActMover->IsFly() == FALSE )
	{
		if( pTargetObj )	// Ä¿¼­¸¦ ´ë°í ÀÖ´ø ¿ÀºêÁ§Æ®°¡ ÀÖÀ¸¸é
		{
			pWorld->SetObjFocus( pTargetObj );	// ±×³ðÀ» ¼¿·ºÆ® ÇÏ´Â µ¿½Ã¿¡.
			
			CMover* pMover = (CMover*)pTargetObj;
			if( pMover->GetType() == OT_MOVER )
				m_dwNextSkill = NEXTSKILL_ACTIONSLOT;	// ½ºÅ³ »ç¿ë ¿¹¾à.
		} else
			m_dwNextSkill = NEXTSKILL_ACTIONSLOT;	// ½ºÅ³ »ç¿ë ¿¹¾à.
	}
}

#ifdef __BUFF_1107
DWORD CWndWorld::GetSystemPetTextureKey( IBuff* pBuff )
#else	// __BUFF_1107
DWORD CWndWorld::GetSystemPetTextureKey( SKILLINFLUENCE* pSkill )
#endif	// __BUFF_1107
{
#ifdef __BUFF_1107
	WORD wId	= pBuff->GetId();
#else	// __BUFF_1107
	WORD wId	= pSkill->wID;
#endif	// __BUFF_1107
	CPet* pPet	= g_pPlayer->GetPet();
	if( pPet )
	{
		BYTE nLevel		= pPet->GetLevel();
		if( nLevel == PL_D || nLevel == PL_C )
			return MAKELONG( wId, 0 );
		else if( nLevel == PL_B || nLevel == PL_A )
			return MAKELONG( wId, 1 );
		else if( nLevel == PL_S )
			return MAKELONG( wId, 2 );
	}
	return static_cast<DWORD>( wId );
}

#ifdef __BUFF_1107
void CWndWorld::RenderBuffIcon( C2DRender *p2DRender, IBuff* pBuff, BOOL bPlayer, BUFFICON_INFO* pInfo, CPoint ptMouse )
{
	RECT rectHittest;
#if __VER >= 14 // __BUFF_CRASH
	multimap< DWORD, BUFFSKILL >::value_type* pp = NULL;
#else // __BUFF_CRASH
	multimap< DWORD, BUFFSKILL >::value_type* pp;
#endif // __BUFF_CRASH

	pInfo->pt.x		+= pInfo->nDelta;
	ItemProp* pItem		= NULL;
	WORD wID	= pBuff->GetId();
	int nTexture	= bPlayer? 0: 1;

	if( pBuff->GetType() == BUFF_SKILL )
	{
#if __VER >= 14 // __BUFF_CRASH
		if(m_pBuffTexture[nTexture].find(pBuff->GetId()) != m_pBuffTexture[nTexture].end())
			pp	= &( *( m_pBuffTexture[nTexture].find( pBuff->GetId() ) ) );
#else // __BUFF_CRASH
		pp	= &( *( m_pBuffTexture[nTexture].find( pBuff->GetId() ) ) );
#endif // __BUFF_CRASH
		pItem	= bPlayer? prj.GetSkillProp( pBuff->GetId() ): prj.GetPartySkill( pBuff->GetId() );
	}
	else if( pBuff->GetType() == BUFF_ITEM || pBuff->GetType() == BUFF_ITEM2 || pBuff->GetType() == BUFF_EQUIP )
	{
#if __VER >= 14 // __BUFF_CRASH
		if(m_pBuffTexture[2].find(pBuff->GetId()) != m_pBuffTexture[2].end())
			pp	= &( *( m_pBuffTexture[2].find( pBuff->GetId() ) ) );
#else // __BUFF_CRASH
		pp	= &( *( m_pBuffTexture[2].find( pBuff->GetId() ) ) );
#endif // __BUFF_CRASH
		pItem	= prj.GetItemProp( pBuff->GetId() );
	}
	else if( pBuff->GetType() == BUFF_PET )
	{
#if __VER >= 14 // __BUFF_CRASH
		if(m_pBuffTexture[2].find(GetSystemPetTextureKey(pBuff)) != m_pBuffTexture[2].end())
			pp	= &( *( m_pBuffTexture[2].find( GetSystemPetTextureKey( pBuff ) ) ) );
#else // __BUFF_CRASH
		pp	= &( *( m_pBuffTexture[2].find( GetSystemPetTextureKey( pBuff ) ) ) );
#endif // __BUFF_CRASH
		pItem	= prj.GetItemProp( pBuff->GetId() );
	}
#if __VER >= 14 // __BUFF_CRASH
	if(pp == NULL)
		return;
#endif // __BUFF_CRASH
	ASSERT( pItem );
	if( pp->second.m_pTexture == NULL )
		return;

	BOOL bFlash	= FALSE;
	DWORD dwOddTime	= 0;
	if( pBuff->GetTotal() > 0 )
	{	
		dwOddTime	= pBuff->GetTotal() - ( g_tmCurrent - pBuff->GetInst() );
		bFlash	= ( dwOddTime < 20 * 1000 );	// 20ÃÊ ÀÌÇÏ ³²¾ÒÀ¸¸é ±ôºý°Å¸²
		if( pItem->dwID == II_SYS_SYS_SCR_RETURN )	// ±ÍÈ¯ÀÇ µÎ·ç¸¶¸®´Â ±ôºý°Å¸²
			bFlash	= TRUE;
	}

	int nAngel = 100;
	__int64 nPercent = 0;
	
	if( pItem->dwItemKind3 == IK3_ANGEL_BUFF )
	{
		IBuff* ptr	= g_pPlayer->m_buffs.GetBuffByIk3( IK3_ANGEL_BUFF );
		if( ptr )
		{
			ItemProp* pItemProp = prj.GetItemProp( ptr->GetId() );
			if( pItemProp )
				nAngel = (int)( (float)pItemProp->nAdjParamVal1 );
		}
		if( nAngel <= 0 || 100 < nAngel  )
			nAngel = 100;
		
		EXPINTEGER maxExp = prj.m_aExpCharacter[g_pPlayer->m_nAngelLevel].nExp1 / 100 * nAngel;
		if( maxExp > 0)
		{
			nPercent = ( g_pPlayer->m_nAngelExp * (EXPINTEGER)100 ) / maxExp;
		}
		if(nPercent == 100)
		{
			if(!m_bAngelFinish)
			{
				g_WndMng.OpenMessageBox( prj.GetText( TID_GAME_ANGELEXP_END ) );
				m_bAngelFinish = TRUE;
			}
			bFlash = TRUE;
		}
		else
			m_bAngelFinish = FALSE;
	}

	D3DXCOLOR color;
	
	if( bFlash )		
	{		
		if( pp->second.m_bFlsh == TRUE )
		{
			pp->second.m_nAlpha	+=6;
			
			if( pp->second.m_nAlpha > 192 )
			{
				pp->second.m_nAlpha = 192;
				pp->second.m_bFlsh = FALSE;
			}
		}
		else
		{
			pp->second.m_nAlpha-=6;
			
			if( pp->second.m_nAlpha < 64 )
			{
				pp->second.m_nAlpha = 64;
				pp->second.m_bFlsh = TRUE;
			}
		}

		if( pItem->nEvildoing < 0 )							// ³ª»Û¸¶¹ýÀº
			color =  D3DCOLOR_ARGB( pp->second.m_nAlpha, 255, 120, 255 );		// »¡°£ »ö 
		else
			color =  D3DCOLOR_ARGB( pp->second.m_nAlpha, 255, 255, 255 );
		
		p2DRender->RenderTexture2( pInfo->pt, pp->second.m_pTexture, 1, 1, color );		
	}
	else
	{
		if( pItem->nEvildoing < 0 )							// ³ª»Û¸¶¹ýÀº
			color =  D3DCOLOR_ARGB( 192, 255, 120, 255 );		// »¡°£ »ö 
		else
			color =  D3DCOLOR_ARGB( 192, 255, 255, 255 );

		p2DRender->RenderTexture2( pInfo->pt, pp->second.m_pTexture, 1, 1, color );
	}
	
	//Áö¼Ó½Ã°£ÀÌ ÀÖ´Â BuffÀÇ °æ¿ì ÇöÀç ³²Àº ½Ã°£À» Ç×»ó Ç¥½ÃÇÏµµ·Ï º¯°æ
	if( dwOddTime > 0 && pItem->dwSkillTime != 999999999
		&& pBuff->GetType() != BUFF_EQUIP
		)
	{
		CTimeSpan ct( (long)(dwOddTime / 1000.0f) );
		RenderOptBuffTime( p2DRender, pInfo->pt, ct, D3DCOLOR_XRGB( 240, 240, 0 ) );
	}
	else if( pItem->dwItemKind2 == IK2_BUFF2 )
	{
		time_t	t = (time_t)pBuff->GetLevel() - time_null();
		if( t < 0 )
			t	= 0;
		CTimeSpan ts( t );
		RenderOptBuffTime( p2DRender, pInfo->pt, ts, D3DCOLOR_XRGB( 240, 240, 0 ) );
	}
	
	SetRect( &rectHittest, pInfo->pt.x, pInfo->pt.y, pInfo->pt.x+32, pInfo->pt.y+32 );
	ClientToScreen( &rectHittest );
	
	CRect rc	= rectHittest;
	if( rc.PtInRect( ptMouse ) )
	{
		CEditString strEdit;
		if( pItem->dwItemRare == 102 )
			strEdit.AddString( pItem->szName, D3DCOLOR_XRGB( 0, 93, 0 ), ESSTY_BOLD );
		else if( pItem->dwItemRare == 103 )
			strEdit.AddString( pItem->szName, D3DCOLOR_XRGB( 182, 0, 255 ), ESSTY_BOLD );
		else if( pItem->dwID == II_SYS_SYS_SCR_PET_FEED_POCKET )
			strEdit.AddString( pItem->szName, D3DCOLOR_XRGB( 46, 112, 169 ), ESSTY_BOLD );
		else if( pItem->dwID == II_SYS_SYS_SCR_PET_FEED_POCKET02 )
			strEdit.AddString( pItem->szName, D3DCOLOR_XRGB( 46, 112, 169 ), ESSTY_BOLD );
		else
			strEdit.AddString( pItem->szName, 0xff2fbe6d, ESSTY_BOLD );

		BOOL bItemKind3 = FALSE;
		CString str;
		if( pItem->dwItemKind3 == IK3_ANGEL_BUFF )
		{
			BUFFICONRECT_INFO info;
			CString strPercent;
			CopyRect( &info.rc, &rectHittest );
			info.dwID = pItem->dwID;
			m_rcCheck.push_back( info );

			strPercent.Format("   %d%%", nPercent);
			strEdit.AddString( strPercent, D3DCOLOR_XRGB( 100, 100, 255 ), ESSTY_BOLD );
			bItemKind3	= TRUE;
		}
		else if( pItem->dwItemKind3 == IK3_EGG )
		{
			CItemElem* pItemElem	= g_pPlayer->GetPetItem();
			if( pItemElem != NULL )
			{
				PutPetTooltipInfo( pItemElem, &strEdit );
				bItemKind3	= TRUE;
			}
		}
#if __VER >= 13 // __COUPLE_1202
		else if( pItem->dwItemKind3 == IK3_COUPLE_BUFF )
		{
			bItemKind3	= TRUE;
		}
#endif	// __COUPLE_1202

#if __VER >= 15 // __CAMPUS
		else if( pItem->dwItemKind3 == IK3_TS_BUFF )
			bItemKind3	= TRUE;
#endif // __CAMPUS

#if __VER >= 15 // __PETVIS
		if( pItem->dwItemKind3 == IK3_PET )
		{
			CItemElem* pItemElem = g_pPlayer->GetVisPetItem( );
			if( pItemElem && ( pItemElem->m_dwItemId == pItem->dwID ) )
			{
				g_WndMng.PutVisPetInfo( pItemElem, &strEdit );
				bItemKind3 = TRUE;
			}
		}
#endif

		switch( pItem->dwID )
		{
			case II_SYS_SYS_SCR_SMELPROT:
#ifdef __SM_ITEM_2ND_EX
			case II_SYS_SYS_SCR_SMELPROT2:
#endif	// __SM_ITEM_2ND_EX
			case II_SYS_SYS_SCR_SMELPROT3:
			case II_SYS_SYS_SCR_SMELPROT4:
			case II_SYS_SYS_SCR_SMELTING:
#if __VER >= 14 // __EXT_ATTRIBUTE
			case II_SYS_SYS_SCR_SMELTING2:
#endif // __EXT_ATTRIBUTE
				str.Format( "\n%s", prj.GetText( TID_GAME_DEMOL_USE ) );
				break;
			case II_SYS_SYS_SCR_RETURN:
				{
					BUFFICONRECT_INFO info;
					CopyRect( &info.rc, &rectHittest );
					info.dwID = pItem->dwID;
					m_rcCheck.push_back( info );			
				}
				break;
			case II_SYS_SYS_SCR_SUPERSMELTING:
				str.Format( "\n%s", prj.GetText( TID_GAME_DEMOL_USE ) );
				break;
			case II_SYS_SYS_SCR_PARTYSUMMON:
				{
					BUFFICONRECT_INFO info;
					CopyRect( &info.rc, &rectHittest );
					info.dwID = pItem->dwID;
					m_rcCheck.push_back( info );

					CTimeSpan ct( (long)(dwOddTime / 1000.0f) );		// ³²Àº½Ã°£À» ÃÊ´ÜÀ§·Î º¯È¯ÇØ¼­ ³Ñ°ÜÁÜ
					if( ct.GetHours() >= 1 )
						str.Format( "\n%.2d:%.2d:%.2d\n%s", ct.GetHours(), ct.GetMinutes(), ct.GetSeconds(), prj.GetText( TID_GAME_SUMMON_BUFF_ICON ) );	//½ÃºÐÃÊ 
					else
						str.Format( "\n%.2d:%.2d\n%s", ct.GetMinutes(), ct.GetSeconds(), prj.GetText( TID_GAME_SUMMON_BUFF_ICON ) );						// ºÐÃÊ
					RenderOptBuffTime( p2DRender, pInfo->pt, ct, D3DCOLOR_XRGB( 240, 240, 0 ) );
				}
				break;
			case II_SYS_SYS_SCR_PET_FEED_POCKET:
				{
					//°Ë»öÇØ¼­ È°¼ºÈ­ µÈ ¸ÔÀÌ ÁÖ¸Ó´Ï¸¦ Ã£´Â´Ù.
					CItemElem* ptr;
					CItemElem* pItemElem = NULL;

					int nMax = g_pPlayer->m_Inventory.GetMax();
					for( int i = 0 ; i < nMax; i++ )
					{
						ptr	= g_pPlayer->m_Inventory.GetAtId( i );
						if( IsUsableItem( ptr ) && ptr->m_dwItemId == II_SYS_SYS_SCR_PET_FEED_POCKET &&
							ptr->m_dwKeepTime > 0 && !ptr->IsFlag( CItemElem::expired ) )		// È°¼ºÈ­ÇÑ ¸ÔÀÌ ÁÖ¸Ó´ÏÀÏ °æ¿ì
						{
							BUFFICONRECT_INFO info;
							CopyRect( &info.rc, &rectHittest );
							info.dwID = pItem->dwID;
							m_rcCheck.push_back( info );			
							
							pItemElem = ptr;
							i = nMax;
						}
					}

					if(pItemElem != NULL)
					{
						CString strTemp;
						//»ç¿ë Á¦ÇÑ ½ÃÇÑ
						time_t t = pItemElem->m_dwKeepTime - time_null();
						{
							if( t > 0 )
							{
								CTimeSpan time( t );
								if( time.GetDays() )
									str.Format( prj.GetText(TID_PK_LIMIT_DAY), static_cast<int>(time.GetDays()+1) );
								else if( time.GetHours() )
									str.Format( prj.GetText(TID_PK_LIMIT_HOUR), time.GetHours() );
								else if( time.GetMinutes() > 1 )
									str.Format( prj.GetText(TID_PK_LIMIT_MINUTE), time.GetMinutes() );
								else
									str.Format( prj.GetText(TID_PK_LIMIT_SECOND), time.GetSeconds() );
							}
							strTemp = str + prj.GetText(TID_TOOLTIP_PERIOD);	
							strEdit.AddString( "\n" );
							strEdit.AddString( strTemp, D3DCOLOR_XRGB( 255, 20, 20 ) );
						}
						//»ç·á °³¼ö
						strEdit.AddString( "\n" );	
						strTemp.Format( "%s %d", prj.GetText( TID_GAME_PET_FEED_COUNT ), g_pPlayer->GetItemNumForClient( II_SYS_SYS_FEED_01 ) );
						strEdit.AddString( strTemp, D3DCOLOR_XRGB( 50, 50, 205 ) );
						//¼³¸í
						strEdit.AddString( "\n" );
						strTemp.Format( "%s", pItem->szCommand );
						strEdit.AddString( strTemp, D3DCOLOR_XRGB( 178, 0, 255 ) ); 
					}
				}
				break;
			
#ifdef __PROTECT_AWAKE
			case II_SYS_SYS_SCR_AWAKESAFE:		
				break;
#endif

			default:
				{
					if( bItemKind3 )	// À§ÂÊ¿¡¼­ Ã³¸®
						break;
					if( pBuff->GetType() == BUFF_EQUIP )
						break;
#ifdef __NEW_FORMATS
					if( pItem->dwItemKind2 == IK2_ONCE )
						break;
#endif
					if( pBuff->GetTotal() > 0 )						
					{
						CTimeSpan ct( (long)(dwOddTime / 1000.0f) );		// ³²Àº½Ã°£À» ÃÊ´ÜÀ§·Î º¯È¯ÇØ¼­ ³Ñ°ÜÁÜ
						if( ct.GetDays() != 0 )
						{
							str.Format( "\n%.2d:%.2d:%.2d:%.2d", static_cast<int>(ct.GetDays()), ct.GetHours(), ct.GetMinutes(), ct.GetSeconds() );	//½ÃºÐÃÊ 
						}
						else
						{
							if( ct.GetHours() >= 1 )
								str.Format( "\n%.2d:%.2d:%.2d", ct.GetHours(), ct.GetMinutes(), ct.GetSeconds() );	//½ÃºÐÃÊ 
							else
								str.Format( "\n%.2d:%.2d", ct.GetMinutes(), ct.GetSeconds() );						// ºÐÃÊ
						}
					}
					else if( prj.GetItemProp( pBuff->GetId() )->dwItemKind2 == IK2_BUFF2 )
					{
						time_t	t = (time_t)pBuff->GetLevel() - time_null();
						if( t < 0 )
							t	= 0;
						CTimeSpan ts( t );
						if( ts.GetDays() != 0 )
						{
							str.Format( "\n%.2d:%.2d:%.2d:%.2d", static_cast<int>(ts.GetDays()), ts.GetHours(), ts.GetMinutes(), ts.GetSeconds() );
						}
						else
						{
							if( ts.GetHours() >= 1 )
								str.Format( "\n%.2d:%.2d:%.2d", ts.GetHours(), ts.GetMinutes(), ts.GetSeconds() );
							else
								str.Format( "\n%.2d:%.2d", ts.GetMinutes(), ts.GetSeconds() );
						}
					}
				}
				break;
		}	// switch

		CString strTemp;
		strTemp.Format( "\n%s", pItem->szCommand );

		if(pItem->dwID != II_SYS_SYS_SCR_PET_FEED_POCKET && pItem->dwID != II_PET_EGG)
			strEdit.AddString( strTemp );

		if( pItem->dwID == II_SYS_SYS_SCR_PET_FEED_POCKET02 )
		{
			strEdit.AddString( "\n" );	
			CString str;
			str.Format( "%s %d", prj.GetText( TID_GAME_PET_FEED_COUNT ), g_pPlayer->GetItemNumForClient( II_SYS_SYS_FEED_01 ) );
			strEdit.AddString( str, D3DCOLOR_XRGB( 50, 50, 205 ) );
		}
		g_WndMng.PutDestParam( pItem->dwDestParam[0], pItem->dwDestParam[1], 
			pItem->nAdjParamVal[0], pItem->nAdjParamVal[1], strEdit );
		g_WndMng.PutDestParam( pItem->dwDestParam[2], 0, pItem->nAdjParamVal[2], 0, strEdit );

		if( pBuff->GetType() == BUFF_SKILL )
		{
			AddSkillProp* pAddSkillProp = prj.GetAddSkillProp( pItem->dwSubDefine, pBuff->GetLevel() );

			if( pAddSkillProp )
			{
				g_WndMng.PutDestParam( pAddSkillProp->dwDestParam[0], pAddSkillProp->dwDestParam[1],
					pAddSkillProp->nAdjParamVal[0], pAddSkillProp->nAdjParamVal[1], strEdit );
			}
		}

		if(pItem->dwID != II_SYS_SYS_SCR_PET_FEED_POCKET 
			&& pItem->dwID != II_PET_EGG)
			strEdit.AddString( str );
#if __VER >= 15 // __PETVIS
		if( pItem->dwItemKind3 == IK3_PET )
		{
			// °¢¼º Á¤º¸ Ãâ·Â 
			CItemElem* pItemElem = g_pPlayer->GetVisPetItem( );
			if( pItemElem && ( pItemElem->m_dwItemId == pItem->dwID ) )
				g_WndMng.PutAwakeningBlessing( pItemElem, &strEdit );
		}
#endif	//__PETVIS

		g_toolTip.PutToolTip( wID, strEdit, rectHittest, ptMouse, 1 );	

	}

	++pInfo->nCount;
	if( (pInfo->nCount % m_nLimitBuffCount) == 0 )
	{
		if( pBuff->GetType() == BUFF_SKILL )
			pInfo->pt.x  = (m_rectWindow.Width() / 2) - 100;
		else
			pInfo->pt.x  = (m_rectWindow.Width() / 2) + 112;

		pInfo->pt.y += GetBuffTimeGap();
	}		
}
#else	// __BUFF_1107
void CWndWorld::RenderBuffIcon( C2DRender *p2DRender, SKILLINFLUENCE* pSkill, BOOL bPlayer, BUFFICON_INFO* pInfo, CPoint ptMouse )
{
	RECT rectHittest;
#if __VER >= 14 // __BUFF_CRASH
	multimap< DWORD, BUFFSKILL >::value_type* pp = NULL;
#else // __BUFF_CRASH
	multimap< DWORD, BUFFSKILL >::value_type* pp;
#endif // __BUFF_CRASH

	pInfo->pt.x		+= pInfo->nDelta;
	ItemProp* pItem		= NULL;
	WORD wID	= pSkill->wID;
	int nTexture	= bPlayer? 0: 1;

	if( pSkill->wType == BUFF_SKILL )
	{
#if __VER >= 14 // __BUFF_CRASH
		if(m_pBuffTexture[nTexture].find(pSkill->wID) != m_pBuffTexture[nTexture].end())
			pp	= &( *( m_pBuffTexture[nTexture].find(pSkill->wID ) ) );
#else // __BUFF_CRASH
		pp	= &( *( m_pBuffTexture[nTexture].find(pSkill->wID ) ) );
#endif // __BUFF_CRASH
		pItem	= bPlayer? prj.GetSkillProp( pSkill->wID ): prj.GetPartySkill( pSkill->wID );
	}
	else if( pSkill->wType == BUFF_ITEM || pSkill->wType == BUFF_ITEM2 || pSkill->wType == BUFF_EQUIP )
	{
#if __VER >= 14 // __BUFF_CRASH
		if(m_pBuffTexture[2].find(pSkill->wID) != m_pBuffTexture[2].end())
			pp	= &( *( m_pBuffTexture[2].find(pSkill->wID ) ) );
#else // __BUFF_CRASH
		pp	= &( *( m_pBuffTexture[2].find(pSkill->wID ) ) );
#endif // __BUFF_CRASH
		pItem	= prj.GetItemProp( pSkill->wID );
	}
	else if( pSkill->wType == BUFF_PET )
	{
#if __VER >= 14 // __BUFF_CRASH
		if(m_pBuffTexture[2].find(GetSystemPetTextureKey(pSkill)) != m_pBuffTexture[2].end())
			pp	= &( *( m_pBuffTexture[2].find( GetSystemPetTextureKey( pSkill ) ) ) );
#else // __BUFF_CRASH
		pp	= &( *( m_pBuffTexture[2].find( GetSystemPetTextureKey( pSkill ) ) ) );
#endif // __BUFF_CRASH
		pItem	= prj.GetItemProp( pSkill->wID );
	}
#if __VER >= 14 // __BUFF_CRASH
	if(pp == NULL)
		return;
#endif // __BUFF_CRASH
	ASSERT( pItem );
	if( pp->second.m_pTexture == NULL )
		return;

	BOOL bFlash	= FALSE;
	DWORD dwOddTime	= 0;
	if( pSkill->tmCount > 0 )
	{	
		dwOddTime	= pSkill->tmCount - (g_tmCurrent - pSkill->tmTime);
		bFlash	= ( dwOddTime < 20 * 1000 );	// 20ÃÊ ÀÌÇÏ ³²¾ÒÀ¸¸é ±ôºý°Å¸²
		if( pItem->dwID == II_SYS_SYS_SCR_RETURN )	// ±ÍÈ¯ÀÇ µÎ·ç¸¶¸®´Â ±ôºý°Å¸²
			bFlash	= TRUE;
	}
#if __VER >= 8 //__CSC_VER8_5
	int nAngel = 100;
	__int64 nPercent = 0;
	
	if( pItem->dwItemKind3 == IK3_ANGEL_BUFF )
	{
		LPSKILLINFLUENCE lpSkillIn = g_pPlayer->m_SkillState.GetItemBuf( IK3_ANGEL_BUFF );
		if( lpSkillIn )
		{
			ItemProp* pItemProp = prj.GetItemProp( lpSkillIn->wID );
			if( pItemProp )
				nAngel = (float)pItemProp->nAdjParamVal1;
		}
		if( nAngel <= 0 || 100 < nAngel  )
			nAngel = 100;
		
		EXPINTEGER maxExp = prj.m_aExpCharacter[g_pPlayer->m_nAngelLevel].nExp1 / 100 * nAngel;
		if( maxExp > 0)
		{
			nPercent = ( g_pPlayer->m_nAngelExp * (EXPINTEGER)100 ) / maxExp;
		}
		if(nPercent == 100)
		{
			if(!m_bAngelFinish)
			{
				g_WndMng.OpenMessageBox( prj.GetText( TID_GAME_ANGELEXP_END ) );
				m_bAngelFinish = TRUE;
			}
			bFlash = TRUE;
		}
		else
			m_bAngelFinish = FALSE;
	}
#endif //__CSC_VER8_5

	D3DXCOLOR color;
	
	if( bFlash )		
	{		
		if( pp->second.m_bFlsh == TRUE )
		{
			pp->second.m_nAlpha	+=6;
			
			if( pp->second.m_nAlpha > 192 )
			{
				pp->second.m_nAlpha = 192;
				pp->second.m_bFlsh = FALSE;
			}
		}
		else
		{
			pp->second.m_nAlpha-=6;
			
			if( pp->second.m_nAlpha < 64 )
			{
				pp->second.m_nAlpha = 64;
				pp->second.m_bFlsh = TRUE;
			}
		}

		if( pItem->nEvildoing < 0 )							// ³ª»Û¸¶¹ýÀº
			color =  D3DCOLOR_ARGB( pp->second.m_nAlpha, 255, 120, 255 );		// »¡°£ »ö 
		else
			color =  D3DCOLOR_ARGB( pp->second.m_nAlpha, 255, 255, 255 );
		
		p2DRender->RenderTexture2( pInfo->pt, pp->second.m_pTexture, 1, 1, color );		
	}
	else
	{
		if( pItem->nEvildoing < 0 )							// ³ª»Û¸¶¹ýÀº
			color =  D3DCOLOR_ARGB( 192, 255, 120, 255 );		// »¡°£ »ö 
		else
			color =  D3DCOLOR_ARGB( 192, 255, 255, 255 );

		p2DRender->RenderTexture2( pInfo->pt, pp->second.m_pTexture, 1, 1, color );
	}
	
	//Áö¼Ó½Ã°£ÀÌ ÀÖ´Â BuffÀÇ °æ¿ì ÇöÀç ³²Àº ½Ã°£À» Ç×»ó Ç¥½ÃÇÏµµ·Ï º¯°æ
	if( dwOddTime > 0 && pItem->dwSkillTime != 999999999
#ifdef __DST_GIFTBOX
		&& pSkill->wType != BUFF_EQUIP
#endif // __DST_GIFTBOX
		)
	{
		CTimeSpan ct( (long)(dwOddTime / 1000.0f) );
		RenderOptBuffTime( p2DRender, pInfo->pt, ct, D3DCOLOR_XRGB( 240, 240, 0 ) );
	}
#if __VER >= 11 // __SYS_COLLECTING
	else if( pItem->dwItemKind2 == IK2_BUFF2 )
	{
		time_t	t = (time_t)pSkill->dwLevel - time_null();
		if( t < 0 )
			t	= 0;
		CTimeSpan ts( t );
		RenderOptBuffTime( p2DRender, pInfo->pt, ts, D3DCOLOR_XRGB( 240, 240, 0 ) );
	}
#endif	// __SYS_COLLECTING
	
	SetRect( &rectHittest, pInfo->pt.x, pInfo->pt.y, pInfo->pt.x+32, pInfo->pt.y+32 );
	ClientToScreen( &rectHittest );
	
	CRect rc	= rectHittest;
	if( rc.PtInRect( ptMouse ) )
	{
		CEditString strEdit;
		if( pItem->dwItemRare == 102 )
			strEdit.AddString( pItem->szName, D3DCOLOR_XRGB( 0, 93, 0 ), ESSTY_BOLD );
		else if( pItem->dwItemRare == 103 )
			strEdit.AddString( pItem->szName, D3DCOLOR_XRGB( 182, 0, 255 ), ESSTY_BOLD );
		else if( pItem->dwID == II_SYS_SYS_SCR_PET_FEED_POCKET )
			strEdit.AddString( pItem->szName, D3DCOLOR_XRGB( 46, 112, 169 ), ESSTY_BOLD );
		else if( pItem->dwID == II_SYS_SYS_SCR_PET_FEED_POCKET02 )
			strEdit.AddString( pItem->szName, D3DCOLOR_XRGB( 46, 112, 169 ), ESSTY_BOLD );
		else
			strEdit.AddString( pItem->szName, 0xff2fbe6d, ESSTY_BOLD );

		BOOL bItemKind3 = FALSE;
		CString str;
#if __VER >= 8 //__CSC_VER8_5
		if( pItem->dwItemKind3 == IK3_ANGEL_BUFF )
		{
			BUFFICONRECT_INFO info;
			CString strPercent;
			CopyRect( &info.rc, &rectHittest );
			info.dwID = pItem->dwID;
			m_rcCheck.push_back( info );

			strPercent.Format("   %d%%", nPercent);
			strEdit.AddString( strPercent, D3DCOLOR_XRGB( 100, 100, 255 ), ESSTY_BOLD );
			bItemKind3	= TRUE;
		}
#endif // __CSC_VER8_5
		else if( pItem->dwItemKind3 == IK3_EGG )
		{
			CItemElem* pItemElem	= g_pPlayer->GetPetItem();
			if( pItemElem != NULL )
			{
				PutPetTooltipInfo( pItemElem, &strEdit );
				bItemKind3	= TRUE;
			}
		}
		switch( pItem->dwID )
		{
			case II_SYS_SYS_SCR_SMELPROT:
#ifdef __SM_ITEM_2ND_EX
			case II_SYS_SYS_SCR_SMELPROT2:
#endif	// __SM_ITEM_2ND_EX
#if __VER >= 9 // __ULTIMATE
			case II_SYS_SYS_SCR_SMELPROT3:
#endif // __ULTIMATE
#if __VER >= 11 // __SYS_COLLECTING
			case II_SYS_SYS_SCR_SMELPROT4:
#endif	// __SYS_COLLECTING
			case II_SYS_SYS_SCR_SMELTING:
#if __VER >= 14 // __EXT_ATTRIBUTE
			case II_SYS_SYS_SCR_SMELTING2:
#endif // __EXT_ATTRIBUTE
				str.Format( "\n%s", prj.GetText( TID_GAME_DEMOL_USE ) );
				break;
			case II_SYS_SYS_SCR_RETURN:
				{
					BUFFICONRECT_INFO info;
					CopyRect( &info.rc, &rectHittest );
					info.dwID = pItem->dwID;
					m_rcCheck.push_back( info );			
				}
				break;
			case II_SYS_SYS_SCR_SUPERSMELTING:
				str.Format( "\n%s", prj.GetText( TID_GAME_DEMOL_USE ) );
				break;
			case II_SYS_SYS_SCR_PARTYSUMMON:
				{
					BUFFICONRECT_INFO info;
					CopyRect( &info.rc, &rectHittest );
					info.dwID = pItem->dwID;
					m_rcCheck.push_back( info );

					CTimeSpan ct( (long)(dwOddTime / 1000.0f) );		// ³²Àº½Ã°£À» ÃÊ´ÜÀ§·Î º¯È¯ÇØ¼­ ³Ñ°ÜÁÜ
					if( ct.GetHours() >= 1 )
						str.Format( "\n%.2d:%.2d:%.2d\n%s", ct.GetHours(), ct.GetMinutes(), ct.GetSeconds(), prj.GetText( TID_GAME_SUMMON_BUFF_ICON ) );	//½ÃºÐÃÊ 
					else
						str.Format( "\n%.2d:%.2d\n%s", ct.GetMinutes(), ct.GetSeconds(), prj.GetText( TID_GAME_SUMMON_BUFF_ICON ) );						// ºÐÃÊ
					RenderOptBuffTime( p2DRender, pInfo->pt, ct, D3DCOLOR_XRGB( 240, 240, 0 ) );
				}
				break;
#if __VER >= 9 // __CSC_VER9_1
			case II_SYS_SYS_SCR_PET_FEED_POCKET:
				{
					//°Ë»öÇØ¼­ È°¼ºÈ­ µÈ ¸ÔÀÌ ÁÖ¸Ó´Ï¸¦ Ã£´Â´Ù.
					CItemElem* ptr;
					CItemElem* pItemElem = NULL;

					int nMax = g_pPlayer->m_Inventory.GetMax();
					for( int i = 0 ; i < nMax; i++ )
					{
						ptr	= g_pPlayer->m_Inventory.GetAtId( i );
						if( IsUsableItem( ptr ) && ptr->m_dwItemId == II_SYS_SYS_SCR_PET_FEED_POCKET &&
							ptr->m_dwKeepTime > 0 && !ptr->IsFlag( CItemElem::expired ) )		// È°¼ºÈ­ÇÑ ¸ÔÀÌ ÁÖ¸Ó´ÏÀÏ °æ¿ì
						{
							BUFFICONRECT_INFO info;
							CopyRect( &info.rc, &rectHittest );
							info.dwID = pItem->dwID;
							m_rcCheck.push_back( info );			
							
							pItemElem = ptr;
							i = nMax;
						}
					}

					if(pItemElem != NULL)
					{
						CString strTemp;
						//»ç¿ë Á¦ÇÑ ½ÃÇÑ
						time_t t = pItemElem->m_dwKeepTime - time_null();
//						if( pItemElem->m_dwKeepTime && !pItemElem->IsFlag( CItemElem::expired ) )
						{
							if( t > 0 )
							{
								CTimeSpan time( t );
								if( time.GetDays() )
									str.Format( prj.GetText(TID_PK_LIMIT_DAY), static_cast<int>(time.GetDays()+1) );
								else if( time.GetHours() )
									str.Format( prj.GetText(TID_PK_LIMIT_HOUR), time.GetHours() );
#if __VER >= 11 // __CHIPI_071210
								else if( time.GetMinutes() > 1 )
									str.Format( prj.GetText(TID_PK_LIMIT_MINUTE), time.GetMinutes() );
								else
									str.Format( prj.GetText(TID_PK_LIMIT_SECOND), time.GetSeconds() );
#else //__CHIPI_071210
								else if( time.GetMinutes() > 10 )
									str.Format( prj.GetText(TID_PK_LIMIT_MINUTE), time.GetMinutes() );
								else
									str.Format( prj.GetText(TID_TOOLTIO_PERIODOFMIN), 10 );
#endif //__CHIPI_071210
							}
#if __VER < 11 // __CHIPI_071210
							else
								str.Format( prj.GetText(TID_TOOLTIO_PERIODOFMIN), 10 );
#endif //__CHIPI_071210
							strTemp = str + prj.GetText(TID_TOOLTIP_PERIOD);	
							strEdit.AddString( "\n" );
							strEdit.AddString( strTemp, D3DCOLOR_XRGB( 255, 20, 20 ) );
						}
						//»ç·á °³¼ö
						strEdit.AddString( "\n" );	
						strTemp.Format( "%s %d", prj.GetText( TID_GAME_PET_FEED_COUNT ), g_pPlayer->GetItemNumForClient( II_SYS_SYS_FEED_01 ) );
						strEdit.AddString( strTemp, D3DCOLOR_XRGB( 50, 50, 205 ) );
						//¼³¸í
						strEdit.AddString( "\n" );
						strTemp.Format( "%s", pItem->szCommand );
						strEdit.AddString( strTemp, D3DCOLOR_XRGB( 178, 0, 255 ) ); 
					}
				}
				break;
#endif //__CSC_VER9_1
			default:
				{
					if( bItemKind3 )	// À§ÂÊ¿¡¼­ Ã³¸®
						break;
				#ifdef __DST_GIFTBOX
					if( pSkill->wType == BUFF_EQUIP )
						break;
				#endif // __DST_GIFTBOX
				#if __VER >= 8 //__Y_FLAG_SKILL_BUFF
					if( pSkill->tmCount > 0 )						
				#endif //__Y_FLAG_SKILL_BUFF
					{
						CTimeSpan ct( (long)(dwOddTime / 1000.0f) );		// ³²Àº½Ã°£À» ÃÊ´ÜÀ§·Î º¯È¯ÇØ¼­ ³Ñ°ÜÁÜ
						
						if( ct.GetDays() != 0 )
						{
							str.Format( "\n%.2d:%.2d:%.2d:%.2d", static_cast<int>(ct.GetDays()), ct.GetHours(), ct.GetMinutes(), ct.GetSeconds() );	//½ÃºÐÃÊ 
						}
						else
						{
							if( ct.GetHours() >= 1 )
								str.Format( "\n%.2d:%.2d:%.2d", ct.GetHours(), ct.GetMinutes(), ct.GetSeconds() );	//½ÃºÐÃÊ 
							else
								str.Format( "\n%.2d:%.2d", ct.GetMinutes(), ct.GetSeconds() );						// ºÐÃÊ
						}
//						RenderOptBuffTime( p2DRender, pInfo->pt, ct, D3DCOLOR_XRGB( 240, 240, 0 ) );
					}
#if __VER >= 11 // __SYS_COLLECTING
					else if( prj.GetItemProp( pSkill->wID )->dwItemKind2 == IK2_BUFF2 )
					{
						time_t	t = (time_t)pSkill->dwLevel - time_null();
						if( t < 0 )
							t	= 0;
						CTimeSpan ts( t );
						if( ts.GetDays() != 0 )
						{
							str.Format( "\n%.2d:%.2d:%.2d:%.2d", static_cast<int>(ts.GetDays()), ts.GetHours(), ts.GetMinutes(), ts.GetSeconds() );
						}
						else
						{
							if( ts.GetHours() >= 1 )
								str.Format( "\n%.2d:%.2d:%.2d", ts.GetHours(), ts.GetMinutes(), ts.GetSeconds() );
							else
								str.Format( "\n%.2d:%.2d", ts.GetMinutes(), ts.GetSeconds() );
						}
					}
#endif	// __SYS_COLLECTING
				}
				break;
		}	// switch

		CString strTemp;
		strTemp.Format( "\n%s", pItem->szCommand );

#if __VER >= 9 // __CSC_VER9_1
		if(pItem->dwID != II_SYS_SYS_SCR_PET_FEED_POCKET && pItem->dwID != II_PET_EGG)
			strEdit.AddString( strTemp );
#else
		strEdit.AddString( strTemp );
#endif //__CSC_VER9_1

#ifdef __JEFF_11_1
		if( pItem->dwID == II_SYS_SYS_SCR_PET_FEED_POCKET02 )
		{
			strEdit.AddString( "\n" );	
			CString str;
			str.Format( "%s %d", prj.GetText( TID_GAME_PET_FEED_COUNT ), g_pPlayer->GetItemNumForClient( II_SYS_SYS_FEED_01 ) );
			strEdit.AddString( str, D3DCOLOR_XRGB( 50, 50, 205 ) );
		}
#endif	// __JEFF_11_1
		g_WndMng.PutDestParam( pItem->dwDestParam[0], pItem->dwDestParam[1], 
			pItem->nAdjParamVal[0], pItem->nAdjParamVal[1], strEdit );
#ifdef __DST_GIFTBOX
		g_WndMng.PutDestParam( pItem->dwDestParam[2], 0, pItem->nAdjParamVal[2], 0, strEdit );
#endif // __DST_GIFTBOX

#if __VER >= 8 //__Y_FLAG_SKILL_BUFF
		if( pSkill->wType == BUFF_SKILL )
		{
			AddSkillProp* pAddSkillProp = prj.GetAddSkillProp( pItem->dwSubDefine, pSkill->dwLevel );

			if( pAddSkillProp )
			{
				g_WndMng.PutDestParam( pAddSkillProp->dwDestParam[0], pAddSkillProp->dwDestParam[1],
					pAddSkillProp->nAdjParamVal[0], pAddSkillProp->nAdjParamVal[1], strEdit );
			}
		}
#endif //__Y_FLAG_SKILL_BUFF		

#ifdef __VTN_TIMELIMIT
		//	mulcom	BEGIN100315	º£Æ®³² ½Ã°£ Á¦ÇÑ
		if( ::GetLanguage() == LANG_VTN )
		{
			if( g_pPlayer->m_nAccountPlayTime > -1 && pItem->dwID == II_VIETNAM_BUFF01 )
			{
				DWORD dwTime = g_tmCurrent - g_pPlayer->m_nAccountPlayTime;
				CTimeSpan ts( dwTime / SEC( 1 ) );
				strTemp.Format( prj.GetText( TID_GAME_PCBANGINFO_TIME ), ts.GetHours(), ts.GetMinutes(), ts.GetSeconds() );	strTemp = '\n' + strTemp;
				if( dwTime > MIN( 300 ) )
					strTemp += "\nExp 0%";
				else if( dwTime <= MIN( 300 ) && dwTime >= MIN( 180 ) )
					strTemp += "\nExp 50%";
				else
					strTemp += "\nExp 100%";
				strEdit.AddString( strTemp, prj.GetTextColor( TID_GAME_PCBANGINFO_TIME ) );
			}
		}
		//	mulcom	END100315	º£Æ®³² ½Ã°£ Á¦ÇÑ
#endif // __VTN_TIMELIMIT

#if __VER >= 9 // __CSC_VER9_1
		if(pItem->dwID != II_SYS_SYS_SCR_PET_FEED_POCKET 
			&& pItem->dwID != II_PET_EGG)
			strEdit.AddString( str );
#else
		strEdit.AddString( str );
#endif //__CSC_VER9_1

		g_toolTip.PutToolTip( wID, strEdit, rectHittest, ptMouse, 1 );	
	}

	++pInfo->nCount;
	if( (pInfo->nCount % m_nLimitBuffCount) == 0 )
	{
		if( pSkill->wType == BUFF_SKILL )
			pInfo->pt.x  = (m_rectWindow.Width() / 2) - 100;
		else
			pInfo->pt.x  = (m_rectWindow.Width() / 2) + 75;

		pInfo->pt.y += GetBuffTimeGap();
	}		
}
#endif	// __BUFF_1107

#if __VER >= 9 // __CSC_VER9_1
void CWndWorld::PutPetTooltipInfo( CItemElem* pItemElem, CEditString* pEdit )
{
	if( pItemElem == NULL || pEdit == NULL )
		return;
	
	CString strTemp;
	pEdit->Empty();
	//Name
//	strTemp.Format( "%s", pItemElem->GetProp()->szName );
	strTemp		= pItemElem->GetName();
	pEdit->AddString( strTemp, D3DCOLOR_XRGB(46, 112, 169), ESSTY_BOLD );
	
	//Level
	int nLevel = PL_EGG;
	if( pItemElem->m_pPet )
	{
		nLevel	= pItemElem->m_pPet->GetLevel();
		
		DWORD dwLevelText;
		switch(nLevel) 
		{
		case PL_EGG:
			dwLevelText = TID_GAME_PETGRADE_E;
			break;
		case PL_D:
			dwLevelText = TID_GAME_PETGRADE_D;
			break;
		case PL_C:
			dwLevelText = TID_GAME_PETGRADE_C;
			break;
		case PL_B:
			dwLevelText = TID_GAME_PETGRADE_B;
			break;
		case PL_A:
			dwLevelText = TID_GAME_PETGRADE_A;
			break;
		case PL_S:
			dwLevelText = TID_GAME_PETGRADE_S;
			break;
		}
		strTemp.Format( "%s : %s", prj.GetText(TID_GAME_CHARACTER_02), prj.GetText(dwLevelText) );
		pEdit->AddString( "\n" );
		pEdit->AddString( strTemp, D3DCOLOR_XRGB(0, 158, 0) );
		
		//Ability value
		if(nLevel != PL_EGG)
		{
			DWORD dwDstParam;
			int nParam;
			DWORD dwTooltip;
			pItemElem->m_pPet->GetAvailDestParam(dwDstParam, nParam);
			
			switch(dwDstParam) 
			{
			case DST_STR:
				dwTooltip = TID_TOOLTIP_STR;
				break;
			case DST_DEX:
				dwTooltip = TID_TOOLTIP_DEX;
				break;
			case DST_INT:
				dwTooltip = TID_TOOLTIP_INT;
				break;
			case DST_STA:
				dwTooltip = TID_TOOLTIP_STA;
				break;
			case DST_ATKPOWER:
				dwTooltip	= TID_TOOLTIP_ATKPOWER_VALUE;
				break;
			case DST_ADJDEF:
				dwTooltip = TID_TOOLTIP_DEFENCE;
				break;
			case DST_HP_MAX:
				dwTooltip = TID_TOOLTIP_DST_HP_MAX;
				break;
			}
			strTemp.Format( "%s : %s +%d", prj.GetText(TID_GAME_ABILITY), prj.GetText(dwTooltip), nParam );
			pEdit->AddString( "\n" );
			pEdit->AddString( strTemp, D3DCOLOR_XRGB(255, 0, 0) );
		}
		//Level History
		int nLevel = pItemElem->m_pPet->GetLevel();
		if(nLevel > PL_EGG)
		{
			pEdit->AddString( "\n" );
			pEdit->AddString( "(", D3DCOLOR_XRGB(0, 200,255) );
			for(int i=PL_D; i<=nLevel; i++)
			{
				BYTE bLevel = pItemElem->m_pPet->GetAvailLevel(i);
				strTemp.Format("Lv%d", bLevel);
				pEdit->AddString( strTemp, D3DCOLOR_XRGB(0, 127,255) );
				if(i != nLevel)
					pEdit->AddString( "/", D3DCOLOR_XRGB(0, 200,255) );
			}
			pEdit->AddString( ")", D3DCOLOR_XRGB(0, 200,255) );
		}
		
		//Description
//		strTemp.Format( "%s", pItemElem->GetProp()->szCommand );
//		pEdit->AddString( "\n" );
//		pEdit->AddString( strTemp, D3DCOLOR_XRGB(178, 0, 255) );
	}
}
#endif //__CSC_VER9_1

#ifdef __BUFF_1107
void CWndWorld::RenderExpBuffIcon( C2DRender *p2DRender, IBuff* pBuff, BUFFICON_INFO* pInfo, CPoint ptMouse, DWORD dwItemID )
#else	// __BUFF_1107
void CWndWorld::RenderExpBuffIcon( C2DRender *p2DRender, SKILLINFLUENCE* pSkill, BUFFICON_INFO* pInfo, CPoint ptMouse, DWORD dwItemID )
#endif	// __BUFF_1107
{
#ifdef __NEW_STACKABLE_AMPS
	int nExpCount = 0;

	DWORD dwItemId[MAX_AMP_STACK_COUNT];
	ZeroMemory( dwItemId, sizeof( dwItemId));

	DWORD dwExpTime[MAX_AMP_STACK_COUNT];
	ZeroMemory( dwExpTime, sizeof( dwExpTime));

	for( MAPBUFF::iterator it = g_pPlayer->m_buffs.m_mapBuffs.begin(); it != g_pPlayer->m_buffs.m_mapBuffs.end(); ++it )
	{
		IBuff* ptr	= it->second;
		ItemProp* pItemProp		= prj.GetItemProp( ptr->GetId() );
		if( !pItemProp )
			continue;
		if( pItemProp->dwItemKind3 == IK3_EXP_RATE )
		{
			dwExpTime[nExpCount] = ptr->GetTotal() - ( g_tmCurrent - ptr->GetInst() );
			dwItemId[nExpCount] = ptr->GetId();
			++nExpCount;
		}
	}

//	int nTexture = 0;
	RECT rectHittest;	
	multimap< DWORD, BUFFSKILL >::value_type* pp = NULL;

	pInfo->pt.x += pInfo->nDelta;

	D3DXCOLOR color =  D3DCOLOR_ARGB( 192, 255, 255, 255 );
	
	for( int j=0 ; j < nExpCount ; ++j )
	{
	//			if( pBuff->GetType() == BUFF_SKILL )
	//			{
		//			if(m_pBuffTexture[nTexture].find(pBuff->GetId()) != m_pBuffTexture[nTexture].end())
		//				pp = &(*(m_pBuffTexture[nTexture].find( pBuff->GetId() )));
		//		}
		//		else
				{
					if(m_pBuffTexture[2].find(dwItemId[j]) != m_pBuffTexture[2].end())
						pp = &(*(m_pBuffTexture[2].find( dwItemId[j] )));
				}
				if(pp == NULL)
					return;
				if( pp->second.m_pTexture == NULL )
					return;

		switch( j )
		{
			case 0:
			{
				p2DRender->RenderTexture2( pInfo->pt, pp->second.m_pTexture, 1, 1, color );
				break;
			}
			case 1:
			{
				p2DRender->RenderTexture2( CPoint( pInfo->pt.x + 5, pInfo->pt.y+30 ), pp->second.m_pTexture, 0.5f, 0.5f, color );
				break;
			}
			case 2:
			{
				p2DRender->RenderTexture2( CPoint( pInfo->pt.x + 22, pInfo->pt.y+30 ), pp->second.m_pTexture, 0.5f, 0.5f, color );
				break;
			}
			case 3:
			{
				p2DRender->RenderTexture2( CPoint( pInfo->pt.x + 5, pInfo->pt.y+47 ), pp->second.m_pTexture, 0.5f, 0.5f, color );
				break;
			}
			case 4:
			{
				p2DRender->RenderTexture2( CPoint( pInfo->pt.x + 22, pInfo->pt.y+47 ), pp->second.m_pTexture, 0.5f, 0.5f, color );
				break;
			}

		}
	}


	SetRect( &rectHittest, pInfo->pt.x, pInfo->pt.y, pInfo->pt.x+32, pInfo->pt.y+32 );
	ClientToScreen( &rectHittest );
	
	CEditString strEdit;
	strEdit.AddString( "Scroll of Amplification" , 0xff0000ff, ESSTY_BOLD );
	strEdit.AddString( '\n' );

	int nExtraEXP = 0;
	for( int i = 0; i < nExpCount; i++ )
	{
		ItemProp* pItemProp		= prj.GetItemProp( dwItemId[i] );
		if( pItemProp )
		{
			nExtraEXP += pItemProp->nEffectValue;
		}
	}

	CString strTemp;
	strEdit.AddString( prj.GetText( TID_GAME_EXPITEM_TOOLTIP ) );
	strTemp.Format( " %d%% ", nExtraEXP );
	strEdit.AddString( strTemp, D3DCOLOR_ARGB( 255, 255, 90, 80 ) );
	strEdit.AddString( prj.GetText( TID_GAME_EXPITEM_TOOLTIP1 ) );

	strEdit.AddString( '\n' );
	strEdit.AddString( prj.GetText( TID_GAME_EXP_COUTMSG0 ));//, 0xff99cc00 );

	for( int i = 0 ; i < nExpCount ; ++i )
	{
		DWORD dwMsg = TID_GAME_EXP_COUTMSG5;
		if( i == 0 )
			dwMsg = TID_GAME_EXP_COUTMSG1;
		else if( i == 1 )
			dwMsg = TID_GAME_EXP_COUTMSG2;
		else if( i == 2 )
			dwMsg = TID_GAME_EXP_COUTMSG3;
		else if( i == 3 )
			dwMsg = TID_GAME_EXP_COUTMSG4;
		
		strEdit.AddString( "\n  " );
		strEdit.AddString( prj.GetText( dwMsg ) );
		
		CString strTime;
		DWORD dwOddTime = dwExpTime[i];		
		CTimeSpan ct( (long)(dwOddTime / 1000.0f) );		// ³²Àº½Ã°£À» ÃÊ´ÜÀ§·Î º¯È¯ÇØ¼­ ³Ñ°ÜÁÜ

		if( ct.GetDays() != 0 )
		{
			strTime.Format( "%.2d:%.2d:%.2d:%.2d", static_cast<int>(ct.GetDays()), ct.GetHours(), ct.GetMinutes(), ct.GetSeconds() );	//½ÃºÐÃÊ 
		}
		else
		{
			if( ct.GetHours() >= 1 )
				strTime.Format( "%.2d:%.2d:%.2d", ct.GetHours(), ct.GetMinutes(), ct.GetSeconds() );	//½ÃºÐÃÊ 
			else
				strTime.Format( "%.2d:%.2d", ct.GetMinutes(), ct.GetSeconds() );						// ºÐÃÊ
		}
		strEdit.AddString( strTime );
	}
	
	g_toolTip.PutToolTip( dwItemID, strEdit, rectHittest, ptMouse, 1 );	
	
	++pInfo->nCount;
	if( (pInfo->nCount % m_nLimitBuffCount) == 0 )
	{
#ifdef __BUFF_1107
		if( pBuff->GetType() == BUFF_SKILL )
#else	// __BUFF_1107
		if( pSkill->wType == BUFF_SKILL )
#endif	// __BUFF_1107
			pInfo->pt.x  = (m_rectWindow.Width() / 2) - 100;
		else
			pInfo->pt.x  = (m_rectWindow.Width() / 2) + 75;

		pInfo->pt.y += GetBuffTimeGap();
	}

#else // __NEW_STACKABLE_AMPS
	// °æÇèÄ¡ Áßº¹ ¾ÆÀÌÅÛ : ·çÇÁ¸¦ µ¹¾Æ¼­ ¸î°³ÀÎÁö È®ÀÎ. ¹öÇÁ¾ÆÀÌÄÜÀº ÇÑ°³, ¼³¸íÀº 3°³¸é 3°³.
	int nExpCount = 0;
	DWORD dwExpTime[3];
	ZeroMemory( dwExpTime, sizeof(dwExpTime) );
	BOOL IsOverlap = TRUE;
	BOOL bSpecial = FALSE;

	if( dwItemID == II_SYS_SYS_SCR_AMPESA || dwItemID == II_SYS_SYS_SCR_AMPESA1 || dwItemID == II_SYS_SYS_SCR_AMPESA2 )
		dwItemID = II_SYS_SYS_SCR_AMPESA;
	else if( dwItemID == II_SYS_SYS_SCR_AMPESB || dwItemID == II_SYS_SYS_SCR_AMPESB1 || dwItemID == II_SYS_SYS_SCR_AMPESB2 )
		dwItemID = II_SYS_SYS_SCR_AMPESB;
	else if( dwItemID == II_SYS_SYS_SCR_AMPESC || dwItemID == II_SYS_SYS_SCR_AMPESC1 || dwItemID == II_SYS_SYS_SCR_AMPESC2 )
		dwItemID = II_SYS_SYS_SCR_AMPESC;
	else if( dwItemID == II_SYS_SYS_SCR_AMPESD || dwItemID == II_SYS_SYS_SCR_AMPESD1 || dwItemID == II_SYS_SYS_SCR_AMPESD2 )
		dwItemID = II_SYS_SYS_SCR_AMPESD;
#ifdef __S_ADD_EXP
	else if( dwItemID == II_SYS_SYS_SCR_AMPESS || dwItemID == II_SYS_SYS_SCR_AMPESS1 || dwItemID == II_SYS_SYS_SCR_AMPESS2 )
	{
		dwItemID = II_SYS_SYS_SCR_AMPESS;	bSpecial = TRUE;
	}
#endif // __S_ADD_EXP
	else if( dwItemID == II_SYS_SYS_SCR_AMPESE)
		IsOverlap = FALSE;

#ifdef __BUFF_1107
	for( MAPBUFF::iterator it = g_pPlayer->m_buffs.m_mapBuffs.begin(); it != g_pPlayer->m_buffs.m_mapBuffs.end(); ++it )
	{
		IBuff* ptr	= it->second;
		if( dwItemID == II_SYS_SYS_SCR_AMPESE ) // Áßº¹µÇÁö ¾Ê´Â ESÁõÆøÀÇ µÎ·ç¸¶¸® defineitem¿¡¼­ Ã³¸® Àß¸øµÇ¾î µû·Î ºÐ±â
		{
			if( ptr->GetId() == dwItemID )
			{
				dwExpTime[0]	= ptr->GetTotal() - ( g_tmCurrent - ptr->GetInst() );
				nExpCount = 1;
				break;
			}
		}
		else
		{
			if( ptr->GetId() == dwItemID || ptr->GetId() == dwItemID + 1 || ptr->GetId() == dwItemID + 2 )	
			{
				if(IsOverlap)
				{
					dwExpTime[nExpCount]	= ptr->GetTotal() - ( g_tmCurrent - ptr->GetInst() );
					++nExpCount;				
				}
				else
				{
					dwExpTime[0]	= ptr->GetTotal() - ( g_tmCurrent - ptr->GetInst() );
					nExpCount	= 1;
					break;
				}
			}
		}
	}
#else	// __BUFF_1107
//{{AFX
	for( int i=0; i<MAX_SKILLINFLUENCE; i++)
	{
		SKILLINFLUENCE* pSkillBuf = g_pPlayer->m_SkillState.Get(i);

		if( dwItemID == II_SYS_SYS_SCR_AMPESE ) // Áßº¹µÇÁö ¾Ê´Â ESÁõÆøÀÇ µÎ·ç¸¶¸® defineitem¿¡¼­ Ã³¸® Àß¸øµÇ¾î µû·Î ºÐ±â
		{
			if( pSkillBuf->wID == dwItemID )
			{
				dwExpTime[0] = pSkillBuf->tmCount - (g_tmCurrent - pSkillBuf->tmTime);
				nExpCount = 1;
				break;
			}
		}
		else
		{
			if( pSkillBuf->wID == dwItemID || pSkillBuf->wID == dwItemID + 1 || pSkillBuf->wID == dwItemID + 2 )	
			{
				if(IsOverlap)
				{
					dwExpTime[nExpCount] = pSkillBuf->tmCount - (g_tmCurrent - pSkillBuf->tmTime);
					++nExpCount;				
				}
				else
				{
					dwExpTime[0] = pSkillBuf->tmCount - (g_tmCurrent - pSkillBuf->tmTime);
					nExpCount = 1;
					break;
				}
			}
		}
	}
//}}AFX
#endif	// __BUFF_1107

	int nTexture;
	RECT rectHittest;	
#if __VER >= 14 // __BUFF_CRASH
	multimap< DWORD, BUFFSKILL >::value_type* pp = NULL;
#else // __BUFF_CRASH
	multimap< DWORD, BUFFSKILL >::value_type* pp;
#endif // __BUFF_CRASH
	
	nTexture = 0;
	pInfo->pt.x += pInfo->nDelta;
	
	ItemProp* pItem = NULL;
#ifdef __BUFF_1107
	if( pBuff->GetType() == BUFF_SKILL )
	{
#if __VER >= 14 // __BUFF_CRASH
		if(m_pBuffTexture[nTexture].find(pBuff->GetId()) != m_pBuffTexture[nTexture].end())
			pp = &(*(m_pBuffTexture[nTexture].find( pBuff->GetId() )));
#else // __BUFF_CRASH
		pp = &(*(m_pBuffTexture[nTexture].find( pBuff->GetId() )));
#endif // __BUFF_CRASH
		pItem = prj.GetSkillProp( pBuff->GetId() );
	}
#else	// __BUFF_1107
	if( pSkill->wType == BUFF_SKILL )
	{
#if __VER >= 14 // __BUFF_CRASH
		if(m_pBuffTexture[nTexture].find(pSkill->wID) != m_pBuffTexture[nTexture].end())
			pp = &(*(m_pBuffTexture[nTexture].find(pSkill->wID)));
#else // __BUFF_CRASH
		pp = &(*(m_pBuffTexture[nTexture].find(pSkill->wID)));
#endif // __BUFF_CRASH
		pItem = prj.GetSkillProp( pSkill->wID );
	}
#endif	// __BUFF_1107
	else
	{
#if __VER >= 14 // __BUFF_CRASH
		if(m_pBuffTexture[2].find(dwItemID) != m_pBuffTexture[2].end())
			pp = &(*(m_pBuffTexture[2].find( dwItemID )));
#else // __BUFF_CRASH
		pp = &(*(m_pBuffTexture[2].find( dwItemID )));
#endif // __BUFF_CRASH
		pItem = prj.GetItemProp( dwItemID );
	}
#if __VER >= 14 // __BUFF_CRASH
	if(pp == NULL)
		return;
#endif // __BUFF_CRASH
	ASSERT( pItem );
	if( pp->second.m_pTexture == NULL )
		return;

	D3DXCOLOR color;

	if( pItem->nEvildoing < 0 )	
		color =  D3DCOLOR_ARGB( 192, 255, 120, 255 );
	else
		color =  D3DCOLOR_ARGB( 192, 255, 255, 255 );

	
	for( int j=0 ; j < nExpCount ; ++j )
	{
		if( j == 0 )
			p2DRender->RenderTexture2( pInfo->pt, pp->second.m_pTexture, 1, 1, color );
		else if( j == 1 )
			p2DRender->RenderTexture2( CPoint( pInfo->pt.x + 5, pInfo->pt.y+30 ), pp->second.m_pTexture, 0.5f, 0.5f, color );
		else 
			p2DRender->RenderTexture2( CPoint( pInfo->pt.x + 22, pInfo->pt.y+30 ), pp->second.m_pTexture, 0.5f, 0.5f, color );
	}

	SetRect( &rectHittest, pInfo->pt.x, pInfo->pt.y, pInfo->pt.x+32, pInfo->pt.y+32 );
	ClientToScreen( &rectHittest );
	
	CEditString strEdit;
	strEdit.AddString( pItem->szName, 0xff0000ff );
	
	float fFactor = 1;
	int nLevel = g_pPlayer->GetLevel();
	switch( nExpCount )
	{
	case 1:
		{
			fFactor *= 1.5f;
		}
		break;
	case 2:
		{
			if( bSpecial || nLevel < 61 )
				fFactor *= 2.0f;
			else
				fFactor *= 1.5f;
		}
		break;
	case 3:
		{
			if( bSpecial || nLevel < 41 )
				fFactor *= 2.5f;
			else if( nLevel < 61 )
				fFactor *= 2.0f;
			else
				fFactor *= 1.5f;
		}
		break;
	}
	
	int nMaxExpCount = 1;
	if( nLevel < 41 )
		nMaxExpCount = 3;
	else if( nLevel < 61 )
		nMaxExpCount = 2;
	
	DWORD dwColor;
	if( nExpCount == 1 )
		dwColor = D3DCOLOR_XRGB( 240, 240, 0 );
	else if( nExpCount == 2 )
		dwColor = D3DCOLOR_XRGB( 0, 240, 0 );
	
	if( nMaxExpCount <= nExpCount )
		dwColor = D3DCOLOR_XRGB( 240, 0, 0 );
	
	CString strTemp;
	//	strTemp.Format( "X %d", nExpCount );
	//	p2DRender->TextOut(  pInfo->pt.x+5, pInfo->pt.y+32, strTemp, dwColor );
	strEdit.AddString( '\n' );
#if __VER >= 11 // __EXPITEM_TOOLTIP_CHANGE
	int nPercent = (int)( (fFactor - 1.0f) * 100.0f );
	strEdit.AddString( prj.GetText( TID_GAME_EXPITEM_TOOLTIP ) );
	strTemp.Format( " %d%% ", nPercent );
	strEdit.AddString( strTemp, D3DCOLOR_ARGB( 255, 255, 90, 80 ) );
	strEdit.AddString( prj.GetText( TID_GAME_EXPITEM_TOOLTIP1 ) );
#else //__EXPITEM_TOOLTIP_CHANGE
	strEdit.AddString( prj.GetText( TID_GAME_EXPTOOLTIP ) );
	strTemp.Format( "%.1f", fFactor );
	strEdit.AddString( strTemp, D3DCOLOR_ARGB( 255, 255, 90, 80 ) );
	strEdit.AddString( prj.GetText( TID_GAME_EXPTOOLTIP1 ) );
#endif //__EXPITEM_TOOLTIP_CHANGE
	strEdit.AddString( '\n' );
	strEdit.AddString( prj.GetText( TID_GAME_EXP_COUTMSG0 ));//, 0xff99cc00 );
#ifdef __BUFF_1107
	for( int i = 0 ; i < nExpCount ; ++i )
#else	// __BUFF_1107
	for( i = 0 ; i < nExpCount ; ++i )
#endif	// __BUFF_1107
	{
		DWORD dwMsg = TID_GAME_EXP_COUTMSG3;
		if( i == 0 )
			dwMsg = TID_GAME_EXP_COUTMSG1;
		else if( i == 1 )
			dwMsg = TID_GAME_EXP_COUTMSG2;
		
		strEdit.AddString( "\n  " );
		strEdit.AddString( prj.GetText( dwMsg ) );
		
		CString strTime;
		DWORD dwOddTime = dwExpTime[i];		
		CTimeSpan ct( (long)(dwOddTime / 1000.0f) );		// ³²Àº½Ã°£À» ÃÊ´ÜÀ§·Î º¯È¯ÇØ¼­ ³Ñ°ÜÁÜ
		if( ct.GetHours() >= 1 )
			strTime.Format( " %.2d:%.2d:%.2d ", ct.GetHours(), ct.GetMinutes(), ct.GetSeconds() );	//½ÃºÐÃÊ 
		else
			strTime.Format( " %.2d:%.2d ", ct.GetMinutes(), ct.GetSeconds() );						// ºÐÃÊ
		strEdit.AddString( strTime );
		//		if( i+1 < nExpCount )
		//			strEdit.AddString( '/', D3DCOLOR_ARGB( 255, 220, 80, 200 ) );
		//		RenderOptBuffTime( p2DRender, pInfo->pt, ct, D3DCOLOR_XRGB( 240, 240, 0 ) );
	}
	
	
	g_toolTip.PutToolTip( dwItemID, strEdit, rectHittest, ptMouse, 1 );	
	
	++pInfo->nCount;
	if( (pInfo->nCount % m_nLimitBuffCount) == 0 )
	{
#ifdef __BUFF_1107
		if( pBuff->GetType() == BUFF_SKILL )
#else	// __BUFF_1107
		if( pSkill->wType == BUFF_SKILL )
#endif	// __BUFF_1107
			pInfo->pt.x  = (m_rectWindow.Width() / 2) - 100;
		else
			pInfo->pt.x  = (m_rectWindow.Width() / 2) + 75;

		pInfo->pt.y += GetBuffTimeGap();
	}
#endif // __NEW_STACKABLE_AMPS
}

//TODO m_rcCheck¸¦ ³ÖÀ» °Í. 
void CWndWorld::RenderSMBuff( C2DRender *p2DRender, BUFFICON_INFO* pInfo, CPoint ptMouse )
{
	RECT rectHittest;
	
	for( int i = 0; i < SM_MAX ; ++i )
	{
		if( g_pPlayer->m_dwSMTime[i] <= 0 )
			continue;
		
		int nResistTexture = 1000;
		if( i == SM_RESIST_ATTACK_LEFT )
			nResistTexture = g_pPlayer->m_nAttackResistLeft - 1;
		else if( i == SM_RESIST_ATTACK_RIGHT )
			nResistTexture = g_pPlayer->m_nAttackResistRight - 1;
		else if( i == SM_RESIST_DEFENSE )
			nResistTexture = g_pPlayer->m_nDefenseResist + 5 - 1;
		
		ItemProp* pItem = prj.GetItemProp( g_AddSMMode.dwSMItemID[i] );
		
		if( pItem != NULL &&
			( m_dwSMItemTexture[i] != NULL || 
			( ( i == SM_RESIST_ATTACK_LEFT || i== SM_RESIST_ATTACK_RIGHT || i == SM_RESIST_DEFENSE ) && m_dwSMResistItemTexture[nResistTexture] != NULL && SAI79::END_PROP > nResistTexture ) 
			) )
		{
			CEditString strEdit;
			CTimeSpan ct( g_pPlayer->m_dwSMTime[i] );
			if( 0 == ct.GetDays() && 0 == ct.GetHours() && ct.GetMinutes() <= 30 || 
				i == SM_STR_DOWN || i == SM_STA_DOWN || i == SM_INT_DOWN || i == SM_DEX_DOWN )
			{
				pInfo->pt.x += (32+5);
				
				if( g_pPlayer->m_dwSMTime[i] < 60 && i != SM_REVIVAL )		// 20ÃÊ ÀÌÇÏ ³²¾ÒÀ¸¸é ±ôºý°Å¸².
				{
					if( i == SM_RESIST_ATTACK_LEFT || i == SM_RESIST_ATTACK_RIGHT || i == SM_RESIST_DEFENSE )
						p2DRender->RenderTexture( pInfo->pt, m_dwSMResistItemTexture[nResistTexture], m_nSMAlpha[i] );
					else
						p2DRender->RenderTexture( pInfo->pt, m_dwSMItemTexture[i], m_nSMAlpha[i] );
					
					if( m_bSMFlsh[i] == TRUE )
					{
						m_nSMAlpha[i]+=6;
						
						if( m_nSMAlpha[i] > 192 )
						{
							m_nSMAlpha[i] = 192;
							m_bSMFlsh[i] = FALSE;
						}
					}
					else
					{
						m_nSMAlpha[i]-=6;
						
						if( m_nSMAlpha[i] < 64 )
						{
							m_nSMAlpha[i] = 64;
							m_bSMFlsh[i] = TRUE;
						}
					}
				}
				else
				{
					if( i == SM_RESIST_ATTACK_LEFT || i == SM_RESIST_ATTACK_RIGHT || i == SM_RESIST_DEFENSE )
						p2DRender->RenderTexture( pInfo->pt, m_dwSMResistItemTexture[nResistTexture], 192 );
					else
						p2DRender->RenderTexture( pInfo->pt, m_dwSMItemTexture[i], 192 );
				}
				
				SetRect( &rectHittest, pInfo->pt.x, pInfo->pt.y, pInfo->pt.x+32, pInfo->pt.y+32 );
				ClientToScreen( &rectHittest );
				if( pItem->dwItemRare == 102 )
					strEdit.AddString( pItem->szName, D3DCOLOR_XRGB( 0, 93, 0 ), ESSTY_BOLD );
				else if( pItem->dwItemRare == 103 )
					strEdit.AddString( pItem->szName, D3DCOLOR_XRGB( 182, 0, 255 ), ESSTY_BOLD );
				else
					strEdit.AddString( pItem->szName, 0xff2fbe6d, ESSTY_BOLD );
				
				CString str;
				if( pItem->dwCircleTime == 1 )
					str.Format( "\n%s", prj.GetText( TID_GAME_COND_USE ) );
				else
				{
					if( ct.GetHours() >= 1 )
						str.Format( "\n%.2d:%.2d:%.2d", ct.GetHours(), ct.GetMinutes(), ct.GetSeconds() );
					else
						str.Format( "\n%.2d:%.2d", ct.GetMinutes(), ct.GetSeconds() );
				}
				strEdit += str;

				//½Ã°£
				g_toolTip.PutToolTip( g_AddSMMode.dwSMItemID[i], strEdit, rectHittest, ptMouse, 1 );
				
				pInfo->nCount++;
				
				if( pItem->dwCircleTime != 1 )
					RenderOptBuffTime( p2DRender, pInfo->pt, ct, D3DCOLOR_XRGB( 240, 240, 0 ) );
				
				if( (pInfo->nCount % m_nLimitBuffCount) == 0 )
				{
					pInfo->pt.x  = (m_rectWindow.Width() / 2) + 75;
					pInfo->pt.y += GetBuffTimeGap();
				}
			}
		}
	}
}

// ½ºÅ³¹öÇÁ´Â ¸ðµÎ ¿ÞÂÊ¿¡, ¾ÆÀÌÅÛ ¹öÇÁ´Â ¿À¸¥ÂÊ¿¡ Ç¥½ÃÇÑ´Ù.
void CWndWorld::RenderBuff(C2DRender *p2DRender)
{
	_PROFILE("CWndWorld::RenderBuff()");

	m_rcCheck.clear();

	if( g_pPlayer == NULL )
		return;
	int i=0, nCount = 0;
	CPoint ptMouse = GetMousePoint();
	ClientToScreen( &ptMouse );
	BUFFICON_INFO left, right;
	
	left.pt = CPoint( (m_rectWindow.Width() / 2) - 100, 10 );
	left.nCount = 0;
	left.nDelta = -(32+5);
	right.pt = CPoint( (m_rectWindow.Width() / 2) + 112, 10 );
	right.nCount = 0;	
	right.nDelta = (32+5);

	BUFFICON_INFO* pInfo;
#ifdef __NEW_STACKABLE_AMPS
	BOOL bHasExpRender = FALSE;
#else // __NEW_STACKABLE_AMPS
	BOOL bExpRander[6];
	ZeroMemory( bExpRander, sizeof( bExpRander ) );
#endif // __NEW_STACKABLE_AMPS

#ifdef __BUFF_1107
	for( MAPBUFF::iterator it = g_pPlayer->m_buffs.m_mapBuffs.begin(); it != g_pPlayer->m_buffs.m_mapBuffs.end(); ++it )
	{
		IBuff* pBuff	= it->second;
		WORD wType	= pBuff->GetType();
		WORD wId	= pBuff->GetId();
#else	// __BUFF_1107
	for( i=0; i<MAX_SKILLINFLUENCE; i++)
	{
		SKILLINFLUENCE* pSkill = g_pPlayer->m_SkillState.Get(i);
		WORD wType	= pSkill->wType;
		WORD wId	= pSkill->wID;
#endif	// __BUFF_1107

		if( wId  )	
		{
			if( wType == BUFF_SKILL )
				pInfo = &left;
			else
				pInfo = &right;

			if( wType == BUFF_ITEM )
			{
				ItemProp* pItemProp		= prj.GetItemProp( wId );
				if( pItemProp && pItemProp->dwItemKind3 == IK3_TICKET )
					continue;
#if __VER >= 13 // __HOUSING
				if( pItemProp && pItemProp->dwItemKind1 == IK1_HOUSING )
					continue;
#endif // __HOUSING
			}
#ifdef __NEW_STACKABLE_AMPS
			if( wType == BUFF_ITEM )
			{
				ItemProp* pItemProp		= prj.GetItemProp( wId );
				if( pItemProp->dwItemKind3 == IK3_EXP_RATE )
				{
					if( bHasExpRender == TRUE )
						continue;
					else
					{
						RenderExpBuffIcon( p2DRender, pBuff, pInfo, ptMouse, wId );
						bHasExpRender = TRUE;
						continue;
					}
				}
			}
#else // __NEW_STACKABLE_AMPS
			int nExpkind = 100;
			if( wId == II_SYS_SYS_SCR_AMPESA || wId == II_SYS_SYS_SCR_AMPESA1 || wId == II_SYS_SYS_SCR_AMPESA2 )
				nExpkind = 0;
			else if( wId == II_SYS_SYS_SCR_AMPESB || wId == II_SYS_SYS_SCR_AMPESB1 || wId == II_SYS_SYS_SCR_AMPESB2 )
				nExpkind = 1;
			else if( wId == II_SYS_SYS_SCR_AMPESC || wId == II_SYS_SYS_SCR_AMPESC1 || wId == II_SYS_SYS_SCR_AMPESC2 )
				nExpkind = 2;
			else if( wId == II_SYS_SYS_SCR_AMPESD || wId == II_SYS_SYS_SCR_AMPESD1 || wId == II_SYS_SYS_SCR_AMPESD2 )
				nExpkind = 3;
			else if( wId == II_SYS_SYS_SCR_AMPESE )
				nExpkind = 4;
			else if( wId == II_SYS_SYS_SCR_AMPESS || wId == II_SYS_SYS_SCR_AMPESS1 || wId == II_SYS_SYS_SCR_AMPESS2 )
				nExpkind = 5;
			
			if( nExpkind != 100 )
			{
				if( bExpRander[nExpkind] == FALSE )
#ifdef __BUFF_1107
					RenderExpBuffIcon( p2DRender, pBuff, pInfo, ptMouse, wId );
#else	// __BUFF_1107
					RenderExpBuffIcon( p2DRender, pSkill, pInfo, ptMouse, wId );
#endif	// __BUFF_1107
				bExpRander[nExpkind] = TRUE;
			}
			else
#endif // __NEW_STACKABLE_AMPS
			{
			#ifdef __BUFF_1107
				if( wType != BUFF_SKILL )
					RenderBuffIcon( p2DRender, pBuff, TRUE, pInfo, ptMouse );
				#else	// __BUFF_1107
				if( wType != BUFF_SKILL )
					RenderBuffIcon( p2DRender, pSkill, TRUE, pInfo, ptMouse );
				#endif	// __BUFF_1107
			}
		}
	}

#if __VER >= 12 // __PARSKILL1001	//12Â÷ ÆÄ½ºÅ³ ¾ÆÀÌÅÛ ¼öÁ¤  world,core,neuz
	BOOL	bNearByLeader = false;
	CMover *pLeader = prj.GetUserByID( g_Party.m_aMember[0].m_uPlayerId );
	if( IsValidObj( (CObj*)pLeader )/* && pLeader->IsNearPC( (CUser*)pAttacker ) && IsOrigin()*/ )
        bNearByLeader = true;


	if( g_Party.m_nModeTime[PARTY_PARSKILL_MODE] || bNearByLeader )
	{
#ifdef __BUFF_1107
		for( MAPBUFF::iterator it2 = m_buffs.m_mapBuffs.begin(); it2 != m_buffs.m_mapBuffs.end(); ++it2 )
		{
			IBuff* ptr2	= it2->second;
			pInfo = &left;
			RenderBuffIcon( p2DRender, ptr2, FALSE, pInfo, ptMouse );		// 
		}
#else	// __BUFF_1107
		for( i=0; i<MAX_SKILLINFLUENCE; i++)
		{
			SKILLINFLUENCE* pSkill = m_partySkillState.Get(i);
			if( pSkill->wID )	
			{
				pInfo = &left;
				RenderBuffIcon( p2DRender, pSkill, FALSE, pInfo, ptMouse );		// 
			}
		}
#endif	// __BUFF_1107
	}
#else	//__PARSKILL1001	//12Â÷ ÆÄ½ºÅ³ ¾ÆÀÌÅÛ ¼öÁ¤  world,core,neuz
	for( i=0; i<MAX_SKILLINFLUENCE; i++)
	{
		pSkill = m_partySkillState.Get(i);
		if( pSkill->wID )	
		{
			pInfo = &left;
			RenderBuffIcon( p2DRender, pSkill, FALSE, pInfo, ptMouse );		// 
		}
	}
#endif //__PARSKILL1001	//12Â÷ ÆÄ½ºÅ³ ¾ÆÀÌÅÛ ¼öÁ¤  world,core,neuz

	// »ó¿ëÈ­ ¾ÆÀÌÅÛ ¹öÇÁ
	RenderSMBuff( p2DRender, &right, ptMouse );

#if __VER >= 12 // __LORD
	RenderEventIcon( p2DRender, &right, ptMouse );
#endif	// __LORD
#ifdef __StayConnected
	renderConExp(p2DRender, &right, ptMouse);
#endif
}

#if __VER >= 12 // __LORD
#define	TTI_LORD_EVENT	123456789
void CWndWorld::RenderEventIcon( C2DRender* p2DRender, BUFFICON_INFO* pInfo, CPoint ptMouse )
{
	RECT rectHittest;
	ILordEvent* pEvent	= CCLord::Instance()->GetEvent();
	for( int i = 0; i < pEvent->GetComponentSize(); i++ )
	{
		CLEComponent* pComponent	= pEvent->GetComponentAt( i );
		pInfo->pt.x	+= ( 32 + 5 );
		p2DRender->RenderTexture( pInfo->pt, pComponent->GetTexture(), 192 );
		SetRect( &rectHittest, pInfo->pt.x, pInfo->pt.y, pInfo->pt.x + 32, pInfo->pt.y + 32 );
		ClientToScreen( &rectHittest );
		// ±ºÁÖ %s´ÔÀÌ °æÇèÄ¡ %3.1f%%, µå·Ó·ü %3.1f%% »ó½Â ÀÌº¥Æ®¸¦ ÁøÇà Áß ÀÔ´Ï´Ù."
		CEditString editString;
		char szTooltip[255]	= { 0,};
		sprintf( szTooltip, prj.GetText( TID_GAME_LORD_EVENT_TOOLTIP ),
			CPlayerDataCenter::GetInstance()->GetPlayerString( pComponent->GetIdPlayer() ),
			pComponent->GetEFactor() * 100, pComponent->GetIFactor() * 100 );
		editString.AddString( szTooltip, D3DCOLOR_XRGB( 0, 93, 0 ), ESSTY_BOLD );
		CString strRest;
		CTimeSpan timeSpan( 0, 0, pComponent->GetTick(), 0 );
		strRest.Format( "\n%d", timeSpan.GetTotalMinutes() );
		editString	+= strRest;
		g_toolTip.PutToolTip( TTI_LORD_EVENT, editString, rectHittest, ptMouse, 1 );
		pInfo->nCount++;
		RenderOptBuffTime( p2DRender, pInfo->pt, timeSpan, D3DCOLOR_XRGB( 240, 240, 0 ) );
		if( ( pInfo->nCount % m_nLimitBuffCount ) == 0 )
		{
			pInfo->pt.x		= ( m_rectWindow.Width() / 2 ) + 75;
			pInfo->pt.y		+= GetBuffTimeGap();
		}
	}
}
#endif	// __LORD


void CWndWorld::RenderCasting(C2DRender *p2DRender)
{
	if( g_pPlayer && g_pPlayer->IsStateMode( STATE_BASEMOTION_MODE ) )
	{
		if( g_pPlayer->m_nReadyTime )
		{
			CItemElem* pItemElem = g_pPlayer->m_Inventory.GetAtId( g_pPlayer->m_dwUseItemId );
			if( pItemElem )
			{
				DWORD dwTime = g_tmCurrent - g_pPlayer->m_nReadyTime;
				// °ÔÀÌÁö Ãâ·Â
				CRect rect;// = GetClientRect();
				int nWidthClient = 200;
				int nWidth;

				nWidth = (int)( nWidthClient * ( (float)dwTime / (float)pItemElem->GetProp()->dwSkillReadyType ) );
				TRACE( "%d / %d : %f\n", pItemElem->GetProp()->dwSkillReadyType, dwTime, ( (float)dwTime / (float)pItemElem->GetProp()->dwSkillReadyType ) );
				int nPos = ( GetClientRect().Width() - nWidthClient ) / 2;
				rect = CRect( nPos, GetClientRect().Height() / 2, nPos + nWidthClient, 0 );
				CRect rectTemp = rect; 
				rectTemp.right = rectTemp.left + nWidth;
				ClientToScreen( rect );
				ClientToScreen( rectTemp );
				m_Theme.MakeGaugeVertex( p2DRender->m_pd3dDevice, &rect, D3DCOLOR_ARGB( 200, 255, 255, 255 ), m_pVBGauge, &m_texGauEmptyNormal );
				m_Theme.RenderGauge( p2DRender->m_pd3dDevice, m_pVBGauge, &m_texGauEmptyNormal );
				m_Theme.MakeGaugeVertex( p2DRender->m_pd3dDevice, &rectTemp, D3DCOLOR_ARGB( 128, 255, 15, 15 ), m_pVBGauge, &m_texGauEmptyNormal );
				m_Theme.RenderGauge( p2DRender->m_pd3dDevice, m_pVBGauge, &m_texGauEmptyNormal );
			}
		}
	}
}


void CWndWorld::RenderMoverBuff( CMover* pMover, C2DRender *p2DRender)
{
	if( pMover == NULL || p2DRender == NULL )
		return;

	int nIconSize = 24;
	
#ifdef __FL_CUSTOM_HP_BAR_V2
	CPoint Lpoint = CPoint((GetClientRect().Width() - 200) / 2 - 20, ((bOnSurface && !pMover->IsPlayer()) ? 63 : 48));
#else // __FL_CUSTOM_HP_BAR_V2
	CPoint Lpoint = CPoint( ( GetClientRect().Width() - 200 ) / 2 - 20, 44 );
#endif // __FL_CUSTOM_HP_BAR_V2
	
	int Count = 0;
	RECT rectHittest;
	CPoint ptMouse = GetMousePoint();
	ClientToScreen( &ptMouse );

	BOOL bExpRander = FALSE;
	
	// ÀÏ¹Ý ½ºÅ³ ¹öÇÁ Ç¥½Ã
#ifdef __BUFF_1107
	for( MAPBUFF::iterator i = pMover->m_buffs.m_mapBuffs.begin(); i != pMover->m_buffs.m_mapBuffs.end(); ++i )
	{
		IBuff* pBuff	= i->second;
		WORD wType	= pBuff->GetType();
		DWORD dwSkillID	= pBuff->GetId();
#else	// __BUFF_1107
	for( int i=0; i<MAX_SKILLINFLUENCE; i++)
	{
		SKILLINFLUENCE* pSkill = pMover->m_SkillState.Get(i);
		if( pSkill->wID == 0 )	continue;
		WORD wType	= pSkill->wType;
		DWORD dwSkillID	= pSkill->wID;
#endif	// __BUFF_1107
		ItemProp* pItem = NULL;
		if( dwSkillID == II_SYS_SYS_SCR_AMPESA || dwSkillID == II_SYS_SYS_SCR_AMPESA1 || dwSkillID == II_SYS_SYS_SCR_AMPESA2 )
			dwSkillID = II_SYS_SYS_SCR_AMPESA;
		else if( dwSkillID == II_SYS_SYS_SCR_AMPESB || dwSkillID == II_SYS_SYS_SCR_AMPESB1 || dwSkillID == II_SYS_SYS_SCR_AMPESB2 )
			dwSkillID = II_SYS_SYS_SCR_AMPESB;
		else if( dwSkillID == II_SYS_SYS_SCR_AMPESC || dwSkillID == II_SYS_SYS_SCR_AMPESC1 || dwSkillID == II_SYS_SYS_SCR_AMPESC2 )
			dwSkillID = II_SYS_SYS_SCR_AMPESC;
		else if( dwSkillID == II_SYS_SYS_SCR_AMPESD || dwSkillID == II_SYS_SYS_SCR_AMPESD1 || dwSkillID == II_SYS_SYS_SCR_AMPESD2 )
			dwSkillID = II_SYS_SYS_SCR_AMPESD;
#ifdef __S_ADD_EXP
		else if( dwSkillID == II_SYS_SYS_SCR_AMPESS || dwSkillID == II_SYS_SYS_SCR_AMPESS1 || dwSkillID == II_SYS_SYS_SCR_AMPESS2 )
			dwSkillID = II_SYS_SYS_SCR_AMPESS;
#endif // __S_ADD_EXP
		
		if( wType == BUFF_SKILL )
			pItem = prj.GetSkillProp( dwSkillID );
		else
			pItem = prj.GetItemProp( dwSkillID );

#if __VER >= 14 // __BUFF_CRASH
		multimap< DWORD, BUFFSKILL >::value_type* pp = NULL;
#else // __BUFF_CRASH
		multimap< DWORD, BUFFSKILL >::value_type* pp;
#endif // __BUFF_CRASH

		if( wType == BUFF_ITEM 
#ifdef __JEFF_11_1
			|| wType == BUFF_ITEM2 
#endif	// __JEFF_11_1
#ifdef __DST_GIFTBOX
			|| wType == BUFF_EQUIP
#endif // __DST_GIFTBOX
			)
#if __VER >= 14 // __BUFF_CRASH
		{
			if(m_pBuffTexture[2].find(dwSkillID) != m_pBuffTexture[2].end())
				pp = &(*(m_pBuffTexture[2].find(dwSkillID)));
		}
#else // __BUFF_CRASH
			pp = &(*(m_pBuffTexture[2].find(dwSkillID)));
#endif // __BUFF_CRASH
#if __VER >= 9	// __PET_0410
		else if( wType == BUFF_PET )
#if __VER >= 14 // __BUFF_CRASH
		{
			if(m_pBuffTexture[2].find(dwSkillID) != m_pBuffTexture[2].end())
				pp = &(*(m_pBuffTexture[2].find(dwSkillID)));
		}
#else // __BUFF_CRASH
			pp = &( *( m_pBuffTexture[2].find( dwSkillID ) ) );
#endif // __BUFF_CRASH
#endif	// __PET_0410
		else if( wType == BUFF_SKILL )
#if __VER >= 14 // __BUFF_CRASH
		{
			if(m_pBuffTexture[0].find(dwSkillID) != m_pBuffTexture[0].end())
				pp = &(*(m_pBuffTexture[0].find(dwSkillID)));
		}
#else // __BUFF_CRASH
			pp = &(*(m_pBuffTexture[0].find(dwSkillID)));
#endif // __BUFF_CRASH
		else
#if __VER >= 14 // __BUFF_CRASH
		{
			if(m_pBuffTexture[1].find(dwSkillID) != m_pBuffTexture[1].end())
				pp = &(*(m_pBuffTexture[1].find(dwSkillID)));
		}
#else // __BUFF_CRASH
			pp = &(*(m_pBuffTexture[1].find(dwSkillID)));
#endif // __BUFF_CRASH
		
		BOOL bCharged = FALSE;
		if( wType == BUFF_ITEM 
#ifdef __JEFF_11_1
			|| wType == BUFF_ITEM2 
#endif	// __JEFF_11_1
#ifdef __DST_GIFTBOX
//			|| wType == BUFF_EQUIP
#endif // __DST_GIFTBOX
			)
		{
			ItemProp* pItemProp = prj.GetItemProp( dwSkillID );
			if( pItemProp )
			{
				if( pItemProp->bCharged )	// »ó¿ëÈ­ ¾ÆÀÌÅÛ ÀÌ¸é ¾È±×·ÁÁÜ
					bCharged = TRUE;
#if __VER >= 13 // __HOUSING
				else if( pItemProp->dwItemKind1 == IK1_HOUSING )	// ÇÏ¿ìÂ¡ ¹öÇÁ´Â ¾È±×¸°´Ù.
					bCharged = TRUE;
#endif // __HOUSING
			}
		}

#if __VER >= 14 // __BUFF_CRASH
		if( pp != NULL && pp->second.m_pTexture != NULL && bCharged == FALSE )
#else // __BUFF_CRASH
		if( pp->second.m_pTexture != NULL && bCharged == FALSE )
#endif // __BUFF_CRASH
		{
#ifdef __BUFF_1107
			DWORD dwOddTime = pBuff->GetTotal() - ( g_tmCurrent - pBuff->GetInst() );
#else	// __BUFF_1107
			DWORD dwOddTime = pSkill->tmCount - (g_tmCurrent - pSkill->tmTime);
#endif	// __BUFF_1107
			if( dwSkillID == II_SYS_SYS_SCR_AMPESA || dwSkillID == II_SYS_SYS_SCR_AMPESA1 || dwSkillID == II_SYS_SYS_SCR_AMPESA2 
				|| dwSkillID == II_SYS_SYS_SCR_AMPESB || dwSkillID == II_SYS_SYS_SCR_AMPESB1 || dwSkillID == II_SYS_SYS_SCR_AMPESB2 
				|| dwSkillID == II_SYS_SYS_SCR_AMPESC || dwSkillID == II_SYS_SYS_SCR_AMPESC1 || dwSkillID == II_SYS_SYS_SCR_AMPESC2 
				|| dwSkillID == II_SYS_SYS_SCR_AMPESD || dwSkillID == II_SYS_SYS_SCR_AMPESD1 || dwSkillID == II_SYS_SYS_SCR_AMPESD2 
#ifdef __S_ADD_EXP
				|| dwSkillID == II_SYS_SYS_SCR_AMPESS || dwSkillID == II_SYS_SYS_SCR_AMPESS1 || dwSkillID == II_SYS_SYS_SCR_AMPESS2 
#endif // __S_ADD_EXP
				|| dwSkillID == II_SYS_SYS_SCR_AMPESE 
				)
				
			{
				if( bExpRander == FALSE )
				{
					Lpoint.x += nIconSize;
					pp->second.m_pTexture->Render( p2DRender, Lpoint, CPoint(nIconSize,nIconSize), 192 );
				}
			}
			else
			{
				Lpoint.x += nIconSize;
		#if __VER >= 8 //__Y_FLAG_SKILL_BUFF
			#ifdef __BUFF_1107
				if( pBuff->GetTotal() > 0 && dwOddTime < 20 * 1000 )		// 20ÃÊ ÀÌÇÏ ³²¾ÒÀ¸¸é ±ôºý°Å¸².					
			#else	// __BUFF_1107
				if( pSkill->tmCount > 0 && dwOddTime < 20 * 1000 )		// 20ÃÊ ÀÌÇÏ ³²¾ÒÀ¸¸é ±ôºý°Å¸².					
			#endif	// __BUFF_1107
		#else //__Y_FLAG_SKILL_BUFF
				if( dwOddTime < 20 * 1000 )		// 20ÃÊ ÀÌÇÏ ³²¾ÒÀ¸¸é ±ôºý°Å¸².
			#endif //__Y_FLAG_SKILL_BUFF
				{
					pp->second.m_pTexture->Render( p2DRender, Lpoint, CPoint(nIconSize,nIconSize), pp->second.m_nAlpha );
					
					if( pp->second.m_bFlsh == TRUE )
					{
						pp->second.m_nAlpha+=6;
						
						if( pp->second.m_nAlpha > 192 )
						{
							pp->second.m_nAlpha = 192;
							pp->second.m_bFlsh = FALSE;
						}
					}
					else
					{
						pp->second.m_nAlpha-=6;
						
						if( pp->second.m_nAlpha < 32 )
						{
							pp->second.m_nAlpha = 32;
							pp->second.m_bFlsh = TRUE;
						}
					}
				}
				else
				{
					pp->second.m_pTexture->Render( p2DRender, Lpoint, CPoint(nIconSize,nIconSize), 192 );
				}				
			}

			BOOL bExpMsg = TRUE;
			if( dwSkillID == II_SYS_SYS_SCR_AMPESA || dwSkillID == II_SYS_SYS_SCR_AMPESA1 || dwSkillID == II_SYS_SYS_SCR_AMPESA2
				|| dwSkillID == II_SYS_SYS_SCR_AMPESB || dwSkillID == II_SYS_SYS_SCR_AMPESB1 || dwSkillID == II_SYS_SYS_SCR_AMPESB2
				|| dwSkillID == II_SYS_SYS_SCR_AMPESC || dwSkillID == II_SYS_SYS_SCR_AMPESC1 || dwSkillID == II_SYS_SYS_SCR_AMPESC2
				|| dwSkillID == II_SYS_SYS_SCR_AMPESD || dwSkillID == II_SYS_SYS_SCR_AMPESD1 || dwSkillID == II_SYS_SYS_SCR_AMPESD2
#ifdef __S_ADD_EXP
				|| dwSkillID == II_SYS_SYS_SCR_AMPESS || dwSkillID == II_SYS_SYS_SCR_AMPESS1 || dwSkillID == II_SYS_SYS_SCR_AMPESS2 
#endif // __S_ADD_EXP
				|| dwSkillID == II_SYS_SYS_SCR_AMPESE 
				)
			{
				if( bExpRander )
					bExpMsg = FALSE;
				bExpRander = TRUE;
			}
			
			if( bExpMsg )
			{
				SetRect( &rectHittest, Lpoint.x, Lpoint.y, Lpoint.x+nIconSize, Lpoint.y+nIconSize );
				ClientToScreen( &rectHittest );
				
				CString str;
				str.Format( "\n%s", pItem->szCommand );	
				
				CEditString strEdit;
				
				if( pItem->dwItemRare == 102 )
					strEdit.AddString( pItem->szName, D3DCOLOR_XRGB( 0, 93, 0 ), ESSTY_BOLD );
				else if( pItem->dwItemRare == 103 )
					strEdit.AddString( pItem->szName, D3DCOLOR_XRGB( 182, 0, 255 ), ESSTY_BOLD );
				else
					strEdit.AddString( pItem->szName, 0xff2fbe6d, ESSTY_BOLD );
				
				strEdit += str;

				BOOL bTime = TRUE;
				if( dwSkillID == II_SYS_SYS_SCR_AMPES || dwSkillID == II_SYS_SYS_SCR_SMELPROT || dwSkillID == II_SYS_SYS_SCR_SMELPROT2 
					|| dwSkillID == II_SYS_SYS_SCR_SMELTING || dwSkillID == II_SYS_SYS_SCR_RETURN || dwSkillID == II_SYS_SYS_SCR_SUPERSMELTING
#if __VER >= 9 // __ULTIMATE
					|| dwSkillID == II_SYS_SYS_SCR_SMELPROT3
#endif // __ULTIMATE
#if __VER >= 11 // __SYS_COLLECTING
					|| dwSkillID == II_SYS_SYS_SCR_SMELPROT4
#endif	// __SYS_COLLECTING
#if __VER >= 14 // __EXT_ATTRIBUTE
					|| dwSkillID == II_SYS_SYS_SCR_SMELTING2
#endif // __EXT_ATTRIBUTE
#ifdef __DST_GIFTBOX
					|| wType == BUFF_EQUIP
#endif // __DST_GIFTBOX
#ifdef __NEW_FORMATS
					|| pItem->dwItemKind2 == IK2_ONCE
#endif
					)
					bTime = FALSE;

		#if __VER >= 8 //__Y_FLAG_SKILL_BUFF
			#ifdef __BUFF_1107
				if( bTime && pBuff->GetTotal() > 0  )					
			#else	// __BUFF_1107
				if( bTime && pSkill->tmCount > 0 )					
			#endif	// __BUFF_1107
		#else //__Y_FLAG_SKILL_BUFF
				if( bTime )					
		#endif //__Y_FLAG_SKILL_BUFF
				{
					CTimeSpan ct( (long)(dwOddTime / 1000.0f) );		// ³²Àº½Ã°£À» ÃÊ´ÜÀ§·Î º¯È¯ÇØ¼­ ³Ñ°ÜÁÜ
					str.Format( "\n%.2d:%.2d", ct.GetMinutes(), ct.GetSeconds() );		// ³²Àº½Ã°£À» ºÐ/ÃÊ ÇüÅÂ·Î Ãâ·Â.
					strEdit += str;
				}
			#if __VER >= 8 //__Y_FLAG_SKILL_BUFF
				else
				{
					g_WndMng.PutDestParam( pItem->dwDestParam[0], pItem->dwDestParam[1],
						pItem->nAdjParamVal[0], pItem->nAdjParamVal[1], strEdit );
				#ifdef __DST_GIFTBOX
					g_WndMng.PutDestParam( pItem->dwDestParam[2], 0,
						pItem->nAdjParamVal[2], 0, strEdit );
				#endif // __DST_GIFTBOX
					
					if( wType == BUFF_SKILL )
					{
#ifdef __BUFF_1107
						AddSkillProp* pAddSkillProp = prj.GetAddSkillProp( pItem->dwSubDefine, pBuff->GetLevel() );
#else	// __BUFF_1107
						AddSkillProp* pAddSkillProp = prj.GetAddSkillProp( pItem->dwSubDefine, pSkill->dwLevel );
#endif	// __BUFF_1107
						
						if( pAddSkillProp )
						{
							g_WndMng.PutDestParam( pAddSkillProp->dwDestParam[0], pAddSkillProp->dwDestParam[1],
								pAddSkillProp->nAdjParamVal[0], pAddSkillProp->nAdjParamVal[1], strEdit );
						}
					}					
				}
			#endif //__Y_FLAG_SKILL_BUFF
				
				if( bTime && pBuff->GetTotal() > 0 )
				{
					if( dwOddTime > pBuff->GetTotal() )
						g_toolTip.CancelToolTip();
					else
						g_toolTip.PutToolTip( dwSkillID, strEdit, rectHittest, ptMouse, 1 );
				}
				else
					g_toolTip.PutToolTip( dwSkillID, strEdit, rectHittest, ptMouse, 1 );
				
				Count++;
				if( (Count % 8) == 0 )
				{
					Lpoint.x = ( GetClientRect().Width() - 200 ) / 2 - 20;
					Lpoint.y += nIconSize;
				}
			}
		}
	}	
}


void CWndWorld::RenderWantedArrow()
{
	CWorld* pWorld = g_WorldMng();
	if( !g_pPlayer || !pWorld ) 
		return; // ÇÃ·¹ÀÌ¾î°¡ ¾øÀ¸¸é ·»´õ ¾ÈÇÑ´Ù

	if( !m_bRenderArrowWanted )
		return;

	if( g_tmCurrent < m_dwRenderArrowTime + MIN(60) )
	{
		D3DXVECTOR3 vSrc = g_pPlayer->GetPos();
		D3DXVECTOR3 vDest = m_v3Dest;

		LPDIRECT3DDEVICE9 pd3dDevice = m_pApp->m_pd3dDevice;

		pd3dDevice->SetRenderState( D3DRS_ALPHABLENDENABLE,   FALSE );
		pd3dDevice->SetRenderState( D3DRS_ALPHATESTENABLE, FALSE );
		pd3dDevice->SetRenderState( D3DRS_CULLMODE,   D3DCULL_NONE );
		
		pd3dDevice->SetTextureStageState( 0, D3DTSS_COLORARG1, D3DTA_TEXTURE);
		pd3dDevice->SetTextureStageState( 0, D3DTSS_COLORARG2, D3DTA_DIFFUSE);
		pd3dDevice->SetTextureStageState( 0, D3DTSS_COLOROP,   D3DTOP_SELECTARG1);
		pd3dDevice->SetTextureStageState( 0, D3DTSS_ALPHAOP,   D3DTOP_DISABLE );
		pd3dDevice->SetTextureStageState( 0, D3DTSS_ALPHAOP,   D3DTOP_SELECTARG1);
		pd3dDevice->SetTextureStageState( 1, D3DTSS_COLOROP,   D3DTOP_DISABLE);
		pd3dDevice->SetTextureStageState( 1, D3DTSS_ALPHAOP,   D3DTOP_DISABLE);

		pd3dDevice->SetRenderState( D3DRS_SRCBLEND, D3DBLEND_SRCALPHA );
		pd3dDevice->SetRenderState( D3DRS_DESTBLEND, D3DBLEND_INVSRCALPHA );

		D3DXMATRIX matWorld;
		D3DXMatrixIdentity( &matWorld );

		// È­»ìÇ¥ÀÇ À§Ä¡, È¸Àü°ªÀ» °áÁ¤ÇÑ´Ù.
		D3DXMatrixLookAtLH( &matWorld, &vDest, &vSrc, &D3DXVECTOR3(0.0f,1.0f,0.0f) );
		D3DXMatrixInverse (&matWorld,NULL,&matWorld);
		matWorld._41 = g_pPlayer->GetPos().x; matWorld._42 = g_pPlayer->GetPos().y + 2.0f; matWorld._43 = g_pPlayer->GetPos().z;

		pd3dDevice->SetRenderState( D3DRS_ZENABLE, TRUE );
		pd3dDevice->SetRenderState( D3DRS_ZWRITEENABLE, TRUE );

		m_meshArrowWanted.SetBlendFactor( 128 );
		m_meshArrowWanted.Render( pd3dDevice, &matWorld );
	}
	else
	{
		m_bRenderArrowWanted = FALSE;
	}
}

void CWndWorld::RenderOptBuffTime(C2DRender *p2DRender, CPoint& point, CTimeSpan &ct, DWORD dwColor )
{
	if(g_Option.m_bVisibleBuffTimeRender)
	{
		CString str;

		if( ct.GetDays() >= 1 )
		{
			str.Format( prj.GetText(TID_PK_LIMIT_DAY), static_cast<int>(ct.GetDays()) );		
			p2DRender->TextOut(  point.x+5, point.y+32, str, dwColor );
		}
		else
		if( ct.GetHours() >= 1 )
		{

			str.Format( prj.GetText(TID_PK_LIMIT_HOUR), ct.GetHours() );				
			p2DRender->TextOut(  point.x+5, point.y+32, str, dwColor );
		}
		else
		if( ct.GetMinutes() >= 1 )
		{
			str.Format( prj.GetText(TID_PK_LIMIT_MINUTE), ct.GetMinutes() );	
			p2DRender->TextOut(  point.x+5, point.y+32, str, dwColor );
		}
		else
		{
			str.Format( prj.GetText(TID_PK_LIMIT_SECOND), ct.GetSeconds() );	
			p2DRender->TextOut(  point.x+3, point.y+32, str, dwColor );
		}
	}		
}

int CWndWorld::GetBuffTimeGap()
{
	if(g_Option.m_bVisibleBuffTimeRender)
		return 40+5;
	else
		return 32+5;
}

void CWndWorld::InviteParty( u_long uidPlayer )
{
	if( g_pPlayer->m_nDuel == 2 )
	{
		DWORD dwText = TID_GAME_PPVP_ADDPARTY;	// ±Ø´Ü µà¾óÁß ÃÊÃ»ºÒ°©´Ï´Ù~
		g_WndMng.PutString( prj.GetText(dwText), NULL, prj.GetTextColor(dwText) );
	}
	else
	{
		if( g_Party.m_aMember[0].m_uPlayerId == 0 || g_Party.IsLeader( g_pPlayer->m_idPlayer ) )
		{
			int nMaxPartyMember = MAX_PTMEMBER_SIZE_SPECIAL;
			CString szMessageBuf;
			szMessageBuf = prj.GetText( TID_GAME_FULLPARTY3 );
			
			if( nMaxPartyMember >= g_Party.m_nSizeofMember + 1 )
			{
				g_DPlay.SendPartyMemberRequest( g_pPlayer, uidPlayer, FALSE );
			}
			else
			{
				g_WndMng.PutString( szMessageBuf, NULL, prj.GetTextColor(TID_GAME_FULLPARTY1) );
			}
		}
		else
		{
			g_WndMng.OpenMessageBox( _T( prj.GetText(TID_DIAG_0007) ) );
		}
	}	
}

void CWndWorld::InviteCompany( OBJID objId )
{
	CGuild* pGuild	= g_pPlayer->GetGuild();
	if( pGuild )
	{
		if( g_GuildCombatMng.m_bRequest && g_GuildCombatMng.m_nState != CGuildCombat::CLOSE_STATE && g_GuildCombatMng.m_nGCState != CGuildCombat::WAR_CLOSE_STATE )
			g_WndMng.OpenMessageBox( prj.GetText(TID_GAME_GUILDCOMBAT_NOT_INVITATION_GUILD) ); //±æµå´ëÀü¿¡ ½ÅÃ»ÇÑ ±æµå´Â ´ëÀüÁß¿¡´Â ±æµå¿ø ÃÊ´ë¸¦ ÇÒ ¼ö ¾ø½À´Ï´Ù.
#if __VER >= 11 // __GUILD_COMBAT_1TO1
		else if( g_GuildCombat1to1Mng.m_nState != CGuildCombat1to1Mng::GC1TO1_CLOSE )
			g_WndMng.OpenMessageBox( prj.GetText(TID_GAME_GUILDCOMBAT1TO1_NOTINVITEGUILD) );
#endif //__GUILD_COMBAT_1TO1
		else
			g_DPlay.SendGuildInvite( objId );
	}
}

CAdvMgr::CAdvMgr()
{
	m_nIndex = 0;
	m_pParentWnd = NULL;
	m_vecButton.clear();
	m_vecButton.reserve(MAX_ADVBUTTON);
}
CAdvMgr::~CAdvMgr()
{
}
void CAdvMgr::Init( CWndBase* pParentWnd )
{
	m_pParentWnd = pParentWnd;
}
void CAdvMgr::RemoveButton()
{
	m_nIndex = 0;
	
	vector<BUTTON_INFO>::iterator i = m_vecButton.begin();
	for( ; i != m_vecButton.end(); ++i )
	{
		BUTTON_INFO* vecButton	= &(*i);
		
		if( vecButton->m_pwndButton )
		{
			vecButton->m_pwndButton->Destroy();
			vecButton->m_pwndButton = NULL;
			m_vecButton.erase( i );
		}
	}	
}
// µµ¿ò¸» ¹öÆ°À» Ãß°¡ÇÑ´Ù.
void CAdvMgr::AddAdvButton( DWORD dwid )
{	
	if( m_pParentWnd == NULL )
		return;

	if( m_vecButton.size() >= MAX_ADVBUTTON )
	{
		Error( "CAdvMgr::AddAdvButton¿¡¼­ MAX_ADVBUTTONº¸´Ù Å­ : %d", m_nIndex );
		return;
	}

	// ±âÁ¸ °°Àº ¹öÆ°±â´ÉÀÇ ¹öÆ°ÀÌ Á¸ÀçÇÏ¸é ±×³É ¸®ÅÏ
	BUTTON_INFO* pButton;
	pButton = FindRunWindowButton( dwid );

	if( pButton )
		return;

	// ¹öÆ°ÀÌ ½ÇÇàÇÒ Ã¢ÀÌ ÀÌ¹Ì ¶ç¿öÁ® ÀÖÀ¸¸é ¹öÆ°Ãß°¡¸¦ ¾ÈÇÑ´Ù.
	if( g_WndMng.GetWndBase(dwid) )
		return;

	int x = 10;
	int y = ((m_nIndex+1)*40);

	y += 90;

	CWndBase* pWndBase = NULL;
	pWndBase = new CWndButton;

	((CWndButton*)pWndBase)->Create("", 0, CRect(x, y, x + 32, y + 32), m_pParentWnd, m_nIndex + 2000);

	if (dwid == APP_CHARACTER3)
		((CWndButton*)pWndBase)->SetTexture(m_pParentWnd->m_pApp->m_pd3dDevice, MakePath(DIR_THEME, "Alert_Character.bmp"), TRUE);
	else if (dwid == APP_SKILL4)
		((CWndButton*)pWndBase)->SetTexture(m_pParentWnd->m_pApp->m_pd3dDevice, MakePath(DIR_THEME, "Alert_SkillTree.bmp"), TRUE);
	else
		((CWndButton*)pWndBase)->SetTexture(m_pParentWnd->m_pApp->m_pd3dDevice, MakePath(DIR_THEME, "Alert_Notice.bmp"), TRUE);

	BUTTON_INFO button;
	button.m_pwndButton  = (CWndButton*)pWndBase;
	button.m_dwRunWindow = dwid;
	m_vecButton.push_back(button);
	m_nIndex++;		

	// ¹öÆ°À» Ãß°¡ÇÑÈÄ ¼ÒÆÃÀ» ÇÑ´Ù...
	SortButton();	
}

// ÇØ´ç¹öÆ°À» ´­·¶À»°æ¿ì ¿¬°áµÈ Ã¢À» È­¸é¿¡ ¶ç¿îÈÄ ¹öÆ°Àº »èÁ¦µÈ´Ù.
BOOL CAdvMgr::RunButton( DWORD dwID )
{
	vector<BUTTON_INFO>::iterator i = m_vecButton.begin();
	for( ; i != m_vecButton.end(); ++i )
	{
		BUTTON_INFO* vecButton	= &(*i);
		
		if( vecButton->m_pwndButton && vecButton->m_pwndButton->m_nIdWnd == dwID )
		{
			vecButton->m_pwndButton->DeleteDeviceObjects();
			vecButton->m_pwndButton->Destroy();
			vecButton->m_pwndButton = NULL;

			g_WndMng.ObjectExecutor( SHORTCUT_APPLET, vecButton->m_dwRunWindow );		
			
			m_vecButton.erase( i );
			
			SortButton();
			return TRUE;
		}
	}

	return FALSE;
}

// ¹öÆ°ÀÇ ½ÇÇàÇÒ Ã¢À» °Ë»öÇÑ´Ù.
BUTTON_INFO* CAdvMgr::FindRunWindowButton( DWORD dwID )
{
	vector<BUTTON_INFO>::iterator i = m_vecButton.begin();
	for( ; i != m_vecButton.end(); ++i )
	{
		BUTTON_INFO* vecButton	= &(*i);
		
		if( vecButton->m_pwndButton  && vecButton->m_dwRunWindow == dwID )
		{
			return vecButton;
		}
	}
	
	return NULL;
}

// ¹öÆ° À§Ä¡¸¦ ¼ÒÆÃÇÑ´Ù...±âÁØÀº È­¸é ¾Æ·¡·Î ºÎÅÍ À§·Î Á¤·Ä
void CAdvMgr::SortButton()
{
	for( int i=0; i<(int)( m_vecButton.size() ); i++ )
	{
		if( m_vecButton[i].m_pwndButton )
		{
			m_vecButton[i].m_pwndButton->Move( 10, ( ((i+1)*40) + 90 ) );
		}
	}	
}

#define PARTSMESH_HEAD( nSex )  ( nSex == SEX_MALE ? _T( "Part_maleHead%02d.o3d" ) : _T( "Part_femaleHead%02d.o3d" ) )

void CWndWorld::InitEyeFlash()
{
#if __VER >= 8 //__Y_EYE_FLASH_8
	CObject3D* pObject3D;
	GMOBJECT*  pGmObj;
	CString str1;
	CString strTexture;

	MATERIAL	*pMtrl;
	D3DMATERIAL9	mMtrl;
	
	TCHAR lpszTemp[64];
	for( int nSex = 0; nSex < 2; nSex++ )
	{
		for( int i=0; i<MAX_HEAD; i++ )
		{
			_stprintf( lpszTemp, PARTSMESH_HEAD( nSex ), i + 1 );
			pObject3D = g_Object3DMng.LoadObject3D( g_Neuz.m_pd3dDevice, lpszTemp );
			pGmObj = pObject3D->GetGMOBJECT();
			str1 = pGmObj->m_MaterialAry[0].strBitMapFileName;
			CMover::m_pTextureEye[nSex][i] = *(pGmObj->m_pMtrlBlkTexture);
			strTexture = str1.Mid( 0, strlen(pGmObj->m_MaterialAry[0].strBitMapFileName) - 4 );	
			strTexture += "_Flash";
			strTexture += str1.Right(4);

			pMtrl = g_TextureMng.AddMaterial( g_Neuz.m_pd3dDevice, &mMtrl, strTexture );
			CMover::m_pTextureEyeFlash[nSex][i] = pMtrl->m_pTexture;
		}
	}
#endif //__Y_EYE_FLASH_8
}

#if __VER >= 15 // __GUILD_HOUSE
void CWndWorld::ShowCCtrlMenu( CCtrl* pCCtrl )
{
	if( !pCCtrl )
	{
		assert( 0 );
		return;
	}

	CtrlProp* pProp = prj.GetCtrlProp( pCCtrl->GetIndex( ) );
	if( !pProp )
		return;

	if( !pProp->IsGuildHousingObj( ) ) //±æµå ÇÏ¿ìÂ¡ °¡±¸ÀÏ°æ¿ì¸¸!		//sun!!
		return;

	//gmpbigsun : ÄÜÆ®·Ñ¿¡ ´ëÇÑ pop-up menu·Î 15Â÷ ±æµåÇÏ¿ì½º°ü·ÃÇØ¼­ Ãß°¡´ï 
	m_wndMenuMover.DeleteAllMenu();
	ReleaseCapture();

	OBJID objId = pCCtrl->GetId();
	GH_Fntr_Info* pInfo = GuildHouse->Find( objId );
	if( !pInfo )
		return;

	int slotIndex = GuildHouse->FindIndex( objId );
	if( slotIndex < 0 )			//ÇØ´ç ¾ÆÀÌµð¸¦ °¡Áø ³à¼®À» ¸øÃ£À½
		return;

	m_wndMenuMover.AppendMenu( slotIndex, MMI_GHOUSE_INFO, GETTEXT(TID_APP_INFOMATION) ); 
	m_wndMenuMover.AppendMenu( slotIndex, MMI_GHOUSE_REINSTALL, GETTEXT(TID_MMI_GHOUSE_REINSTALL) ); 
	m_wndMenuMover.AppendMenu( slotIndex, MMI_GHOUSE_RECALL, GETTEXT(TID_MMI_GHOUSE_RECALL) ); 

	CRect rectBound;
	GetBoundRect( pCCtrl, &rectBound );
	m_wndMenuMover.Move( CPoint( rectBound.right, rectBound.top ) );
	m_wndMenuMover.SetVisible( TRUE );
}

#endif //__GUILD_HOUSE

#if __VER >= 15 // __IMPROVE_SYSTEM_VER15
BOOL CWndWorld::MenuException( CPoint point )
{
	if( m_bViewMap )
		return FALSE;
	if( g_pPlayer == NULL || g_pPlayer->IsDie() )
		return FALSE;
	if( g_pPlayer->m_vtInfo.VendorIsVendor() )
		return FALSE;
#ifdef __S_SERVER_UNIFY
	if( g_WndMng.m_bAllAction == FALSE )
		return FALSE;
#endif // __S_SERVER_UNIFY
	if( g_WndMng.GetWndVendorBase() )
		return FALSE;
	if( g_pPlayer->m_dwMode & DONMOVE_MODE )	// µ·¹«ºê ¸ðµå¸é ¾Ï°Íµµ ¸øÇÔ.
		return FALSE;
#if __VER >= 10 // __LEGEND	//	10Â÷ Àü½Â½Ã½ºÅÛ	Neuz, World, Trans
	if( g_pPlayer->GetAdjParam( DST_CHRSTATE ) & CHS_SETSTONE)
		return FALSE;
#endif	//__LEGEND	//	10Â÷ Àü½Â½Ã½ºÅÛ	Neuz, World, Trans
#ifdef __EVE_MINIGAME
	if( g_WndMng.GetWndBase(APP_MINIGAME_KAWIBAWIBO) )
		return FALSE;
	if( g_WndMng.GetWndBase(APP_MINIGAME_DICE) )
		return FALSE;
#endif
#if __VER >= 13 // __RAINBOW_RACE
	if( g_WndMng.GetWndBase(APP_RR_MINIGAME_KAWIBAWIBO) )
		return FALSE;
	if( g_WndMng.GetWndBase(APP_RR_MINIGAME_DICE) )
		return FALSE;
	if( g_WndMng.GetWndBase(APP_RR_MINIGAME_ARITHMETIC) )
		return FALSE;
	if( g_WndMng.GetWndBase(APP_RR_MINIGAME_STOPWATCH) )
		return FALSE;
	if( g_WndMng.GetWndBase(APP_RR_MINIGAME_TYPING) )
		return FALSE;
	if( g_WndMng.GetWndBase(APP_RR_MINIGAME_CARD) )
		return FALSE;
	if( g_WndMng.GetWndBase(APP_RR_MINIGAME_LADDER) )
		return FALSE;
#endif //__RAINBOW_RACE
#if __VER >= 9 // __CSC_VER9_1
	if( g_WndMng.GetWndBase(APP_SMELT_JEWEL) )
		return FALSE;
#endif //__CSC_VER9_1
	if( GetBuffIconRect( II_SYS_SYS_SCR_RETURN, point ) )	// ±ÍÈ¯ÀÇ µÎ·ç¸¶¸® ¾ÆÀÌÄÜÀ» Å¬¸¯ÇÏ¸é ´õºíÅ¬¸¯±îÁö °Ë»ç
		return FALSE;
	if( GetBuffIconRect( II_SYS_SYS_SCR_PARTYSUMMON, point ) )	// ±ÍÈ¯ÀÇ µÎ·ç¸¶¸® ¾ÆÀÌÄÜÀ» Å¬¸¯ÇÏ¸é ´õºíÅ¬¸¯±îÁö °Ë»ç
		return FALSE;
#if __VER >= 8 //__CSC_VER8_5
#ifdef __PKSERVER_USE_ANGEL
	if(g_eLocal.GetState( EVE_PK ))
	{
		if( GetBuffIconRect(II_SYS_SYS_QUE_ANGEL_RED, point) ||
			GetBuffIconRect(II_SYS_SYS_QUE_ANGEL_GREEN, point) ||
			GetBuffIconRect(II_SYS_SYS_QUE_ANGEL_BLUE, point) ||
			GetBuffIconRect(II_SYS_SYS_QUE_ANGEL_WHITE, point) )
		{
			//Create 100 % Angel Item.
			g_DPlay.SendAngelBuff();
			return FALSE;
		}
	}
#else //__PKSERVER_USE_ANGEL
	if( GetBuffIconRect(II_SYS_SYS_QUE_ANGEL_RED, point) ||
		GetBuffIconRect(II_SYS_SYS_QUE_ANGEL_GREEN, point) ||
		GetBuffIconRect(II_SYS_SYS_QUE_ANGEL_BLUE, point) ||
		GetBuffIconRect(II_SYS_SYS_QUE_ANGEL_WHITE, point) )
	{
		//Create 100 % Angel Item.
		g_DPlay.SendAngelBuff();
		return FALSE;
	}
#endif //__PKSERVER_USE_ANGEL
#endif //__CSC_VER8_5
#if __VER >= 9	// __PET_0410
	if( GetBuffIconRect(II_SYS_SYS_SCR_PET_FEED_POCKET, point) )
		return FALSE;
#endif //__PET_0410
	if( g_WndMng.GetWndBase(APP_WEBBOX) || g_WndMng.GetWndBase(APP_WEBBOX2) )
		return FALSE;
#if __VER >= 13 // __HOUSING
	if(CDeployManager::GetInstance()->IsReady())
	{
		if(CDeployManager::GetInstance()->IsCollide())
		{
			g_WndMng.PutString( prj.GetText( TID_GAME_HOUSING_INSTALL_FAIL01 ), NULL, prj.GetTextColor( TID_GAME_HOUSING_INSTALL_FAIL01 ) );
			return FALSE;
		}
		HOUSINGINFO *phousingInfo;
		phousingInfo = CDeployManager::GetInstance()->EndDeploy();
		g_DPlay.SendHousingReqSetupFurniture( *phousingInfo );
		return FALSE;
	}
#endif // __HOUSING
#if __VER >= 15 // __GUILD_HOUSE
	if( GuildDeploy()->IsReady( ) )
	{
		if( GuildDeploy()->IsCollide( ) )
		{
			g_WndMng.PutString( prj.GetText( TID_GAME_HOUSING_INSTALL_FAIL01 ), NULL, prj.GetTextColor( TID_GAME_HOUSING_INSTALL_FAIL01 ) );
			return FALSE;
		}
		HOUSING_ITEM* pItem = GuildDeploy()->EndDeploy();
		if( GUILDHOUSE_PCKTTYPE_SETUP == GuildHouse->GetMode( ) )
			GuildHouse->Setup( *pItem );
		else if( GUILDHOUSE_PCKTTYPE_RESET == GuildHouse->GetMode( ) )
			GuildHouse->Reset( *pItem );
		return FALSE;
	}
#endif
	return TRUE;
}
#endif // __IMPROVE_SYSTEM_VER15
#ifdef __StayConnected
void CWndWorld::renderConExp(C2DRender* p2DRender, BUFFICON_INFO* pInfo, CPoint ptMouse)
{
	RECT rectHittest;
	pInfo->pt.x += (32 + 5);
	p2DRender->RenderTexture(pInfo->pt, texConExp, 192);
	SetRect(&rectHittest, pInfo->pt.x, pInfo->pt.y, pInfo->pt.x + 32, pInfo->pt.y + 32);
	ClientToScreen(&rectHittest);

	stayConnectedPlayer* snPlayer = stayConnectedPlayer::getInstance();

	//playtime
	const unsigned long onlineTime = g_tmCurrent - snPlayer->getConnectionTime();
	CTimeSpan connectionTimeSpan(0, 0, 0, onlineTime / 1000);

	CEditString editString;
	CString szCon;
	szCon.Format("Community Bonus\n");
	editString.AddString(szCon, 0xFF53a775, ESSTY_BOLD);

	szCon.Format("Playtime: %dh %dm %ds\n", connectionTimeSpan.GetHours(), connectionTimeSpan.GetMinutes(), connectionTimeSpan.GetSeconds());
	editString.AddString(szCon, 0xff000000);

	connectionBonus playTimeBonus = snPlayer->getPlayTimeBonus();
	if (playTimeBonus.fExpBonus != 0.0f)
	{
		szCon.Format("Bonus Exp: %d%%\n", static_cast<int>(playTimeBonus.fExpBonus * 100.f));
		editString.AddString(szCon, 0xFF8d8db1);
	}
	if (playTimeBonus.fPieceBonus != 0.0f)
	{
		szCon.Format("Bonus Drop: %d%%\n", static_cast<int>(playTimeBonus.fPieceBonus * 100.0f));
		editString.AddString(szCon, 0xFF8d8db1);
	}
	if (playTimeBonus.fPenyaBonus != 0.0f)
	{
		szCon.Format("Bonus Penya: %d%%\n", static_cast<int>(playTimeBonus.fPenyaBonus * 100.0f));
		editString.AddString(szCon, 0xFF8d8db1);
	}

	if (playTimeBonus.nextRequired != -1)
	{
		const unsigned long timeTillBonus = ((snPlayer->getConnectionTime() + playTimeBonus.nextRequired) - g_tmCurrent);
		CTimeSpan nextTimeSpan(0, 0, 0, timeTillBonus / 1000);

		if (timeTillBonus < MIN(1))
			szCon.Format("Next Bonus in: %d seconds\n", nextTimeSpan.GetSeconds());
		else
			szCon.Format("Next Bonus in: %dm %ds\n", nextTimeSpan.GetMinutes(), nextTimeSpan.GetSeconds());
		editString.AddString(szCon, 0xff000000);
	}


	playTimeBonus = snPlayer->getOnlineBonus();
	szCon.Format("\nOnline player: %d\n", snPlayer->getOnlineCount());
	editString.AddString(szCon, 0xff000000);
	if (playTimeBonus.fExpBonus != 0.0f)
	{
		szCon.Format("Bonus Exp: %d%%\n", static_cast<int>(playTimeBonus.fExpBonus * 100.f));
		editString.AddString(szCon, 0xFF8d8db1);
	}
	if (playTimeBonus.fPieceBonus != 0.0f)
	{
		szCon.Format("Bonus Drop: %d%%\n", static_cast<int>(playTimeBonus.fPieceBonus * 100.0f));
		editString.AddString(szCon, 0xFF8d8db1);
	}
	if (playTimeBonus.fPenyaBonus != 0.0f)
	{
		szCon.Format("Bonus Penya: %d%%\n", static_cast<int>(playTimeBonus.fPenyaBonus * 100.0f));
		editString.AddString(szCon, 0xFF8d8db1);
	}

	if (playTimeBonus.nextRequired != -1)
	{
		szCon.Format("Next Bonus at: %d", playTimeBonus.nextRequired);
		editString.AddString(szCon, 0xff000000);
	}

	g_toolTip.PutToolTip(93252, editString, rectHittest, ptMouse, 1);
	pInfo->nCount++;
	if ((pInfo->nCount % m_nLimitBuffCount) == 0)
	{
		pInfo->pt.x = (m_rectWindow.Width() / 2) + 75;
		pInfo->pt.y += GetBuffTimeGap();
	}
}
#endif