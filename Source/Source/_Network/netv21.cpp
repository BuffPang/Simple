#include "StdAfx.h"
#include "netv21.h"

#include "Net/Include/sock.h"


FLSystemInfo::FLSystemInfo()
{
	SYSTEM_INFO* pSysInfo = this;
	::memset(pSysInfo, 0, sizeof(*pSysInfo));

	if (FLIsWow64() == false)
	{
		::GetSystemInfo(pSysInfo);
	}
	else
	{
#if _WIN32_WINNT >= 0x0501
		::GetNativeSystemInfo(pSysInfo);
#else
		::GetSystemInfo(pSysInfo);
#endif
	}
}



void FLXOR(BYTE& byKeyIndex, LPBYTE pOutput, LPBYTE pInput, const int nSize, const unsigned char* pXORTable)
{
	for (int i = 0; i < nSize; ++i)
	{
		pOutput[i] = pInput[i] ^ pXORTable[byKeyIndex];
		++byKeyIndex;
	}
}


unsigned int __stdcall AcceptThread(LPVOID lpParam)
{
	FLAccepter* pAccepter = static_cast<FLAccepter*>(lpParam);
	if (pAccepter == nullptr)
	{
		return 0;
	}

	pAccepter->DoAccept();
	return 0;
}


FLAccepter::FLAccepter()
{
	m_hListenThread = nullptr;
	m_hClose = nullptr;
	m_hListen = WSA_INVALID_EVENT;

	m_hListenSocket = INVALID_SOCKET;
	m_pHandler = nullptr;
}

FLAccepter::~FLAccepter()
{
	Stop();
}

bool FLAccepter::Create(CSock* pSock, const char* lpAddr, WORD wPort)
{
	SOCKET hSocket = CSock::CreateSocket();
	if (hSocket == INVALID_SOCKET)
	{
		const int err = WSAGetLastError();
		pSock->SetDebugInfo(err);

		Error("CSock::CreateSocket  IP: %s, Port: %d, Err: %d", lpAddr, wPort, WSAGetLastError());
		return false;
	}

	int reuse = 1;
	setsockopt(hSocket, SOL_SOCKET, SO_REUSEADDR, reinterpret_cast<const char*>(&reuse), sizeof(reuse));

	SOCKADDR_IN sin;
	sin.sin_family = AF_INET;
	if (lpAddr == nullptr || strlen(lpAddr) == 0)
	{
		sin.sin_addr.s_addr = htonl(INADDR_ANY);
	}
	else
	{
		sin.sin_addr.s_addr = inet_addr(lpAddr);
	}

	sin.sin_port = htons(wPort);
	if (::bind(hSocket, reinterpret_cast<const struct sockaddr*>(&sin), sizeof(sin)) == SOCKET_ERROR)
	{
		const int err = WSAGetLastError();
		pSock->SetDebugInfo(err);

		CLOSE_SOCKET(hSocket);

		Error("bind IP: %s, Port: %d, Err: %d", lpAddr, wPort, err);
		return false;
	}

	if (listen(hSocket, SOMAXCONN) == SOCKET_ERROR)
	{
		int err = WSAGetLastError();
		pSock->SetDebugInfo(err);

		CLOSE_SOCKET(hSocket);

		Error("listen  IP: %s, Port: %d, Err: %d", lpAddr, wPort, err);
		return false;
	}

	pSock->Attach(hSocket);
	m_hListenSocket = hSocket;
	return true;
}

void	FLAccepter::Destroy()
{
	Stop();
	m_hListenSocket = INVALID_SOCKET;
}

