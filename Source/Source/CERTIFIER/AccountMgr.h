// AccountMgr.h: interface for the CAccountMgr class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_ACCOUNTMGR_H__57A5D903_C611_4722_99DD_AAA9FB5A8D57__INCLUDED_)
#define AFX_ACCOUNTMGR_H__57A5D903_C611_4722_99DD_AAA9FB5A8D57__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
#ifdef __V21NetLib
#include "dbmanager.h"
#endif


enum ACCOUNT_CHECK {
	CHECK_OK,				// 틀린 적이 없거나, 처음 
	CHECK_1TIMES_ERROR,		// 1회 틀림
	CHECK_3TIMES_ERROR,		// 3회 틀림 
};

struct ACCOUNT_CACHE 
{
#ifdef __V21NetLib
	TCHAR	szAccount[MAX_ACCOUNT];
#endif
	DWORD	m_dwIP;
	int		m_nError;
	time_t	m_tmError;
#ifdef __V21NetLib
	ACCOUNT_CACHE()
	{
		szAccount[0] = '\0';
		m_dwIP = 0;
		m_nError = 0;
		m_tmError = 0;
	}
#endif
};


class CAccountMgr
{
public:
	list< ACCOUNT_CACHE* >	m_cache;		// LRU로 유지되는 캐쉬 정보 

public:
	CAccountMgr();
	~CAccountMgr();

#ifdef __V21NetLib
	ACCOUNT_CHECK Check(const AUTH_INFO& kAuthInfo);
	void IncErrorCount();
	void ResetErrorCount();
#else
	ACCOUNT_CHECK	Check(DWORD dwIP);

	void			SetError(int nError);
#endif
};

#endif // !defined(AFX_ACCOUNTMGR_H__57A5D903_C611_4722_99DD_AAA9FB5A8D57__INCLUDED_)
