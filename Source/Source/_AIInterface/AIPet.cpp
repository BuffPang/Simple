// AIPet.cpp : 
//

#include "stdafx.h"
#include "AIPet.h"
#include "lang.h"
#include "User.h"
#include "dpcoreclient.h"
#ifdef __PetChanges
#include "defineFilter.h"
#endif //__PetChanges

extern	CUserMng		g_UserMng;
extern	CDPCoreClient	g_DPCoreClient;

enum
{
	STATE_INIT = 1,
	STATE_IDLE,
	STATE_RAGE
};
BEGIN_AISTATE_MAP( CAIPet, CAIInterface )

	ON_STATE( STATE_INIT   , &CAIPet::StateInit   )
	ON_STATE( STATE_IDLE   , &CAIPet::StateIdle   )
	ON_STATE( STATE_RAGE   , &CAIPet::StateRage   )

END_AISTATE_MAP()

#define		PETSTATE_IDLE		0
#define		PETSTATE_TRACE		1

//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
#ifndef __VM_0820
#ifndef __MEM_TRACE
	#ifdef __VM_0819
	MemPooler<CAIPet>*	CAIPet::m_pPool		= new MemPooler<CAIPet>( 128, "CAIPet" );
	#else	// __VM_0819
	MemPooler<CAIPet>*	CAIPet::m_pPool		= new MemPooler<CAIPet>( 128 );
	#endif	// __VM_0819
#endif	// __MEM_TRACE
#endif	// __VM_0820

CAIPet::CAIPet()
{
	Init();
}
CAIPet::CAIPet( CObj* pObj ) : CAIInterface( pObj )
{
	Init();
}

CAIPet::~CAIPet()
{
	Destroy();
}

void CAIPet::Init( void )
{
	m_idOwner	= NULL_ID;
	m_bLootMove		= FALSE;				
	m_idLootItem	= NULL_ID;				
	m_nState	= PETSTATE_IDLE;
#if __VER >= 12 // __PET_0519
	m_dwSkillId		= NULL_ID;	// 
	m_idPetItem		= NULL_ID;	// 먹펫 아이템
#endif	// __PET_0519
}

void CAIPet::Destroy( void )
{
	// 여기다 파괴코드를 넣을것.


	Init();
}

void CAIPet::InitAI()
{
	PostAIMsg( AIMSG_SETSTATE, STATE_IDLE ); 
}

// vDst쪽으로 이동.
void CAIPet::MoveToDst(	D3DXVECTOR3 vDst )
{
	CMover* pMover = GetMover();
	CWorld* pWorld = GetWorld();
	pMover->SetDestPos( vDst );
	pMover->m_nCorr		= -1;
	g_UserMng.AddSetDestPos( pMover, vDst, 1 );
	
}

// idTarget쪽으로 이동.
void CAIPet::MoveToDst(	OBJID idTarget )
{
	CMover* pMover = GetMover();
	if( pMover->GetDestId() == idTarget )
		return;
	pMover->SetDestObj( idTarget ); // 목표를 재설정해준다.
	g_UserMng.AddMoverSetDestObj( (CMover*)pMover, idTarget );
}