bool	FLAccepter::Start(FLAcceptHandler* pHandler)
{
	m_hListen = WSACreateEvent();
	ASSERT(m_hListen != WSA_INVALID_EVENT);
	if (m_hListen == WSA_INVALID_EVENT)
	{
		return false;
	}

	m_hClose = CreateEvent(nullptr, FALSE, FALSE, NULL);
	ASSERT(m_hClose);
	if (m_hClose == nullptr)
	{
		return false;
	}

	DWORD dwThreadId;
	m_hListenThread = chBEGINTHREADEX(NULL, 0, AcceptThread, this, NULL, &dwThreadId);
	ASSERT(m_hListenThread);
	if (m_hListenThread == nullptr)
	{
		return false;
	}

	if (WSAEventSelect(m_hListenSocket, m_hListen, FD_ACCEPT | FD_CONNECT) == SOCKET_ERROR)
	{
		return false;
	}

	m_pHandler = pHandler;
	return true;
}

void	FLAccepter::Stop()
{
	CLOSE_WSAEVENT(m_hListen);
	CLOSE_THREAD(m_hListenThread, m_hClose);

	m_pHandler = nullptr;
}

void	FLAccepter::DoAccept()
{
	HANDLE handle[2] = { nullptr, };
	handle[0] = m_hClose;
	handle[1] = m_hListen;

#pragma	warning( push )
#pragma warning( disable : 4127 )
	while (true)
#pragma	warning( pop )
	{
		const DWORD dw = WaitForMultipleObjects(_countof(handle), handle, FALSE, INFINITE);
		switch (dw)
		{
			case (WAIT_OBJECT_0):	// close event
				return;

			case (WAIT_OBJECT_0 + 1):	// accept event
			{
				WSANETWORKEVENTS ne;
				if (WSAEnumNetworkEvents(m_hListenSocket, m_hListen, &ne) == SOCKET_ERROR)
				{
					Error("WSAEnumNetworkEvents ListenSocket: %d", m_hListenSocket);
					break;
				}

				if (ne.lNetworkEvents != FD_ACCEPT)
				{
					Error("ne.lNetworkEvents != FD_ACCEPT");
					break;
				}

				SOCKADDR_IN addr = {};
				int nSize = sizeof(addr);

				const SOCKET hSocket = WSAAccept(m_hListenSocket, reinterpret_cast<SOCKADDR*>(&addr), &nSize, nullptr, 0);
				if (hSocket == INVALID_SOCKET)
				{
					Error("WSAAccept Err: %d", WSAGetLastError());
					break;
				}

				const DWORD dwAddr = addr.sin_addr.S_un.S_addr;
				OnAccept(hSocket, dwAddr);
				break;
			}

			case WAIT_TIMEOUT:
			default:
				break;
		}
	}
}

void	FLAccepter::OnAccept(SOCKET hSocket, const DWORD dwAddr)
{
	if (m_pHandler != nullptr)
	{
		m_pHandler->OnAccept(hSocket, dwAddr);
	}
}




FLConnecter::FLConnecter()
= default;


bool	FLConnecter::Connect(CSock* pSock, const char* lpAddr, WORD wPort)
{
	SOCKET hSocket = CSock::CreateSocket();
	if (hSocket == INVALID_SOCKET)
	{
		const int err = WSAGetLastError();
		pSock->SetDebugInfo(err);

		Error("[FLConnector] CSock::CreateSocket lpAddr : %s, Port : %d, Err : %d", lpAddr, wPort, err);
		return false;
	}

	SOCKADDR_IN sin = {};

	sin.sin_family = AF_INET;
	sin.sin_addr.s_addr = inet_addr(lpAddr);
	sin.sin_port = htons(wPort);

	if (sin.sin_addr.s_addr == INADDR_NONE)
	{
		if (const hostent* lphost = gethostbyname(lpAddr))
			sin.sin_addr.s_addr = reinterpret_cast<LPIN_ADDR>(lphost->h_addr)->s_addr;
		else
		{
			pSock->SetDebugInfo(WSAEINVAL);
			WSASetLastError(WSAEINVAL);
			CLOSE_SOCKET(hSocket);

			Error("[FLconnector] gethostbyname IP: %s, Port: %d, Err: %d", lpAddr, wPort, WSAGetLastError());
			return false;
		}
	}

	if (connect(hSocket, reinterpret_cast<LPSOCKADDR>(&sin), sizeof(sin)) == SOCKET_ERROR)
	{
		const int err = WSAGetLastError();
		if (err == WSAEWOULDBLOCK)
		{
			return TRUE;
		}

		pSock->SetDebugInfo(err);
		Error("[FLCONNECTOR] connect IP: %s, Port: %d, Err: %d", lpAddr, wPort, err);

		CLOSE_SOCKET(hSocket);
		return false;
	}

	pSock->Attach(hSocket);
	return true;
}




