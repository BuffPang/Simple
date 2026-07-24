// String format:
//      UNICODE strings are always prefixed by 0xff, 0xfffe
//      if < 0xff chars: len:BYTE, TCHAR chars
//      if >= 0xff characters: 0xff, len:WORD, TCHAR chars
//      if >= 0xfffe characters: 0xff, 0xffff, len:DWORD, TCHARs

#include "StdAfx.h"
#include "Ar.h"

#ifdef __VM_0819
CHeapMng*	CAr::m_pHeapMng		= new CHeapMng( "CAr" );
#else	// __VM_0819
CHeapMng*	CAr::m_pHeapMng		= new CHeapMng;
#endif	// __VM_0819

CAr::CAr( void* lpBuf, u_int nBufSize )
{
	if( lpBuf )
	{
		m_nMode		= load;
		m_lpBufStart	= (LPBYTE)lpBuf;
		m_nBufSize	= nBufSize;
	}
	else
	{
		m_nMode		= store;
#ifndef __V21NetLib
		m_lpBufStart	= m_lpBuf;
#else
		m_lpBufStart = new BYTE[nGrowSize];
#endif
		m_nBufSize	= nGrowSize;
	}
	m_lpBufMax	= m_lpBufStart + m_nBufSize;
	m_lpBufCur	= m_lpBufStart;
}

#ifdef __V21NetLib
CAr::CAr(u_long nBufSize)
{
	if (nBufSize < nGrowSize)
	{
		nBufSize = nGrowSize;
	}

	m_nMode = store;
	m_lpBufStart = new BYTE[nBufSize];

	ASSERT(m_lpBufStart);
	m_nBufSize = nBufSize;
	m_lpBufCur = m_lpBufStart;
	m_lpBufMax = m_lpBufStart + m_nBufSize;
}
#endif



CAr::~CAr()
{
#ifdef __V21NetLib
	if (IsStoring() /*&& ( m_nBufSize > nGrowSize ) */)
	{
		if (m_lpBufStart)
			delete[]m_lpBufStart;
/*#ifdef __VM_0819
		CAr::m_pHeapMng->Free( m_lpBufStart, m_nBufSize );
#else	// __VM_0819
		CAr::m_pHeapMng->Free( m_lpBufStart );
#endif	// __VM_0819*/
	}
#else
	if( IsStoring() && ( m_nBufSize > nGrowSize ) )
	{
#ifdef __VM_0819
		CAr::m_pHeapMng->Free( m_lpBufStart, m_nBufSize );
#else	// __VM_0819
		CAr::m_pHeapMng->Free( m_lpBufStart );
#endif	// __VM_0819
	}
#endif
}

void CAr::Read( void* lpBuf, u_int nSize )
{
	if( nSize == 0 )
		return;
#ifdef __V21NetLib
	if (lpBuf == nullptr)
		return;
	if (IsLoading() == false)
		return;
#else
	ASSERT( IsLoading() );
	ASSERT( lpBuf );
#endif

	if( m_lpBufCur + nSize <= m_lpBufMax )
	{
		memcpy( lpBuf, m_lpBufCur, nSize );
		m_lpBufCur	+= nSize;
	}
	else	// overflow
	{
		memset( lpBuf, 0, nSize );
		m_lpBufCur	= m_lpBufMax;
	}
}

void CAr::Write( const void* lpBuf, u_int nSize )
{
	if( nSize == 0 )
		return;
	
#ifdef __V21NetLib
	if (lpBuf == nullptr)
		return;
	if (IsStoring() == false)
		return;
#else
	ASSERT( IsStoring() );
	ASSERT( lpBuf );
#endif
	CheckBuf( nSize );

	memcpy( m_lpBufCur, lpBuf, nSize );
	m_lpBufCur	+= nSize;
}

// special functions for text file input and output
void CAr::WriteString( LPCTSTR lpsz )
{
#ifdef __V21NetLib
	if (lpsz == nullptr)
		return;

	size_t nLen = _tcslen(lpsz);
	if (nLen >= INT_MAX)
		nLen = 0;

	const u_long nSafeLen = static_cast<u_long>(nLen);
	*this << nSafeLen;
	Write(lpsz, sizeof(TCHAR) * nSafeLen);
#else
	int nLen	= _tcslen( lpsz );
	*this << nLen;
	Write( lpsz, sizeof(TCHAR) * nLen );
#endif
}

