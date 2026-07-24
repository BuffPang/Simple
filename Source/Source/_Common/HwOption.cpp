#include "stdafx.h"
#include <stdio.h>

#ifndef __MINIMIZE_USE_OPTION
	#include "scanner.h"
	#include "lang.h"
#endif

#include "HwOption.h"

#if __VER >= 9 // __CSC_VER9_RESOLUTION
#include "D3D9.h"
#pragma comment	(lib, "d3d9.lib")
#endif //__CSC_VER9_RESOLUTION

#ifdef __FTOOL
#include "Ftool.h"
extern CFTool g_FTool;
#endif // __FTOOL

COption		g_Option;

#if defined(__SYS_AUTO_SHOUT) && defined(__PATCHVER2)
#define MAX_AUTO_SHOUT	8
#endif // __SYS_AUTO_SHOUT

#ifdef __MINIMIZE_USE_OPTION
	// chat style ( copy from \\_Interface\\WndManager.h )
	#define CHATSTY_GENERAL   0x0001
	#define CHATSTY_WHISPER   0x0002
	#define CHATSTY_SHOUT     0x0004
	#define CHATSTY_PARTY     0x0008
	#define CHATSTY_GUILD     0x0010

	#define CHATSTY_HELP          0x0060
	#define CHATSTY_HELP_CLIENT   0x0020
	#define CHATSTY_HELP_CHAT     0x0040
	#define CHATSTY_SYSTEM        0x0180
	#define CHATSTY_SYSTEM_CLIENT 0x0080
	#define CHATSTY_SYSTEM_CHAT   0x0100
	#define CHATSTY_GAME          0x0600
	#define CHATSTY_GAME_CLIENT   0x0200
	#define CHATSTY_GAME_CHAT     0x0400

	#define FINISHED	true
	#define Error		printf
	static const char g_seps[] = " ,\t";

	class CScannerEx
	{
	public:
		CScannerEx();
		~CScannerEx();

		BOOL	Load_FileIO( LPCTSTR szFilename );
		void	GetToken();
		void	GetTokenEx();
		int		GetNumber();
		float	GetFloat();

	public:
		CString	Token;
		bool	tok;

	private:
		char	m_szBuffer[256];
		char*	m_szToken;
		FILE*   m_pFILE;

	};

	CScannerEx::CScannerEx()
	{
		Token.Empty();
		tok = false;
		m_pFILE = NULL;
		m_szToken = NULL;
	}

	CScannerEx::~CScannerEx()
	{
		if( m_pFILE )
			fclose( m_pFILE );
	}

	BOOL CScannerEx::Load_FileIO( LPCTSTR szFilename )
	{
		FILE* fp = fopen( szFilename, "rt" );
		if( fp == NULL )
			return FALSE;
		else
		{
			m_pFILE = fp;
			return TRUE;
		}
	}
	void CScannerEx::GetToken()
	{
		if( fgets( m_szBuffer, sizeof( m_szBuffer ), m_pFILE ) )
		{
			m_szToken = strtok( m_szBuffer, g_seps );
			Token = m_szToken; 
		}
		else
		{
			tok = FINISHED;
			Token = "";
		}
	}

	void CScannerEx::GetTokenEx()
	{
		m_szToken = strtok( NULL, g_seps );
		if( m_szToken[0] == '"' )
		{
			Token = "";
			for( int i=1; m_szToken[i] != '"'; ++i )
				Token += m_szToken[i];
		}
		else
		{
			Token = m_szToken;
		}
	}
	
	int	 CScannerEx::GetNumber()
	{
		m_szToken = strtok( NULL, g_seps );
		if( m_szToken )
			return atoi( m_szToken );
		else
			return 0;
	}

	float CScannerEx::GetFloat()
	{
		m_szToken = strtok( NULL, g_seps );
		if( m_szToken )
			return static_cast< float >( atof( m_szToken ) );
		else
			return 0.0f;
	}
	int GetLanguage()
	{
		return __CURRENT_LANG;	// patchclient의 versioncommon.h에 정의됨 
	}
#else

	#define CScannerEx	CScanner
	#define GetTokenEx	GetToken

#endif





COption::COption()
{
	Init();
}

COption::~COption()
{
}