constexpr char HEADERMARK = '^';		// Normal message header
#pragma pack( 1 )
struct	T_NORMAL_HEADER
{
	BYTE	byMark;
	DWORD	dwSize;

	T_NORMAL_HEADER()
	{
		byMark = HEADERMARK;
		dwSize = 0;
	}
};
#pragma pack()


FLStreamProtocol* FLNormalProtocol::GetInstance()
{
	static FLNormalProtocol xNormalProtocol;
	return &xNormalProtocol;
}

FLNormalProtocol::FLNormalProtocol() = default;
FLNormalProtocol::~FLNormalProtocol() = default;

bool	FLNormalProtocol::FetchStream(CBuffer** pBuffer, CBufferQueue* pQueue)
{
	u_long nRemnant = 0;
	LPBYTE ptr = (*pBuffer)->GetReadableBuffer(&nRemnant);

#pragma	warning( push )
#pragma warning( disable : 4127 )
	while (true)
#pragma	warning( pop )
	{
		if (nRemnant < sizeof(T_NORMAL_HEADER))
		{
			if ((*pBuffer)->GetBlockCount() > 0)
			{
				CBuffer* pOld = (*pBuffer);

				(*pBuffer) = CBufferFactory::GetInstance().CreateBuffer(MAX_BUFFER);
				if ((*pBuffer) == nullptr)
				{
					*pBuffer = pOld;
					Error("Buffer allocation failure");
					return false;
				}

				(*pBuffer)->Write(ptr, nRemnant);
				pOld->CutTail(nRemnant);
				pQueue->AddTail(pOld);
			}
			return true;
		}

		// header mark check
		T_NORMAL_HEADER* pHeader = reinterpret_cast<T_NORMAL_HEADER*>(ptr);
		if (pHeader->byMark != HEADERMARK)
		{
			Error("Header Mark Error: Mark: %d, RecvMark: %d", HEADERMARK, pHeader->byMark);
			return false;
		}

		const u_long uPacketSize = sizeof(*pHeader) + pHeader->dwSize;
		if (nRemnant < uPacketSize)
		{
			if (uPacketSize > (*pBuffer)->GetSize() || (*pBuffer)->GetBlockCount() > 0)
			{
				CBuffer* pOld = (*pBuffer);

				(*pBuffer) = CBufferFactory::GetInstance().CreateBuffer(uPacketSize);
				if ((*pBuffer) == nullptr)
				{
					*pBuffer = pOld;

					Error("Buffer Allocation Failure Size: %d", uPacketSize);
					return false;
				}

				(*pBuffer)->Write(ptr, nRemnant);
				pOld->CutTail(nRemnant);

				if (pOld->GetBlockCount() > 0)
				{
					pQueue->AddTail(pOld);
				}
				else
				{
					SAFE_DELETE(pOld);
				}
			}
			return true;
		}
		(*pBuffer)->IncBlockCount();
		nRemnant -= (uPacketSize);
		ptr += (uPacketSize);
	}
}

bool	FLNormalProtocol::PushSystemStream(CBuffer* pBuffer, LPBYTE lpData, u_long uDataSize)
{
	T_NORMAL_HEADER tHeader;
	tHeader.dwSize = uDataSize;

	if (pBuffer->Write(&tHeader, sizeof(tHeader)) == false)
		return false;
	if (pBuffer->Write(lpData, uDataSize) == false)
		return false;
	return true;
}

bool	FLNormalProtocol::SendStream(CBufferQueue* pQueue, LPBYTE lpData, const u_long uDataSize)
{
	//	header
	T_NORMAL_HEADER tHeader;
	tHeader.dwSize = uDataSize;

	if (pQueue->Write(&tHeader, sizeof(tHeader)) == false)
		return false;
	if (pQueue->Write(lpData, uDataSize) == false)
		return false;
	return true;
}

