#include "stdafx.h"
#include "resource.h"
#include "defineText.h"
#include "AppDefine.h"
#include "Webbox.h"
#include "dpmng.h"
#include "WorldMap.h"
#include "msghdr.h"

#ifdef __CSC_VER9_4
#include "OpenLoadWnd.h"
#endif //__CSC_VER9_4

#if __VER >= 15 // __2ND_PASSWORD_SYSTEM
#include "xUtil.h"
#endif // __2ND_PASSWORD_SYSTEM

HANDLE	g_hMutex = NULL;
static char		g_szProtocolVersion[32];			// MSG_VER
static HHOOK	g_hHook;

extern	LPTSTR WEB_ADDRESS_DEFAULT;
extern	LPTSTR WEB_POSTDATA;
#ifdef __LINK_PORTAL
BOOL	g_bBuddyFlag;
#endif //__LINK_PORTAL

#ifdef __BS_CHECKLEAK
#include <crtdbg.h>
#define CRTDBG_MAP_ALLOC

#ifdef _DEBUG
#define new new( _NORMAL_BLOCK, __FILE__, __LINE__ )
#endif
#endif

#ifdef __CERTIFIER_COLLECTING_SYSTEM
#ifdef __CLIENT
void EncryptedValidCertifierIPSetup( void );
#endif // __CLIENT
#endif // __CERTIFIER_COLLECTING_SYSTEM

#ifdef __FTOOL
#include "FTool.h"
extern CFTool g_FTool;
#endif // __FTOOL

/*
//////////////////////////////////////////////////////////////////////////
//	BEGINTEST100111	FFL_DUMP
#include "../__ffl_dump/include/ffl_dump_unexception_filter.h"

#ifdef	_DEBUG
#pragma comment( lib, "../__lib/win32/msvc71/ffl_dumpd.lib" )
#else
#pragma comment( lib, "../__lib/win32/msvc71/ffl_dumpr.lib" )
#endif
//	ENDTEST100111	FFL_DUMP
//////////////////////////////////////////////////////////////////////////
*/
#ifdef __Bugtrap
#include "BT.hpp"
#endif
LPCTSTR GetProtocolVersion()
{
	return g_szProtocolVersion;
}

#ifndef __AIO_BULK_FIX_001
LRESULT CALLBACK LowLevelKeyboardProc (INT nCode, WPARAM wParam, LPARAM lParam)
{
    // By returning a non-zero value from the hook procedure, the
    // message does not get passed to the target window
    KBDLLHOOKSTRUCT *pkbhs = (KBDLLHOOKSTRUCT *) lParam;
    BOOL bControlKeyDown = 0;
	
    switch (nCode)
    {
	case HC_ACTION:
        {
            // Check to see if the CTRL key is pressed
            bControlKeyDown = GetAsyncKeyState (VK_CONTROL) >> ((sizeof(SHORT) * 8) - 1);
            
            // Disable CTRL+ESC
            if (pkbhs->vkCode == VK_ESCAPE && bControlKeyDown)
                return 1;
		#ifndef _DEBUG
			#ifndef __XALTTAB            
			// Disable ALT+TAB
//			if (pkbhs->vkCode == VK_TAB && pkbhs->flags & LLKHF_ALTDOWN)
//				return 1;
			#endif
		#endif	
            // Disable ALT+ESC
            if (pkbhs->vkCode == VK_ESCAPE && pkbhs->flags & LLKHF_ALTDOWN)
                return 1;
			if( pkbhs->vkCode == VK_LWIN || pkbhs->vkCode == VK_RWIN ) // disable windows key
				return 1;
			
            break;
        }
		
	default:
		break;
    }
    return CallNextHookEx (g_hHook, nCode, wParam, lParam);
}
#endif

void InitLanguageFromResource( HINSTANCE hInstance )
{
	char szLang[16], szSubLang[16];

	LoadString(hInstance, IDS_LANG, szLang, 16);	
	LoadString(hInstance, IDS_SUBLANG, szSubLang, 16);	
	::SetLanguageInfo( atoi( szLang ), atoi( szSubLang ) );
#ifdef __LANG_1013
	char szCodePage[16]	= { 0,};
	LoadString( hInstance, IDS_CODEPAGE, szCodePage, 16 );
	g_codePage	= atoi( szCodePage );
#endif	// __LANG_1013
}

