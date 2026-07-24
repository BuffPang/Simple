#ifndef __AUTHORIZATION_H
#define __AUTHORIZATION_H
#pragma once

#define AUTH_OBSERVER 'D'
#define AUTH_GENERAL 'F'
#define AUTH_LOGCHATTING 'G'
#define AUTH_JOURNALIST 'H'
#define AUTH_HELPER 'J'
#define AUTH_GAMEMASTER 'L'
#define AUTH_GAMEMASTER2 'M'
#define AUTH_GAMEMASTER3 'N'
#define AUTH_OPERATOR 'O'
#define AUTH_ADMINISTRATOR 'P' 


#define MATCHLESS_MODE static_cast<unsigned long>(0x00000001)
#define TRANSPARENT_MODE static_cast<unsigned long>(0x00000002)
#define ONEKILL_MODE static_cast<unsigned long>(0x00000004)
#define DONMOVE_MODE static_cast<unsigned long>(0x00000008)
#define SAYTALK_MODE static_cast<unsigned long>(0x00000010)
#define MATCHLESS2_MODE static_cast<unsigned long>(0x00000020)
#define NO_ATTACK_MODE static_cast<unsigned long>(0x00000040)
//#define ITEM_MODE static_cast<unsigned long>(0x00000080)
//#define COMMUNITY_MODE static_cast<unsigned long>(0x00000100) // freeed
#define TALK_MODE static_cast<unsigned long>(0x00000200)
#define SHOUTTALK_MODE static_cast<unsigned long>(0x00000400)
//#define RECOVERCHAO_MODE static_cast<unsigned long>(0x00000800)
#define	FREEPK_MODE static_cast<unsigned long>(0x00001000)
#define	PVPCONFIRM_MODE static_cast<unsigned long>(0x00002000)
#define	QUERYSETPLAYERNAME_MODE	static_cast<unsigned long>(0x00004000)
#define	MODE_MAILBOX static_cast<unsigned long>(0x00008000)

//#define	EVENT_OLDBOY_MODE (DWORD)0x00010000
#define EQUIP_DENIAL_FRIEND_MODE (DWORD)0x00010000
#define	EQUIP_DENIAL_MODE (DWORD)0x00020000

#define MODE_EXPUP_STOP (DWORD)0x00040000

#define GCWAR_NOT_CLICK_MODE	(DWORD)0x00080000
#define GCWAR_RENDER_SKIP_MODE	(DWORD)0x00100000
#define	MODE_OPTION_DONT_RENDER_MASK	(DWORD)0x01000000	// 마스크 랜더 여부

#ifdef __PLAYER_LIST
#define	PLAYER_LIST_HIDE_MODE			(DWORD)0x08000000
#endif
#define MODE_PET_NOEXP (DWORD)0x10000000	

#define	MODE_OUTOF_PARTYQUESTRGN	(DWORD)0x80000000	// 파티 퀘스트 밖으로 
#define DONTALK_MODE		(DWORD)0x00000610	// 말 못하는 상태 TALK_MODE, SAYTALK_MODE, SHOUTTALK_MODE 합한것
#define OBSERVE_MODE		(DWORD)0x000000c0	// COMMUNITY_MODE, ITEM_MODE, ATACK_MODE, SHOUTTALK_MODE, SAYTALK_MODE 합한것
#define	ALL_MODE			(DWORD)0x000005d0

#define	QUIZ_RENDER_SKIP_MODE		(DWORD)0x00200000	// 퀴즈이벤트 지역에서의 랜더링 스킵

#define STATE_PK_MODE			(DWORD)0x00000001	// PK 상태
#define STATE_PVP_MODE			(DWORD)0x00000002	// PVP 상태
#define STATE_BASEMOTION_MODE	(DWORD)0x00000004	// 시전중인 상태
#define STATE_BASEMOTION		(DWORD)0x0000000c	// STATE_BASEMOTION_MODE + STATE_BASEMOTION_END_MODE

#define STATEMODE_BASEMOTION_ON			(BYTE)0x00
#define STATEMODE_BASEMOTION_OFF		(BYTE)0x01
#define STATEMODE_BASEMOTION_CANCEL		(BYTE)0x02


#endif