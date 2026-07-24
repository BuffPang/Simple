#ifndef __NEUZAPP_H 
#define __NEUZAPP_H

#define WM_LOGOUT ( WM_USER + 10 )


#define CUR_ATTACK       0
#define CUR_BASE         1
#define CUR_CAMERA       2
#define CUR_CONTROL      3
#define CUR_DELAY        4
#define CUR_EDIT         5
#define CUR_GETITEM      6
#define CUR_HELP         7
#define CUR_NO           8
#define CUR_NPC          9
#define CUR_SELECT       10
#define CUR_RESIZE_HORI  11
#define CUR_RESIZE_VERT  12
#define CUR_RESIZE_HV1   13
#define CUR_RESIZE_HV2   14
#define CUR_DOOR	     15
#define CUR_GATE	     16
#define CUR_LEVER        17
#define CUR_HAMMER       18


#ifdef __SECURITY_FIXES
char ce64[30] = "cheatengine-x86_64.exe";
char ce[30] = "cheatengine-i386.exe";
char cheat[30] = "Cheat Engine.exe";
#define CE72 "Cheat Engine 7.2"
#define CE71 "Cheat Engine 7.1"
#define CE7 "Cheat Engine 7.0"
#define CE69 "Cheat Engine 6.9"
#define CE68 "Cheat Engine 6.8"
#define CE67 "Cheat Engine 6.7"
#define CE66 "Cheat Engine 6.6"
#define CE65 "Cheat Engine 6.5"
#define CE64 "Cheat Engine 6.4"
#define CE63 "Cheat Engine 6.3"
#define CE62 "Cheat Engine 6.2"
#define CE61 "Cheat Engine 6.1"
#define CE6 "Cheat Engine 6.0"
#define CE561 "Cheat Engine 5.6.1"
#define	CE56 "Cheat Engine 5.6"
#define	CE55 "Cheat Engine 5.5"
#define CE54 "Cheat Engine 5.4"
#define CE53 "Cheat Engine 5.3"
#define CE52 "Cheat Engine 5.2"
#define CE51 "Cheat Engine 5.1"
#define CE4 "Cheat Engine 4.9"
#define SpeedG "Speed Gear v7.1"
#define MSH "L. Spiro Memory Hacking Software"
#define HACK "Winject.exe"
#define HACK1 "PerX"
#define HACK2 "rPE"
#define HACK3 "Dawn's F(ly)Tool v2"
#define HACK4 "ReShow"
#define HACK5 "FKey"
#define HACK6 "Level und Farmbot NEW"
#define HACK7 "cookie69B0t"
#define HACK8 "FlyffBot"
#define HACK9 "NaviBot_x86"
#define HACK10 "Occultator"
#define HACK11 "LvlBotLauncher"
#define HACK12 "Insanity FlyFF Teleport"
#define HACK13 "HackNeuz"
#define HACK14 "Aether"
#define HACK15 "Awake Bott100_GER"
#define HACK16 "speedy Awakes 2 (32Bits)"
#define HACK17 "speedy Awakes 2 (64Bits)"
#define HACK18 "awakening-ext"
#define ANTIXENOX "decrypter"
#define ANTIXENOX2 "FlyffResourceManager"
#define HACK19 "Upgrade bot by Maffiagang 32-Bit"
#define HACK20 "Upgrade bot by Maffiagang 64-Bit"
#define HACK21 "InsanityFlyff-Superjump"
#endif // __SECURITY_FIXES

#ifdef __SECURITY_FIXES
BOOL KillProcess(char* szProcessToKill);
void CheatEngine();
#endif // __SECURITY_FIXES

struct LOGIN_STEP_INFO
{
	LPCTSTR		pszAccount;			// account
	LPCTSTR		pszPassword;		// password
	DWORD		dwID;				// pServerDesc->dwID 서버번호 
	int			nCount;				// 
};

#include "NeuzEnemy.h"