void COption::Init()
{
	m_nWeatherEffect = true;
	m_nResWidth = 1024;
	m_nResHeight = 768;
	m_bStartFullScreen = false;		
	m_nTextureQuality = 1;
	m_nViewArea = 1;
	m_nObjectDistant = 1;
	m_nObjectDetail = 1;
	m_nShadow = 2;
	m_nWindowAlpha = 255; 
	m_nWindowEffect = 0;
	m_nSlangWord = 0;
	m_nInterface = 1;
	m_bRollEffect = 0;
	m_bTip = 1;
	
	m_bSaveAccount = 0;
	m_szAccount[ 0 ] = 0;
	m_bNotice = true;
	m_bTip = true;
	m_tNoticeTime = 0;
	m_bTrade = TRUE;
	m_bSay = TRUE;
	m_bParty = TRUE;
	m_bShout = TRUE;
	m_bMessengerJoin = TRUE;
	m_bMessenger = TRUE;
	m_bBattleBGM = true;
	m_nToggleScreen = 0;
	m_nSer = m_nMSer = 0;
	m_nBloom = 0;

	m_nMonName = 1;
	m_nToolTipTexture = 0;
	m_nToolTipText = 0;
	
	m_bVoice        = TRUE;
	m_fEffectVolume = 1.0f;
	m_fBGMVolume    = 0.5f;
#ifndef __CS_ON_OFF
	m_bViewMask = TRUE;
#endif

	m_dwChatFilter[0] = CHATSTY_GENERAL | CHATSTY_WHISPER | CHATSTY_SHOUT | CHATSTY_PARTY | CHATSTY_GUILD;
	m_dwChatFilter[1] = CHATSTY_GENERAL | CHATSTY_WHISPER ;
	m_dwChatFilter[2] = CHATSTY_GENERAL | CHATSTY_SHOUT ;
	m_dwChatFilter[3] = CHATSTY_GENERAL | CHATSTY_PARTY ;
	m_dwChatFilter[4] = CHATSTY_GENERAL | CHATSTY_GUILD;
	m_dwChatFilterEtc = CHATSTY_HELP_CHAT | CHATSTY_SYSTEM_CHAT | CHATSTY_GAME_CLIENT; 

#ifdef __YENV
	m_bExitChange = FALSE;
	m_bSpecBump = TRUE;
#endif //__YENV

	m_bDamageRender = 0;	
	m_bVisibleBuffTimeRender = true;
#ifndef __KiaOptions
	m_MouseSpeed = 1;
#endif
	m_bSFXRender = true;	

	m_bCameraLock = true;			// 디폴트로 켜져있게 내가 고쳤슴데이~ -xuzhu-
	m_bAutoAttack = true;
	m_nPlayerName		= 1;		    // 자신 이름 On / Off
	m_nOtherPlayerName	= 1;		    // 다른 플레이어 이름 On / Off
	m_nOverBright = 10;
	m_fGamma = 1.0f;
	m_fContrast = 1.0f;

	m_BuffStatusMode = 0;
	m_bZoomLimit = TRUE;
#ifdef __PetChanges
	m_dwPetfilter = 0;
#endif 
#ifdef __UI_OPT_TASKBARLOCK
	m_bLockTaskbar = FALSE;
#endif
#ifdef __UI_OPT_GUILDINVITEDECLINE
	m_bGuildInviteDecline = false;
#endif
#ifdef __UI_OPT_SKILLTOOLTIP
	m_bDetailedSkills = FALSE;
#endif
#if defined(__SYS_AUTO_SHOUT) && defined(__CLIENT)
	for (size_t i = 0; i < MAX_AUTO_SHOUT; i++)
	{
		m_Shouts[i].Empty();
		m_CheckShouts[i] = false;
	}
#endif

#if defined __SYS_AUTO_POWER_UPS && defined __CLIENT
	ZeroMemory(m_AutoPowerUps, sizeof(DWORD)* MAX_AUTO_POWER_UPS);
	ZeroMemory(m_CheckAutoPowerUps, sizeof(bool)* MAX_AUTO_POWER_UPS);
#endif
}

#if defined(__SYS_AUTO_POWER_UPS) && defined(__CLIENT)
void COption::SaveAutoPowerUps()
{
	FILE* fp = fopen(MakePath(DIR_CLIENT, "AutoPowerUps.ini"), "wt");
	if (fp == nullptr)
		return;

	for (int i = 0; i < MAX_AUTO_POWER_UPS; i++)
	{
		_ftprintf(fp, "%d %d\n", m_AutoPowerUps[i], m_CheckAutoPowerUps[i]);
	}
	fclose(fp);
}

void COption::LoadAutoPowerUps()
{
	CScript s;
	if (!s.Load(MakePath(DIR_CLIENT, "AutoPowerUps.ini")))
		return;

	for (int i = 0; i < MAX_AUTO_POWER_UPS; i++)
	{
		m_AutoPowerUps[i] = s.GetNumber();
		m_CheckAutoPowerUps[i] = s.GetNumber();
	}
}
#endif 

