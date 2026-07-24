#pragma once

enum
{
	FLLOG_MAX_LOG_NAME = 128,
	FLLOG_MAX_LOG_STRING = 8 * 1024,
};


enum
{
	FLLOG_ALL,
	FLLOG_DEBUG,
	FLLOG_TRACE,
	FLLOG_INFO,
	FLLOG_WARNING,
	FLLOG_ERROR,
	FLLOG_FAULT,
	FLLOG_NONE,
};


class FLMyTrace
{
	public:
		static unsigned long Key(const char* pszKey);
		FLMyTrace();
		virtual	~FLMyTrace();

		void	Initialize(HWND hWnd, const TCHAR* pszFace, COLORREF cr, COLORREF crBk);
		void	Add(DWORD dwKey, BOOL bInverse, const TCHAR* pszFormat, ...);
		void	AddLine(TCHAR ch);
		void	Paint(HDC hDC);
		void	GetText(DWORD dwKey, TCHAR* pszText, size_t cchText);

	private:
		void	TextOut(HDC hDC, int x, int y, const TCHAR* pszString, BOOL bInverse);
		int		FindKey(DWORD dwKey);

		enum {
			MAX_LOG = 26,
		};

		struct	T_MY_TRACE
		{
			DWORD	dwKey;
			BOOL	bInverse;
			TCHAR	szText[160];
		};


		T_MY_TRACE		m_tMyTrace[MAX_LOG];
		int				m_nHead;
		int				m_nTail;

		HFONT			m_hFont;
		HWND			m_hWnd;
		COLORREF		m_cr;
		COLORREF		m_crBk;
		TCHAR			m_szStatusBar[160];
		CMclCritSec		m_kAddRemoveLock;
};

#ifndef PROGRAM_NAME_DEF
#ifdef __CLIENT
#define PROGRAM_NAME_DEF inline TCHAR PROGRAM_NAME[128] = _T("Neuz")
#elif defined(__ACCOUNT)
#define PROGRAM_NAME_DEF inline TCHAR PROGRAM_NAME[128] = _T("AccountServer")
#elif defined(__WORLDSERVER)
#define PROGRAM_NAME_DEF inline TCHAR PROGRAM_NAME[128] = _T("Worldserver")
#elif defined(__CERTIFIER)
#define PROGRAM_NAME_DEF inline TCHAR PROGRAM_NAME[128] = _T("Certifier")
#elif defined(__CORESERVER)
#define PROGRAM_NAME_DEF inline TCHAR PROGRAM_NAME[128] = _T("Coreserver")
#elif defined(__DBSERVER)
#define PROGRAM_NAME_DEF inline TCHAR PROGRAM_NAME[128] = _T("DBSserver")
#elif defined(__LOGINSERVER)
#define PROGRAM_NAME_DEF inline TCHAR PROGRAM_NAME[128] = _T("Login")
#elif defined(__CACHESERVER)
#define PROGRAM_NAME_DEF inline TCHAR PROGRAM_NAME[128] = _T("CacheServer")
#endif
PROGRAM_NAME_DEF;
#endif


void  NOOP_FUNC(...);		//C4100 warning을 없애기 위한 몸부림






class	FLLogEvent
{
	public:

	static	FLLogEvent* Alloc();
	static	void		Free(FLLogEvent* pEvent);

	private:

	FLLogEvent();
	~FLLogEvent();

	public:

	void	Set(int nLevel, const TCHAR* szFunction, const TCHAR* szFile, int nLine);

	void	Format(const TCHAR* szFormat, ...);
	//void	FormatV(const TCHAR* szFormat, va_list args);

	template <typename ...Args> void FormatV(const TCHAR* szFormat, Args... args)
	{
		sprintf_s(szText, _countof(szText), szFormat, args...);
	}

	void	Clear();

	//MEMPOOLER_DECLARE(FLLogEvent);

	public:

	FLLogEvent* pNext;

	int				nLevel;
	const TCHAR* szFunction;
	const TCHAR* szFile;
	int				nLine;
	SYSTEMTIME		tTime;
	TCHAR			szText[FLLOG_MAX_LOG_STRING];

};

void	FLLogEventPoolDestroy();

class	FLLogFilter
{
	public:

	virtual ~FLLogFilter();

	bool	IsPublish(const FLLogEvent* pEvent);

	private:

	virtual bool	DoIsPublish(const FLLogEvent* pEvent) = 0;

};


class	FLLogFlush
{
	public:

	void	Flush();

	private:

	virtual void	DoFlush() = 0;

};



class	FLLogPublisher
{
	public:

	virtual ~FLLogPublisher();

	void	Publish(const FLLogEvent* pEvent);
	void	DoneTick();

	private:

	virtual void	DoPublish(const FLLogEvent* pEvent) = 0;
	virtual void	DoDoneTick();

};


class	FLLogModule : public FLLogFlush
{
	public:

	FLLogModule();
	~FLLogModule();

	bool		Create(FLLogPublisher* pPublisher, FLLogFilter* pFilter);
	void		Destroy();

	void		Push(FLLogEvent* pEvent);

	private:

	void		DoFlush();

	FLLogEvent* Fetch();

	private:

	CMclCritSec		m_csEvent;
	FLLogEvent* m_pHead;
	FLLogEvent* m_pTail;

	FLLogFilter* m_pFilter;
	FLLogPublisher* m_pPublisher;

};




class	FLLogLevelFilter : public FLLogFilter
{
	public:

	FLLogLevelFilter();
	~FLLogLevelFilter();

	int		SetLevel(int nLevel);

	private:

	bool	DoIsPublish(const FLLogEvent* pEvent);

	private:

	int		m_nLevel;

};




class	FLLogFileName
{
	public:

	virtual ~FLLogFileName();

	bool	Generate(TCHAR* szFileName, size_t cchFileName, DWORD dwTryCount);

	private:

	virtual bool	DoGenerate(TCHAR* szFileName, size_t cchFileName, DWORD dwTryCount) = 0;

};

class	FLLogFixedFileName : public FLLogFileName
{
	public:

	FLLogFixedFileName();
	~FLLogFixedFileName();

	bool	SetInfo(const TCHAR* szFolder, const TCHAR* szFixedName);

	private:

	bool	DoGenerate(TCHAR* szFileName, size_t cchFileName, DWORD dwTryCount);

	private:

	TCHAR	m_szFolder[MAX_PATH];
	TCHAR	m_szFileName[MAX_PATH];

};

class	FLLogDateFileName : public FLLogFileName
{
	public:

	FLLogDateFileName();
	~FLLogDateFileName();

	bool	SetInfo(const TCHAR* szFolder, const TCHAR* szPrefix);

	private:

	bool	DoGenerate(TCHAR* szFileName, size_t cchFileName, DWORD dwTryCount);

	private:

	TCHAR	m_szFolder[MAX_PATH];
	TCHAR	m_szPrefix[MAX_PATH];

};

class	FLLogDateTimeFileName : public FLLogFileName
{
	public:

	FLLogDateTimeFileName();
	~FLLogDateTimeFileName();

	bool	SetInfo(const TCHAR* szFolder, const TCHAR* szPrefix);

	private:

	bool	DoGenerate(TCHAR* szFileName, size_t cchFileName, DWORD dwTryCount);

	private:

	TCHAR	m_szFolder[MAX_PATH];
	TCHAR	m_szPrefix[MAX_PATH];

};


class	FLLogFormat
{
	public:

	bool	Format(const FLLogEvent* pEvent, TCHAR* szBuffer, size_t cchCount);

	private:

	virtual bool	DoFormat(const FLLogEvent* pEvent, TCHAR* szBuffer, size_t cchCount) = 0;

};



class	FLLogSampleFormat : public FLLogFormat
{
	private:

	bool	DoFormat(const FLLogEvent* pEvent, TCHAR* szBuffer, size_t cchCount);

};

//////////////////////////////////////////////////////////////////////////

class	FLLogGenericFormat : public FLLogFormat
{
	private:

	bool	DoFormat(const FLLogEvent* pEvent, TCHAR* szBuffer, size_t cchCount);

};

//////////////////////////////////////////////////////////////////////////

class	FLLogCSVFormat : public FLLogFormat
{
	private:

	bool	DoFormat(const FLLogEvent* pEvent, TCHAR* szBuffer, size_t cchCount);

};


class	FLFile
{
	public:
	FLFile();
	~FLFile();

