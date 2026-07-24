#include "stdafx.h"
#include "ThreadMng.h"
#include "WorldMng.h"
#include "DPSrvr.h"
#include "User.h"
#include "WorldServer.h"
#include "GlobalTime.h"
#include "party.h"
#include "dpdatabaseclient.h"
#include "guildquest.h"

#ifdef	__COLOSSEUM
#include "Colosseum.h"
#endif // __COLOSSEUM

#include "eveschool.h"
extern	CGuildCombat	g_GuildCombatMng;

#if __VER >= 12 // __ITEMCREATEMON_S0602
#if __VER < 12 // __NEW_ITEMCREATEMON_SERVER
#include "CreateMonster.h"
extern	CCreateMonster	g_CreateMonster;
#endif // __NEW_ITEMCREATEMON_SERVER
#endif // __ITEMCREATEMON_S0602

#if __VER >= 12 // __SECRET_ROOM
#include "SecretRoom.h"
#endif // __SECRET_ROOM

#if __VER >= 12 // __NEW_ITEMCREATEMON_SERVER
#include "CreateMonster.h"
#endif // __NEW_ITEMCREATEMON_SERVER

#if __VER >= 12 // __RANGDA_0521
#include "rangda.h"
#endif	// __RANGDA_0521

#if __VER >= 13 // __RAINBOW_RACE
#include "RainbowRace.h"
#endif // __RAINBOW_RACE

#if __VER >= 14 // __INSTANCE_DUNGEON
#include "InstanceDungeonParty.h"
#endif // __INSTANCE_DUNGEON

#ifdef __DAILY_QUEST
#include "DailyQuestMng.h"
#endif

#ifdef __QUIZ
#include "Quiz.h"
#endif // __QUIZ

#ifdef __NEW_PROFILE
#include "ProfileInfo.h"
#endif // __NEW_PROFILE

#ifdef __StayConnected
#include "StayConnected.h"
#endif
#ifdef __BUYBACK
#include "Buyback.h"
#endif

#include "dpcoreclient.h"
#include "dpdatabaseclient.h"
#include "spevent.h"
#include "guild.h"
#include "guildwar.h"
extern	CDPCoreClient		g_DPCoreClient;
extern	CDPDatabaseClient	g_dpDBClient;
extern	char				g_szDBAddr[16];
extern	char				g_szCoreAddr[16];
#ifdef __V21NetLib
extern char			g_szCacheBindIP[16];
#endif
extern	CGuildMng			g_GuildMng;
extern	CGuildWarMng		g_GuildWarMng;

extern	CWorldMng			g_WorldMng;
extern	CDPSrvr				g_DPSrvr;
extern	CUserMng			g_UserMng;
extern  DWORD				g_tmCurrent;
//extern	time_t	g_tCurrent;
extern	char				g_sHeartbeat[32];
extern	CPartyMng			g_PartyMng;

extern  BOOL LoadAIScript();		// aimonster2.cpp

float	r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12;

#if defined(_DEBUG) || defined(__TESTSERVER)
	BOOL g_bProfiling = TRUE;
#else
	BOOL g_bProfiling = FALSE;
#endif

void LogPerformance( DWORD dwCurTick );

////////////////////////////////////////////////////////////////////////////////////////////////////////
// CTimeout
////////////////////////////////////////////////////////////////////////////////////////////////////////

CTimeout::CTimeout( DWORD dwInterval, DWORD dwFirstTimeout )
{
	m_dwInterval		= dwInterval;
	m_endTime	= timeGetTime() + dwFirstTimeout;
}

DWORD CTimeout::Over( DWORD dwCurr )
{
	if( dwCurr > m_endTime )
		return ( dwCurr - m_endTime );
	return 0;
}
void CTimeout::Reset( DWORD dwCurr, DWORD dwTimeout )
{
	if( dwTimeout > m_dwInterval )
		m_endTime	= dwCurr;
	else
		m_endTime	= dwCurr + ( m_dwInterval - dwTimeout );
}
BOOL CTimeout::TimeoutReset( DWORD dwCurr )
{
#ifdef __AIO_BULK_FIX_001  // No need to return false. it just delays the next check.
	if( dwCurr < m_endTime && dwCurr + m_dwInterval < m_endTime )
		m_endTime = dwCurr + m_dwInterval;
#endif
	DWORD dwTimeout	= Over( dwCurr );
	if( dwTimeout > 0 )
	{
		Reset( dwCurr, dwTimeout );
		return TRUE; 
	}
	return FALSE;
}

