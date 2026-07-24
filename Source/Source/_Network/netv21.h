#pragma once
#ifdef __V21NetLib
#include "buffer.h"
#include "sock.h"


class	FLSystemInfo : public SYSTEM_INFO
{
	public:

	FLSystemInfo();

};

inline bool FLIsWow64()
{
	typedef BOOL(WINAPI* PIS_WOW64_PROCESS)(HANDLE, PBOOL);

	BOOL bIsWow64 = false;
	PIS_WOW64_PROCESS pIsWow64Process = reinterpret_cast<PIS_WOW64_PROCESS>(::GetProcAddress(::GetModuleHandle(_T("kernel32")), "IsWow64Process"));
	if (pIsWow64Process != nullptr)
	{
		if (pIsWow64Process(::GetCurrentProcess(), &bIsWow64) == FALSE)
		{
			bIsWow64 = false;
		}
	}

	return (bIsWow64 != false);
}

inline bool FLIsWindows9x()
{
	OSVERSIONINFOEX pOSInfo;
	::memset(&pOSInfo, 0, sizeof(pOSInfo));

	pOSInfo.dwOSVersionInfoSize = sizeof(OSVERSIONINFOEX);
	if (::GetVersionEx(reinterpret_cast<OSVERSIONINFO*>(&pOSInfo)) == FALSE)
	{
		pOSInfo.dwOSVersionInfoSize = sizeof(OSVERSIONINFO);
		::GetVersionEx(reinterpret_cast<OSVERSIONINFO*>(&pOSInfo));
	}

	return pOSInfo.dwPlatformId != VER_PLATFORM_WIN32_NT;
}


void FLXOR(BYTE& byKeyIndex, LPBYTE pOutput, LPBYTE pInput, int nSize, const unsigned char* pXORTable);




class	FLAcceptHandler
{
	public:
	virtual ~FLAcceptHandler() = default;
	virtual void OnAccept(SOCKET hSocket, DWORD dwAddr) = 0;

};

class	FLAccepter
{
	public:

	FLAccepter();
	~FLAccepter();

	bool	Create(CSock* pSock, const char* lpAddr, WORD wPort);
	void	Destroy();

	bool	Start(FLAcceptHandler* pHandler);
	void	Stop();

	void	DoAccept();
	void	OnAccept(SOCKET hSocket, DWORD dwAddr);

	private:

	bool	Listen(const char* lpAddr, WORD wPort);

	private:

	HANDLE			m_hListenThread;

	HANDLE			m_hClose;
	WSAEVENT		m_hListen;

	SOCKET			m_hListenSocket;

	FLAcceptHandler* m_pHandler;

};


class	FLConnecter
{
	public:

	FLConnecter();
	~FLConnecter() = default;
	bool Connect(CSock* pSock, const char* lpAddr, WORD wPort);

};

class FLStreamProtocol
{
	protected:
	FLStreamProtocol() = default;
	virtual ~FLStreamProtocol() = default;

	public:

		// recv stream
	virtual	bool FetchStream(CBuffer** pBuffer, CBufferQueue* pQueue) = 0;
	virtual bool PushSystemStream(CBuffer* pBuffer, LPBYTE lpData, u_long uDataSize) = 0;
	// send stream
	virtual bool SendStream(CBufferQueue* pQueue, LPBYTE lpData, u_long uDataSize) = 0;

	// creator
	virtual FLStreamProtocol* Clone() = 0;
	virtual void Release() = 0;

	// protocol sync
	virtual bool StartProtocol(CBufferQueue*) { return true; }
	virtual bool ReadySyncProtocol() { return true; }
	virtual bool WaitSyncProtocol(unsigned long) { return true; }

	// message handling
	virtual void GetData(void* pStream, void** pData, unsigned long* nDataSize) = 0;
	virtual void* GetNextStream(void* pStream) = 0;

};

class FLNormalProtocol final : public FLStreamProtocol
{
	FLNormalProtocol();
	~FLNormalProtocol();

	public:
	bool FetchStream(CBuffer** pBuffer, CBufferQueue* pQueue) override;
	bool PushSystemStream(CBuffer* pBuffer, LPBYTE lpData, u_long uDataSize) override;

	bool SendStream(CBufferQueue* pQueue, LPBYTE lpData, u_long uDataSize) override;

	FLStreamProtocol* Clone() override;
	void Release() override;

	void GetData(void* pStream, void** pData, u_long* nDataSize) override;
	void* GetNextStream(void* pStream) override;
	static FLStreamProtocol* GetInstance();

};


class FLXORProtocol final : public FLStreamProtocol
{
	FLXORProtocol();
	~FLXORProtocol();

	unsigned long m_dwProtocolId;
	unsigned char m_byRecvIndex;
	unsigned char m_bySendIndex;
	void* m_hInitWait; //handle

	public:
	bool FetchStream(CBuffer** pBuffer, CBufferQueue* pQueue) override;
	bool PushSystemStream(CBuffer* pBuffer, LPBYTE lpData, u_long uDataSize) override;

	bool SendStream(CBufferQueue* pQueue, LPBYTE lpData, u_long uDataSize) override;

	FLStreamProtocol* Clone() override;
	void Release() override;

	bool StartProtocol(CBufferQueue* pQueue) override;
	bool ReadySyncProtocol() override;
	bool WaitSyncProtocol(DWORD dwTimeout) override;

	void GetData(void* pStream, void** pData, u_long* nDataSize) override;
	void* GetNextStream(void* pStream) override;

	static FLStreamProtocol* GetInstance();
};





#endif