FLStreamProtocol* FLNormalProtocol::Clone()
{
	return this;
}

void FLNormalProtocol::Release()
{
}

void FLNormalProtocol::GetData(void* pStream, void** pData, u_long* nDataSize)
{
	T_NORMAL_HEADER* pHeader = static_cast<T_NORMAL_HEADER*>(pStream);
	*pData = pHeader + 1;
	*nDataSize = pHeader->dwSize;
}

void* FLNormalProtocol::GetNextStream(void* pStream)
{
	T_NORMAL_HEADER* pHeader = static_cast<T_NORMAL_HEADER*>(pStream);
	char* pStart = reinterpret_cast<char*>(pHeader);
	return pStart + sizeof(*pHeader) + pHeader->dwSize;
}

//////////////////////////////////////////////////////////////////////////
#include "crc.h"
//////////////////////////////////////////////////////////////////////////
static const unsigned char FLXORPROTOCOL_KEY_TABLE[256] =
{

	0xd0, 0x36, 0x05, 0xcd,		0xa2, 0x0f, 0x00, 0xf9,		0xd7, 0x06, 0x93, 0x54,		0xbe, 0xb8, 0xea, 0xfc,
	0xd6, 0xf4, 0xfb, 0x4a,		0x34, 0x96, 0x09, 0xa8,		0xdf, 0xa5, 0x41, 0x3d,		0xd1, 0xc4, 0x6d, 0xd3,
	0xbc, 0x4d, 0xb2, 0x61,		0x1c, 0x6c, 0x61, 0x62,		0x58, 0x3a, 0x00, 0x74,		0xb5, 0x51, 0xce, 0xa3,
	0x12, 0xb7, 0xe9, 0xb9,		0xf5, 0x0f, 0xc4, 0x57,		0x88, 0x7c, 0x50, 0x8b,		0x65, 0xb0, 0xd9, 0xc6,

	0xc3, 0x0c, 0x8e, 0xa1,		0xb4, 0x0b, 0xbe, 0x37,		0x5a, 0xdc, 0x40, 0xdf,		0x5a, 0x05, 0xdf, 0x1b,
	0xd7, 0x0d, 0xd2, 0xee,		0xa0, 0x0a, 0xe2, 0x78,		0x8e, 0xe1, 0x0e, 0x98,		0x4e, 0x04, 0x83, 0x54,
	0xfb, 0xd4, 0x4c, 0x65,		0xde, 0x57, 0x29, 0x23,		0xb3, 0x66, 0x7a, 0x2e,		0xd8, 0x95, 0xd7, 0xa4,
	0xb5, 0xff, 0xe9, 0xbc,		0xa9, 0xcf, 0x7f, 0x30,		0xf2, 0x62, 0x00, 0x4e,		0xae, 0x53, 0xde, 0xbb,

	0x0b, 0xae, 0xd1, 0x6a,		0x2d, 0x02, 0xef, 0x8d,		0x37, 0xd8, 0x3b, 0xf0,		0x4a, 0xd9, 0xd6, 0x66,
	0x18, 0x78, 0x07, 0xc9,		0x39, 0x03, 0xb3, 0xc2,		0x85, 0x65, 0x30, 0xd8,		0x6b, 0x6b, 0x51, 0xf4,
	0xc4, 0x2a, 0x6f, 0x2b,		0xd4, 0xbb, 0x30, 0xe2,		0x5d, 0x68, 0x1b, 0x02,		0x94, 0x61, 0x4a, 0xb8,
	0x82, 0x08, 0xf4, 0xc1,		0x9e, 0xc5, 0x47, 0xb2,		0x1b, 0x01, 0xa5, 0x7b,		0x6c, 0x06, 0x95, 0xed,

	0x93, 0x30, 0x24, 0xb4,		0xa3, 0xa6, 0xf2, 0x1c,		0xbd, 0xbd, 0x53, 0xb3,		0xca, 0xba, 0xc2, 0x8a,
	0xd0, 0x6e, 0x77, 0xdb,		0x60, 0x16, 0xf7, 0x49,		0xa7, 0x67, 0x26, 0x61,		0x69, 0x47, 0x4d, 0x3e,
	0x08, 0xe6, 0x63, 0x5c,		0x01, 0x6d, 0x3d, 0x2d,		0x7f, 0x6a, 0x0d, 0xbb,		0x91, 0x64, 0x6c, 0x97,
	0x15, 0xda, 0x2d, 0x49,		0x8c, 0xd3, 0x7c, 0xf3,		0x62, 0xdd, 0x1d, 0xdf,		0xd9, 0x67, 0xbf, 0xba,


};
//////////////////////////////////////////////////////////////////////////