	bool Create(const TCHAR* szName, DWORD dwAccessMode = GENERIC_WRITE, DWORD dwShareMode = FILE_SHARE_READ, DWORD dwFlagsAndAttributes = FILE_ATTRIBUTE_NORMAL);
	bool Open(const TCHAR* szName, DWORD dwAccessMode = GENERIC_READ, DWORD dwShareMode = FILE_SHARE_READ | FILE_SHARE_WRITE, DWORD dwFlagsAndAttributes = FILE_ATTRIBUTE_NORMAL);

	void				Close();
	bool				Opened()	const;
	size_t				Read(void* pBuffer, size_t nSize);
	size_t				Write(const void* pBuffer, size_t nSize);
	__int64				Seek(__int64 n64Offset, int nOrigin);
	bool				Flush();
	unsigned __int64	Size()	const;

	private:
		HANDLE				m_hFile;

};

class	FLTextFile
{
	public:

	FLTextFile();
	~FLTextFile();

	bool				Create(const TCHAR* szName,
		DWORD dwAccessMode = GENERIC_WRITE,
		DWORD dwShareMode = FILE_SHARE_READ,
		DWORD dwFlagsAndAttributes = FILE_ATTRIBUTE_NORMAL);
	bool				Open(const TCHAR* szName,
		DWORD dwAccessMode = GENERIC_READ,
		DWORD dwShareMode = FILE_SHARE_READ | FILE_SHARE_WRITE,
		DWORD dwFlagsAndAttributes = FILE_ATTRIBUTE_NORMAL);

	void				Close();

	bool				Opened()	const;

	size_t				WriteText(const TCHAR* szText, size_t cchCount);

	size_t				ReadText(TCHAR* szText, size_t cchCount);
	size_t				ReadLine(TCHAR* szText, size_t cchCount);	// TODO 공백 라인과 EOF 구분

	__int64				Seek(__int64 n64Offset, int nOrigin);
	bool				Flush();

	unsigned __int64	Size()	const;

	private:

	FLFile				m_cFile;

};

class	FLLogPubFile : public FLLogPublisher
{
	public:

	FLLogPubFile();
	~FLLogPubFile();

	bool	Create(FLLogFileName* pLogFileName, FLLogFormat* pFormater, size_t nMaxSize);
	void	Destroy();

	private:

	void	DoPublish(const FLLogEvent* pEvent);
	void	DoDoneTick();

	bool	NeedNewFile()	const;
	bool	CreateNewFile();
	void	WriteLogEvent(const FLLogEvent* pEvent);

	private:

	FLLogFileName* m_pLogFileName;
	FLTextFile		m_cTextFile;

	size_t			m_nMaxSize;
	FLLogFormat* m_pFormater;

};


class	FLLogPubGeneric : public FLLogPublisher
{
	public:

	FLLogPubGeneric();
	~FLLogPubGeneric();

	bool	Create(const TCHAR* szName, const TCHAR* szFolder, const TCHAR* szFormat, size_t nMaxLogFileSize);
	void	Destroy();

	private:

	void	DoPublish(const FLLogEvent* pEvent);

	private:

	FLLogDateTimeFileName	m_cLogFileName;
	FLLogFormat* m_pFormater;
	FLLogPubFile			m_cPubFile;
#ifdef	_DEBUG
	FLLogPubDebugString		m_cPubDebugString;
#endif
};


class	FLLogPubFactory
{
	public:

	virtual ~FLLogPubFactory();

	FLLogPublisher* Create(const TCHAR* szName);
	void	Destroy(FLLogPublisher* pPublisher);

	private:

	virtual FLLogPublisher* DoCreate(const TCHAR* szName) = 0;
	virtual void	DoDestroy(FLLogPublisher* pPublisher) = 0;

};



class	FLLogGenericPubFactory : public FLLogPubFactory
{
	public:

	enum
	{
		MAX_LOGFILE_SIZE = (10 * 10 * 1024 * 1024),	// 100M
	};

	public:

	FLLogGenericPubFactory();
	~FLLogGenericPubFactory();

	// szFormat는 미리 정의된 로그 출력 포맷을 지정합니다.
	// 지원 포맷 "CSV", "Generic". 대소문자를 구분하지 않습니다.
	// 기본 포맷은 "Generic" 입니다.
	void	SetFormater(const TCHAR* szFormat = _T("Generic"));
	void	SetFolder(const TCHAR* szFolder = _T("./Log"));
	void	SetMaxLogFileSize(size_t nMaxLogFileSize = MAX_LOGFILE_SIZE);

	private:

	FLLogPublisher* DoCreate(const TCHAR* szName);
	void	DoDestroy(FLLogPublisher* pPublisher);

	private:

	TCHAR	m_szFormat[32];
	TCHAR	m_szFolder[MAX_PATH];
	size_t	m_nMaxLogFileSize;

};



//////////////////////////////////////////////////////////////////////////





















#include <list>

class	FLLogContext
{
	public:

	FLLogContext();
	~FLLogContext();

	bool	Start(DWORD dwInterval = 10);
	void	Stop(DWORD dwTimeout = INFINITE);

	void	Attach(FLLogFlush* pFlush);
	void	Detach(FLLogFlush* pFlush);

	void	Run();
	void	Flush();

	private:

	void	RunFlush();
	void	Clear();

	private:

	typedef	std::list< FLLogFlush* >		LOGFLUSH_LIST;
	typedef	LOGFLUSH_LIST::iterator			LOGFLUSH_ITER;
	typedef	LOGFLUSH_LIST::const_iterator	LOGFLUSH_CITER;

	HANDLE			m_hThread;
	volatile bool	m_bIsStop;

	DWORD			m_dwInterval;

	CMclCritSec		m_csFlushs;
	LOGFLUSH_LIST	m_listFlushs;

};


// thread-safe
class	FLLogPubComposite : public FLLogPublisher
{
	public:

	FLLogPubComposite();
	~FLLogPubComposite();

	void	Add(FLLogPublisher* pPublisher);
	void	Delete(FLLogPublisher* pPublisher);

	void	Clear();

	private:

	void	DoPublish(const FLLogEvent* pEvent);
	void	DoDoneTick();

	private:

	CMclCritSec						m_csPublishers;
	std::list< FLLogPublisher* >	m_listPublishers;

};


class	FLLogFacade
{
	public:

	static	FLLogFacade* GetInstance();

	private:

	FLLogFacade();
	~FLLogFacade();

	class	FLLog
	{
		public:

		FLLog();
		~FLLog();

		bool	Create(FLLogContext* pContext, const TCHAR* szName, FLLogPubFactory* pFactory);
		void	Destroy();

		void	AddPublisher(FLLogPublisher* pPublisher);
		void	DeletePublisher(FLLogPublisher* pPublisher);

		void	Push(FLLogEvent* pEvent);

		bool	IsEqual(const TCHAR* szName)	const;
		int		SetLevel(int nLevel);

		const TCHAR* GetName()	const;

		private:

		TCHAR				m_szName[FLLOG_MAX_LOG_NAME];

		FLLogModule			m_cModule;
		FLLogLevelFilter	m_cLevelFilter;
		FLLogPubComposite	m_cPubComposite;

		FLLogPubFactory* m_pFactory;
		FLLogPublisher* m_pUserPublisher;

	};

	public:

	bool	AddNetworkLog(const TCHAR* szName);
	bool	Add(const TCHAR* szName);

	void	AddPublisher(const TCHAR* szName, FLLogPublisher* pPublisher);
	void	DeletePublisher(const TCHAR* szName, FLLogPublisher* pPublisher);

	int		ChangeLevel(const TCHAR* szName, int nLevel);

	void	Push(const TCHAR* szName, int nLevel, const TCHAR* szFunction, const TCHAR* szFile, int nLine, const TCHAR* szFormat, ...);
	bool	Push(const TCHAR* szName, FLLogEvent* pEvent);

	void	Flush();

	private:

	void	Start();
	void	Stop();

	FLLog* SearchAndCreate(const TCHAR* szName);
	FLLog* Search(const TCHAR* szName);

	private:

	typedef	std::list< FLLog* >	LOG_LIST;
	typedef	LOG_LIST::iterator	LOG_ITER;

	FLLogContext			m_cContext;
	FLLogGenericPubFactory	m_cPubFactory;

	CMclCritSec				m_csLogs;
	LOG_LIST				m_listLogs;

	FLLog* m_pLastHit;

};


#define	g_cLogFacade	FLLogFacade::GetInstance()


#ifdef	__FLLOG_NOT_LOGGING