// 근처의 아이템을 집으러 간다.
BOOL CAIPet::SubItemLoot( void )
{
	CMover* pMover = GetMover();
	CMover* pOwner = prj.GetMover( m_idOwner );

#ifdef __AIO_BULK_FIX_001
	if (!pMover || !pOwner)
		return FALSE;
#endif

	CWorld* pWorld = GetWorld();
	MoverProp *pProp = pMover->GetProp();
	D3DXVECTOR3 vPos = pMover->GetPos();
	CObj *pObj = NULL;
	int nRange = 0;
	D3DXVECTOR3 vDist;
	FLOAT fDistSq, fMinDist = 9999999.0f;
	CObj *pMinObj = NULL;

	vDist = pOwner->GetPos() - pMover->GetPos();
	fDistSq = D3DXVec3LengthSq( &vDist );
#ifdef __FIX_PET_ACTIVATE
	if (fDistSq > 60.0f * 60.0f)	// 주인님과의 거리가 32미터가 넘으면 아이템 안집는다.
		return FALSE;
#else
	if( fDistSq > 32.0f * 32.0f )	// 주인님과의 거리가 32미터가 넘으면 아이템 안집는다.
		return FALSE;
#endif

	if( pOwner && pOwner->IsFly() )
		return FALSE;
		
	// 근처의 아이템을 검색함. - 주인님꺼만 검색해야할듯...
	FOR_LINKMAP( pWorld, vPos, pObj, nRange, CObj::linkDynamic, pMover->GetLayer() )
	{
		if( pObj->GetType() == OT_ITEM )	// 아템만 검색
		{
			CItem *pItem = (CItem *)pObj;
			ItemProp* pItemProp	= pItem->GetProp();
			// 이걸 따로 넣은이유는 StateIdle ARRIVAL에서 DoLoot()하고 난직후에 다시 SubItemLoot()을 호출했을때
			// Loot한 아이템이 아직 안지워져서 여기서 또 검색이 되더라고.. 그래서 중복되는 아이템은 검색 안되게 고쳐봤다.
//			if( pItem->GetId() != m_idLootItem )		
			if( pItem->IsDelete() == FALSE )
			{
				if( pItemProp )
				{
#ifdef __PetChanges
                    BOOL b1 = TRUE;

					if( ((CUser*)pOwner)->m_dwPetfilter & FILTER_ENABLE )
					{                        
						if( (((CUser*)pOwner)->m_dwPetfilter & FILTER_HPFOOD) && pItem->GetProp()->dwItemKind2 == IK2_FOOD )
                            b1 = FALSE;

                        if( (((CUser*)pOwner)->m_dwPetfilter & FILTER_MPFOOD) && pItem->GetProp()->dwItemKind3 == IK3_REFRESHER )
                            b1 = FALSE;

                        if( (((CUser*)pOwner)->m_dwPetfilter & FILTER_FPFOOD) 
							&& pItem->GetProp()->dwItemKind2 == IK2_POTION 
							|| pItem->GetProp()->dwItemKind3 == IK3_DRINK 
							|| pItem->GetProp()->dwItemKind3 == IK3_REFRESHER
							)
                            b1 = FALSE;

						if ((((CUser*)pOwner)->m_dwPetfilter & FILTER_BWEAPON) && pItem->GetProp()->dwReferStat1 == WEAPON_GENERAL)
							b1 = FALSE;

						if ((((CUser*)pOwner)->m_dwPetfilter & FILTER_BSET) && pItem->GetProp()->dwItemKind3 != IK3_SHIELD
							&& pItem->GetProp()->dwReferStat1 != ARMOR_SET
							&& pItem->GetProp()->dwItemKind1 == IK1_ARMOR)
							b1 = FALSE;

						if ((((CUser*)pOwner)->m_dwPetfilter & FILTER_GWEAPON) && pItem->GetProp()->dwReferStat1 == WEAPON_UNIQUE)
							b1 = FALSE;

						if ((((CUser*)pOwner)->m_dwPetfilter & FILTER_GSET) && pItem->GetProp()->dwReferStat1 == ARMOR_SET)
							b1 = FALSE;

						if( (((CUser*)pOwner)->m_dwPetfilter & FILTER_SHIELD) && pItem->GetProp()->dwItemKind3 == IK3_SHIELD )
							b1 = FALSE;

						if( (((CUser*)pOwner)->m_dwPetfilter & FILTER_NECKLACE) && pItem->GetProp()->dwItemKind3 == IK3_NECKLACE )
                            b1 = FALSE;

                        if( (((CUser*)pOwner)->m_dwPetfilter & FILTER_EARRING) && pItem->GetProp()->dwItemKind3 == IK3_EARRING )
                            b1 = FALSE;

                        if( (((CUser*)pOwner)->m_dwPetfilter & FILTER_RING) && pItem->GetProp()->dwItemKind3 == IK3_RING )
                            b1 = FALSE;

                        if( (((CUser*)pOwner)->m_dwPetfilter & FILTER_EGG) && pItem->GetProp()->dwID == II_PET_EGG )
                            b1 = FALSE;

                        if( (((CUser*)pOwner)->m_dwPetfilter & FILTER_SUNSTONE) 
							&& pItem->GetProp()->dwID == II_GEN_MAT_ORICHALCUM01
							|| pItem->GetProp()->dwID == II_SYS_SYS_SCR_SCRAPORICHALCUM
							|| pItem->GetProp()->dwID == II_GEN_MAT_ORICHALCUM02
							|| pItem->GetProp()->dwID == II_GEN_MAT_ORICHALCUM01_1)
                            b1 = FALSE;

                        if( (((CUser*)pOwner)->m_dwPetfilter & FILTER_MOONSTONE) 
							&& pItem->GetProp()->dwID == II_GEN_MAT_MOONSTONE
							|| pItem->GetProp()->dwID == II_SYS_SYS_SCR_SCRAPMOONSTONE
							|| pItem->GetProp()->dwID == II_GEN_MAT_MOONSTONE_1 )
                            b1 = FALSE;

                        if( (((CUser*)pOwner)->m_dwPetfilter & FILTER_QUESTITEM) 
							&& pItem->GetProp()->dwItemKind2 == IK2_GEM
							|| pItem->GetProp()->dwID == IK3_GEM
							|| pItem->GetProp()->dwID == IK3_QUEST )
                            b1 = FALSE;

						if( (((CUser*)pOwner)->m_dwPetfilter & FILTER_PENYA) && pItem->GetProp()->dwItemKind1 == IK1_GOLD)
							b1 = FALSE;

						if( (((CUser*)pOwner)->m_dwPetfilter & FILTER_ARMOR) && pItem->GetProp()->dwItemKind1 == IK1_ARMOR)
							b1 = FALSE;

						if( (((CUser*)pOwner)->m_dwPetfilter & FILTER_JEWELS) && pItem->GetProp()->dwItemKind2 == IK2_JEWELRY)
							b1 = FALSE;

						if( (((CUser*)pOwner)->m_dwPetfilter & FILTER_ELECARDS) && pItem->GetProp()->dwItemKind3 == IK3_ELECARD )
							b1 = FALSE;

						if( (((CUser*)pOwner)->m_dwPetfilter & FILTER_4PCARD) 
							&& pItem->GetProp()->dwID == II_GEN_MAT_ELE_MAGMA
							|| pItem->GetProp()->dwID == II_GEN_MAT_ELE_FLOOD
							|| pItem->GetProp()->dwID == II_GEN_MAT_ELE_STORM
							|| pItem->GetProp()->dwID == II_GEN_MAT_ELE_THUNDER
							|| pItem->GetProp()->dwID == II_GEN_MAT_ELE_MOUNTAIN)
							b1 = FALSE;

						if( (((CUser*)pOwner)->m_dwPetfilter & FILTER_7PCARD) 
							&& pItem->GetProp()->dwID == II_GEN_MAT_ELE_EARTHQUAKE
							|| pItem->GetProp()->dwID == II_GEN_MAT_ELE_LIGHTING
							|| pItem->GetProp()->dwID == II_GEN_MAT_ELE_VACCUM
							|| pItem->GetProp()->dwID == II_GEN_MAT_ELE_OCEAN
							|| pItem->GetProp()->dwID == II_GEN_MAT_ELE_VOLCANO)
							b1 = FALSE;

						if( (((CUser*)pOwner)->m_dwPetfilter & FILTER_BPIECARD) 
							&& pItem->GetProp()->dwID == II_GEN_MAT_ELE_CANDLEB
							|| pItem->GetProp()->dwID == II_GEN_MAT_ELE_RAINATKB
							|| pItem->GetProp()->dwID == II_GEN_MAT_ELE_BREEZEATKB
							|| pItem->GetProp()->dwID == II_GEN_MAT_ELE_SPARKATKB
							|| pItem->GetProp()->dwID == II_GEN_MAT_ELE_SANDATKB)
							b1 = FALSE;

						if( (((CUser*)pOwner)->m_dwPetfilter & FILTER_APIECARD) 
							&& pItem->GetProp()->dwID == II_GEN_MAT_ELE_SANDATKA
							|| pItem->GetProp()->dwID == II_GEN_MAT_ELE_BREEZEATKA
							|| pItem->GetProp()->dwID == II_GEN_MAT_ELE_SPARKATKA
							|| pItem->GetProp()->dwID == II_GEN_MAT_ELE_RAINATKA
							|| pItem->GetProp()->dwID == II_GEN_MAT_ELE_CANDLEA
							)
							b1 = FALSE;

						if( (((CUser*)pOwner)->m_dwPetfilter & FILTER_SOCKETCARDS) && pItem->GetProp()->dwItemKind3 == IK3_SOCKETCARD)
							b1 = FALSE;

						if ((((CUser*)pOwner)->m_dwPetfilter & FILTER_CHIPS) 
							&& pItem->GetProp()->dwID == II_CHP_TURKEY
							|| pItem->GetProp()->dwID == II_CHP_RED
							|| pItem->GetProp()->dwID == II_CHP_EVEBLUE
							|| pItem->GetProp()->dwID == II_CHP_EVEGOLD)
							b1 = FALSE;

						if ((((CUser*)pOwner)->m_dwPetfilter & FILTER_TREASS) 
							&& pItem->GetProp()->dwID == II_GEN_MAT_ELE_CANDLE
							|| pItem->GetProp()->dwID == II_GEN_MAT_ELE_VOLCANO3
							|| pItem->GetProp()->dwID == II_GEN_MAT_ELE_RAIN
							|| pItem->GetProp()->dwID == II_GEN_MAT_ELE_OCEAN3
							|| pItem->GetProp()->dwID == II_GEN_MAT_ELE_SPARK
							|| pItem->GetProp()->dwID == II_GEN_MAT_ELE_LIGHTING3
							|| pItem->GetProp()->dwID == II_GEN_MAT_ELE_SAND
							|| pItem->GetProp()->dwID == II_GEN_MAT_ELE_EARTHQUAKE3
							|| pItem->GetProp()->dwID == II_GEN_MAT_ELE_BREEZE
							|| pItem->GetProp()->dwID == II_GEN_MAT_ELE_VACCUM3)
							b1 = FALSE;

						if ((((CUser*)pOwner)->m_dwPetfilter & FILTER_ULTIS)
							&& pItem->GetProp()->dwID == II_GEN_MAT_ELE_CANDLED
							|| pItem->GetProp()->dwID == II_GEN_MAT_ELE_CANDLEC	 
							|| pItem->GetProp()->dwID == II_GEN_MAT_ELE_RAINATKD
							|| pItem->GetProp()->dwID == II_GEN_MAT_ELE_RAINATKC
							|| pItem->GetProp()->dwID == II_GEN_MAT_ELE_BREEZEATKD
							|| pItem->GetProp()->dwID == II_GEN_MAT_ELE_BREEZEATKC
							|| pItem->GetProp()->dwID == II_GEN_MAT_ELE_SPARKATKD
							|| pItem->GetProp()->dwID == II_GEN_MAT_ELE_SPARKATKC
							|| pItem->GetProp()->dwID == II_GEN_MAT_ELE_SANDATKD
							|| pItem->GetProp()->dwID == II_GEN_MAT_ELE_SANDATKC)
							b1 = FALSE;
					}
						if( pOwner->IsLoot( pItem, TRUE ) && b1 )// 루팅되는아이템인지 검사함.
#else //__PetChanges
                    if( pOwner->IsLoot( pItem, TRUE) )
#endif //__PetChanges
					{
#ifdef __FIX_PET_ACTIVATE // updates the min distance. Also, now ignores Y to 0.
						vDist = pObj->GetPos() - pMover->GetPos();
						vDist.y = 0.0f; // ignore y.

						fDistSq = D3DXVec3LengthSq(&vDist);
						if (fDistSq < 45 * 45 && fDistSq < fMinDist && pOwner->IsLoot(pItem, TRUE))
						{
							pMinObj = pObj;
							fMinDist = fDistSq;
#else 
						if (pOwner->IsLoot(pItem, TRUE))	// 루팅되는아이템인지 검사함.
						{
							vDist = pObj->GetPos() - pMover->GetPos();
							fDistSq = D3DXVec3LengthSq(&vDist);		// 거리 구함.
							if (fDistSq < 15 * 15 && fDistSq < fMinDist)	// 10미터 이내고... 가장 거리가 가까운 아템을 찾음.
								pMinObj = pObj;
#endif
						}
					}
				}
			}
		}
	}
	END_LINKMAP

	if( pMinObj )
	{
		// Get object ID of the loot item
#ifdef __PetChanges
		if (pMinObj->GetType() == OT_ITEM)
#endif
		{
			DWORD dwIdLootItem = ((CItem *)pMinObj)->GetId();
			// Get the item obj
			CCtrl *pCtrl = prj.GetCtrl( dwIdLootItem );	
	
			// if exists...
			if( IsValidObj(pCtrl) )
			{
					MoveToDst( pMinObj->GetPos() );		// 목표쪽으로 이동.
					m_idLootItem = dwIdLootItem;
					m_bLootMove = TRUE;
			}
		}
	}
		
	return m_bLootMove;
}

BOOL CAIPet::StateInit( const AIMSG & msg )
{
	return TRUE;
}

BOOL CAIPet::MoveProcessIdle( const AIMSG & msg )
{
	CMover *pMover = GetMover();
	CMover *pOwner = prj.GetMover( m_idOwner ); 
	CWorld *pWorld = GetWorld();
	MoverProp *pProp = pMover->GetProp();


	// 데미지 상태거나 죽었을 경우 이동 처리 수행 않음 
#ifdef __AIO_BULK_FIX_001
    if (pMover->m_pActMover->GetState() & OBJSTA_DMG_FLY_ALL)
#else
	if( pMover->IsDie() || (pMover->m_pActMover->GetState() & OBJSTA_DMG_FLY_ALL) )
#endif
		return FALSE;

	if( NotOwnedPetInactivated() )
		return FALSE;
	
	if( m_bLootMove == FALSE )	// 루팅하러 갈땐 아래 처리를 하면 안되긋제...
	{
		// 주인님과의 거리가 멀어지면 주인님쪽으로 달려간다.
		if( m_nState == PETSTATE_IDLE )
		{
			D3DXVECTOR3 vDist = pOwner->GetPos() - pMover->GetPos();
			FLOAT fDistSq = D3DXVec3LengthSq( &vDist );
			if( fDistSq > 1.0f * 1.0f )
			{
				MoveToDst( m_idOwner );
				m_nState = PETSTATE_TRACE;
			}
		} else
		if( m_nState == PETSTATE_TRACE )
		{
			if( pOwner->IsRangeObj( pMover, 0 ) == TRUE )		// 주인님 곁으로 다가갔다.
			{
				m_nState = PETSTATE_IDLE;			// 대기상태로 전환
				pMover->SendActMsg( OBJMSG_STOP );	// 모션 정지
				pMover->ClearDest();				// 이동목표 클리어.
			}
			if( pMover->IsEmptyDest() )			// 알수없는 이유로 인해 이동하지 않고 제자리 있으면 .
			{
				m_bLootMove = FALSE;			// 집으러 가던거 취소.
				m_idLootItem = NULL_ID;
				m_nState = PETSTATE_IDLE;
			}
			
		}
	}

	// 아이템 스캔/루팅
	{
		{
			if( (pMover->GetCount() & 15) == 0 )		// 가끔씩 주변을 스캔해서... 서버니까 15가 1초
			{	
				if( m_bLootMove == FALSE )		// 루팅하러 가고 있을때 또 체크하면 안뒘
					if( SubItemLoot() )		// 아이템을 루팅함.
						m_nState = PETSTATE_IDLE;	// 루팅시작했으면 대기상태로 바꿔야함.
			}
		}

		if( m_bLootMove == TRUE )
		{
			CCtrl *pCtrl = prj.GetCtrl( m_idLootItem );		// 그아이템이 사라졌을수 있으니까 검사함.
			if( IsInvalidObj(pCtrl) )		// 아이템 집으러 이동중에 아템이 없어지면
			{
				MoveToDst( pMover->GetPos() );	// 제자리에 섬.
				m_bLootMove = FALSE;
				m_idLootItem = NULL_ID;
				m_nState = PETSTATE_IDLE;
			} else
			{
				if( pMover->IsEmptyDest() )			// 알수없는 이유로 인해 이동하지 않고 제자리 있으면 .
				{
					m_bLootMove = FALSE;			// 집으러 가던거 취소.
					m_idLootItem = NULL_ID;
					m_nState = PETSTATE_IDLE;
				}
			}
		}
	}

	return TRUE;
}

BOOL CAIPet::StateIdle( const AIMSG & msg )
{
	CMover* pMover = GetMover();
	CWorld* pWorld = GetWorld();

	BeginAIHandler( )

	///////////////////////////////////////////////////////////////////////////////////////////////////
	OnMessage( AIMSG_INIT ) 
//		SetStop( SEC( 0 ) );
	///////////////////////////////////////////////////////////////////////////////////////////////////
	OnMessage( AIMSG_INIT_TARGETCLEAR )
//		m_dwIdTarget = NULL_ID;
			
	///////////////////////////////////////////////////////////////////////////////////////////////////
	OnMessage( AIMSG_PROCESS ) 
		MoveProcessIdle( msg );

	///////////////////////////////////////////////////////////////////////////////////////////////////
	OnMessage( AIMSG_DAMAGE ) 

	///////////////////////////////////////////////////////////////////////////////////////////////////
	OnMessage( AIMSG_DIE ) 
		SendAIMsg( AIMSG_EXIT );

	///////////////////////////////////////////////////////////////////////////////////////////////////
	OnMessage( AIMSG_COLLISION )

	///////////////////////////////////////////////////////////////////////////////////////////////////
	OnMessage( AIMSG_ARRIVAL )
		{
			if( m_bLootMove )	// 아이템 루팅모드였음.
			{
				CMover *pOwner = prj.GetMover( m_idOwner );
				if( IsValidObj(pOwner) )
				{
					BOOL bSuccess = FALSE;
					CCtrl *pCtrl = prj.GetCtrl( m_idLootItem );		// 그아이템이 사라졌을수 있으니까 검사함.
					if( IsValidObj(pCtrl) )
					{
						CItem *pItem = (CItem *)pCtrl;
						D3DXVECTOR3 vDist = pCtrl->GetPos() - pMover->GetPos();
#ifdef __AIO_BULK_FIX_001
						vDist.y = 0;
#endif
						FLOAT fDistSq = D3DXVec3LengthSq( &vDist );
						if( fDistSq < 5.0f * 5.0f )		// 도착해서 거리 검사 한번더 해서 
						{
							if( pItem->IsDelete() )
								return TRUE;
							CItemElem* pItemElem = (CItemElem *)pItem->m_pItemBase;
							ItemProp *pItemProp = pItem->GetProp();
							// 주인이 아이템을 줍는것과 같은 효과를 냄.
							bSuccess = pOwner->DoLoot( pItem );
						}
					}
					if( bSuccess )
					{
						if( SubItemLoot() == FALSE )		// 아이템집고 주위를 한번더 스캔해서 먹을거 있으면 다시가고 없으면 주인에게 돌아간다.
						{
							m_bLootMove = FALSE;		// this가 아이템 집는중이라는거 해제.
							m_idLootItem = NULL_ID;
						}
					} else
					{
						m_bLootMove = FALSE;		// this가 아이템 집는중이라는거 해제.
						m_idLootItem = NULL_ID;
					}
				}
			}
		}
		
	///////////////////////////////////////////////////////////////////////////////////////////////////
	OnMessage( AIMSG_EXIT )	

	EndAIHandler( )

	return TRUE;
}

/////////////////////////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////////////////////////



BOOL CAIPet::MoveProcessRage( const AIMSG & msg )
{
	CMover* pMover = GetMover();
	CWorld* pWorld = GetWorld();
	MoverProp *pProp = pMover->GetProp();
	
	// 데미지 상태거나 죽었을 경우 이동 처리 수행 않음 
	if( pMover->IsDie() || (pMover->m_pActMover->GetState() & OBJSTA_DMG_FLY_ALL) )
		return FALSE;

	return TRUE;
}

BOOL CAIPet::StateRage( const AIMSG & msg )
{
	CMover* pMover = GetMover();
	CWorld* pWorld = GetWorld();
	if( IsInvalidObj(pMover) )	return FALSE;

	BeginAIHandler( )

	///////////////////////////////////////////////////////////////////////////////////////////////////
	OnMessage( AIMSG_INIT ) 

	///////////////////////////////////////////////////////////////////////////////////////////////////
	OnMessage( AIMSG_INIT_TARGETCLEAR )		// 타겟을 클리어하고 대기모드로 돌아감.
		
	///////////////////////////////////////////////////////////////////////////////////////////////////
	OnMessage( AIMSG_PROCESS ) 
		MoveProcessRage( msg );
		
	///////////////////////////////////////////////////////////////////////////////////////////////////
	OnMessage( AIMSG_DAMAGE ) 

	///////////////////////////////////////////////////////////////////////////////////////////////////
	OnMessage( AIMSG_COLLISION )
	///////////////////////////////////////////////////////////////////////////////////////////////////
	OnMessage( AIMSG_DIE ) 
	
	///////////////////////////////////////////////////////////////////////////////////////////////////
	OnMessage( AIMSG_DSTDIE ) 
		SendAIMsg( AIMSG_SETSTATE, STATE_IDLE );

	///////////////////////////////////////////////////////////////////////////////////////////////////
	OnMessage( AIMSG_BEGINMOVE )

	///////////////////////////////////////////////////////////////////////////////////////////////////
	OnMessage( AIMSG_ARRIVAL )

	///////////////////////////////////////////////////////////////////////////////////////////////////
	OnMessage( AIMSG_EXIT )	
//		SendAIMsg( AIMSG_SETPROCESS, FALSE );

	EndAIHandler( )
	
	return TRUE;
}

BOOL CAIPet::NotOwnedPetInactivated( void )
{
	CMover *pEatPet		= GetMover();
	CMover *pOwner	= prj.GetMover( m_idOwner ); 

	if( IsInvalidObj( pOwner ) )
	{
		pEatPet->Delete();
		return TRUE;
	}
	if( pOwner->IsDie() )
	{
		pOwner->InactivateEatPet();
		return TRUE;
	}
#ifdef __FIX_PET_ACTIVATE
	else if( !pOwner->IsValidArea( pEatPet, 60 ) )
#else
	else if (!pOwner->IsValidArea(pEatPet, 32))
#endif
	{
#ifdef __FIX_PET_ACTIVATE
		pOwner->InactivateEatPet();
		return TRUE;
#else // __FIX_PET_ACTIVATE
		CItemElem* pItemElem = pOwner->GetVisPetItem();
		pOwner->InactivateEatPet();
		pOwner->ActivateEatPet(pItemElem);
		return TRUE;
#endif // __FIX_PET_ACTIVATE
	}
//#endif // __REACTIVATE_EATPET
	return FALSE;
}

#if __VER >= 12 // __PET_0519
void CAIPet::SetItem( CMover* pPlayer, CItemElem* pItem )
{	// 사용자에게 먹펫 각성 효과 적용
	m_idPetItem		= pItem->m_dwObjId;
	pPlayer->SetDestParamRandomOptExtension( pItem );
	SetSkill( pPlayer, pItem->GetProp() );		// 현재 사용 예 없음
																		// 윤상이 이전 작업 부분을 리팩토링하면서 이곳으로 이동 시킴
}

void CAIPet::SetSkill( CMover* pPlayer, ItemProp* Prop )
{	// 현재 사용 예 없음
	if( Prop->dwActiveSkill != NULL_ID )
	{
		SetSkillId( Prop->dwActiveSkill );
		pPlayer->DoActiveSkill( Prop->dwActiveSkill, 1, pPlayer );
	}
}

void CAIPet::ResetItem( void )
{	// 주인으로부터 먹펫 각성 효과 제거
	CMover* pPlayer		= prj.GetMover( m_idOwner );
	if( IsValidObj( pPlayer ) )
	{
		CItemElem* pItem	= static_cast<CItemElem*>( pPlayer->GetItemId( m_idPetItem ) );
		if( pItem && pItem->IsEatPet() )
		{
			pPlayer->ResetDestParamRandomOptExtension( pItem );
			ResetSkill( pPlayer );	// 사용 예 없음
		}
	}
	m_idPetItem		= NULL_ID;
}

void CAIPet::ResetSkill( CMover* pPlayer )
{	// 사용 예 없음
	if( GetSkillId() != NULL_ID && pPlayer->HasBuff( BUFF_SKILL, (WORD)( GetSkillId() ) ) )
		pPlayer->RemoveBuff( BUFF_SKILL, (WORD)( GetSkillId() ) );
}
#endif	// __PET_0519