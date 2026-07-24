// AccountMgr.cpp: implementation of the CAccountMgr class.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "AccountMgr.h"
#include "..\Resource\lang.h"

//////////////////////////////////////////////////////////////////////

UINT HashKey( const char* key )
{
	UINT nHash = 0;
	while( *key )
		nHash = (nHash<<5) + nHash + *key++;
	return nHash;
}

//////////////////////////////////////////////////////////////////////

CAccountMgr::CAccountMgr()
{
}

CAccountMgr::~CAccountMgr()
{
	list< ACCOUNT_CACHE* >::iterator it;
	for( it = m_cache.begin(); it != m_cache.end(); ++it )
		safe_delete( *it );
}

//////////////////////////////////////////////////////////////////////

#ifdef __V21NetLib
ACCOUNT_CHECK CAccountMgr::Check(const AUTH_INFO& kAuthInfo)
#else
ACCOUNT_CHECK CAccountMgr::Check(DWORD dwIP)
#endif
{
	time_t	tmCur = time( NULL );

	// 캐쉬에서 찾는다.
	list< ACCOUNT_CACHE* >::iterator it;
	for( it = m_cache.begin(); it != m_cache.end(); ++it )
	{
		ACCOUNT_CACHE* pInfo = *it;
#ifdef __V21NetLib
		if (pInfo->m_dwIP == kAuthInfo.dwIP && _tcscmp(pInfo->szAccount, kAuthInfo.AccountInfo.szAccount) == 0)
#else
		if (pInfo->m_dwIP == dwIP)
#endif
		{
			ACCOUNT_CHECK result = CHECK_OK;

			if( pInfo->m_nError >= 3 )
			{
				if(const long nSec = tmCur - pInfo->m_tmError; nSec <= 15 )
					result = CHECK_1TIMES_ERROR;
			}
			m_cache.erase( it );
			m_cache.push_front( pInfo );		// 사용된 것은 앞으로 
			return result;
		}
	}
	
	// MAX보다 크면 - LRU를 재사용 
	//     or       - new로 넣는다. 
	ACCOUNT_CACHE* pInfo = NULL; 
	if( m_cache.size() < 3 )
		pInfo = new ACCOUNT_CACHE;
	else
	{
		pInfo = m_cache.back();					// 가장 덜 사용된 것은 맨 뒤에 남아 있다.
		m_cache.pop_back();
	}

	pInfo->m_nError  = 0;
#ifdef __V21NetLib
	pInfo->m_dwIP = kAuthInfo.dwIP;
	strcpy_s(pInfo->szAccount, _countof(pInfo->szAccount), kAuthInfo.AccountInfo.szAccount);
#else
	pInfo->m_dwIP = dwIP;
#endif
	pInfo->m_tmError = tmCur;

	m_cache.push_front( pInfo );

	return CHECK_OK;
}


#ifndef __V21NetLib
void CAccountMgr::SetError(int nError)
{
	ACCOUNT_CACHE* pInfo = m_cache.front();		// MRU

	if (nError > 0)
		++pInfo->m_nError;
	else
		pInfo->m_nError = 0;

	pInfo->m_tmError = time(NULL);
}
#else

void	CAccountMgr::IncErrorCount()
{
	if (m_cache.empty() == false)
	{
		ACCOUNT_CACHE* pInfo = m_cache.front();

		++pInfo->m_nError;
		pInfo->m_tmError = time(NULL);
	}
}

void	CAccountMgr::ResetErrorCount()
{
	if (m_cache.empty() == false)
	{
		ACCOUNT_CACHE* pInfo = m_cache.front();		// MRU

		pInfo->m_nError = 0;
		pInfo->m_tmError = time(NULL);
	}
}

#endif
/*
int main(int argc, char* argv[])
{

	CAccountMgr mgr;
	ACCOUNT_CHECK check = mgr.Check("tester");
	if( check == CHECK_OK )
	{
		mgr.SetError( 1 );
		check = mgr.Check("tester");
		assert( check == CHECK_1TIMES_ERROR );

		Sleep( 1000 * 16 );

		check = mgr.Check("tester");
		assert( check == CHECK_OK );

		mgr.SetError( 1 );
		mgr.SetError( 1 );
		mgr.SetError( 1 );

		check = mgr.Check("tester");
		assert( check == CHECK_3TIMES_ERROR );

		Sleep( 1000 * 60 * 15 + 1000 );

		check = mgr.Check("tester");
		assert( check == CHECK_OK );
	}

	return 0;
}

*/