#if defined(__SYS_AUTO_SHOUT) && defined(__CLIENT)
void COption::SaveShout()
{
	FILE* fp = fopen(MakePath(DIR_CLIENT, "AutoShouts.ini"), "wt");
	if (fp == NULL)
		return;

	for (int i = NULL; i < MAX_AUTO_SHOUT; i++)
	{
		_ftprintf(fp, "\"%s\" %d\n", m_Shouts[i], m_CheckShouts[i]);
	}
	fclose(fp);
}
void COption::LoadShout()
{
	CScript s;
	if (!s.Load(MakePath(DIR_CLIENT, "AutoShouts.ini")))
		return;

	for (int i = NULL; i < MAX_AUTO_SHOUT; i++)
	{
		s.GetTokenEx();
		m_Shouts[i] = s.Token;

		m_CheckShouts[i] = s.GetNumber();
	}
}
#endif // __SYS_AUTO_SHOUT


#if __VER >= 9 // __CSC_VER9_RESOLUTION
void COption::CheckResolution()
{
	IDirect3D9* pD3D9 = Direct3DCreate9(D3D_SDK_VERSION);
	constexpr D3DFORMAT allowedAdapterFormat = D3DFMT_X8R8G8B8;
	const UINT numAdapterModes = pD3D9->GetAdapterModeCount( 0, allowedAdapterFormat );
	for (UINT mode = 0; mode < numAdapterModes; mode++)
	{
		D3DDISPLAYMODE displayMode;
		pD3D9->EnumAdapterModes( 0, allowedAdapterFormat, mode, &displayMode );
		if( displayMode.Width == m_nResWidth && displayMode.Height == m_nResHeight )
		{
		}
	}
	if (m_nResHeight < 600 || m_nResWidth < 800)
	{
		m_nResWidth = 800;
		m_nResHeight = 600;
	}

	Default_Resolution_Setting = 13;
	switch (m_nResWidth)
	{
		case 3840: if (g_Option.m_nResHeight == 2160) Default_Resolution_Setting = 0; break;
		case 2560: if (g_Option.m_nResHeight == 1440) Default_Resolution_Setting = 1; break;
		case 1920:
			switch (m_nResHeight)
			{
				case 1080: Default_Resolution_Setting = 2; break;
				case 1440: Default_Resolution_Setting = 4; break;
				case 1200: Default_Resolution_Setting = 10; break;
				default: break;
			}
			break;
		case 1280:
			switch (m_nResHeight)
			{
				case 720: Default_Resolution_Setting = 3; break;
				case 800: Default_Resolution_Setting = 12; break;
				case 920: Default_Resolution_Setting = 7; break;
				default: break;
			}
			break;
		case 1600: if (g_Option.m_nResHeight == 1200) Default_Resolution_Setting = 5; break;
		case 1680: if (g_Option.m_nResHeight == 1050) Default_Resolution_Setting = 11; break;
		case 1440: if (g_Option.m_nResHeight == 1080) Default_Resolution_Setting = 6; break;
		case 1024: if (g_Option.m_nResHeight == 768) Default_Resolution_Setting = 8; break;
		case 800: if (g_Option.m_nResHeight == 600) Default_Resolution_Setting = 9; break;
		default: break;
	}
	switch (m_nResWidth)
	{
		case 800: //800x600
		case 1024:
		case 1280:
		case 1600:
		case 1360:
		case 1400:
		case 1440:
		case 1680:
#ifdef __TASKBAR_1920
		case 1920: 
		case 1900:
			break;
#endif
		default:
			//Error( "We Can't Support this Resolution!! - Width : %d, Height : %d", m_nResWidth, m_nResHeight );
			m_nResWidth = 800;
			m_nResHeight = 600;
			break;
	}
	pD3D9->Release();
}
#endif//__CSC_VER9_RESOLUTION