#pragma pack( 1 )
struct	T_XOR_HEADER
{
	BYTE	byMark;
	DWORD	dwSizeCrc;
	DWORD	dwSize;
	DWORD	dwDataCrc;

	T_XOR_HEADER()
	{
		byMark = HEADERMARK;
		dwSizeCrc = 0;
		dwSize = 0;
		dwDataCrc = 0;
	}
};
#pragma pack()


FLStreamProtocol* FLXORProtocol::GetInstance()
{
	static FLXORProtocol xXORProtocol;
	return &xXORProtocol;
}


FLXORProtocol::FLXORProtocol()
{
	m_dwProtocolId = 0;
	m_byRecvIndex = 0;
	m_bySendIndex = 0;
	m_hInitWait = nullptr;
}

FLXORProtocol::~FLXORProtocol()
{
	if (m_hInitWait != nullptr)
	{
		SetEvent(m_hInitWait);
		m_hInitWait = nullptr;
	}
}

bool	FLXORProtocol::FetchStream(CBuffer** pBuffer, CBufferQueue* pQueue)
{
	u_long nRemnant = 0;
	LPBYTE ptr = (*pBuffer)->GetReadableBuffer(&nRemnant);
	unsigned char digest[4];

#pragma	warning( push )
#pragma warning( disable : 4127 )
	while (true)
#pragma	warning( pop )
	{
		if (nRemnant < sizeof(T_XOR_HEADER))
		{
			if ((*pBuffer)->GetBlockCount() > 0)
			{
				CBuffer* pOld = (*pBuffer);

				(*pBuffer) = CBufferFactory::GetInstance().CreateBuffer(MAX_BUFFER);
				if ((*pBuffer) == nullptr)
				{
					*pBuffer = pOld;
					Error("Vuffer Allocation Failed at MAX_BUFFER DefaultSize");
					return false;
				}
				(*pBuffer)->Write(ptr, nRemnant);
				pOld->CutTail(nRemnant);
				pQueue->AddTail(pOld);
			}
			return true;
		}


		// header mark check
		T_XOR_HEADER* pHeader = reinterpret_cast<T_XOR_HEADER*>(ptr);
		if (pHeader->byMark != HEADERMARK)
		{
			Error("HeaderMark error Mark: %d, RecvMark: %d", HEADERMARK, pHeader->byMark);
			return false;
		}

		// size crc check
		CRC32 crc;
		crc.Restart();
		crc.Update(reinterpret_cast<const unsigned char*>(&pHeader->dwSize), sizeof(pHeader->dwSize));
		crc.Final(digest);
		if (~(*reinterpret_cast<UNALIGNED LPDWORD>(digest) ^ m_dwProtocolId) != pHeader->dwSizeCrc)
		{
			Error("SizeCrc failure m_dwProtocolId: %d", m_dwProtocolId);
			return false;
		}

		const u_long uPacketSize = sizeof(T_XOR_HEADER) + pHeader->dwSize;
		if (nRemnant < uPacketSize)	// 모든 데이터를 다 받지 못했다.
		{
			if (uPacketSize > (*pBuffer)->GetSize() || (*pBuffer)->GetBlockCount() > 0)
			{
				CBuffer* pOld = (*pBuffer);

				(*pBuffer) = CBufferFactory::GetInstance().CreateBuffer(uPacketSize);
				if ((*pBuffer) == nullptr)
				{
					*pBuffer = pOld;

					Error("Buffer Allocation failure Size: %d", uPacketSize);
					return false;
				}

				(*pBuffer)->Write(ptr, nRemnant);
				pOld->CutTail(nRemnant);

				if (pOld->GetBlockCount() > 0)
				{
					pQueue->AddTail(pOld);
				}
				else
				{
					SAFE_DELETE(pOld);
				}
			}

			return true;
		}

		// data crc check
		FLXOR(m_byRecvIndex, ptr + sizeof(T_XOR_HEADER), ptr + sizeof(T_XOR_HEADER), pHeader->dwSize, FLXORPROTOCOL_KEY_TABLE);
		crc.Restart();
		crc.Update(ptr + sizeof(T_XOR_HEADER), pHeader->dwSize);
		crc.Final(digest);
		if (~(*reinterpret_cast<UNALIGNED LPDWORD>(digest) ^ m_dwProtocolId) != pHeader->dwDataCrc)
		{
			Error("DataCrc Faiulre m_dwProtocolId: %d", m_dwProtocolId);
			return false;
		}

		//////////////////////////////////////////////////////////////////////////
		void* hInitWait = m_hInitWait;
		if (m_dwProtocolId == 0 && hInitWait != nullptr)
		{
			if (pHeader->dwSize == 8)
			{
				DWORD* pProtocolID = reinterpret_cast<DWORD*>(pHeader + 1);
				if (*pProtocolID == 0x00000000)
				{
					++pProtocolID;
					m_dwProtocolId = *pProtocolID;

					// Client
					m_byRecvIndex = HIBYTE(LOWORD(m_dwProtocolId));
					m_bySendIndex = LOBYTE(LOWORD(m_dwProtocolId));

					SetEvent(hInitWait);
					m_hInitWait = nullptr;
				}
			}
		}
		//////////////////////////////////////////////////////////////////////////

		(*pBuffer)->IncBlockCount();
		nRemnant -= (uPacketSize);
		ptr += (uPacketSize);
	}
}