#ifdef __fixes
#include <atomic>
#endif

#ifdef __SECURITY_FIXES
struct FindWindowData
{
	FindWindowData(TCHAR const* windowTitle)
		: WindowTitle(windowTitle)
		, ResultHandle(0)
	{}

	std::basic_string<TCHAR> WindowTitle;
	HWND ResultHandle;
};
#endif  

class CNeuzApp : public CD3DApplication 
{
public:
	CNeuzApp();
private:
	bool				m_bLocalMode = false;
public:

#ifdef __GAMMARESET_FIX
	bool grabbedDefaultGamma = false;
	unsigned short deframp[3 * 256];
#endif

public:
	DWORD					m_dwTimeOutDis;
	int						m_nTexAlpha;
	BOOL					m_bTexLoad;
	BOOL					m_bTexLoadAlpha;
	CTexture				m_TexLoading;
	BOOL					m_bActiveNeuz;
	CNeuzEnemy				m_NeuzEnemy;
	DWORD					m_dwTimeReSkillPoint;
	BOOL					m_bQuit;
	CTimer					m_timerQuit;//.Set( SEC( 1 ) );	
	bool					m_showOtherPlayers = true;

#ifdef __SECURITY_FIXES 
	CWinThread* m_threadSecurity;
	static    UINT            _SecurityThreadFunc(LPVOID param);
	bool                    isRunning(string pName);

	bool					checkProcesses();
	CWinThread* m_threadSecurity2;
	static    UINT            _SecurityThread2Func(LPVOID param);
	void                    StartSecurityThread();
#endif

