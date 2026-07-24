#ifndef __HWOPTION_H__
#define	__HWOPTION_H__

class COption
{
	public:
		enum class FilterA
		{
		};

		int m_nResWidth;
		int m_nResHeight;
		BOOL m_bStartFullScreen;
		int m_nTextureQuality;
		int m_nViewArea;
		int m_nObjectDetail;
		int m_nObjectDistant;
		int m_nShadow; 
		int m_nToggleScreen;
		DWORD m_dwChatFilter[5];
		DWORD m_dwChatFilterEtc;
		int m_nBloom;
		int m_nMonName;
		int m_nPlayerName;
		int m_nOtherPlayerName;
		int m_nToolTipTexture;
		int m_nToolTipText;
		bool m_nWeatherEffect;
		bool m_bVoice;
		
		float m_fEffectVolume;
		float m_fBGMVolume;
		float m_fAmbiVolume;
		float m_fVoiceVol;

		int m_nWindowAlpha; 
		int m_nWindowEffect; 
		int m_nSlangWord; 
		int m_nInterface;
		BOOL m_bRollEffect;	
		BOOL m_bSay;
		BOOL m_bTrade;
		BOOL m_bParty;
		BOOL m_bShout;
		BOOL m_bMessengerJoin;  // friend join login
		BOOL m_bMessenger; // friend request
		BOOL m_bBattleBGM;
		int	m_nSer;
		int m_nMSer;
		BOOL m_bSaveAccount;
		TCHAR m_szAccount[ 64 ];
		BOOL m_bNotice;
		BOOL m_bTip;
		time_t m_tNoticeTime;
#ifndef __CS_ON_OFF
		BOOL m_bViewMask;
#endif
	
#ifdef __YENV
		BOOL m_bExitChange;
		BOOL m_bSpecBump;
#endif 

		int m_bDamageRender;
		BOOL m_bVisibleBuffTimeRender;
	
#ifndef __KiaOptions
	int		m_MouseSpeed;
#endif
		BOOL m_bSFXRender;
		BOOL m_bCameraLock;
		BOOL m_bAutoAttack;
	
		int m_nOverBright;
		float m_fGamma;
		float m_fContrast;
		int m_BuffStatusMode;
		bool m_bZoomLimit;

#if defined __SYS_AUTO_SHOUT && defined __CLIENT
	CString	m_Shouts[MAX_AUTO_SHOUT];
	BOOL m_CheckShouts[MAX_AUTO_SHOUT];

	void LoadShout();
	void SaveShout();
#endif

#if defined __SYS_AUTO_POWER_UPS && defined __CLIENT
	DWORD m_AutoPowerUps[MAX_AUTO_POWER_UPS];
	BOOL m_CheckAutoPowerUps[MAX_AUTO_POWER_UPS];

	void LoadAutoPowerUps();
	void SaveAutoPowerUps();
#endif
#ifdef __PetChanges
	DWORD m_dwPetfilter;
#endif 
#ifdef __DISCORD_RPC
	bool discShowCharacter = true;
	bool discShowLocation = true;
	bool discShowTime = true;
#endif

#ifdef __KiaOptions
	unsigned char Anisotropic = 16;  // __Anisotropy
	unsigned char MultiSampling = 4;
	unsigned long FarPlane = 2;
	bool RenderTitleAboveName = true; 

	bool Camera_InvertScroll = false;
	bool Camera_AngleScroll = true;
	float Camera_ZoomSpeed = 0.5f;
	float Camera_RotateSpeed_Mouse = 0.2f;
	float Camera_RotateSpeed_Keys = 4.0f;
	bool Camera_RotateInvert_Mouse = false;
	bool Camera_RotateInvert_KeysXZ = false;
	bool Camera_RotateInvert_KeysY = false;

	bool IgnoreNPCBubbles = false;

	bool Disable_Global_Announce_LevelMax = true;
	bool Disable_Global_Announce_Drop = true;
	bool Disable_Global_Announce_UpgradeMax = true;
	bool Disable_Global_Announce_BossKill = true;

	unsigned char Default_Resolution_Setting = 13;

	float buffSize = 1.0f; // __BuffOptions
	bool buffLock = false;
	int buffCount = 7;

	bool bViewerMonsterHPbars = true;	//__MonsterHPBars

	// __AltToClickPetOrNpc
	unsigned char holdAltToClickPet{ 1 };
	unsigned char holdAltToClickNPC{ 0 };

	bool dayNight{ false }; //__DayNight
	bool ViewItemNames { true };
#endif

#ifdef __UI_OPT_TASKBARLOCK
	BOOL	m_bLockTaskbar;
#endif
#ifdef __UI_OPT_GUILDINVITEDECLINE
	bool	m_bGuildInviteDecline;
#endif
#ifdef __UI_OPT_SKILLTOOLTIP
	BOOL	m_bDetailedSkills;
#endif

	COption();
	~COption();
	
	void Init();
	int Load( LPCTSTR szFileName );
	int Save( LPCTSTR szFileName );
	void CheckResolution();
};
extern COption g_Option;

#endif