int COption::Load(LPCTSTR szFileName)
{
#if defined(__SYS_AUTO_SHOUT) && defined (__CLIENT)
	LoadShout();
#endif // __SYS_AUTO_SHOUT

#if defined __SYS_AUTO_POWER_UPS && defined __CLIENT
	LoadAutoPowerUps();
#endif 

	CScannerEx scan;
	if (scan.Load_FileIO(szFileName) == FALSE)
		return 0;

	do {
		scan.GetToken();
		if (scan.Token == _T("resolution"))
		{
			m_nResWidth = scan.GetNumber();
			m_nResHeight = scan.GetNumber();
		}
		else if (scan.Token == _T("fullscreen"))
			m_bStartFullScreen = scan.GetNumber();
		else if (scan.Token == _T("texture"))
			m_nTextureQuality = scan.GetNumber();
		else if (scan.Token == _T("view"))
			m_nViewArea = scan.GetNumber();
		else if (scan.Token == _T("distant"))
			m_nObjectDistant = scan.GetNumber();
		else if (scan.Token == _T("shadow"))
			m_nShadow = scan.GetNumber();
		else if (scan.Token == _T("bloom"))
		{
			m_nBloom = scan.GetNumber();
			m_nBloom = 0;
		}
		else if (scan.Token == _T("detail"))
			m_nObjectDetail = scan.GetNumber();
		else if (scan.Token == _T("WindowAlpha"))
			m_nWindowAlpha = scan.GetNumber();
		else if (scan.Token == _T("SlangWord"))
			m_nSlangWord = scan.GetNumber();
		else if (scan.Token == _T("Interface"))
			m_nInterface = scan.GetNumber();
		else if (scan.Token == _T("RollEffect"))
			m_bRollEffect = scan.GetNumber();
		else if (scan.Token == _T("account"))
		{
			scan.GetTokenEx();
			strcpy(m_szAccount, scan.Token);
		}
		else if (scan.Token == _T("saveAccount"))
			m_bSaveAccount = scan.GetNumber();
		else if (scan.Token == _T("notice"))
			m_bNotice = scan.GetNumber();
		else if (scan.Token == _T("noticeTime"))
			m_tNoticeTime = scan.GetNumber();
		else if (scan.Token == _T("tip"))
			m_bTip = scan.GetNumber();
		else if (scan.Token == _T("Trade"))
			m_bTrade = scan.GetNumber();
		else if (scan.Token == _T("Say"))
			m_bSay = scan.GetNumber();
		else if (scan.Token == _T("Party"))
			m_bParty = scan.GetNumber();
		else if (scan.Token == _T("Shout"))
			m_bShout = scan.GetNumber();
		else if (scan.Token == _T("MessengerJoin"))
			m_bMessengerJoin = scan.GetNumber();
		else if (scan.Token == _T("Messenger"))
			m_bMessenger = scan.GetNumber();
		else if (scan.Token == _T("BattleBGM"))
			m_bBattleBGM = scan.GetNumber();
		else if (scan.Token == _T("Server"))
		{
			m_nSer = scan.GetNumber();
			m_nMSer = scan.GetNumber();
		}
		else if (scan.Token == _T("Sound"))
		{
			m_bVoice = scan.GetNumber();
			m_fEffectVolume = scan.GetFloat();
			m_fBGMVolume = scan.GetFloat();
		}
		else if (scan.Token == _T("ChatFilter0"))
		{
			m_dwChatFilter[0] = scan.GetNumber();
			m_dwChatFilter[0] &= ~(CHATSTY_HELP | CHATSTY_SYSTEM | CHATSTY_GAME);
		}
		else if (scan.Token == _T("ChatFilter1"))
		{
			m_dwChatFilter[1] = scan.GetNumber();
			m_dwChatFilter[1] &= ~(CHATSTY_HELP | CHATSTY_SYSTEM | CHATSTY_GAME);
		}
		else if (scan.Token == _T("ChatFilter2"))
		{
			m_dwChatFilter[2] = scan.GetNumber();
			m_dwChatFilter[2] &= ~(CHATSTY_HELP | CHATSTY_SYSTEM | CHATSTY_GAME);
		}
		else if (scan.Token == _T("ChatFilter3"))
		{
			m_dwChatFilter[3] = scan.GetNumber();
			m_dwChatFilter[3] &= ~(CHATSTY_HELP | CHATSTY_SYSTEM | CHATSTY_GAME);
		}
		else if (scan.Token == _T("ChatFilter4"))
		{
			m_dwChatFilter[4] = scan.GetNumber();
			m_dwChatFilter[4] &= ~(CHATSTY_HELP | CHATSTY_SYSTEM | CHATSTY_GAME);
		}
		else if (scan.Token == _T("ChatFilterEtc"))
		{
			m_dwChatFilterEtc = CHATSTY_HELP_CHAT | CHATSTY_SYSTEM_CHAT | CHATSTY_GAME_CLIENT;
		}
#ifdef __YENV
		else if (scan.Token == _T("SpecBumpEffect"))
			m_bSpecBump = scan.GetNumber();
#endif //__YENV
		else if (scan.Token == _T("DamageRender"))
			m_bDamageRender = scan.GetNumber();
		else if (scan.Token == _T("BuffTimeRender"))
			m_bVisibleBuffTimeRender = scan.GetNumber();
#ifndef __KiaOptions
		else if (scan.Token == _T("MouseSpeed"))
			m_MouseSpeed = scan.GetNumber();
#endif
		else if (scan.Token == _T("SFXRender"))
			m_bSFXRender = scan.GetNumber();
		else if (scan.Token == _T("CameraLock"))
			m_bCameraLock = scan.GetNumber();
		else if (scan.Token == _T("AutoAttack"))
			m_bAutoAttack = scan.GetNumber();
		else if (scan.Token == _T("PRenderName"))
			m_nPlayerName = scan.GetNumber();
		else if (scan.Token == _T("OPRenderName"))
			m_nOtherPlayerName = scan.GetNumber();
		else if (scan.Token == _T("NRenderName"))
			m_nMonName = scan.GetNumber();
		else if (scan.Token == _T("BRIGHT"))
			m_nOverBright = scan.GetNumber();
		else if (scan.Token == _T("GAMMA"))
			m_fGamma = scan.GetFloat();
		else if (scan.Token == _T("CONTRAST"))
			m_fContrast = scan.GetFloat();
		else if (scan.Token == _T("BUFFSTATUSMODE"))
			m_BuffStatusMode = scan.GetNumber();
		else if (scan.Token == _T("ZOOMLIMIT"))
			m_bZoomLimit = scan.GetNumber();
		else if (scan.Token == _T("WEATHEREFFECT"))
			m_nWeatherEffect = scan.GetNumber();
#ifdef __PetChanges
		else if (scan.Token == _T("Petfilter"))
			m_dwPetfilter = scan.GetNumber();
#endif 
#ifdef __DISCORD_RPC
		else if (scan.Token == _T("discShowCharacter"))
			discShowCharacter = scan.GetNumber() != 0;
		else if (scan.Token == _T("discShowLocation"))
			discShowLocation = scan.GetNumber() != 0;
		else if (scan.Token == _T("discShowTime"))
		{
			discShowTime = scan.GetNumber() != 0;
#ifdef __CLIENT
			g_disc.showTimer(discShowTime);
#endif
		}
#endif
#ifdef __KiaOptions
		else if (scan.Token == _T("Multisampling")) // __AntiAliasing
			MultiSampling = scan.GetNumber();
		else if (scan.Token == _T("Anisotropy"))  // __Anisotropy
		{
			Anisotropic = scan.GetNumber();
			if (Anisotropic > 16)
				Anisotropic = 16;
		}
		//else if (scan.Token == _T("TerrainMipLOD"))
		//	eRenderTerrain = scan.GetNumber();
		//else if (scan.Token == _T("ObjMipLOD"))
		//	eRenderDist = scan.GetNumber();

		else if (scan.Token == _T("Camera_AngleScroll"))
			Camera_AngleScroll = scan.GetNumber() != 0;
		else if (scan.Token == _T("Camera_InvertScroll"))
			Camera_InvertScroll = scan.GetNumber() != 0;
		else if (scan.Token == _T("Camera_ZoomSpeed"))
			Camera_ZoomSpeed = scan.GetFloat();
		else if (scan.Token == _T("Camera_RotateSpeed_Mouse"))
			Camera_RotateSpeed_Mouse = scan.GetFloat();
		else if (scan.Token == _T("Camera_RotateSpeed_Keys"))
			Camera_RotateSpeed_Keys = scan.GetFloat();
		else if (scan.Token == _T("Camera_RotateInvert_Mouse"))
			Camera_RotateInvert_Mouse = scan.GetNumber() != 0;
		else if (scan.Token == _T("Camera_RotateInvert_KeysXZ"))
			Camera_RotateInvert_KeysXZ = scan.GetNumber() != 0;
		else if (scan.Token == _T("Camera_RotateInvert_KeysY"))
			Camera_RotateInvert_KeysY = scan.GetNumber() != 0;

		else if (scan.Token == _T("IgnoreNPCBubbles"))
			IgnoreNPCBubbles = scan.GetNumber() != 0;

		else if (scan.Token == _T("FarPlane"))
		{
			FarPlane = scan.GetNumber();
#ifdef __CLIENT
			switch (FarPlane)
			{
				case 0: CWorld::m_fFarPlane = 4096.f; break;
				case 1: CWorld::m_fFarPlane = 2048.f; break;
				default:
				case 2: CWorld::m_fFarPlane = 1024.f; break;
				case 3: CWorld::m_fFarPlane = 512.f; break;
				case 4: CWorld::m_fFarPlane = 256.f; break;
			}
#endif
			if (FarPlane > 4)
				FarPlane = 2;
		}
		else if (scan.Token == _T("Disable_Global_Announce_LevelMax"))
			Disable_Global_Announce_LevelMax = scan.GetNumber() != 0;
		else if (scan.Token == _T("Disable_Global_Announce_Drop"))
			Disable_Global_Announce_Drop = scan.GetNumber() != 0;
		else if (scan.Token == _T("Disable_Global_Announce_UpgradeMax"))
			Disable_Global_Announce_UpgradeMax = scan.GetNumber() != 0;
		else if (scan.Token == _T("Disable_Global_Announce_BossKill"))
			Disable_Global_Announce_BossKill = scan.GetNumber() != 0;
		else if (scan.Token == _T("View_Item_Names"))
			ViewItemNames = scan.GetNumber() != 0;

#ifdef __MonsterHPBars
		else if (scan.Token == _T("ViewMonsterHPBars"))
			bViewerMonsterHPbars = scan.GetNumber() != 0;
#endif
#ifdef __BuffOptions
		else if (scan.Token == _T("BuffSize"))
			buffSize = scan.GetFloat();
		else if (scan.Token == _T("LockBuffs"))
			buffLock = scan.GetNumber() != 0;
		else if (scan.Token == _T("BuffsPerRow"))
			buffCount = scan.GetNumber();
#endif
#endif
#ifdef __DayNight
		else if (scan.Token == _T("DayNight"))
			dayNight = scan.GetNumber() != 0;
#endif
#ifdef __UI_OPT_TASKBARLOCK
		else if (scan.Token == _T("LockTaskbar"))
			m_bLockTaskbar = scan.GetNumber();
#endif
#ifdef __UI_OPT_GUILDINVITEDECLINE
		else if (scan.Token == _T("GuildInviteMode"))
			m_bGuildInviteDecline = scan.GetNumber();
#endif
#ifdef __UI_OPT_SKILLTOOLTIP
		else if (scan.Token == _T("DetailedTooltips"))
			m_bDetailedSkills = scan.GetNumber();
#endif

#ifdef __FTOOL
		else if (scan.Token == _T("FTOOL"))
		{
			for (int j = 0; j < 8; j++) {
				for (int i = 0; i < 9; i++) {
					g_FTool.SetActiv(scan.GetNumber(), i, j);
					g_FTool.SetDelay(scan.GetNumber(), i, j);
				}
			}
		}
#endif

	} while (scan.tok != FINISHED);



#ifdef __KiaOptions
	if (Camera_ZoomSpeed <= 0.0f)
		Camera_ZoomSpeed = 0.5f;
	if (Camera_RotateSpeed_Keys <= 0)
		Camera_RotateSpeed_Keys = 2;
	if (Camera_RotateSpeed_Mouse <= 0.0f)
		Camera_RotateSpeed_Mouse = 0.2f;
#endif
#if __VER >= 9 // __CSC_VER9_RESOLUTION
	CheckResolution();
#endif //__CSC_VER9_RESOLUTION

	m_nInterface				= 1;
	m_bRollEffect				= FALSE;
#ifndef __KiaOptions
	m_MouseSpeed				= 1;
#endif
	m_bVisibleBuffTimeRender	= TRUE;
	m_bShout					= TRUE;
	m_bMessengerJoin   			= TRUE;

	return 1;
}