void InitGlobalVars( HINSTANCE hInstance )
{
	InitLanguageFromResource( hInstance );
	SetCodePage( ::GetLanguage() );

	char szEnryptPWD[4];
	char szFakeFullmode[4];
//	char szCachePort[16];
	char szSecond[16];
	char szCount[16];
	char szUsing2ndPassword[4];

	LoadString(hInstance, IDS_ENCRYPTPWD, szEnryptPWD, 4);	
	LoadString(hInstance, IDS_FAKEFULLMODE, szFakeFullmode, 4);	
	LoadString(hInstance, IDS_SHOUTLIMIT_SECOND, szSecond, 16);
	LoadString(hInstance, IDS_SHOUTLIMIT_COUNT, szCount, 16);
	LoadString(hInstance, IDS_2ND_PASSWORD, szUsing2ndPassword, 4);

	g_Neuz.m_dwShoutLimitSecond = atoi( szSecond );
	g_Neuz.m_nShoutLimitCount = atoi( szCount );
	g_Neuz.m_uCachePort = atoi(NEUZ_CPORT);
	g_Neuz.m_bFakeFullMode = ( atoi(szFakeFullmode) == 1 );
	g_Neuz.m_bEncryptPWD = ( atoi(szEnryptPWD) == 1 );
#if __VER >= 15 // __2ND_PASSWORD_SYSTEM
	::SetUse2ndPassWord( atoi( szUsing2ndPassword ) == 1 );
#endif // __2ND_PASSWORD_SYSTEM
#ifdef __GPAUTH
	g_Neuz.m_bGPotatoAuth	= ::GetLanguage() == LANG_GER || ::GetLanguage() == LANG_FRE;
	if( g_Neuz.m_bGPotatoAuth )
		g_Neuz.m_bEncryptPWD	= FALSE;
#endif	// __GPAUTH
	if( g_Neuz.m_bFakeFullMode )
		g_Neuz.m_bStartFullscreen = FALSE;	

#if defined(__INTERNALSERVER ) || defined(__TESTSERVER)
	strcpy( g_szProtocolVersion, "20040706" );
#endif

	if( ::GetLanguage() == LANG_KOR )
	{
	#if defined(__TESTSERVER)
		strcpy( g_Neuz.m_lpCertifierAddr, "119.207.77.54" );
	#elif defined(__MAINSERVER)
		strcpy( g_Neuz.m_lpCertifierAddr, "119.207.77.44" );
	#endif
	}

	g_Neuz.m_uCachePort = atoi(NEUZ_CPORT);       // szCachePort
	strcpy(g_szProtocolVersion, NEUZ_MSGVR);      // g_szProtocolVersion
	strcpy(g_Neuz.m_lpCertifierAddr, NEUZ_IPSET); // m_lpCertifierAddr

	InitWebGlobalVar();					// WEB_ADDRESS_DEFAULT, WEB_POSTDATA설정 

	if( ::GetLanguage() == LANG_FRE )
	{
		g_Neuz.Key.chLeft	= 'Q';
		g_Neuz.Key.chUp	= 'Z';
		g_Neuz.Key.chTrace	= 'F';
		g_Neuz.Key.chQuest	= 'L';
		g_Neuz.Key.chWalk	= 'W';
	}
	else
	{
		g_Neuz.Key.chLeft	= 'A';
		g_Neuz.Key.chUp	= 'W';
		g_Neuz.Key.chTrace	= 'Z';
		g_Neuz.Key.chQuest	= 'Q';
		g_Neuz.Key.chWalk	= 'X';
	}
}

#ifndef __AIO_BULK_FIX_001
void DisableTaskSwitching( HINSTANCE hInstance )
{
#ifndef _DEBUG	
	OSVERSIONINFO versionInformation;
	versionInformation.dwOSVersionInfoSize = sizeof(OSVERSIONINFO);
	if( GetVersionEx( &versionInformation ) )
	{
		if( versionInformation.dwPlatformId == VER_PLATFORM_WIN32_NT )		// NT계열이면 키보드를 후킹하고
		{
		} 
		else
		{
			// Disables task switching
			UINT nPreviousState;
			::SystemParametersInfo(SPI_SCREENSAVERRUNNING, 1, &nPreviousState, 0);		// 95, 98, Me면 API를 쓴다.
		}
	}
#endif	
}
void GetIPFromFile( TCHAR* szArg1, TCHAR* szArg2 )
{
#ifdef _DEBUG
	if( strcmpi( szArg1, "secom" ) == 0 )
	{	
		CScanner scanner;
		if( scanner.Load( "ServerIPList.txt" ) )
		{
			CStringArray strArray;
			scanner.GetToken();
			while( scanner.tok != FINISHED )
			{
				strArray.Add( scanner.token );
				scanner.GetToken();
			} 
			CString strIP = strArray.GetAt( atoi( szArg2 ) );
			_tcscpy( g_Neuz.m_lpCertifierAddr, strIP );
		}
	}
#endif
}
#endif

