#ifndef __SERVERSOCK_H__
#define __SERVERSOCK_H__
#pragma once
#include "clientsock.h"
#include "mymap.h"

#include "SimpleFlyFF.h"
#ifdef __V21NetLib
#include "netv21.h"
#include <map>
#include "dos2.h"
#include "cmclautolock.h"
//#include "cmclcritsec.h"


template< typename T >
class	FLServerSockBase : public CSock, public FLAcceptHandler
{
	private:

	typedef	std::map<DPID, T*> CHILD_LIST;
	typedef typename CHILD_LIST::iterator CHILD_ITER;

	FLAccepter			m_cAccepter;

	CMclCritSec m_AddRemoveLock;
	CHILD_LIST m_mapChild;

	FLStreamProtocol* m_pProtocol;
	CDos2 m_cDOS;

	public:
	FLServerSockBase(FLStreamProtocol* pProtocol)
	{
		m_pProtocol = pProtocol->Clone();
	}
	virtual ~FLServerSockBase()
	{
		Close();

		if (m_pProtocol != NULL)
		{
			m_pProtocol->Release();
			m_pProtocol = NULL;
		}
	}

	bool SendProtocolSync(T* pChild)
	{
		if (pChild->StartProtocol() == false)
		{
			return false;
		}

		return true;
	}

	bool	Send(const char* lpData, u_long dwDataSize, DPID dpidTo)
	{
		if (dpidTo == DPID_ALLPLAYERS)
		{
			CMclAutoLock	Lock(m_AddRemoveLock);

			CHILD_ITER pos = m_mapChild.begin();
			CHILD_ITER end = m_mapChild.end();

			for (; pos != end; ++pos)
			{
				CSock* pChild = pos->second;
				if (pChild != NULL)
			{
					pChild->Send(lpData, dwDataSize, pChild->GetHandle());
			}
		}

			return true;
		}
		else
		{
			CMclAutoLock	Lock(m_AddRemoveLock);
			CSock* pChild = Get(dpidTo);
			if (pChild != NULL)
		{
			if (pChild->Send(lpData, dwDataSize, dpidTo) == true)
				{
				return true;
		}
			}
		}

		return false;
	}

	void	Close()
	{
		m_cAccepter.Destroy();
		CLOSE_SOCKET(m_hSocket);
		CloseAllChild();
	}

	bool	Shutdown(SOCKET hSocket)
	{
		CMclAutoLock Lock(m_AddRemoveLock);
		CSock* pChild = Get(hSocket);
		if (pChild)
		{
			closesocket(pChild->GetHandle());
			return true;
		}
		return false;
	}
	void	ShutdownAddr(DWORD dwAddr)
	{
		CMclAutoLock Lock(m_AddRemoveLock);
		CHILD_ITER pos = m_mapChild.begin();
		CHILD_ITER end = m_mapChild.end();

		for (; pos != end; ++pos)
		{
			CSock* pChild = pos->second;
			if (pChild->GetPeerAddr(pChild->GetID()) == dwAddr)
			{
				shutdown(pChild->GetHandle(), SD_BOTH);
		}
	}
	}
	bool	CloseConnection(SOCKET hSocket)
	{
		return CloseChild(hSocket);
	}

	bool	GetPeerAddr(DPID dpid, char* lpAddr, size_t cchAddr)
	{
		ASSERT(lpAddr);

		CMclAutoLock Lock(m_AddRemoveLock);
		CSock* pChild = Get(dpid);
		if (pChild != NULL)
		{
			return pChild->GetPeerAddr(dpid, lpAddr, cchAddr);
		}

		if (lpAddr != NULL && cchAddr > 0)
		{
			*lpAddr = '\0';
	}

		return false;
	}
	DWORD	GetPeerAddr(DPID dpid)
	{
		CMclAutoLock Lock(m_AddRemoveLock);
		CSock* pChild = Get(dpid);
		if (pChild != NULL)
		{
			return pChild->GetPeerAddr(dpid);
		}

		return 0;
	}