LPTSTR CAr::ReadString( LPTSTR lpsz )
{
#ifdef __V21NetLib
	if (lpsz == nullptr)
		return "";

	u_long nLen = 0;
#else
	int nLen;
#endif

	*this >> nLen;
	Read( lpsz, sizeof(TCHAR) * nLen );
#if defined(__CLIENT) || defined(__DBSERVER)
	for( int i=0;i<nLen;i++ )
#ifdef __CLIENT
		if( lpsz[i] == '\x60' )
			lpsz[i] = '\x27';
#else // __CLIENT
#ifdef __DBSERVER
		if( lpsz[i] == '\x27' )
			lpsz[i] = '\x60';
#endif // __DBSERVER
#endif // __CLIENT
#endif // defined(__CLIENT) || defined(__DBSERVER)
	lpsz[nLen] = '\0';
	return lpsz;
}

LPTSTR CAr::ReadString( LPTSTR lpsz, int nBufSize )
{
#ifdef __V21NetLib
	if (lpsz == nullptr)
		return "";

	u_long nLen = 0;
	*this >> nLen;

#ifdef __TestAbso
	if (nBufSize >= nLen)
#else
	if (nLen + 1 <= nBufSize)
#endif
	{
		Read(lpsz, sizeof(TCHAR) * nLen);
#if defined(__CLIENT) || defined(__DBSERVER)
		for (int i = 0; i < nLen; i++)
#ifdef __CLIENT
			if (lpsz[i] == '\x60') lpsz[i] = '\x27';
#else 
#ifdef __DBSERVER
			if (lpsz[i] == '\x27') lpsz[i] = '\x60';
#endif 
#endif 
#endif 
		lpsz[nLen] = _T('\0');
	}
	else
	{
		memset(lpsz, 0, nBufSize);
		m_lpBufCur = m_lpBufMax;
	}

#else
	int nLen;
	*this >> nLen;
	int nReadable	= nBufSize - 1;
	if (nLen > nReadable || nLen < 0)
	{
		memset( (void*)lpsz, 0, nBufSize );
		m_lpBufCur	= m_lpBufMax;
		return lpsz;
	}
	else
	{
		Read( lpsz, sizeof(TCHAR) * nLen );
#if defined(__CLIENT) || defined(__DBSERVER)
		for( int i=0;i<nLen;i++ )
#ifdef __CLIENT
			if( lpsz[i] == '\x60' )
				lpsz[i] = '\x27';
#else // __CLIENT
#ifdef __DBSERVER
			if( lpsz[i] == '\x27' )
				lpsz[i] = '\x60';
#endif // __DBSERVER
#endif // __CLIENT
#endif // defined(__CLIENT) || defined(__DBSERVER)

		lpsz[nLen] = '\0';
		return lpsz;
	}
#endif
}

void CAr::Reserve( u_int nSize )
{
#ifdef __V21NetLib
	ptrdiff_t nOffset = -1;

	ASSERT(nSize > 0);
	if (nSize > 0)
	{
		CheckBuf(nSize);

		nOffset = m_lpBufCur - m_lpBufStart;

		::memset(m_lpBufCur, 0, nSize);
		m_lpBufCur += nSize;
	}
#else
	ASSERT( IsStoring() );
	ASSERT( m_lpBufCur == m_lpBufStart );
	if( nSize <= nGrowSize )
		return;
//	LPBYTE lpBuf	= (LPBYTE) heapAlloc( nSize );
	LPBYTE lpBuf	= (LPBYTE)CAr::m_pHeapMng->Malloc( nSize );
	m_lpBufStart	= lpBuf;

	ASSERT( m_lpBufStart );
	m_nBufSize	= nSize;
	m_lpBufCur	= m_lpBufStart;
	m_lpBufMax	= m_lpBufStart + m_nBufSize;
#endif
}

#ifdef __V21NetLib
bool CAr::IsOverflow(u_long nSize)	const
{
	return (m_lpBufCur + nSize > m_lpBufMax);
}
#endif

