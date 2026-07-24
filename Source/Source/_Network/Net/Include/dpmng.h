#ifndef __DPMNG_H__
#define __DPMNG_H__

#pragma once

#include "dpsock.h"
#include "ar.h"
#include "mymap.h"
#ifdef __V21NetLib
#include "netv21.h"


extern	BOOL	InitializeNetLib();
extern	void	UninitializeNetLib();

#define LOAD_WS2_32_DLL	\
	WSADATA wsaData;	\
	int err;	\
	err	= WSAStartup( 0x0202, &wsaData );	\
	if( err == SOCKET_ERROR )	\
	{	\
		TRACE( "WSAStartup() failed with error %ld\n", WSAGetLastError() );	\
		return FALSE;	\
	}

#define UNLOAD_WS2_32_DLL	\
	WSACleanup();



#define BEFORESEND( ar, dw )	\
	CAr ar;	\
	u_long nBufSize;	\
	ar << dw;

#define	BEFORESENDSOLE( ar, dw, dpid_ )	\
	CAr ar;		\
	u_long nBufSize;	\
	ar << dpid_ << (dw);

#define BEFORESENDDUAL( ar, dw, dpid_, dpid__ )	\
	CAr ar;		\
	u_long nBufSize;	\
	ar << dpid_ << dpid__ << dw;

#define	SEND( ar, pDPMng, idTo ) \
	LPBYTE lpBuf	= ar.GetBuffer( &nBufSize );	\
	(pDPMng)->Send( lpBuf, nBufSize, idTo );

#define GETTYPE(ar)		\
	DWORD dw;	\
	ar >> dw;


/*#define	USES_PFNENTRIES( theClass, theParameters )	\
	private:	\
	typedef	theClass thisClass;	\
	typedef	void (theClass::*PACKET_HANDLER_FUNC) (theParameters) ;	\
	std::map<DWORD, PACKET_HANDLER_FUNC >	m_pfnEntries;	\
	PACKET_HANDLER_FUNC theClass::GetHandler( DWORD dwType ) 	\
	{	\
		std::map< DWORD, PACKET_HANDLER_FUNC >::iterator i = m_pfnEntries.find( dwType );	\
		if( i != m_pfnEntries.end() )	\
			return i->second;	\
		return nullptr;	\
	}*/


#define	USES_PFNENTRIES	\
		private:	\
		typedef	void (theClass::*PACKET_HANDLER_FUNC) (theParameters) ;	\
		std::map<unsigned long, PACKET_HANDLER_FUNC>	m_pfnEntries;	\
		void ( theClass::*GetHandler(unsigned long dwType)) (theParameters)	\
			{	\
				std::map<DWORD, PACKET_HANDLER_FUNC>::iterator i = m_pfnEntries.find( dwType );	\
				if( i != m_pfnEntries.end() )	\
					return i->second;	\
				return nullptr;	\
			}

#ifdef __V21NetLib
#define BEGIN_MSG
#else
#define BEGIN_MSG	\
		void ( theClass::*pfn )( theParameters );
#endif

#define	ON_MSG( dwKey, hndlr )	\
		m_pfnEntries.insert( std::map<DWORD, PACKET_HANDLER_FUNC>::value_type( dwKey, hndlr ) );
	//m_pfnEntries.insert( std::map< DWORD, PACKET_HANDLER_FUNC >::value_type( dwKey, &thisClass::hndlr ) );

class CDPMng
{
	private:
	CDPSock* m_pDPSock;
	HANDLE	m_hRecvThread;
	HANDLE	m_hClose;

	FLStreamProtocol* m_pProtocol;

	public:
	//	Constructions
	CDPMng();
	virtual	~CDPMng();
//	Operations
	HANDLE	GetRecvHandle(void);
	HANDLE	GetCloseHandle(void);
	BOOL	CreateDPObject(FLStreamProtocol* pProtocol, BOOL bSingleThreaded = FALSE);
	BOOL	DeleteDPObject(void);
	void	SetConnectionInfo(const char* szIP, WORD wPort = 0);
	BOOL	ReceiveMessage(void);

	BOOL	JoinSession(FLStreamProtocol* pProtocol, u_long uWaitingTime);
	BOOL	ConnectToServer(LPCSTR lpConnection, WORD wPort, FLStreamProtocol* pProtocol, BOOL bSingleThreaded = FALSE, u_long uWaitingTime = 10000);

	BOOL	CreateSession(FLStreamProtocol* pProtocol);
	BOOL	StartServer(const char* szIP, WORD wPort, FLStreamProtocol* pProtocol, BOOL bSingleThreaded = FALSE);

	BOOL	Send(LPVOID lpData, DWORD dwDataSize, DPID dpidTo);
	BOOL	DestroyPlayer(DPID dpid);

	DWORD	GetDebugInfo(DPID dpid);