	DWORD	GetDebugInfo(SOCKET hSocket)
	{
		CMclAutoLock Lock(m_AddRemoveLock);
		CSock* pChild = Get(hSocket);
		if (pChild != NULL)
		{
			return pChild->GetDebugInfo(hSocket);
		}

		return 0;
	}

	CSock* Get(SOCKET hSocket)
	{
		CHILD_ITER i = m_mapChild.find(hSocket);
		if (i != m_mapChild.end())
	{
			return i->second;
	}

		return NULL;
	}

	protected:

	bool	Accept(const char* lpAddr, WORD wPort)
	{
		if (m_cAccepter.Create(this, lpAddr, wPort) == false)
	{
			return false;
		}

		if (m_cAccepter.Start(this) == false)
		{
			m_cAccepter.Destroy();
			CLOSE_SOCKET(m_hSocket);
			return false;
		}
		return true;
	}

	bool	CheckDOS(SOCKET hSocket, DWORD dwAddr)
		{
		int i = m_cDOS.IsOver(dwAddr);
		if (i < 0)
		{	// close
			ShutdownAddr(dwAddr);
			return false;
		}
		else if (i > 0)
		{	// close this socket
			CLOSE_SOCKET(hSocket);
			return false;
		}
		return true;
	}

	T* AddChild(SOCKET hSocket)
	{
		T* pChild = new T(m_pProtocol);
		pChild->Attach(hSocket);
		pChild->SetID(DPID_SERVERPLAYER);
		pChild->SetPeerID(hSocket);

		CMclAutoLock Lock(m_AddRemoveLock);

		CHILD_ITER i = m_mapChild.find(hSocket);
		if (i != m_mapChild.end())
		{
			CSock* ptr = i->second;
			ptr->Detach();

			m_mapChild.erase(i);
			SAFE_DELETE(ptr);
		}

		m_mapChild.insert(CHILD_LIST::value_type(hSocket, pChild));
		return pChild;
	}

	bool CloseChild(SOCKET hSocket)
	{
		CMclAutoLock Lock(m_AddRemoveLock);

		CHILD_ITER i = m_mapChild.find(hSocket);
		if (i != m_mapChild.end())
		{
			CSock* pChild = i->second;
			m_mapChild.erase(i);

			pChild->Close();
			SAFE_DELETE(pChild);
			return true;
		}
		return false;
	}

	void CloseAllChild()
	{
		CMclAutoLock Lock(m_AddRemoveLock);

		CHILD_ITER pos = m_mapChild.begin();
		CHILD_ITER end = m_mapChild.end();

		for (; pos != end; ++pos)
		{
			CSock* pChild = pos->second;

			pChild->Close();
			SAFE_DELETE(pChild);
		}
		m_mapChild.clear();
	}

};


class CServerSock : public FLServerSockBase<CClientSock>
{
	private:

	HANDLE* m_phCompletionPort;
	u_long	m_uIoWorker;

	public:
	explicit CServerSock(FLStreamProtocol* pProtocol);
	virtual	~CServerSock();

	bool	StartServer(const char* lpAddr, WORD wPort, HANDLE* phCompletionPort, u_long uIoWorker);

	void	OnAccept(SOCKET hSocket, DWORD dwAddr);
	bool OnNewChild(SOCKET hSocket, DWORD dwAddr);

	HANDLE GetCompletionPort(u_long iIoWorker) const;
	int	 GetIoWorkerCount() const;

};

#else


#ifdef __NEWDPMNG
typedef struct _socklist : public OVERLAPPED
{
	SOCKET	sock;
	int		iIndex;
}	Socklist, * PSocklist;
#define	MAX_IO_PEND	128		// maximum pending I/0 requests
#define	PADDED_ADDR_SIZE	sizeof(SOCKADDR_IN)+16
#define	MAX_BYTES	2000
#endif	// __NEWDPMNG