bool FLXORProtocol::PushSystemStream(CBuffer* pBuffer, LPBYTE lpData, const u_long uDataSize)
{
	T_XOR_HEADER tHeader;
	tHeader.dwSize = uDataSize;

	if (pBuffer->Write(&tHeader, sizeof(tHeader)) == false)
		return false;
	if (pBuffer->Write(lpData, uDataSize) == false)
		return false;

	return true;
}

bool FLXORProtocol::SendStream(CBufferQueue* pQueue, LPBYTE lpData, u_long uDataSize)
{
	u_long	uRemnant = uDataSize;
	CBuffer* pBuffer = pQueue->GetTail();
	u_long cb;

	if (pBuffer)
	{
		cb = pBuffer->GetWritableBufferSize();
		if (cb < sizeof(T_XOR_HEADER))
		{
			pBuffer = CBufferFactory::GetInstance().CreateBuffer(MAX_BUFFER);
			if (pBuffer == nullptr)
			{
				Error("buffer Allocation failed");
				return false;
			}
			pQueue->AddTail(pBuffer);
		}
	}
	else
	{
		pBuffer = CBufferFactory::GetInstance().CreateBuffer(MAX_BUFFER);
		if (pBuffer == nullptr)
		{
			Error("Buffer Allocation Failued 2");
			return false;
		}

		pQueue->AddTail(pBuffer);
	}

	LPBYTE ptr = pBuffer->GetWritableBuffer(&cb);

	//	header
	T_XOR_HEADER tHeader;
	BYTE digest[sizeof(DWORD)];

	CRC32 crc;
	crc.Restart();
	crc.Update(reinterpret_cast<const unsigned char*>(&uDataSize), sizeof(uDataSize));
	crc.Final(digest);

	tHeader.dwSizeCrc = ~((*reinterpret_cast<DWORD*>(digest)) ^ m_dwProtocolId);
	tHeader.dwSize = uDataSize;

	crc.Restart();
	crc.Update(static_cast<const unsigned char*>(lpData), uDataSize);
	crc.Final(digest);

	tHeader.dwDataCrc = ~((*reinterpret_cast<DWORD*>(digest)) ^ m_dwProtocolId);

	pBuffer->Write(&tHeader, sizeof(tHeader));
	cb -= sizeof(tHeader);

	//	data
	cb = (cb < static_cast<int>(uRemnant) ? cb : uRemnant);

	FLXOR(m_bySendIndex, &ptr[sizeof(T_XOR_HEADER)], lpData, cb, FLXORPROTOCOL_KEY_TABLE);

	pBuffer->UseTail(cb);

	uRemnant -= cb;
	while (uRemnant > 0)
	{
		pBuffer = CBufferFactory::GetInstance().CreateBuffer(MAX_BUFFER);
		if (pBuffer == nullptr)
		{
			Error("Buffer Allocation Failure MAX_BUFFER");
			return false;
		}

		pQueue->AddTail(pBuffer);

		ptr = pBuffer->GetWritableBuffer(&cb);
		cb = (cb < static_cast<int>(uRemnant) ? cb : uRemnant);

		FLXOR(m_bySendIndex, ptr, &lpData[uDataSize - uRemnant], cb, FLXORPROTOCOL_KEY_TABLE);

		pBuffer->UseTail(cb);
		uRemnant -= cb;
	}

	return true;
}