	void	GetHostAddr(LPSTR lpAddr, size_t cchAddr);
	void	GetPlayerAddr(DPID dpid, char* lpAddr, size_t cchAddr);
	DWORD	GetPlayerAddr(DPID dpid);


//	Override
	virtual	void	SysMessageHandler(LPDPMSG_GENERIC lpMsg, DWORD dwMsgSize, DPID idFrom) = 0;
	virtual	void	UserMessageHandler(LPDPMSG_GENERIC lpMsg, DWORD dwMsgSize, DPID idFrom) = 0;
};

inline HANDLE CDPMng::GetRecvHandle(void)
{
	return	m_pDPSock->GetRecvHandle();
}

inline HANDLE CDPMng::GetCloseHandle(void)
{
	return m_hClose;
}

inline BOOL	CDPMng::ConnectToServer(LPCSTR lpConnection, WORD wPort, FLStreamProtocol* pProtocol, BOOL bSingleThreaded, u_long uWaitingTime)
{
	if (CreateDPObject(pProtocol, bSingleThreaded) == TRUE)
	{
		SetConnectionInfo(lpConnection, wPort);
		if (JoinSession(pProtocol, uWaitingTime) == TRUE)
		{
			return TRUE;
		}
	}

	return FALSE;
}

inline BOOL CDPMng::StartServer(const char* szIP, WORD wPort, FLStreamProtocol* pProtocol, BOOL bSingleThreaded)
{
	if (CreateDPObject(pProtocol, bSingleThreaded) == TRUE)
	{
		SetConnectionInfo(szIP, wPort);
		if (CreateSession(pProtocol) == TRUE)
		{
			return TRUE;
		}
	}

	return FALSE;
}

inline BOOL CDPMng::Send(LPVOID lpData, DWORD dwDataSize, DPID dpidTo)
{
	if (!m_pDPSock)
		return FALSE;
	return m_pDPSock->Send(static_cast<char*>(lpData), dwDataSize, dpidTo);
}

#else

extern void UninitializeNetLib();
extern BOOL InitializeNetLib();
extern	void	TestNetLib( const char* lpAddr, u_short uPort );

#define LOAD_WS2_32_DLL	\
	WSADATA wsaData;	\
	int err;	\
	err	= WSAStartup( 0x0202, &wsaData );	\
	if( err == SOCKET_ERROR )	\
	{	\
		TRACE( "WSAStartup() failed with error %ld\n", WSAGetLastError() );	\
		return FALSE;	\
	}

#define UNLOAD_WS2_32_DLL	\
	WSACleanup();

#define BEFORESEND( ar, dw )	\
	CAr ar;	\
	int nBufSize;	\
	ar << dw;

#define	BEFORESENDSOLE( ar, dw, dpid_ )	\
	CAr ar;		\
	int nBufSize;	\
	ar << dpid_ << dw;

#define BEFORESENDDUAL( ar, dw, dpid_, dpid__ )	\
	CAr ar;		\
	int nBufSize;	\
	ar << dpid_ << dpid__ << dw;

#define	SEND( ar, pDPMng, idTo ) \
	LPBYTE lpBuf	= ar.GetBuffer( &nBufSize );	\
	(pDPMng)->Send( (LPVOID)lpBuf, nBufSize, idTo );

#define GETTYPE(ar)		\
	DWORD dw;	\
	ar >> dw;

#ifdef __STL_0402
	#define	USES_PFNENTRIES	\
		private:	\
		map<DWORD, void (theClass::*)( theParameters )>	m_pfnEntries;	\
		void ( theClass::*GetHandler( DWORD dwType ) )( theParameters )	\
			{	\
				map<DWORD, void (theClass::*)( theParameters )>::iterator i = m_pfnEntries.find( dwType );	\
				if( i != m_pfnEntries.end() )	\
					return i->second;	\
				return NULL;	\
			}
				
	#define BEGIN_MSG	\
		void ( theClass::*pfn )( theParameters );

	#define	ON_MSG( dwKey, hndlr )	\
		pfn		= hndlr;	\
		m_pfnEntries.insert( map<DWORD, void (theClass::*)( theParameters )>::value_type( dwKey, pfn ) );

#else	// __STL_0402
	#define	USES_PFNENTRIES	\
		private:	\
		CMyMap<void (theClass::*)( theParameters )>	m_pfnEntries;	\
		void ( theClass::*GetHandler( DWORD dwType ) )( theParameters )	\
			{ void ( theClass::*pfn )( theParameters );	return ( m_pfnEntries.Lookup( dwType, pfn ) ? pfn : NULL ); }

	#define BEGIN_MSG	\
		m_pfnEntries.SetSize( 64, 128, 64 );	\
		void ( theClass::*pfn )( theParameters );

	#define	ON_MSG( dwKey, hndlr )	\
		pfn		= hndlr;	\
		m_pfnEntries.SetAt( dwKey, pfn );