	CTexturePack			m_texQuestEmoticon;
	CTexture				m_texChar;
	C2DRender				m_2DRender;
	HCURSOR					m_ahCursor[ 20 ];
	TCHAR					m_szCaptureFileName[ 64 ];
	BOOL					m_bCapture;
	int						m_nCaptureCnt;
	CTimer					m_timerConnect;
	DWORD					m_dwTempMessage;
	BOOL					m_bLButtonDown;
	BOOL					m_bRButtonDown;
	CBackCamera				m_camera;
	BOOL					m_bFrameSkip;			// 프레임 스키핑 플래그
	CTexture				m_TextureGauge[5];
	CTexture				m_TextureTurboGauge[2];
	CTexture				m_TextureCastingGauge[2];
	CTexturePack			m_TexturePackPVP;
	int						m_nPVPCount;
	DWORD					m_dwPVPTime;
	CStringArray			m_strArray;
	TCHAR					m_lpCertifierAddr[64];				// 서버 IP Address
	TCHAR					m_lpCacheAddr[16];
	u_short					m_uCachePort;						// 15400, 5400
	LOGIN_STEP_INFO			m_loginSI;
	TCHAR					m_szAccount[MAX_ACCOUNT];			// account
	TCHAR					m_szPassword[MAX_PASSWORD];			// password

#ifdef __SECURITY_FIXES
	CWinThread* m_threadGuard;
	static    UINT            _GuardThreadFunc(LPVOID param);
	CWinThread* m_threadGuard2;
	static    UINT            _GuardThread2Func(LPVOID param);
	CWinThread* m_threadGuard3;
	static    UINT            _GuardThread3Func(LPVOID param);
	void                    StartGuardThread();
	static    BOOL                     BlockAPI(HANDLE hProcess, CHAR* libName, CHAR* apiName);
	BOOL                m_SecutityDLL;
	static BOOL CALLBACK FindWindowImpl(HWND hWnd, LPARAM lParam);
	static  HWND FindWindowStart(TCHAR const* windowTitle);
#endif  
#ifdef __GPAUTH_01
	BOOL	m_bGPotatoAuth;
	TCHAR	m_szGPotatoNo[10];
#ifdef __GPAUTH_02
	TCHAR	m_szCheck[255];
#endif	// __GPAUTH_02
#endif	// __GPAUTH_01
	DWORD					m_dwSys;
	DWORD					m_dwAuthKey;
	CMover*					m_apPlayer[MAX_CHARACTER_LIST];
	DWORD					m_adwWorldID[MAX_CHARACTER_LIST];
	int						m_nCharacterBlock[MAX_CHARACTER_LIST];
#ifdef __RT_1025
	CRTMessenger	m_aRTMessenger[MAX_CHARACTER_LIST];
#else	// __RT_1025
	CMessenger				m_Messenger[MAX_CHARACTER_LIST];
#endif	// __RT_1025
#ifdef __THROUGHPORTAL0810
	BOOL	m_bThroughPortal;
#else	// __THROUGHPORTAL0810
	BOOL					m_bHanGame;
#endif	// __THROUGHPORTAL0810
#ifdef __TWN_LOGIN0816
	TCHAR	m_szSessionPwd[MAX_SESSION_PWD];
#endif	// __TWN_LOGIN0816
	BOOL					m_bEncryptPWD;
	u_long					m_idPlayer;
	int						m_nTagCount;
	BOOL					m_bCheckTag;
	char					m_strTagName[ 20 ][ 65 ];
	DWORD					m_dwtegDate[ 20 ];
	char					m_strTagMessage[ 20 ][ 256 ];
	DWORD					m_dwPingTime;
	short					m_nPingCount;
	BYTE					m_cbAccountFlag;	// 18세이상, 학교대항전, 24시간플레이 플래그 
	DWORD					m_dwCurTick;
	DWORD					m_dwTimeLeft;		// 플레이할 수 있게 남은 시간 (태국의 경우)
	UINT					m_nLeftTimeNotifyStatus;
	DWORD					m_dwShoutLimitSecond;
	int						m_nShoutLimitCount;
	u_long					m_uIdofMulti;
	BOOL					m_b18Server;		
	HANDLE					m_hThread;
	DWORD					m_dwSummonPartyData;
	OBJID					m_dwSummonPartyObjid;
	char					m_szSummonPartyWorldName[128];
	CTexture				m_TextureHPGauge[3];
	CTexture*				m_pMasterIcon[6];
	CTexture*				m_pHeroIcon;
#ifdef __VIPS
	CTexture*				m_pVipIcon;
#endif

#if __VER >= 11 //	__SYS_COLLECTING
	CTexture				m_TexCltGauge[2];
#endif
#if __VER >= 11 // __MOD_VENDOR
	CItemBase				m_aSavedInven[MAX_VENDITEM];
#endif
#if __VER >= 15 // __2ND_PASSWORD_SYSTEM
	int						m_n2ndPasswordNumber;
#endif // __2ND_PASSWORD_SYSTEM

#ifdef __GAME_GRADE_SYSTEM
#ifdef __CLIENT
	enum GameGradeMarkState { FADE_IN, SHOW, FADE_OUT };
	enum { GAME_GRADE_MARK_MINIMUM_ALPHA = 0, GAME_GRADE_MARK_MAXIMUM_ALPHA = 255 };
	enum { GAME_GRADE_MARK_RENDERING_INTERVAL_SECOND = 3600 };
	enum { GAME_GRADE_MARK_SHOWING_SECOND = 3 };

	void CalculateGameGradeMarkAlpha( void );

	static const FLOAT GAME_GRADE_MARK_FADING_SPEED;

	DWORD m_dwTimeGameGradeMarkRendering;
	BOOL m_bGameGradeMarkRenderingSwitch;
	int m_nGameGradeMarkAlpha;
	GameGradeMarkState m_eGameGradeMarkState;
	DWORD m_dwTimeOld;
	DWORD m_dwTimeGameGradeMarkShowing;
#endif // __CLIENT
#endif // __GAME_GRADE_SYSTEM
	

#if __VER >= 8 //__CSC_VER8_5
	CTexture				m_TextureAngelGauge[2];
#endif //__CSC_VER8_5