#define	FLLOG_ADD( szName )								__noop
#define	FLLOG_ADD_NETWORK( szName )						__noop
#define	FLLOG_ADD_PUBLISHER( szName, pPublisher )		__noop
#define	FLLOG_DEL_PUBLISHER( szName, pPublisher )		__noop
#define	FLLOG_LEVEL( szName, nLevel )					__noop
#define	FLLOG_FLUSH()									__noop
#define	FLLOG_IMPL( nLevel, szFunction, szFile, nLine )	__noop
#define	FLLOG( nLevel )									__noop

#else

#define	FLLOG_ADD( szName )								g_cLogFacade->Add( szName )
#define	FLLOG_ADD_NETWORK( szName )						g_cLogFacade->AddNetworkLog( szName )
#define	FLLOG_ADD_PUBLISHER( szName, pPublisher )		g_cLogFacade->AddPublisher( szName, pPublisher )
#define	FLLOG_DEL_PUBLISHER( szName, pPublisher )		g_cLogFacade->DeletePublisher( szName, pPublisher )
#define	FLLOG_LEVEL( szName, nLevel )					g_cLogFacade->ChangeLevel( szName, nLevel )
#define	FLLOG_FLUSH()									g_cLogFacade->Flush()
#define	FLLOG_IMPL( nLevel, szFunction, szFile, nLine )	FLLogPoster( nLevel, szFunction, szFile, nLine )
#define	FLLOG( nLevel )									FLLOG_IMPL( nLevel, _T( __FUNCTION__ ), _T( __FILE__ ), __LINE__ )

#endif





#ifdef	__FLLOG_EXCLUDE_DEBUG_TRACE
#define	FLDEBUG_LOG		NOOP_FUNC//__noop
#define	FLTRACE_LOG		NOOP_FUNC//__noop
#else
#define	FLDEBUG_LOG		FLLOG( FLLOG_DEBUG )
#define	FLTRACE_LOG		FLLOG( FLLOG_TRACE )
#endif

#define	FLINFO_LOG		FLLOG( FLLOG_INFO )
#define	FLWARNING_LOG	FLLOG( FLLOG_WARNING )
#define	FLERROR_LOG		FLLOG( FLLOG_ERROR )
#define	FLFAULT_LOG		FLLOG( FLLOG_FAULT )


//////////////////////////////////////////////////////////////////////////
#if _MSC_VER >= 1400