////////////////////////////////////////////////////////////////////////////////////////////////////////
void LogPerformance( DWORD dwCurTick )
{
	static int nFrame = 0;			
	static DWORD dwPrev = 0;
	static DWORD dwElapsed = 0;

	++nFrame;
	DWORD dwTick = dwCurTick - dwPrev; 
	dwPrev = dwCurTick;
	dwElapsed += dwTick;

	SetLogInfo( LOGTYPE_WARN1, "tick: %d", dwTick );

	if (dwElapsed > 1000)
	{
		SetLogInfo(LOGTYPE_CCU, "Online: %d", g_UserMng.GetCount());

		if (g_bProfiling)
			SetLogInfo(LOGTYPE_PERFOMANCE, "frame:%d tick:%d", nFrame, dwTick);

		dwElapsed = 0; // -= 1000
		nFrame = 0;

		SetLogInfo(LOGTYPE_REDRAW, "");
#ifdef __NEW_PROFILE
		if (CProfileInfo::GetInstance()->IsToggleProfiling())
			CProfileInfo::GetInstance()->SetProfileInfo();
#endif // __NEW_PROFILE
	}
}

////////////////////////////////////////////////////////////////////////////////////////////////////////
// CRunObject
////////////////////////////////////////////////////////////////////////////////////////////////////////
CRunObject::CRunObject()
{
	m_hRunObject	= (HANDLE)0;
	m_hClose	= (HANDLE)0;
}

CRunObject::~CRunObject()
{
	Close();
}

BOOL CRunObject::Init( void )
{
	if( LoadAIScript() == FALSE )
		return FALSE;
#ifdef __V21NetLib
	if (!g_dpDBClient.Run(g_szDBAddr, PN_DBSRVR_1, TRUE))
	{
		return FALSE;
	}
#endif
// 
	m_hClose	= CreateEvent( NULL, FALSE, FALSE, NULL );
	DWORD dwThreadId;
	m_hRunObject	= chBEGINTHREADEX( NULL, 0, _Run, (LPVOID)this, 0, &dwThreadId ); 
//
	/*
#ifdef __GIFTBOX0213
	if( !CDPAccountClient::GetInstance()->ConnectToServer( s_szAccountAddr, PN_ACCOUNTSRVR_2, TRUE ) )
	{
		OutputDebugString( "Can't connect to account server." );
		return FALSE;
	}
	CGiftboxMan::GetInstance()->Upload( CDPAccountClient::GetInstance() );
#endif	// __GIFTBOX0213
	*/
#ifdef __V21NetLib

	if (!g_DPSrvr.StartServer(g_szCacheBindIP, (u_short)(g_uKey + PN_WORLDSRVR), FLNormalProtocol::GetInstance(), TRUE))
	{
		Error("Can't start server.");
		return FALSE;
	}
	if (!g_DPCoreClient.Run(g_szCoreAddr, PN_CORESRVR + 0, g_uKey))
	{
		Error("cant core");
		return FALSE;
	}
#else

	if( !g_DPSrvr.StartServer( (u_short)( g_uKey + PN_WORLDSRVR ), TRUE ) )
	{
		OutputDebugString( "Can't start server." );
		return FALSE;
	}
	if( !g_DPCoreClient.Run( g_szCoreAddr, PN_CORESRVR + 0, g_uKey ) )
	{
		OutputDebugString( "Can't connect to core server." );
		return FALSE;
	}
	if( !g_dpDBClient.ConnectToServer( g_szDBAddr, PN_DBSRVR_1, TRUE ) )
	{
		OutputDebugString( "Can't connect to database server." );
		return FALSE;
	}
#endif
	if ( g_eLocal.GetState( ENABLE_GUILD_INVENTORY ) )
		g_dpDBClient.SendQueryGuildBank();
	if( g_eLocal.GetState( EVE_WORMON ) )
		g_dpDBClient.SendQueryGuildQuest();

#if __VER >= 13 // __RAINBOW_RACE
	if( g_eLocal.GetState( EVE_RAINBOWRACE ) )
		g_dpDBClient.SendRainbowRaceReqLoad();
#endif // __RAINBOW_RACE

#ifdef __INVALID_LOGIN_0320
	g_dpDBClient.CalluspXXXMultiServer( g_uIdofMulti, NULL );
#else	// __INVALID_LOGIN_0320
	g_dpDBClient.CalluspXXXMultiServer( g_uIdofMulti, 0 );
#endif	// __INVALID_LOGIN_0320
	if( !CXMasEvent::GetInstance()->LoadScript( "spevent.txt" ) )
	{
		OutputDebugString( "can't read spevent.txt" );
		return FALSE;
	}
	if( g_eLocal.GetState( EVE_GUILDCOMBAT ) && !g_GuildCombatMng.LoadScript( "GuildCombat.txt" ) )
	{
		OutputDebugString( "[CRITICAL] Missing File ->GuildCombat.txt" );
		return FALSE;
	}

	return TRUE;
}