int	COption::Save( LPCTSTR szFileName )
{
	FILE *fp = fopen( szFileName, _T( "wt" ) );
	if(fp == nullptr) 
		return 0;

	_ftprintf(fp, _T("resolution %d %d\n"), m_nResWidth, m_nResHeight);
	_ftprintf(fp, _T("fullscreen %d\n"), m_bStartFullScreen);
	_ftprintf(fp, _T("texture %d\n"), m_nTextureQuality);
	_ftprintf(fp, _T("view %d\n"), m_nViewArea);
	_ftprintf(fp, _T("detail %d\n"), m_nObjectDetail);
	_ftprintf(fp, _T("distant %d\n"), m_nObjectDistant);
	_ftprintf(fp, _T("shadow %d\n"), m_nShadow);
	_ftprintf(fp, _T("bloom %d\n"), m_nBloom);
	_ftprintf(fp, _T("WindowAlpha %d\n"), m_nWindowAlpha);
	_ftprintf(fp, _T("SlangWord %d\n"), m_nSlangWord);
	_ftprintf(fp, _T("Interface %d\n"), m_nInterface);
	_ftprintf(fp, _T("RollEffect %d\n"), m_bRollEffect);
	_ftprintf(fp, _T("saveAccount %d\n"), m_bSaveAccount);

	if (m_bSaveAccount)
		_ftprintf(fp, _T("account \"%s\"\n"), m_szAccount);
	else
		_ftprintf(fp, _T("account \"%s\"\n"), "");

	_ftprintf(fp, _T("notice %d\n"), m_bNotice);
	_ftprintf(fp, _T("noticeTime %d\n"), m_tNoticeTime);
	_ftprintf(fp, _T("tip %d\n"), m_bTip);
	_ftprintf(fp, _T("Trade %d\n"), m_bTrade);
	_ftprintf(fp, _T("Say %d\n"), m_bSay);
	_ftprintf(fp, _T("Party %d\n"), m_bParty);
	_ftprintf(fp, _T("Shout %d\n"), m_bShout);
	_ftprintf(fp, _T("MessengerJoin %d\n"), m_bMessengerJoin);
	_ftprintf(fp, _T("Messenger %d\n"), m_bMessenger);
#if __VER >= 15 // __IMPROVE_SYSTEM_VER15
	_ftprintf(fp, _T("BattleBGM %d\n"), m_bBattleBGM);
#endif // __IMPROVE_SYSTEM_VER15
	_ftprintf(fp, _T("Server %d %d\n"), m_nSer, m_nMSer);

	_ftprintf(fp, _T("Sound %d %.1f %.1f\n"), m_bVoice, m_fEffectVolume, m_fBGMVolume);
	_ftprintf(fp, _T("ChatFilter0 %d\n"), m_dwChatFilter[0]);
	_ftprintf(fp, _T("ChatFilter1 %d\n"), m_dwChatFilter[1]);
	_ftprintf(fp, _T("ChatFilter2 %d\n"), m_dwChatFilter[2]);
	_ftprintf(fp, _T("ChatFilter3 %d\n"), m_dwChatFilter[3]);
	_ftprintf(fp, _T("ChatFilter4 %d\n"), m_dwChatFilter[4]);
	_ftprintf(fp, _T("ChatFilterEtc %d\n"), m_dwChatFilterEtc);

#ifdef __YENV
	if (m_bExitChange)
		_ftprintf(fp, _T("SpecBumpEffect %d\n"), !m_bSpecBump);
	else
		_ftprintf(fp, _T("SpecBumpEffect %d\n"), m_bSpecBump);
#endif 

	_ftprintf(fp, _T( "DamageRender %d\n" ), m_bDamageRender );
	_ftprintf(fp, _T( "BuffTimeRender %d\n" ), m_bVisibleBuffTimeRender );
#ifndef __KiaOptions
	_ftprintf(fp, _T( "MouseSpeed %d\n" ), m_MouseSpeed );
#endif
	_ftprintf(fp, _T( "SFXRender %d\n" ), m_bSFXRender );
	_ftprintf(fp, _T( "CameraLock %d\n" ), m_bCameraLock );
	_ftprintf(fp, _T( "AutoAttack %d\n" ), m_bAutoAttack );
	_ftprintf(fp, _T( "PRenderName %d\n" ), m_nPlayerName );
	_ftprintf(fp, _T( "OPRenderName %d\n" ), m_nOtherPlayerName );
	_ftprintf(fp, _T( "NRenderName %d\n" ), m_nMonName );


	_ftprintf(fp, _T( "BRIGHT %d\n" ),   m_nOverBright );
	_ftprintf(fp, _T( "GAMMA %f\n" ),    m_fGamma );
	_ftprintf(fp, _T( "CONTRAST %f\n" ), m_fContrast );
	_ftprintf(fp, _T( "BUFFSTATUSMODE %d\n" ), m_BuffStatusMode );
	_ftprintf(fp, _T( "ZOOMLIMIT %d\n" ), m_bZoomLimit );
	_ftprintf(fp, _T( "WEATHEREFFECT %d\n" ), m_nWeatherEffect );
#ifdef __PetChanges
	_ftprintf(fp, _T( "Petfilter %d\n" ), m_dwPetfilter );
#endif
#ifdef __DISCORD_RPC
	_ftprintf(fp, _T("discShowCharacter %d\n"), static_cast<int>(discShowCharacter));
	_ftprintf(fp, _T("discShowLocation %d\n"), static_cast<int>(discShowLocation));
	_ftprintf(fp, _T("discShowTime %d\n"), static_cast<int>(discShowTime));
#endif
#ifdef __KiaOptions
	_ftprintf(fp, _T("Multisampling %d\n"), MultiSampling);
	_ftprintf(fp, _T("Anisotropy %d\n"), Anisotropic);
//	_ftprintf(fp, _T("TerrainMipLOD %d\n"), static_cast<int>(eRenderTerrain));
//	_ftprintf(fp, _T("ObjMipLOD %d\n"), static_cast<int>(eRenderDist));
//	_ftprintf(fp, _T("DeathIndicator %d\n"), static_cast<int>(deathIndication));
//	_ftprintf(fp, _T("dayNight %d\n"), static_cast<int>(dayNight));

	_ftprintf(fp, _T("Camera_InvertScroll %d\n"), static_cast<int>(Camera_InvertScroll));
	_ftprintf(fp, _T("Camera_AngleScroll %d\n"), static_cast<int>(Camera_AngleScroll));
	_ftprintf(fp, _T("Camera_ZoomSpeed %.1f\n"), Camera_ZoomSpeed);

	_ftprintf(fp, _T("Camera_RotateSpeed_Mouse %.1f\n"), Camera_RotateSpeed_Mouse);
	_ftprintf(fp, _T("cameraRotateKeys %.1f\n"), Camera_RotateSpeed_Keys);
	_ftprintf(fp, _T("Camera_RotateInvert_Mouse %d\n"), static_cast<int>(Camera_RotateInvert_Mouse));
	_ftprintf(fp, _T("Camera_RotateInvert_KeysXZ %d\n"), static_cast<int>(Camera_RotateInvert_KeysXZ));
	_ftprintf(fp, _T("Camera_RotateInvert_KeysY %d\n"), static_cast<int>(Camera_RotateInvert_KeysY));
	_ftprintf(fp, _T("HidePet %d\n"), static_cast<int>(holdAltToClickPet));
	_ftprintf(fp, _T("FarPlane %d\n"), FarPlane);
	_ftprintf(fp, _T("IgnoreNPCBubbles %d\n"), static_cast<int>(IgnoreNPCBubbles));
#ifdef __DayNight
	_ftprintf(fp, _T("DayNight %d\n"), static_cast<int>(dayNight));
#endif
	_ftprintf(fp, _T("View_Item_Names %d\n"), static_cast<int>(ViewItemNames));
#ifdef __MonsterHPBars
	_ftprintf(fp, _T("ViewMonsterHPBars %d\n"), static_cast<int>(bViewerMonsterHPbars));
#endif
#ifdef __BuffOptions
	_ftprintf(fp, _T("BuffSize %.2f\n"), buffSize);
	_ftprintf(fp, _T("LockBuffs %d\n"), static_cast<int>(buffLock));
	_ftprintf(fp, _T("BuffsPerRow %d\n"), static_cast<int>(buffCount));
#endif

#endif

#ifdef __UI_OPT_TASKBARLOCK
	fprintf(fp, _T("LockTaskbar %d\n"), m_bLockTaskbar);
#endif
#ifdef __UI_OPT_GUILDINVITEDECLINE
	fprintf(fp, _T("GuildInviteMode %d\n"), m_bGuildInviteDecline);
#endif
#ifdef __UI_OPT_SKILLTOOLTIP
	fprintf(fp, _T("DetailedTooltips %d\n"), m_bDetailedSkills);
#endif
	_ftprintf(fp, _T("Disable_Global_Announce_LevelMax %d\n"), static_cast<int>(Disable_Global_Announce_LevelMax));
	_ftprintf(fp, _T("Disable_Global_Announce_Drop %d\n"), static_cast<int>(Disable_Global_Announce_Drop));
	_ftprintf(fp, _T("Disable_Global_Announce_UpgradeMax %d\n"), static_cast<int>(Disable_Global_Announce_UpgradeMax));
	_ftprintf(fp, _T("Disable_Global_Announce_BossKill %d\n"), static_cast<int>(Disable_Global_Announce_BossKill));
	
#ifdef __FTOOL
	CString str = "";
	for (int j = 0; j < 8; j++) {
		for (int i = 0; i < 9; i++) {
			str.Format("%s	%d	%d", str, g_FTool.GetActiv(i, j), g_FTool.GetDelay(i, j));
		}
	}
	_ftprintf(fp, _T("FTOOL %s\n"), str);
#endif

	fclose(fp);
	return 1;
}





