	TCHAR					m_szWhisperName[MAX_NAME];			// 귓속말 보낼 이름
	
#if __VER >= 12 // __ITEMCREATEMON_S0602
	D3DXVECTOR3				m_vCursorPos;
	CItemElem*				m_pCreateMonItem;
#endif // __ITEMCREATEMON_S0602

#ifdef __YENV
	LPD3DXEFFECT			m_pEffect;
	D3DXHANDLE				m_hTechnique;
	D3DXHANDLE				m_hmWVP;
	D3DXHANDLE				m_hvLightDir;

	D3DXHANDLE				m_hTexDiffuse;
	D3DXHANDLE				m_hTexBump;
	D3DXHANDLE				m_hTexSpecular;

	D3DXHANDLE				m_hvEyePos;
	D3DXHANDLE				m_hvFog;
	D3DXHANDLE				m_hvEye;
	D3DXHANDLE				m_hvDiffuse;
	D3DXHANDLE				m_hvSpecual;	
	D3DXHANDLE				m_hvAmbient;
	
	LPDIRECT3DTEXTURE9		m_pEnvTex;
#endif //__YENV	

	CWndBase* pOldModalWindow;

	struct
	{
		char	chLeft;		// 'A'
		char	chUp;		// 'W'
		char	chTrace;	// 'Z'
		char	chQuest;	// 'Q'
		char	chWalk;	// 'X'
	}	Key;

protected:
	HRESULT		OneTimeSceneInit();
	HRESULT		InitDeviceObjects();
	HRESULT		RestoreDeviceObjects();
	HRESULT		InvalidateDeviceObjects();
	HRESULT		DeleteDeviceObjects();
	HRESULT		FinalCleanup();
	HRESULT		Render(); 
	HRESULT		FrameMove();
	HRESULT		ConfirmDevice( D3DCAPS9* pCaps, DWORD dwBehavior, 
								D3DFORMAT adapterFormat, D3DFORMAT backBufferFormat );
	void		NotifyLeftTime();
	void		NotifyLeftMinute( UINT type, int nMin );
	void		HashMD5( char* szResult, LPCTSTR szPWD );

public:
#if __VER >= 15
	void		ResetStaticValues( );	//gmpbigsun(100429)
#endif

#if __VER >= 8 //__Y_GAMMA_CONTROL_8
	void Drv_SetGamma(HWND hWnd, float gamma, int overbright, float fContrast);
#endif //__Y_GAMMA_CONTROL_8	

	LRESULT		MsgProc( HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam );
	void		SetLeftTime( long lTimeLeft );
	HRESULT		CaptureBitmap();	   
#ifdef __TWN_LOGIN0816
	void		SetAccountInfo( LPCTSTR lpszAccount, LPCTSTR lpszpw, LPCTSTR lpszSessionPwd = "" );
#else	// __TWN_LOGIN0816
	void		SetAccountInfo( LPCTSTR lpszAccount, LPCTSTR lpszpw );
#endif	// __TWN_LOGIN0816
	LPCTSTR		GetDeleteKey( LPCTSTR szNo );
	BOOL		LoadOption();
	BOOL		KillWindow( int wParam );
	void		BeginLoadThread();	
	void		WaitLoading();
#ifdef __AUTO_HELPER_THREAD
	CWinThread*               	m_AutoHelperThread;
	static UINT					AutoHelperThreadLoop(LPVOID param);
	void						StartAutoHelperThread();
#ifdef __fixes
	void StopAutoHelperThread() const;
	void ResumeAutoHelperThread() const;
	inline static std::atomic<bool> IsStopping { false };
#endif
#endif
};

extern LPCTSTR GetProtocolVersion();
extern void SetMouseCursor( DWORD dwCursor );

extern CNeuzApp g_Neuz;
#ifdef __LINK_PORTAL
extern BOOL	g_bBuddyFlag;
#endif //__LINK_PORTAL

#endif