bool	FLXORProtocol::StartProtocol(CBufferQueue* pQueue)
{
	if (m_hInitWait == nullptr)
	{
		const DWORD dwProtocolId = GetTickCount();
		char lpData[8];
		*reinterpret_cast<UNALIGNED DWORD*>(lpData) = 0x00000000;
		*reinterpret_cast<UNALIGNED DWORD*>(&lpData[4]) = dwProtocolId;

		if (SendStream(pQueue, reinterpret_cast<unsigned char*>(lpData), sizeof(lpData)) == false)
		{
			Error("SendStream() FLX protocol");
			return false;
		}

		m_dwProtocolId = dwProtocolId;

		// Server
		m_byRecvIndex = LOBYTE(LOWORD(m_dwProtocolId));
		m_bySendIndex = HIBYTE(LOWORD(m_dwProtocolId));
	}

	return true;
}

bool	FLXORProtocol::ReadySyncProtocol()
{
	m_hInitWait = CreateEvent(nullptr, FALSE, FALSE, nullptr);
	if (m_hInitWait == nullptr)
	{
		Error("SendStream() m_hInitWait == NULL");
		return false;
	}
	return true;
}

bool	FLXORProtocol::WaitSyncProtocol(DWORD dwTimeout)
{
	HANDLE hTempHandle = m_hInitWait;
	if (hTempHandle != nullptr)
	{
		const DWORD dwRet = WaitForSingleObject(hTempHandle, dwTimeout);
		CLOSE_HANDLE(hTempHandle);

		if (dwRet != WAIT_OBJECT_0)
		{
			Error("SendStream() dwRet != WAIT_OBJECT_0");
			return false;
		}
	}

	return true;
}

FLStreamProtocol* FLXORProtocol::Clone()
{
	return new FLXORProtocol();
}

void FLXORProtocol::Release()
{
	if (this != GetInstance())
	{
		delete this;
	}
}

void	FLXORProtocol::GetData(void* pStream, void** pData, u_long* nDataSize)
{
	T_XOR_HEADER* pHeader = static_cast<T_XOR_HEADER*>(pStream);
	*pData = pHeader + 1;
	*nDataSize = pHeader->dwSize;
}

void* FLXORProtocol::GetNextStream(void* pStream)
{
	T_XOR_HEADER* pHeader = static_cast<T_XOR_HEADER*>(pStream);
	char* pStart = reinterpret_cast<char*>(pHeader);
	return pStart + sizeof(*pHeader) + pHeader->dwSize;
}