#define FLERROR_ASSERT_LOG( obj, ... ) \
		if( NULL == obj ) \
		{ \
			FLERROR_LOG( PROGRAM_NAME, ##__VA_ARGS__ ); \
			FLASSERT( obj ); \
			return; \
		} \

#define FLERROR_ASSERT_LOG_RETURN_VOID( obj, ... ) \
		if( NULL == obj ) \
		{ \
			FLERROR_LOG( PROGRAM_NAME, ##__VA_ARGS__ ); \
			FLASSERT( obj ); \
			return; \
		} \

#define FLERROR_ASSERT_LOG_RETURN( obj, return_value, ... ) \
		if( NULL == obj ) \
		{ \
			FLERROR_LOG( PROGRAM_NAME, ##__VA_ARGS__ ); \
			FLASSERT( obj ); \
			return return_value; \
		} \

#define FLERROR_ASSERT_LOG_DO( obj, do_type, ... )\
		if( NULL == obj ) \
		{ \
			FLERROR_LOG( PROGRAM_NAME, ##__VA_ARGS__ ); \
			FLASSERT( obj ); \
			do_type; \
		} 
#endif 
//////////////////////////////////////////////////////////////////////////



class	FLLogPoster
{
	public:

	FLLogPoster(int nLevel, const TCHAR* szFunction, const TCHAR* szFile, int nLine);
	//void	operator()(const TCHAR* szFormat, ...);

	template <typename... Args> void operator()(const TCHAR* szFormat, Args... args)
	{
		const TCHAR* szName = PROGRAM_NAME;

//		vsnprintf_s(szFormat, _countof(szFormat), szFormat, args...);
	//	va_list args;
	//	va_start(args, szFormat);

		FLLogEvent* pEvent = FLLogEvent::Alloc();
		pEvent->Set(m_nLevel, m_szFunction, m_szFile, m_nLine);
		pEvent->FormatV(szFormat, args...);

		//va_end(args);
		if (g_cLogFacade->Push(szName, pEvent) == false)
		{
			FLLogEvent::Free(pEvent);
		}
	}

	private:

	int				m_nLevel;
	const TCHAR* m_szFunction;
	const TCHAR* m_szFile;
	int				m_nLine;

};




#ifndef	__FUNCTION__
#define	__FUNCTION__	"Unknown"
#endif


#ifdef	_UNICODE

#ifndef	WIDEN2
#define WIDEN2( x )		L ##x
#endif

#ifndef	WIDEN
#define WIDEN( x )		WIDEN2( x )
#endif

#else

#ifndef	WIDEN
#define	WIDEN( x )		x
#endif

#endif

#ifndef	__TFILE__
#define __TFILE__		WIDEN( __FILE__ )
#endif

#ifndef	__TFUNCTION__
#define __TFUNCTION__	WIDEN( __FUNCTION__ )
#endif



#define	MAX_LOG_STRING			1024

enum
{
	LOG_DEBUG,
	LOG_TRACE,
	LOG_INFO,
	LOG_WARNING,
	LOG_ERROR,
	LOG_FAULT,
	LOG_UNKNOWN,
};




/*

class	FLDialog
{
	public:

	static INT_PTR CALLBACK	DefaultDialogProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam);

	public:

	FLDialog();
	virtual ~FLDialog();

	INT_PTR	Modal(const TCHAR* szResourceID, HWND hParent, HINSTANCE hInstance = NULL);

	bool	Create(const TCHAR* szResourceID, HWND hParent, HINSTANCE hInstance = NULL);
	void	Destroy();

	void	SetTitle(const TCHAR* szTitle);

	void	Show();
	void	Hide();

	void	MoveCenterOfParent();

	private:

	virtual INT_PTR	MessageHandler(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam);

	protected:

	HWND	m_hParent;
	HWND	m_hWnd;

};*/






const TCHAR* GetLogLevelString(int nLevel);



#include <list>

/*
class	FLLogPubLoggingDialog : public FLLogPublisher, public FLDialog
{
	public:

	FLLogPubLoggingDialog();
	~FLLogPubLoggingDialog();

	bool	Create(const TCHAR* szName, HWND hParent, const TCHAR* szResDllPath);
	void	Destroy();

	int		SetShowLevel(int nLevel);

	void	MoveUnderOfParent();

	private:

	void	DoPublish(const FLLogEvent* pEvent);

	void	InsertLog(const TCHAR* szDate, const TCHAR* szLevel, const TCHAR* szFunction, const TCHAR* szLine, const TCHAR* szMessage);

	bool	InitListView();
	bool	InitComboBox();

	INT_PTR	MessageHandler(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam);

	INT_PTR	OnInitDialog(HWND hWnd, WPARAM wParam, LPARAM lParam);
	INT_PTR	OnCommand(HWND hWnd, WPARAM wParam, LPARAM lParam);
	INT_PTR	OnLoggingMessage(HWND hWnd, WPARAM wParam, LPARAM lParam);

	void	OnComboBoxSelChange();

	private:

	struct	T_LOGGING_MESSAGE_PARAM
	{
		int				nLevel;
		const TCHAR* szFunction;
		const TCHAR* szFile;
		int				nLine;
		SYSTEMTIME		tTime;
		std::string			strText;
	};

	typedef	std::list< T_LOGGING_MESSAGE_PARAM* >	LOGGING_LIST;
	typedef	LOGGING_LIST::iterator					LOGGING_LIST_ITER;

	FLLogLevelFilter	m_cLevelFilter;
	HMODULE				m_hResDll;

	FLListView			m_cListView;
	FLComboBox			m_cComboBox;

	CMclCritSec			m_kListLock;
	LOGGING_LIST		m_listLoggingMessage;

};*/














class	FLLogPubDebugString : public FLLogPublisher
{
	public:

	FLLogPubDebugString();
	~FLLogPubDebugString();

	private:

	void	DoPublish(const FLLogEvent* pEvent);

};

//////////////////////////////////////////////////////////////////////////

class	FLLogPubStdOut : public FLLogPublisher
{
	public:

	FLLogPubStdOut();
	~FLLogPubStdOut();

	private:

	void	DoPublish(const FLLogEvent* pEvent);

};

//////////////////////////////////////////////////////////////////////////

class	FLLogPubMessageBox : public FLLogPublisher
{
	public:

	FLLogPubMessageBox();
	~FLLogPubMessageBox();

	private:

	void	DoPublish(const FLLogEvent* pEvent);

	private:

	bool	m_bShow;

};

//////////////////////////////////////////////////////////////////////////

//