bool ParseCmdLine(const char* lpCmdLine )
{
	TCHAR szArg1[64] = {0, }; 
	TCHAR szArg2[64] = {0, }; 
	TCHAR szArg3[64] = {0, }; 
	TCHAR szArg4[64] = {0, }; 
	TCHAR szArg5[64] = {0, }; 
	_stscanf( lpCmdLine, "%s %s %s %s %s", szArg1, szArg2, szArg3, szArg4, szArg5 );

#ifdef __AIO_BULK_FIX_001
    g_Neuz.m_SecutityDLL = false;
#endif 
#ifndef __MAINSERVER
	g_Neuz.m_bEncryptPWD	= TRUE;
#else
	if( strcmpi( szArg1, NEUZ_BHASH ) )
		return FALSE;

#ifdef __AllowLocalhostSetting
	if (_strcmpi(szArg2, "localhost") == 0) {
		strcpy_s(g_Neuz.m_lpCertifierAddr, "127.0.0.1"); // m_lpCertifierAddr
		SwapSupportServer(BugTrap::Server::Local);
	}
	else if (_strcmpi(szArg2, "testserver") == 0) {
		strcpy_s(g_Neuz.m_lpCertifierAddr, NEUZ_TEST_IPSET); // m_lpCertifierAddr
		SwapSupportServer(BugTrap::Server::Test);
	}
#endif
#endif	// __MAINSERVER

#ifdef __THROUGHPORTAL0810
	char	szPortal[LANG_MAX][3][100]	=
		{
			"localhost",	"",	"",		// LANG_KOR
			"",	"",	"",		// LANG_ENG
			"hangame.co.jp",	"",	"",		// LANG_JAP
			"",	"",	"",		// LANG_CHI
			"flyffonline.ini3.co.th",	"",	"",		// LANG_THA
			"www.omg.com.tw/fff/", "", "",		// LANG_TWN
			"",	"",	"",		// LANG_GER
			"http://www.zoomby.net/",	"",	"",		// LANG_SPA
			"",	"",	"",		// LANG_FRE
			"",	"",	"",		// LANG_HK
			"",	"",	"",		// LANG_POR
			"",	"",	"",		// LANG_VTN
			"", "", "",		// LANG_RUS
		};
	if( lstrlen( szPortal[GetLanguage()][GetSubLanguage()] ) > 0 && lstrcmpi( szArg2, szPortal[GetLanguage()][GetSubLanguage()] ) == 0 )
	{
		g_Neuz.m_bThroughPortal		= TRUE;

		//	mulcom	BEGIN100323	일본 인증관련
#ifdef __JAPAN_AUTH
		if( ::GetLanguage() == LANG_JAP  && lstrcmpi( szArg2, "hangame.co.jp" ) != 0 )
		{
			g_Neuz.m_bEncryptPWD = FALSE;
		}
#endif // __JAPAN_AUTH
		//	mulcom	END100323	일본 인증관련

#ifdef __TWN_LOGIN0816
		g_Neuz.SetAccountInfo( szArg3, szArg4, szArg5 );
#else	// __TWN_LOGIN0816
		g_Neuz.SetAccountInfo( szArg3, szArg4 );
#endif	// __TWN_LOGIN0816

	}
//	if( GetLanguage() == LANG_TWN && !g_Neuz.m_bThroughPortal )
//		return 0;
#else	// __THROUGHPORTAL0810
	if( ::GetLanguage() == LANG_JAP && lstrcmpi( szArg2, "hangame.co.jp" ) == 0 )
	{
		g_Neuz.m_bHanGame = TRUE;
		g_Neuz.SetAccountInfo( szArg3, szArg4 ); // account, password
	}
#endif	// __THROUGHPORTAL0810

#ifndef __AIO_BULK_FIX_001
	GetIPFromFile( szArg1, szArg2 );
#endif

	return TRUE;
}

void EnableFloatException()
{
#ifdef __AIO_BULK_FIX_001
#if	defined(_MSC_VER) && (_MSC_VER >= 1400)
	unsigned int dwCurrent = 0;
	::_controlfp_s(&dwCurrent, 0, 0);
	unsigned int dwNew = dwCurrent & ~(EM_OVERFLOW | EM_UNDERFLOW | EM_ZERODIVIDE | EM_DENORMAL);
	::_controlfp_s(NULL, dwNew, MCW_EM);
#else
	int cw = _controlfp(0, 0);
	cw &= ~(EM_OVERFLOW | EM_UNDERFLOW | EM_ZERODIVIDE | EM_DENORMAL);
	_controlfp(cw, MCW_EM);
#endif
#else
	int cw = _controlfp(0, 0);
	cw &= ~(EM_OVERFLOW | EM_UNDERFLOW | EM_ZERODIVIDE | EM_DENORMAL);
	_controlfp(cw, MCW_EM);
#endif
}