#endif	// __STL_0402

class CDPMng
{
private:
	CDPSock*	m_pDPSock;
	HANDLE	m_hRecvThread;
	HANDLE	m_hClose;
public:
//	Constructions
	CDPMng();
	virtual	~CDPMng();
//	Operations
	HANDLE	GetRecvHandle( void );
	HANDLE	GetCloseHandle( void );
	BOOL	CreateDPObject( BOOL bSingleThreaded = FALSE );
	BOOL	DeleteDPObject( void );
	BOOL	InitConnection( LPVOID lpConnection, u_short uPort = 0 );
	BOOL	ReceiveMessage( void );

#ifdef __CRC
	BOOL	CreateSession( LPCSTR lpSession, DWORD dwcrc = 0 );
	BOOL	JoinSession( LPCSTR lpSession, DWORD dwcrc = 0, u_long uWaitingTime = 10000 );
	BOOL	StartServer( u_short uPort, BOOL bSingleThreaded = FALSE, DWORD dwcrc = 0 );
	BOOL	ConnectToServer( LPCSTR lpConnection, u_short uPort, BOOL bSingleThreaded = FALSE, DWORD dwcrc = 0, u_long uWaitingTime = 10000 );
#else	// __CRC
	BOOL	CreateSession( LPCSTR lpSession, BUFFER_TYPE nBufferType = BUFFER_TYPE_5BYTE );
	BOOL	JoinSession( LPCSTR lpSession, BUFFER_TYPE nBufferType = BUFFER_TYPE_5BYTE );
	BOOL	StartServer( u_short uPort, BOOL bSingleThreaded = FALSE, BUFFER_TYPE nBufferType = BUFFER_TYPE_5BYTE );
	BOOL	ConnectToServer( LPCSTR lpConnection, u_short uPort, BOOL bSingleThreaded = FALSE, BUFFER_TYPE nBufferType = BUFFER_TYPE_5BYTE );
#endif	// __CRC
	BOOL	Send( LPVOID lpData, DWORD dwDataSize, DPID dpidTo );
	BOOL	DestroyPlayer( DPID dpid );

#ifdef __INFO_SOCKLIB0516
	DWORD	GetDebugInfo( DPID dpid );
#endif	// __INFO_SOCKLIB0516

	void	GetHostAddr( LPSTR lpAddr );
	void	GetPlayerAddr( DPID dpid, LPSTR lpAddr );
	DWORD	GetPlayerAddr( DPID dpid );


//	Override
	virtual	void	SysMessageHandler( LPDPMSG_GENERIC lpMsg, DWORD dwMsgSize, DPID idFrom )		= 0;
	virtual	void	UserMessageHandler( LPDPMSG_GENERIC lpMsg, DWORD dwMsgSize, DPID idFrom )	= 0;
};

inline HANDLE CDPMng::GetRecvHandle( void )
{	
	return	m_pDPSock->GetRecvHandle();	
}

inline HANDLE CDPMng::GetCloseHandle( void )
{	
	return m_hClose;	
}

#ifdef __CRC
	inline BOOL CDPMng::StartServer( u_short uPort, BOOL bSingleThreaded, DWORD dwcrc )
	{	
		return( CreateDPObject( bSingleThreaded ) && 
			    InitConnection( (LPVOID)NULL, uPort ) && 
				CreateSession( NULL, dwcrc ) );	
	}
	inline BOOL CDPMng::ConnectToServer( LPCSTR lpConnection, u_short uPort, BOOL bSingleThreaded, DWORD dwcrc, u_long uWaitingTime )
	{	
		return( CreateDPObject( bSingleThreaded ) && 
			    InitConnection( (LPVOID)lpConnection, uPort ) && 
				JoinSession( NULL, dwcrc, uWaitingTime ) );	
	}
#else	
	inline BOOL CDPMng::StartServer( u_short uPort, BOOL bSingleThreaded, BUFFER_TYPE nBufferType )
	{	
		return( CreateDPObject( bSingleThreaded ) && 
			    InitConnection( (LPVOID)NULL, uPort ) && 
				CreateSession( NULL, nBufferType ) );	
	}
	inline BOOL CDPMng::ConnectToServer( LPCSTR lpConnection, u_short uPort, BOOL bSingleThreaded, BUFFER_TYPE nBufferType )
	{	
		return( CreateDPObject( bSingleThreaded ) && 
			    InitConnection( (LPVOID)lpConnection, uPort ) && 
				JoinSession( NULL, nBufferType ) );	
	}
#endif	// __CRC

inline BOOL CDPMng::Send( LPVOID lpData, DWORD dwDataSize, DPID dpidTo )
{	
	if( !m_pDPSock )
		return FALSE;
	return m_pDPSock->Send( (char*)lpData, dwDataSize, dpidTo );
}
#endif

#endif //__DPMNG_H__