void CRunObject::Close( void )
{
	CLOSE_THREAD( m_hRunObject, m_hClose );
}

u_int CRunObject::_Run( LPVOID pParam )
{
	CRunObject* pRunObject	= (CRunObject*)pParam;
	pRunObject->Run();
	return 0;
}

#ifdef __PROFILE_RUN
	#define PROFILE_RUN( a ) \
			 dwCur = timeGetTime(); \
			 a = (float)( dwCur - dwOld ); \
			 dwOld = dwCur;
#else
	#define PROFILE_RUN( a ) ((void)0);
#endif

void CRunObject::Run()
{
	HANDLE hHeartbeat;
	if (!(hHeartbeat = CreateEvent(nullptr, FALSE, FALSE, g_sHeartbeat)))
		hHeartbeat = OpenEvent(EVENT_MODIFY_STATE, FALSE, g_sHeartbeat);
	if (nullptr == hHeartbeat)
		Error("MAPI_E_NOT_ENOUGH_RESOURCES");

	DWORD dwTickHearbeat = timeGetTime() + SEC(2);
	CTimeout timeoutObject(67, 0);
	CTimeout timeoutReadAgent(67, 20);
	CTimeout timeoutReadCore(67, 40);
	CTimeout timeoutReadTrans(67, 50);
	CTimeout timeoutReadAccount(134, SEC(30));
	CTimeout timeoutRespawn(1000, 180);
	CTimeout timeout(1000, 600);
#if defined(__fixes) || defined(__BUYBACK) || defined(__DAILY_QUEST)
	CTimeout TimeOutMinute(MIN(1), MIN(1));
#endif

	while (WaitForSingleObject(m_hClose, 1) != WAIT_OBJECT_0)
	{
		{
			g_tmCurrent = timeGetTime();
			g_tCurrent = time(nullptr);

			const DWORD dwCur = g_tmCurrent;
			[[maybe_unused]] DWORD dwOld = dwCur;

#ifdef __V21NetLib
			if (g_tmCurrent > dwTickHearbeat)
			{
				if (SetEvent(hHeartbeat) != FALSE) 
					dwTickHearbeat = g_tmCurrent + SEC(2);
			}

			if (timeoutObject.TimeoutReset(g_tmCurrent))
				g_WorldMng.Process();
#else
			if (timeoutObject.TimeoutReset(g_tmCurrent))
			{
				g_WorldMng.Process();
				if (g_tmCurrent > dwTickHearbeat)
				{
					SetEvent(hHeartbeat);
					dwTickHearbeat = g_tmCurrent + SEC(2);
				}
			}
#endif
			
			if (timeoutReadAgent.TimeoutReset(g_tmCurrent))
				g_DPSrvr.ReceiveMessage();

			if (timeoutReadCore.TimeoutReset(g_tmCurrent))
				g_DPCoreClient.ReceiveMessage();

			if (timeoutReadTrans.TimeoutReset(g_tmCurrent))
				g_dpDBClient.ReceiveMessage();
#ifdef __EVENTLUA_KEEPCONNECT
			if (timeoutReadAccount.TimeoutReset(g_tmCurrent))
				prj.m_EventLua.KeepConnectEventProcess();
#endif

			if (timeoutRespawn.TimeoutReset(g_tmCurrent))
			{
				const u_long uRespawned = g_WorldMng.Respawn();
				SetLogInfo(LOGTYPE_RESPAWN, "Respawn:%d Object:%d", uRespawned, g_WorldMng.GetObjCount());
			}

			if (timeout.TimeoutReset(g_tmCurrent)) // 1sec
			{
				g_GameTimer.Compute();
				CGuildQuestProcessor::GetInstance()->Process();
				CPartyQuestProcessor::GetInstance()->Process();

				g_PartyMng.PartyMapInfo();

				if (g_eLocal.GetState(EVE_GUILDWAR))
					g_GuildWarMng.Process();
				if( g_eLocal.GetState( EVE_GUILDCOMBAT ) )
					g_GuildCombatMng.Process();
#if __VER >= 11 // __GUILD_COMBAT_1TO1
				if( g_eLocal.GetState( EVE_GUILDCOMBAT1TO1 ) )
					g_GuildCombat1to1Mng.Process();
#endif

#if __VER >= 12 // __SECRET_ROOM
				if( g_eLocal.GetState( EVE_SECRETROOM ) )
					CSecretRoomMng::GetInstance()->Process();
#endif
#if __VER >= 13 // __RAINBOW_RACE
				if( g_eLocal.GetState( EVE_RAINBOWRACE ) )
					CRainbowRaceMng::GetInstance()->Process();
#endif
#ifdef __StayConnected
				stayConnectedHandler::getInstance()->processTimerUpdate();
#endif
#if __VER >= 14 // __INSTANCE_DUNGEON
				CInstanceDungeonParty::GetInstance()->Process();
#endif

#ifndef __fixes // NO_QUIZ
#ifdef __QUIZ
				if( CQuiz::GetInstance()->IsAutoMode() && CQuiz::GetInstance()->IsRun() )
					CQuiz::GetInstance()->Process();
#endif // __QUIZ
#endif
#ifndef __fixes
				if( g_eLocal.GetState( ENABLE_GUILD_INVENTORY ) )
					g_GuildMng.Process();
#ifdef __EVENTLUA_SPAWN
				prj.m_EventLua.EventSpawnProcess();
#endif 	
#endif

#ifdef	__COLOSSEUM
				CColosseumMng::GetInstance()->Process();
#endif 
#ifdef __fixes
#ifdef __EVENT_0117
				CEventGeneric::GetInstance()->Spawn();
#endif	// __EVENT_0117
#endif
			}

#ifndef __fixes
			if (timeoutCallTheRoll.TimeoutReset(g_tmCurrent))
			{
			}
#endif

			if (TimeOutMinute.TimeoutReset(g_tmCurrent)) {
#ifdef __BUYBACK
				BuyBack::Sys.Process();
#endif
#ifdef __DAILY_QUEST
				CDailyQuestMng::GetInstance()->Process();
#endif
#ifdef __fixes
				if (g_eLocal.GetState(ENABLE_GUILD_INVENTORY))
					g_GuildMng.Process();
#ifdef __EVENTLUA_SPAWN
				prj.m_EventLua.EventSpawnProcess();
#endif 	
#if __VER >= 12 // __NEW_ITEMCREATEMON_SERVER
				CCreateMonster::GetInstance()->ProcessRemoveMonster();
#endif 
#endif
#if __VER >= 12 // __RANGDA_0521
				CRangdaController::Instance()->OnTimer();
#endif	// __RANGDA_0521
			}

#ifndef __fixes
#ifdef __EVENT_0117
			CEventGeneric::GetInstance()->Spawn();
#endif
#endif
		}		
		LogPerformance(timeGetTime());
	}
	CLOSE_HANDLE(m_hClose);
	CLOSE_HANDLE(hHeartbeat);
}

CRunObject*	CRunObject::GetInstance( void )
{
	static CRunObject	sRunObject;
	return &sRunObject;
}

void CRunObject::ToggleProfiling()
{
	g_bProfiling = !g_bProfiling; 
}