#ifdef __AIO_BULK_FIX_001
#include "VersionHelpers.h"
#endif
BOOL InitApp()
{
	D3DADAPTER_IDENTIFIER9 Identifier;
	if (LPDIRECT3D9 pD3D = Direct3DCreate9(D3D_SDK_VERSION); pD3D != nullptr)
	{
		pD3D->GetAdapterIdentifier(D3DADAPTER_DEFAULT, 0, &Identifier);
#ifndef __AIO_BULK_FIX_001
		if (bGetOsVr && hres == S_OK && versionInfo.dwMajorVersion != 6 && Identifier.VendorId != 4098)
			EnableFloatException();
#else
		if (!IsWindowsVistaOrGreater() && Identifier.VendorId != 4098)
			EnableFloatException();
#endif
		SAFE_RELEASE(pD3D);
	}

#ifdef __AIO_BULK_FIX_001
	g_Neuz.StartSecurityThread();
    g_Neuz.StartGuardThread();
#endif  

	// Set up the highest resolution timer we can manage
	TIMECAPS tc;
	const UINT uPeriod = (TIMERR_NOERROR == timeGetDevCaps(&tc, sizeof(tc))) ? tc.wPeriodMin : 1;  
	timeBeginPeriod( uPeriod ); 

	xSRand( timeGetTime() );	// 속도를 요하는 랜덤은 xRandom()을 쓰도록...
	srand( timeGetTime() );		// c내장 rand를 쓰고 싶다면 random()을 쓰도록...
 
	InitUPS();					// 애니메이션 타이머 초기화

	if( InitializeNetLib() == FALSE )
		return FALSE;

	LPCTSTR szCPU = GetCPUInfo();
	
	g_Neuz.LoadOption(); 	
#ifndef __AIO_BULK_FIX_001
	if( lstrlen( g_Option.m_IPAddress ) > 2 )
		lstrcpy( g_Neuz.m_lpCertifierAddr, g_Option.m_IPAddress );

	TestNetLib( g_Neuz.m_lpCertifierAddr, PN_CERTIFIER );
#endif
#ifdef __AUTO_HELPER_THREAD
	g_Neuz.StartAutoHelperThread();
#endif
//	g_Neuz.BeginLoadThread();	// prj.OpenProject()
	return TRUE;
}

void SkipPatch()
{
	g_hMutex = OpenMutex( MUTEX_ALL_ACCESS, TRUE, "neuz" );
	if( g_hMutex == nullptr)
	{
		g_hMutex = CreateMutex(nullptr, TRUE, "neuz" );
		if( g_hMutex )
			ReleaseMutex( g_hMutex );
	}
}

int APIENTRY WinMain( HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nCmdShow )
{

#ifdef __Bugtrap
	BugTrap::SetupExceptionHandler(std::string("Neuz") + NEUZ_MSGVR, false);
#endif

#ifdef __LINK_PORTAL
	g_bBuddyFlag = TRUE;
#endif //__LINK_PORTAL

#ifdef _DEBUG
	afxTraceEnabled = TRUE;
#endif

#ifdef __BS_CHECKLEAK
	_CrtSetDbgFlag( _CRTDBG_ALLOC_MEM_DF | _CRTDBG_LEAK_CHECK_DF );
#endif 
	
#ifdef __CSC_VER9_4	//Make Openning Load Window
	g_OpLoadWnd.Create(hInstance);
#endif //__CSC_VER9_4

	SkipPatch();
	InitGlobalVars(hInstance);
#ifndef __AIO_BULK_FIX_001
	DisableTaskSwitching( hInstance );	
#endif

	if( ParseCmdLine( lpCmdLine ) == FALSE )
		return 0;

	InitApp();

	if( FAILED( g_Neuz.Create( hInstance ) ) )
		return 0;
	
#ifdef __CSC_VER9_4
	if(g_OpLoadWnd.GetSafeHwnd() != NULL)
		DestroyWindow(g_OpLoadWnd.GetSafeHwnd());	
	
	::ShowWindow(g_Neuz.GetSafeHwnd(), SW_SHOW);
#endif 
	return g_Neuz.Run();
}