#ifdef __STL_0402
class CMapChild : public std::map<DPID, CClientSock*>
{
	public:
	CMapChild() {}
	virtual	~CMapChild() {}
	void	Lock(void) { m_AddRemoveLock.Enter(); }
	void	Unlock(void) { m_AddRemoveLock.Leave(); }
	public:
	CMclCritSec		m_AddRemoveLock;
};
#endif	// __STL_0402

class CServerSock : public CSock
{
	public:
#ifndef __NEWDPMNG
	HANDLE	m_hListenThread;
	HANDLE	m_hClose;
	WSAEVENT	m_hListen;
#else	// __NEWDPMNG
	HANDLE	m_hAcptThread;
	HANDLE	m_hIocpAcpt;
	Socklist	m_socklist[MAX_IO_PEND];
	BOOL	AcptRequest(int iIndex);
#endif	// __NEWDPMNG

#ifdef __STL_0402
	CMapChild	m_mapChild;
#else	// __STL_0402
	CMyMap<CClientSock*>	m_mapChild;
#endif	// __STL_0402

	HANDLE* m_phCompletionPort;
	u_long	m_uIoWorker;
#ifdef __CRC
	DWORD	m_dwcrc;
#endif	// __CRC
	BUFFER_TYPE		m_nBufferType;

	public:
	//	Constructions
#ifdef __CRC
	CServerSock(DWORD dwcrc);
#else	// __CRC
	CServerSock(BUFFER_TYPE nBufferType);
#endif	// __CRC
	virtual	~CServerSock();
//	Operations
	BOOL	Listen(void);

	HANDLE	GetListenHandle(void);
	HANDLE	GetCloseHandle(void);

	HANDLE	GetCompletionPort(int iIoWorker);
	BOOL	StartServer(HANDLE* phCompletionPort, u_long uIoWorker);
	int		GetIoWorkerCount(void);
	CClientSock* AddChild(SOCKET hSocket);
	BOOL	CloseChild(SOCKET hSocket);
	void	CloseAllChild(void);
#ifdef __DOS1101
	void	ShutdownAddr(DWORD dwAddr);
#endif	// __DOS1101
	HRESULT	GetPeerAddr(SOCKET hSocket, u_long* paddr);
	BOOL	AllocAndAssoc(SOCKET hSocket, DWORD dwAddr);

//	Override
	virtual	void	Close(void);
	virtual	BOOL	CloseConnection(SOCKET hSocket);
	virtual	BOOL	Shutdown(SOCKET hSocket);
#ifdef __INFO_SOCKLIB0516
	virtual	DWORD	GetDebugInfo(SOCKET hSocket);
#endif	// __INFO_SOCKLIB0516
	virtual	void	Send(char* lpData, DWORD dwDataSize, DPID dpidTo);
	virtual	HRESULT	GetPeerAddr(DPID dpid, LPVOID lpAddr, LPDWORD lpdwSize);
	virtual DWORD	GetPeerAddr(DPID dpid);
	virtual	CSock* Get(SOCKET hSocket);
};

#ifndef __NEWDPMNG
inline HANDLE CServerSock::GetListenHandle(void) { return m_hListen; }
inline HANDLE CServerSock::GetCloseHandle(void) { return m_hClose; }
#endif	// __NEWDPMNG

inline HANDLE CServerSock::GetCompletionPort(int iIoWorker) { ASSERT(m_phCompletionPort);	return m_phCompletionPort[iIoWorker]; }

inline int CServerSock::GetIoWorkerCount(void) { return m_uIoWorker; }

inline CSock* CServerSock::Get(SOCKET hSocket)
{
#ifdef __STL_0402
	CMapChild::iterator i = m_mapChild.find(hSocket);
	if (i != m_mapChild.end())
		return i->second;
	return NULL;
#else	// __STL_0402
	CClientSock* pChild;
	if (m_mapChild.Lookup(hSocket, pChild))
		return pChild;
	return NULL;
#endif	// __STL_0402
}
#endif
#endif //__SERVERSOCK_H__