void CAr::CheckBuf( u_int nSize )
{
#ifdef __V21NetLib
	if (IsOverflow(nSize) == true)
		Grow();
#else
	if( m_lpBufCur + nSize > m_lpBufMax )
	{
		u_int uOffset	= m_lpBufCur - m_lpBufStart;

//		u_int nExtension	= nGrowSize * ( nSize / nGrowSize + 1 );
		u_int nExtension	= m_nBufSize * 2;
		
		if( m_nBufSize > nGrowSize )
		{
#ifdef __VM_0819
			m_lpBufStart	= (LPBYTE)CAr::m_pHeapMng->Realloc( m_lpBufStart, m_nBufSize + nExtension, m_nBufSize );
#else	// __VM_0819
			m_lpBufStart	= (LPBYTE)CAr::m_pHeapMng->Realloc( m_lpBufStart, m_nBufSize + nExtension );
#endif	// __VM_0819

// 			//	BEGINTEST
// 			Error( "m_nBufSize : %d, Realloc Size : %d", m_nBufSize, m_nBufSize + nExtension );
		}
		else
		{
			LPBYTE lpBuf	= (LPBYTE)CAr::m_pHeapMng->Malloc( m_nBufSize + nExtension );
			memcpy( lpBuf, m_lpBufStart, m_nBufSize );
			m_lpBufStart	= lpBuf;
		}

		ASSERT( m_lpBufStart );

		m_nBufSize	+= nExtension;
		m_lpBufCur	= m_lpBufStart + uOffset;
		m_lpBufMax	= m_lpBufStart + m_nBufSize;
	}
#endif
}

LPBYTE CAr::GetBuffer( int* pnBufSize )
{
	if (const ptrdiff_t nBufSize = m_lpBufCur - m_lpBufStart; nBufSize >= 0 && nBufSize < INT_MAX)
		*pnBufSize = static_cast<int>(nBufSize);
	return m_lpBufStart;
}
#ifdef __V21NetLib
LPBYTE CAr::GetBuffer(u_long* pnBufSize)
{
	if (const ptrdiff_t nBufSize = m_lpBufCur - m_lpBufStart; nBufSize >= 0 && nBufSize < INT_MAX)
		*pnBufSize = static_cast<u_long>(nBufSize);
	return m_lpBufStart;
}

void CAr::Grow()
{
	const ptrdiff_t uOffset = m_lpBufCur - m_lpBufStart;
	if (uOffset >= 0)
	{
		const u_long nExtension = m_nBufSize * 2;

		unsigned char* pTemp = new unsigned char[nExtension];
		memcpy(pTemp, m_lpBufStart, uOffset);
		delete[]m_lpBufStart;

		m_lpBufStart = pTemp;
		m_nBufSize = nExtension;
		m_lpBufCur = m_lpBufStart + uOffset;
		m_lpBufMax = m_lpBufStart + m_nBufSize;
	}
}
#endif

void CAr::Flush( void )
{
#ifdef __V21NetLib
	if (IsStoring())
	{
		m_lpBufCur = m_lpBufStart;
	}
#else
	ASSERT( IsStoring() );
	m_lpBufCur	= m_lpBufStart;
#endif
}

void CAr::ReelIn( u_int uOffset )
{
#ifdef __V21NetLib
	ASSERT(IsStoring());
	ASSERT(m_lpBufStart + uOffset <= m_lpBufCur);
	ASSERT(uOffset <= nGrowSize);

	if (m_nBufSize > nGrowSize)
	{
		unsigned char* pTemp = new unsigned char[nGrowSize];
		::memcpy(pTemp, m_lpBufStart, uOffset);
		delete[]m_lpBufStart;

		m_lpBufStart = pTemp;
		m_nBufSize = nGrowSize;
		m_lpBufMax = m_lpBufStart + m_nBufSize;
	}
	m_lpBufCur = m_lpBufStart + uOffset;
#else
	ASSERT( IsStoring() );
	ASSERT( m_lpBufStart + uOffset <= m_lpBufCur );
#if 1
	if( m_nBufSize > nGrowSize )
	{
#ifdef __VM_0819
		CAr::m_pHeapMng->Free( m_lpBufStart, m_nBufSize );
#else	// __VM_0819
		CAr::m_pHeapMng->Free( m_lpBufStart );
#endif	// __VM_0819
		m_lpBufStart	= m_lpBuf;
		m_nBufSize	= nGrowSize;
		m_lpBufMax	= m_lpBufStart + m_nBufSize;
	}
#endif	// 1
	m_lpBufCur	= m_lpBufStart + uOffset;
#endif
}

void CAr::WriteStringStd(const std::string& str)
{
	int nLen = str.length();
	*this << nLen;
	Write(&str[0], sizeof(char) * nLen);
}
void CAr::WriteStringStd(std::string && str)
{
	int nLen = str.length();
	*this << nLen;
	Write(&str[0], sizeof(char) * nLen);
}

/*
void CAr::WriteStringStd17(std::string_view && str)
{
	int nLen = str.length();
	*this << nLen;
	Write(&str[0], sizeof(char) * nLen);
}
*/

void CAr::ReadStringStd(std::string& str)
{
	int nLen;
	*this >> nLen;
	str.resize(nLen);
	Read(&str[0], sizeof(char) * nLen);
}