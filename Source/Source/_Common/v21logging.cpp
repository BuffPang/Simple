#include "StdAfx.h"
#include "v21logging.h"
#define	FLVERIFY( bExp )	((void)(bExp))

namespace
{
	bool	FLCreateDirectory(const TCHAR* szDirectory)
	{
		if (szDirectory != NULL)
		{
			if (::CreateDirectory(szDirectory, NULL) == FALSE)
			{
				if (::GetLastError() != ERROR_ALREADY_EXISTS)
				{
					return false;
				}
			}

			return true;
		}

		return false;
	}
}

bool	FLIsFolder(const TCHAR* szFolder)
{
	if (szFolder != NULL)
	{
		DWORD dwAttr = ::GetFileAttributes(szFolder);
		if (dwAttr != INVALID_FILE_ATTRIBUTES)
		{
			if (dwAttr & FILE_ATTRIBUTE_DIRECTORY)
			{
				return true;
			}
		}
	}

	return false;
}

bool	FLCreateFolder(const TCHAR* szFolder)
{
	if (szFolder == NULL)
	{
		return false;
	}

	size_t nSize = ::_tcslen(szFolder);
	if (nSize > 0)
	{
		if (FLIsFolder(szFolder) == true)
		{
			return true;
		}

		// 부모 폴더를 생성한다.
		TCHAR szPathBuffer[MAX_PATH] = { 0, };
		for (size_t i = 0; i < nSize; ++i)
		{
			szPathBuffer[i] = szFolder[i];
			if (szPathBuffer[i] == _T('\\') || szPathBuffer[i] == _T('/'))
			{
				szPathBuffer[i + 1] = _T('\0');
				if (FLIsFolder(szPathBuffer) == false)
				{
					if (FLCreateDirectory(szPathBuffer) == false)
					{
						return false;
					}
				}
			}
		}

		// 최종 폴더를 생성한다.
		// 마지막이 '\\' '/' 로 끝났다면 위에서 생성되었다.
		if (FLIsFolder(szFolder) == false)
		{
			if (FLCreateDirectory(szFolder) == false)
			{
				return false;
			}
		}
	}

	return true;
}



int		FLStrConvertChars(char* szString, const char* szOld, const char* szNew)
{
	int nReplaceCount = 0;
	if (szString != NULL && szOld != NULL && szNew != NULL)
	{
		size_t nNewLen = ::strlen(szNew);
		for (; *szString != '\0'; ++szString)
		{
			const char* pFind = ::strchr(szOld, *szString);
			if (pFind != NULL)
			{
				ptrdiff_t idx = pFind - szOld;
				if (0 <= idx && static_cast<size_t>(idx) < nNewLen)
				{
					*szString = szNew[idx];
					++nReplaceCount;
				}
			}
		}
	}
	return nReplaceCount;
}

void	FLStrLowercase(char* szString, size_t cchString)
{
	if (szString != NULL && cchString > 0)
	{
#if	defined(_MSC_VER) && (_MSC_VER >= 1400)
		FLVERIFY(::_strlwr_s(szString, cchString) == 0);
#else
		::_strlwr(szString);
#endif
	}
}

static const TCHAR	LOGGING_LEVEL_STRING[][10] = {
	_T("UNKNOWN"),
	_T("DEBUG"),
	_T("TRACE"),
	_T("INFO"),
	_T("WARNING"),
	_T("ERROR"),
	_T("FAULT"),
};


const TCHAR* GetLogLevelString(int nLevel)
{
	switch (nLevel)
	{
		case FLLOG_DEBUG:
		case FLLOG_TRACE:
		case FLLOG_INFO:
		case FLLOG_WARNING:
		case FLLOG_ERROR:
		case FLLOG_FAULT:
			return LOGGING_LEVEL_STRING[nLevel];
	}

	return LOGGING_LEVEL_STRING[0];
}


namespace
{
	unsigned int	__stdcall	FlushThread(void* pValue)
	{
		FLLogContext* pContext = reinterpret_cast<FLLogContext*>(pValue);
		pContext->Run();
		return 0;
	}
}


FLLogContext::FLLogContext()
{
	m_hThread = nullptr;
	m_bIsStop = true;

	m_dwInterval = 0;
}

FLLogContext::~FLLogContext()
{
	Stop();
	Clear();
}

void	FLLogContext::Clear()
{
	CMclAutoLock Lock(m_csFlushs);
	m_listFlushs.clear();
}

bool	FLLogContext::Start(DWORD dwInterval)
{
	m_bIsStop = false;
	m_dwInterval = dwInterval;

	DWORD dwThreadID = 0;
	m_hThread = chBEGINTHREADEX(NULL, 0, FlushThread, this, 0, &dwThreadID);
	if (m_hThread == nullptr || m_hThread == INVALID_HANDLE_VALUE)
	{
		m_bIsStop = true;
		return false;
	}
	return true;
}

void	FLLogContext::Stop(DWORD dwTimeout)
{
	if (m_hThread != NULL && m_hThread != INVALID_HANDLE_VALUE)
	{
		m_bIsStop = true;

		if (::WaitForSingleObject(m_hThread, dwTimeout) != WAIT_OBJECT_0)
		{
			::TerminateThread(m_hThread, 1);
		}

		::CloseHandle(m_hThread);
		m_hThread = NULL;
	}
}

void	FLLogContext::Attach(FLLogFlush* pFlush)
{
	if (pFlush != NULL)
	{
		CMclAutoLock Lock(m_csFlushs);
		m_listFlushs.push_back(pFlush);
	}
}

void	FLLogContext::Detach(FLLogFlush* pFlush)
{
	CMclAutoLock Lock(m_csFlushs);

	LOGFLUSH_ITER pos = m_listFlushs.begin();
	LOGFLUSH_ITER end = m_listFlushs.end();

	for (; pos != end; ++pos)
	{
		FLLogFlush* pTemp = (*pos);
		if (pTemp == pFlush)
		{
			m_listFlushs.erase(pos);
			break;
		}
	}
}

void	FLLogContext::Run()
{
	while (m_bIsStop == false)
	{
		RunFlush();
		::Sleep(m_dwInterval);
	}
	RunFlush();

	::TerminateThread(m_hThread, 1);
}

void	FLLogContext::Flush()
{
	RunFlush();
}

void	FLLogContext::RunFlush()
{
	CMclAutoLock Lock(m_csFlushs);

	LOGFLUSH_CITER pos = m_listFlushs.begin();
	LOGFLUSH_CITER end = m_listFlushs.end();

	for (; pos != end; ++pos)
	{
		FLLogFlush* pFlush = (*pos);
		if (pFlush != NULL)
		{
			pFlush->Flush();
		}
	}


}




//MEMPOOLER_IMPLEMENT(FLLogEvent, 128);

FLLogEvent* FLLogEvent::Alloc()
{
	return new FLLogEvent();
}

void	FLLogEvent::Free(FLLogEvent* pEvent)
{
	SAFE_DELETE(pEvent);
}

FLLogEvent::FLLogEvent()
{
	Clear();
}

FLLogEvent::~FLLogEvent()
{
	Clear();
}

void	FLLogEvent::Set(int nLevel, const TCHAR* szFunction, const TCHAR* szFile, int nLine)
{
	this->nLevel = nLevel;
	this->szFunction = szFunction;
	this->szFile = szFile;
	this->nLine = nLine;
	::GetLocalTime(&tTime);
}

void	FLLogEvent::Format(const TCHAR* szFormat, ...)
{
	va_list args;

	va_start(args, szFormat);
	FormatV(szFormat, args);
	va_end(args);
}

/*void	FLLogEvent::FormatV(const TCHAR* szFormat, va_list args)
{
	vsnprintf_s(szText, _countof(szText), szFormat, args);
}*/

void	FLLogEvent::Clear()
{
	pNext = NULL;

	nLevel = FLLOG_NONE;

	szFunction = NULL;
	szFile = NULL;
	nLine = 0;

	::memset(&tTime, 0, sizeof(tTime));

	::memset(szText, 0, sizeof(szText));
}


void	FLLogEventPoolDestroy()
{
	//MEMPOOLER_DESTROY(FLLogEvent);
}


FLLogFileName::~FLLogFileName()
{
}

bool	FLLogFileName::Generate(TCHAR* szFileName, size_t cchFileName, DWORD dwTryCount)
{
	return DoGenerate(szFileName, cchFileName, dwTryCount);
}


FLLogFixedFileName::FLLogFixedFileName()
{
	::memset(m_szFolder, 0, sizeof(m_szFolder));
	::memset(m_szFileName, 0, sizeof(m_szFileName));
}

FLLogFixedFileName::~FLLogFixedFileName()
{
	::memset(m_szFolder, 0, sizeof(m_szFolder));
	::memset(m_szFileName, 0, sizeof(m_szFileName));
}

bool	FLLogFixedFileName::SetInfo(const TCHAR* szFolder, const TCHAR* szFixedName)
{
	if (szFixedName == NULL)
		return false;

	if (szFolder != NULL)
		strcpy_s(m_szFolder, _countof(m_szFolder), szFolder);

	strcpy_s(m_szFileName, _countof(m_szFileName), szFixedName);

	if (FLCreateFolder(m_szFolder) == false)
		return false;

	return true;
}

bool	FLLogFixedFileName::DoGenerate(TCHAR* szFileName, size_t cchFileName, DWORD dwTryCount)
{
	if (szFileName != NULL && cchFileName > 0)
	{
		if (dwTryCount == 0)
		{
			sprintf_s(szFileName, cchFileName, _T("%s/%s"), m_szFolder, m_szFileName);
			return true;
		}
	}

	return false;
}

//////////////////////////////////////////////////////////////////////////

FLLogDateFileName::FLLogDateFileName()
{
	::memset(m_szFolder, 0, sizeof(m_szFolder));
	::memset(m_szPrefix, 0, sizeof(m_szPrefix));
}

FLLogDateFileName::~FLLogDateFileName()
{
	::memset(m_szFolder, 0, sizeof(m_szFolder));
	::memset(m_szPrefix, 0, sizeof(m_szPrefix));
}

bool	FLLogDateFileName::SetInfo(const TCHAR* szFolder, const TCHAR* szPrefix)
{
	if (szFolder != nullptr)
		strcpy_s(m_szFolder, _countof(m_szFolder), szFolder);

	if (szPrefix != nullptr)
		strcpy_s(m_szPrefix, _countof(m_szPrefix), szPrefix);

	if (FLCreateFolder(m_szFolder) == false)
		return false;

	return true;
}

bool	FLLogDateFileName::DoGenerate(TCHAR* szFileName, size_t cchFileName, DWORD dwTryCount)
{
	if (szFileName != NULL && cchFileName > 0)
	{
		SYSTEMTIME tNow = {};
		::GetLocalTime(&tNow);

		if (dwTryCount == 0)
		{
			sprintf_s(szFileName, cchFileName, _T("%s/%s_%04d-%02d-%02d.log"),
				(::_tcslen(m_szFolder) > 0 ? m_szFolder : _T(".")),
				(::_tcslen(m_szPrefix) > 0 ? m_szPrefix : _T("log")),
				tNow.wYear, tNow.wMonth, tNow.wDay);
		}
		else
		{
			sprintf_s(szFileName, cchFileName, _T("%s/%s_%04d-%02d-%02d(%u).log"),
				(::_tcslen(m_szFolder) > 0 ? m_szFolder : _T(".")),
				(::_tcslen(m_szPrefix) > 0 ? m_szPrefix : _T("log")),
				tNow.wYear, tNow.wMonth, tNow.wDay,
				dwTryCount);
		}

		return true;
	}

	return false;
}

//////////////////////////////////////////////////////////////////////////


FLLogDateTimeFileName::FLLogDateTimeFileName()
{
	::memset(m_szFolder, 0, sizeof(m_szFolder));
	::memset(m_szPrefix, 0, sizeof(m_szPrefix));
}

FLLogDateTimeFileName::~FLLogDateTimeFileName()
{
	::memset(m_szFolder, 0, sizeof(m_szFolder));
	::memset(m_szPrefix, 0, sizeof(m_szPrefix));
}

bool	FLLogDateTimeFileName::SetInfo(const TCHAR* szFolder, const TCHAR* szPrefix)
{
	if (szFolder != NULL)
		strcpy_s(m_szFolder, _countof(m_szFolder), szFolder);

	if (szPrefix != NULL)
		strcpy_s(m_szPrefix, _countof(m_szPrefix), szPrefix);

	if (FLCreateFolder(m_szFolder) == false)
		return false;
	return true;
}

bool	FLLogDateTimeFileName::DoGenerate(TCHAR* szFileName, size_t cchFileName, DWORD dwTryCount)
{
	if (szFileName != NULL && cchFileName > 0)
	{
		SYSTEMTIME tNow = {};
		::GetLocalTime(&tNow);

		if (dwTryCount == 0)
		{
			sprintf_s(szFileName, cchFileName, _T("%s/%s_%04d-%02d-%02d_%02d-%02d-%02d.log"),
				(::_tcslen(m_szFolder) > 0 ? m_szFolder : _T(".")),
				(::_tcslen(m_szPrefix) > 0 ? m_szPrefix : _T("log")),
				tNow.wYear, tNow.wMonth, tNow.wDay,
				tNow.wHour, tNow.wMinute, tNow.wSecond);
		}
		else
		{
			sprintf_s(szFileName, cchFileName, _T("%s/%s_%04d-%02d-%02d_%02d-%02d-%02d(%u).log"),
				(::_tcslen(m_szFolder) > 0 ? m_szFolder : _T(".")),
				(::_tcslen(m_szPrefix) > 0 ? m_szPrefix : _T("log")),
				tNow.wYear, tNow.wMonth, tNow.wDay,
				tNow.wHour, tNow.wMinute, tNow.wSecond,
				dwTryCount);
		}

		return true;
	}

	return false;
}



FLFile::FLFile()
{
	m_hFile = INVALID_HANDLE_VALUE;
}

FLFile::~FLFile()
{
	Close();
}

bool	FLFile::Create(const TCHAR* szName, DWORD dwAccessMode, DWORD dwShareMode, DWORD dwFlagsAndAttributes)
{
	m_hFile = ::CreateFile(szName, dwAccessMode, dwShareMode, NULL, CREATE_ALWAYS, dwFlagsAndAttributes, NULL);
	if (m_hFile == INVALID_HANDLE_VALUE)
	{
		return false;
	}

	if (::GetFileType(m_hFile) != FILE_TYPE_DISK)
	{
		Close();
		return false;
	}

	return true;
}

bool	FLFile::Open(const TCHAR* szName, DWORD dwAccessMode, DWORD dwShareMode, DWORD dwFlagsAndAttributes)
{

	m_hFile = ::CreateFile(szName, dwAccessMode, dwShareMode, NULL, OPEN_EXISTING, dwFlagsAndAttributes, NULL);
	if (m_hFile == INVALID_HANDLE_VALUE)
	{
		return false;
	}

	if (::GetFileType(m_hFile) != FILE_TYPE_DISK)
	{
		Close();
		return false;
	}

	return true;
}

void	FLFile::Close()
{
	if (m_hFile != INVALID_HANDLE_VALUE)
	{
		m_hFile = INVALID_HANDLE_VALUE;
	}
}

bool	FLFile::Opened()	const
{
	return (m_hFile != INVALID_HANDLE_VALUE);
}

size_t	FLFile::Read(void* pBuffer, size_t nSize)
{
	DWORD dwReadSize = 0;
	if (Opened() == true && pBuffer != NULL)
	{
		if (::ReadFile(m_hFile, pBuffer, static_cast<DWORD>(nSize), &dwReadSize, NULL) == FALSE)
		{
			dwReadSize = 0;
		}
	}

	return dwReadSize;
}

size_t	FLFile::Write(const void* pBuffer, size_t nSize)
{
	DWORD dwWrittenSize = 0;
	if (Opened() == true)
	{
		if (::WriteFile(m_hFile, pBuffer, static_cast<DWORD>(nSize), &dwWrittenSize, NULL) == FALSE)
		{
			dwWrittenSize = 0;
		}
	}

	return dwWrittenSize;
}

__int64	FLFile::Seek(__int64 n64Offset, int nOrigin)
{

	LARGE_INTEGER tLarge;
	tLarge.QuadPart = 0;

	if (Opened() == true)
	{
		tLarge.QuadPart = n64Offset;
		tLarge.LowPart = ::SetFilePointer(m_hFile, tLarge.LowPart, &tLarge.HighPart, nOrigin);
		if (tLarge.LowPart == INVALID_SET_FILE_POINTER && ::GetLastError() != NO_ERROR)
		{
			tLarge.QuadPart = INVALID_SET_FILE_POINTER;
		}
	}

	return tLarge.QuadPart;
}

bool	FLFile::Flush()
{
	if (Opened() == true)
	{
		if (::FlushFileBuffers(m_hFile) == FALSE)
		{
			return false;
		}

		return true;
	}

	return false;
}

unsigned __int64	FLFile::Size()	const
{

	ULARGE_INTEGER	tLarge;
	tLarge.QuadPart = 0;

	if (Opened() == true)
	{
		tLarge.LowPart = ::GetFileSize(m_hFile, &tLarge.HighPart);
		if (tLarge.LowPart == INVALID_SET_FILE_POINTER && ::GetLastError() != NO_ERROR)
		{
			tLarge.QuadPart = 0;
		}
	}

	return tLarge.QuadPart;
}

#if defined(_UNICODE) || defined(UNICODE)
static const unsigned char FLUTF16_LITTLE_ENDIAN_BOM[] = { 0xFF, 0xFE };
#endif

FLTextFile::FLTextFile()
{
}

FLTextFile::~FLTextFile()
{
	Close();
}

bool	FLTextFile::Create(const TCHAR* szName, DWORD dwAccessMode, DWORD dwShareMode, DWORD dwFlagsAndAttributes)
{
	if (szName != NULL)
	{
		if (m_cFile.Create(szName, dwAccessMode, dwShareMode, dwFlagsAndAttributes) == false)
		{
			return false;
		}

#if defined(_UNICODE) || defined(UNICODE)
		FLVERIFY(m_cFile.Write(FLUTF16_LITTLE_ENDIAN_BOM, sizeof(FLUTF16_LITTLE_ENDIAN_BOM)) == sizeof(FLUTF16_LITTLE_ENDIAN_BOM));
#endif

		return true;
	}

	return false;
}

bool	FLTextFile::Open(const TCHAR* szName, DWORD dwAccessMode, DWORD dwShareMode, DWORD dwFlagsAndAttributes)
{
	if (szName != NULL)
	{
		if (m_cFile.Open(szName, dwAccessMode, dwShareMode, dwFlagsAndAttributes) == false)
		{
			return false;
		}

#if defined(_UNICODE) || defined(UNICODE)
		unsigned char byBOM[sizeof(FLUTF16_LITTLE_ENDIAN_BOM)] = { 0, };
		if (m_cFile.Read(byBOM, sizeof(byBOM)) != 0)
		{
			if (::memcmp(byBOM, FLUTF16_LITTLE_ENDIAN_BOM, sizeof(FLUTF16_LITTLE_ENDIAN_BOM)) != 0)
			{
				m_cFile.Seek(0, FILE_BEGIN);
			}
		}
#endif

		return true;
	}

	return false;
}

void	FLTextFile::Close()
{
	m_cFile.Close();
}

bool	FLTextFile::Opened()	const
{
	return m_cFile.Opened();
}

size_t	FLTextFile::WriteText(const TCHAR* szText, size_t cchCount)
{
	size_t nWrittenSize = 0;
	if (szText != NULL && cchCount > 0 && Opened() == true)
	{
		nWrittenSize = m_cFile.Write(szText, (cchCount * sizeof(TCHAR)));
	}

	return (nWrittenSize / sizeof(TCHAR));
}

size_t	FLTextFile::ReadText(TCHAR* szText, size_t cchCount)
{
	size_t nReadSize = 0;
	if (szText != NULL && cchCount > 0 && Opened() == true)
	{
		nReadSize = m_cFile.Read(szText, ((cchCount - 1) * sizeof(TCHAR)));
		szText[nReadSize] = _T('\0');
	}

	return (nReadSize / sizeof(TCHAR));
}

size_t	FLTextFile::ReadLine(TCHAR* szText, size_t cchCount)
{
	size_t nReadCount = 0;
	if (szText != NULL && cchCount > 0 && Opened() == true)
	{
		size_t nMaxReadCount = cchCount - 1;
		while (nMaxReadCount > nReadCount)
		{
			TCHAR szOneChar = _T('\0');
			if (m_cFile.Read(&szOneChar, sizeof(szOneChar)) == 0)
			{
				// end of file
				break;
			}

			if (szOneChar != _T('\r') && szOneChar != _T('\n'))
			{
				// not new line
				szText[nReadCount] = szOneChar;
				++nReadCount;
			}
			else
			{
				// move next line
				if (m_cFile.Read(&szOneChar, sizeof(szOneChar)) != 0)
				{
					if (szOneChar != _T('\r') && szOneChar != _T('\n'))
					{
						m_cFile.Seek(-1i64 * static_cast<__int64>(sizeof(szOneChar)), FILE_CURRENT);
						break;
					}
				}

				break;
			}
		}

		szText[nReadCount] = _T('\0');
	}

	return nReadCount;
}

__int64	FLTextFile::Seek(__int64 n64Offset, int nOrigin)
{
	return m_cFile.Seek(n64Offset, nOrigin);
}

bool	FLTextFile::Flush()
{
	return m_cFile.Flush();
}

unsigned __int64	FLTextFile::Size()	const
{
	return m_cFile.Size();
}




FLLogFilter::~FLLogFilter()
{
}

bool	FLLogFilter::IsPublish(const FLLogEvent* pEvent)
{
	return DoIsPublish(pEvent);
}


void	FLLogFlush::Flush()
{
	DoFlush();
}


bool	FLLogFormat::Format(const FLLogEvent* pEvent, TCHAR* szBuffer, size_t cchCount)
{
	return DoFormat(pEvent, szBuffer, cchCount);
}



#include <iomanip>


//////////////////////////////////////////////////////////////////////////
namespace
{
	const TCHAR* szUnknownFunction = _T("Unknown Function");
}
//////////////////////////////////////////////////////////////////////////


//////////////////////////////////////////////////////////////////////////

bool	FLLogSampleFormat::DoFormat(const FLLogEvent* pEvent, TCHAR* szBuffer, size_t cchCount)
{
	const TCHAR* szFunction = pEvent->szFunction;
	if (szFunction == NULL)
	{
		szFunction = szUnknownFunction;
	}

	if (sprintf_s(szBuffer, cchCount, _T("[%s] %s(%d): %s\r\n"),
		GetLogLevelString(pEvent->nLevel),
		szFunction,
		pEvent->nLine,
		pEvent->szText) < 0)
	{
		return false;
	}

	return true;
}

//////////////////////////////////////////////////////////////////////////

bool	FLLogGenericFormat::DoFormat(const FLLogEvent* pEvent, TCHAR* szBuffer, size_t cchCount)
{
	const TCHAR* szFunction = pEvent->szFunction;
	if (szFunction == NULL)
	{
		szFunction = szUnknownFunction;
	}

	if (sprintf_s(szBuffer, cchCount,
		_T("[%04d-%02d-%02d %02d:%02d:%02d] (%s) %s(%d): %s\r\n"),
		pEvent->tTime.wYear, pEvent->tTime.wMonth, pEvent->tTime.wDay,
		pEvent->tTime.wHour, pEvent->tTime.wMinute, pEvent->tTime.wSecond,
		GetLogLevelString(pEvent->nLevel),
		szFunction,
		pEvent->nLine,
		pEvent->szText) < 0)
	{
		return false;
	}

	return true;
}

//////////////////////////////////////////////////////////////////////////

bool	FLLogCSVFormat::DoFormat(const FLLogEvent* pEvent, TCHAR* szBuffer, size_t cchCount)
{
	//////////////////////////////////////////////////////////////////////////
	// TODO 변환자 변경
	TCHAR szTempText[FLLOG_MAX_LOG_STRING] = { 0, };
	strcpy_s(szTempText, _countof(szTempText), pEvent->szText);
	FLStrConvertChars(szTempText, _T("\""), _T("`"));
	//////////////////////////////////////////////////////////////////////////

	const TCHAR* szFunction = pEvent->szFunction;
	if (szFunction == NULL)
	{
		szFunction = szUnknownFunction;
	}

	if (sprintf_s(szBuffer, cchCount,
		_T("\"%04d-%02d-%02d %02d:%02d:%02d\",\"%s\",\"%s\",\"%d\",\"%s\"\r\n"),
		pEvent->tTime.wYear, pEvent->tTime.wMonth, pEvent->tTime.wDay,
		pEvent->tTime.wHour, pEvent->tTime.wMinute, pEvent->tTime.wSecond,
		GetLogLevelString(pEvent->nLevel),
		szFunction,
		pEvent->nLine,
		szTempText) < 0)
	{
		return false;
	}

	return true;
}

//////////////////////////////////////////////////////////////////////////



FLLogLevelFilter::FLLogLevelFilter()
{
	m_nLevel = FLLOG_ALL;
}

FLLogLevelFilter::~FLLogLevelFilter()
{
}

int		FLLogLevelFilter::SetLevel(int nLevel)
{
	int nOldLevel = m_nLevel;
	m_nLevel = nLevel;
	return nOldLevel;
}

bool	FLLogLevelFilter::DoIsPublish(const FLLogEvent* pEvent)
{
	if (pEvent != NULL)
	{
		if (pEvent->nLevel >= m_nLevel)
		{
			return true;
		}
	}

	return false;
}

FLLogModule::FLLogModule()
{
	m_pHead = NULL;
	m_pTail = NULL;

	m_pFilter = NULL;
	m_pPublisher = NULL;
}

FLLogModule::~FLLogModule()
{
	Destroy();
}

bool	FLLogModule::Create(FLLogPublisher* pPublisher, FLLogFilter* pFilter)
{
	m_pFilter = pFilter;
	m_pPublisher = pPublisher;
	return true;
}

void	FLLogModule::Destroy()
{
	Flush();

	m_pFilter = NULL;
	m_pPublisher = NULL;
}

void	FLLogModule::Push(FLLogEvent* pEvent)
{
	if (pEvent != NULL)
	{
		pEvent->pNext = NULL;

		CMclAutoLock Lock(m_csEvent);
		if (m_pHead == NULL)
		{
			m_pHead = pEvent;
		}
		else
		{
			m_pTail->pNext = pEvent;
		}

		m_pTail = pEvent;
	}
}

void	FLLogModule::DoFlush()
{
	FLLogPublisher* pPublisher = m_pPublisher;
	FLLogFilter* pFilter = m_pFilter;
	if (pPublisher != NULL)
	{
		FLLogEvent* pEvent = Fetch();
		while (pEvent != NULL)
		{
			if (pFilter != NULL)
			{
				if (pFilter->IsPublish(pEvent) == true)
				{
					pPublisher->Publish(pEvent);
				}
			}

			FLLogEvent* pDelete = pEvent;
			pEvent = pEvent->pNext;

			FLLogEvent::Free(pDelete);
			pDelete = NULL;
		}

		pPublisher->DoneTick();
	}
}

FLLogEvent* FLLogModule::Fetch()
{
	CMclAutoLock Lock(m_csEvent);

	FLLogEvent* pEvent = m_pHead;
	m_pHead = NULL;
	m_pTail = NULL;

	return pEvent;
}



//////////////////////////////////////////////////////////////////////////

FLLogPubDebugString::FLLogPubDebugString()
{
}

FLLogPubDebugString::~FLLogPubDebugString()
{
}

void	FLLogPubDebugString::DoPublish(const FLLogEvent* pEvent)
{
	if (pEvent != NULL)
	{
		TCHAR szBuffer[FLLOG_MAX_LOG_STRING + 1024] = { 0, };

		FLLogSampleFormat cFormater;
		cFormater.Format(pEvent, szBuffer, _countof(szBuffer));

		::OutputDebugString(szBuffer);
	}
}

//////////////////////////////////////////////////////////////////////////

#include <cstdio>

FLLogPubStdOut::FLLogPubStdOut()
{
}

FLLogPubStdOut::~FLLogPubStdOut()
{
}

void	FLLogPubStdOut::DoPublish(const FLLogEvent* pEvent)
{
	if (pEvent != NULL)
	{
		TCHAR szBuffer[FLLOG_MAX_LOG_STRING + 1024] = { 0, };

		FLLogSampleFormat cFormater;
		cFormater.Format(pEvent, szBuffer, _countof(szBuffer));

		::_tprintf(_T("%s"), szBuffer);
	}
}

//////////////////////////////////////////////////////////////////////////

FLLogPubMessageBox::FLLogPubMessageBox()
{
	m_bShow = true;
}

FLLogPubMessageBox::~FLLogPubMessageBox()
{
}

void	FLLogPubMessageBox::DoPublish(const FLLogEvent* pEvent)
{
	if (pEvent != NULL)
	{
		if (m_bShow == true)
		{
			TCHAR szBuffer[FLLOG_MAX_LOG_STRING + 1024] = { 0, };

			FLLogSampleFormat cFormater;
			cFormater.Format(pEvent, szBuffer, _countof(szBuffer));

			if (::MessageBox(NULL, szBuffer, GetLogLevelString(pEvent->nLevel), MB_OKCANCEL) == IDCANCEL)
			{
				m_bShow = false;
			}
		}
	}
}

//////////////////////////////////////////////////////////////////////////

FLLogPubComposite::FLLogPubComposite()
{
}

FLLogPubComposite::~FLLogPubComposite()
{
	Clear();
}

void	FLLogPubComposite::Add(FLLogPublisher* pPublisher)
{
	if (pPublisher != NULL)
	{
		CMclAutoLock	Lock(m_csPublishers);
		m_listPublishers.push_back(pPublisher);
	}
}

void	FLLogPubComposite::Delete(FLLogPublisher* pPublisher)
{
	CMclAutoLock	Lock(m_csPublishers);

	std::list< FLLogPublisher* >::iterator pos = m_listPublishers.begin();
	std::list< FLLogPublisher* >::iterator end = m_listPublishers.end();

	for (; pos != end; ++pos)
	{
		FLLogPublisher* pDestPublisher = (*pos);
		if (pDestPublisher == pPublisher)
		{
			m_listPublishers.erase(pos);
			break;
		}
	}
}

void	FLLogPubComposite::Clear()
{
	CMclAutoLock	Lock(m_csPublishers);
	m_listPublishers.clear();
}

void	FLLogPubComposite::DoPublish(const FLLogEvent* pEvent)
{
	if (pEvent != NULL)
	{
		CMclAutoLock	Lock(m_csPublishers);

		std::list< FLLogPublisher* >::const_iterator pos = m_listPublishers.begin();
		std::list< FLLogPublisher* >::const_iterator end = m_listPublishers.end();

		for (; pos != end; ++pos)
		{
			FLLogPublisher* pPublisher = (*pos);
			if (pPublisher != NULL)
			{
				pPublisher->Publish(pEvent);
			}
		}
	}
}

void	FLLogPubComposite::DoDoneTick()
{
	CMclAutoLock	Lock(m_csPublishers);

	std::list< FLLogPublisher* >::const_iterator pos = m_listPublishers.begin();
	std::list< FLLogPublisher* >::const_iterator end = m_listPublishers.end();

	for (; pos != end; ++pos)
	{
		FLLogPublisher* pPublisher = (*pos);
		if (pPublisher != NULL)
		{
			pPublisher->DoneTick();
		}
	}
}


FLLogPubFile::FLLogPubFile()
{
	m_pLogFileName = NULL;
	m_pFormater = NULL;
	m_nMaxSize = 0;
}

FLLogPubFile::~FLLogPubFile()
{
	Destroy();
}

bool	FLLogPubFile::Create(FLLogFileName* pLogFileName, FLLogFormat* pFormater, size_t nMaxSize)
{
	if (pLogFileName == NULL || pFormater == NULL)
	{
		return false;
	}

	m_pFormater = pFormater;
	m_pLogFileName = pLogFileName;
	m_nMaxSize = nMaxSize;
	return true;
}

void	FLLogPubFile::Destroy()
{
	if (m_cTextFile.Opened() == true)
	{
		m_cTextFile.Flush();
		m_cTextFile.Close();
	}

	m_pLogFileName = NULL;
	m_pFormater = NULL;
	m_nMaxSize = 0;
}

void	FLLogPubFile::DoPublish(const FLLogEvent* pEvent)
{
	if (NeedNewFile() == true)
	{
		if (CreateNewFile() == false)
		{
			return;
		}
	}

	WriteLogEvent(pEvent);
}

void	FLLogPubFile::DoDoneTick()
{
	m_cTextFile.Flush();
}

bool	FLLogPubFile::NeedNewFile()	const
{
	if (m_cTextFile.Opened() == false)
	{
		return true;
	}

	if (m_nMaxSize > 0 && m_cTextFile.Size() >= m_nMaxSize)
	{
		return true;
	}

	return false;
}

bool	FLLogPubFile::CreateNewFile()
{
	if (m_pLogFileName == NULL)
	{
		return false;
	}

	if (m_cTextFile.Opened() == true)
	{
		m_cTextFile.Close();
	}

	TCHAR szFileName[MAX_PATH] = { 0, };
	DWORD dwTryCount = 0;

	while (dwTryCount < USHRT_MAX)
	{
		if (m_pLogFileName->Generate(szFileName, _countof(szFileName), dwTryCount) == false)
		{
			return false;
		}

		if (m_cTextFile.Open(szFileName, GENERIC_WRITE, FILE_SHARE_READ) == true ||
			m_cTextFile.Create(szFileName, GENERIC_WRITE, FILE_SHARE_READ) == true)
		{
			m_cTextFile.Seek(0, FILE_END);
			break;
		}

		++dwTryCount;
	}

	return true;
}

void	FLLogPubFile::WriteLogEvent(const FLLogEvent* pEvent)
{
	if (pEvent == NULL || m_pFormater == NULL)
	{
		return;
	}

	TCHAR szBuffer[FLLOG_MAX_LOG_STRING + 1024] = { 0, };
	if (m_pFormater->Format(pEvent, szBuffer, _countof(szBuffer)) == true)
	{
		m_cTextFile.WriteText(szBuffer, strnlen_s(szBuffer, _countof(szBuffer)));
	}
}



FLLogPublisher::~FLLogPublisher()
{
}

void	FLLogPublisher::Publish(const FLLogEvent* pEvent)
{
	DoPublish(pEvent);
}

void	FLLogPublisher::DoneTick()
{
	DoDoneTick();
}

void	FLLogPublisher::DoDoneTick()
{
}


//////////////////////////////////////////////////////////////////////////
DWORD	FLMyTrace::Key(const char* pszKey)
{
	char szLwr[256] = { 0, };
	strcpy_s(szLwr, _countof(szLwr), pszKey);
	FLStrLowercase(szLwr, _countof(szLwr));

	DWORD dwKey = 0, dwNum = 0;
	for (int i = static_cast<int>(::strlen(szLwr)), j = 0; i > 0 && j < 4; j++, i--)
	{
		dwKey = dwKey << 8;
		dwNum = szLwr[i - 1];
		dwKey |= dwNum;
	}

	return dwKey;
}
//////////////////////////////////////////////////////////////////////////

FLMyTrace::FLMyTrace()
{
	m_hFont = NULL;
	m_nHead = m_nTail = 0;
	::memset(m_szStatusBar, 0, sizeof(m_szStatusBar));
}

FLMyTrace::~FLMyTrace()
{
	if (m_hFont)
	{
		::DeleteObject(m_hFont);
		m_hFont = NULL;
	}
}

void	FLMyTrace::Initialize(HWND hWnd, const TCHAR* pszFace, COLORREF cr, COLORREF crBk)
{
	m_hWnd = hWnd;
	m_cr = cr;
	m_crBk = crBk;
	m_hFont = ::CreateFont(24, 0, 0, 0, 0, 0, 0, 0, DEFAULT_CHARSET, 0, 0, PROOF_QUALITY, VARIABLE_PITCH | FF_DONTCARE, pszFace);
}

int		FLMyTrace::FindKey(DWORD dwKey)
{
	if (m_nHead <= m_nTail)
	{
		for (int i = m_nHead; i < m_nTail; i++)
		{
			if (m_tMyTrace[i].dwKey == dwKey)
				return i;
		}
	}
	else
	{
		for (int i = m_nHead; i < MAX_LOG; i++)
		{
			if (m_tMyTrace[i].dwKey == dwKey)
				return i;
		}
		for (int i = 0; i < m_nTail; i++)
		{
			if (m_tMyTrace[i].dwKey == dwKey)
				return i;
		}
	}

	return -1;
}

void	FLMyTrace::Add(DWORD dwKey, BOOL bInverse, const TCHAR* pszFormat, ...)
{
	static const DWORD dwKeyStatusBar = FLMyTrace::Key("status");

	va_list args;
	va_start(args, pszFormat);
	TCHAR szBuffer[512] = { 0, };
	vsprintf_s(szBuffer, _countof(szBuffer), pszFormat, args);
	va_end(args);

	if (bInverse)
	{
		int nString = static_cast<int>(::_tcslen(szBuffer));
		for (int i = 0; i < 160 - nString; ++i)
		{
			szBuffer[nString + i] = _T(' ');
		}

		szBuffer[159] = _T('\0');
	}

	{
		int nIndex = 0;
		CMclAutoLock kLock(m_kAddRemoveLock);

		if (dwKey == dwKeyStatusBar)
		{
			strcpy_s(m_szStatusBar, _countof(m_szStatusBar), szBuffer);
		}
		else
		{
			if (dwKey == 0 || (nIndex = FindKey(dwKey)) < 0)
			{
				m_tMyTrace[m_nTail].dwKey = dwKey;
				m_tMyTrace[m_nTail].bInverse = bInverse;

				strcpy_s(m_tMyTrace[m_nTail].szText, _countof(m_tMyTrace[m_nTail].szText), szBuffer);

				m_nTail = (m_nTail + 1) % MAX_LOG;
				if (m_nTail == m_nHead)
				{
					m_nHead = (m_nHead + 1) % MAX_LOG;
				}
			}
			else
			{
				m_tMyTrace[nIndex].bInverse = bInverse;
				strcpy_s(m_tMyTrace[nIndex].szText, _countof(m_tMyTrace[nIndex].szText), szBuffer);
			}
		}
	}

	::InvalidateRect(m_hWnd, NULL, TRUE);
}

void	FLMyTrace::AddLine(TCHAR ch)
{
	TCHAR szLine[160] = { 0, };
	for (int i = 0; i < _countof(szLine) - 1; ++i)
	{
		szLine[i] = ch;
	}

	szLine[159] = _T('\0');
	Add(0, FALSE, szLine);
}

void	FLMyTrace::Paint(HDC hDC)
{
	static const int nYStatusBar = 14 * (MAX_LOG - 1) + 5;

	HFONT hFontOld = reinterpret_cast<HFONT>(::SelectObject(hDC, m_hFont));
	::SetBkColor(hDC, m_cr);

	{
		int cy = 0;

		CMclAutoLock kLock(m_kAddRemoveLock);
		if (m_nHead <= m_nTail)
		{
			for (int i = m_nHead; i < m_nTail; i++, cy += 14)
			{
				TextOut(hDC, 4, cy, m_tMyTrace[i].szText, m_tMyTrace[i].bInverse);
			}
		}
		else
		{
			for (int i = m_nHead; i < MAX_LOG; i++, cy += 14)
			{
				TextOut(hDC, 4, cy, m_tMyTrace[i].szText, m_tMyTrace[i].bInverse);
			}
			for (int i = 0; i < m_nTail; i++, cy += 14)
			{
				TextOut(hDC, 4, cy, m_tMyTrace[i].szText, m_tMyTrace[i].bInverse);
			}
		}

		if (m_szStatusBar[0] != '\0')
		{
			FLMyTrace::TextOut(hDC, 0, nYStatusBar - 14, _T("________________________________________________________________________________________________________________________________________________________________"), FALSE);
			FLMyTrace::TextOut(hDC, 4, nYStatusBar, m_szStatusBar, FALSE);
		}
	}

	::SelectObject(hDC, hFontOld);
}

void	FLMyTrace::TextOut(HDC hDC, int x, int y, const TCHAR* pszString, BOOL bInverse)
{
	::SetBkMode(hDC, bInverse ? OPAQUE : TRANSPARENT);
	::SetTextColor(hDC, bInverse ? m_crBk : m_cr);

	int nString = static_cast<int>(::_tcslen(pszString));
	::TextOut(hDC, x, y, pszString, nString);
}

void	FLMyTrace::GetText(DWORD dwKey, LPTSTR pszText, size_t cchText)
{
	int nIndex = FindKey(dwKey);
	if (nIndex >= 0)
	{
		strcpy_s(pszText, cchText, m_tMyTrace[nIndex].szText);
	}
}




//////////////////////////////////////////////////////////////////////////
FLLogFacade::FLLog::FLLog()
{
	m_pFactory = NULL;
	m_pUserPublisher = NULL;
	::memset(m_szName, 0, sizeof(m_szName));
}

FLLogFacade::FLLog::~FLLog()
{
	Destroy();
}

bool	FLLogFacade::FLLog::Create(FLLogContext* pContext, const TCHAR* szName, FLLogPubFactory* pFactory)
{
	if (pContext == NULL || szName == NULL || pFactory == NULL)
	{
		return false;
	}

	strcpy_s(m_szName, _countof(m_szName), szName);

	m_pFactory = pFactory;
	m_pUserPublisher = m_pFactory->Create(szName);
	if (m_pUserPublisher == NULL)
	{
		return false;
	}

	m_cPubComposite.Add(m_pUserPublisher);

#ifndef	_DEBUG
	m_cLevelFilter.SetLevel(FLLOG_INFO);
#endif

	if (m_cModule.Create(&m_cPubComposite, &m_cLevelFilter) == false)
	{
		return false;
	}

	pContext->Attach(&m_cModule);
	return true;
}

void	FLLogFacade::FLLog::Destroy()
{
	::memset(m_szName, 0, sizeof(m_szName));
	m_cModule.Destroy();

	m_cPubComposite.Clear();

	if (m_pFactory != NULL && m_pUserPublisher != NULL)
	{
		m_pFactory->Destroy(m_pUserPublisher);
	}

	m_pFactory = NULL;
	m_pUserPublisher = NULL;
}

void	FLLogFacade::FLLog::AddPublisher(FLLogPublisher* pPublisher)
{
	m_cPubComposite.Add(pPublisher);
}

void	FLLogFacade::FLLog::DeletePublisher(FLLogPublisher* pPublisher)
{
	m_cPubComposite.Delete(pPublisher);
}

void	FLLogFacade::FLLog::Push(FLLogEvent* pEvent)
{
	m_cModule.Push(pEvent);
}

bool	FLLogFacade::FLLog::IsEqual(const TCHAR* szName)	const
{
	if (m_szName == szName || ::_tcsicmp(m_szName, szName) == 0)
	{
		return true;
	}

	return false;
}

int		FLLogFacade::FLLog::SetLevel(int nLevel)
{
	return m_cLevelFilter.SetLevel(nLevel);
}

const TCHAR* FLLogFacade::FLLog::GetName()	const
{
	return m_szName;
}
//////////////////////////////////////////////////////////////////////////

static const TCHAR* NETWORK_LOG_NAME = nullptr;

void	SetNetworkLogName(const TCHAR* szName)
{
	NETWORK_LOG_NAME = szName;
}

const TCHAR* GetNetworkLogName()
{
	return NETWORK_LOG_NAME;
}

FLLogFacade* FLLogFacade::GetInstance()
{
	static FLLogFacade cLogFacade;
	return &cLogFacade;
}

FLLogFacade::FLLogFacade()
{
	m_pLastHit = NULL;
	Start();
}

FLLogFacade::~FLLogFacade()
{
	SetNetworkLogName(NULL);
	Stop();

	{
		m_pLastHit = NULL;

		CMclAutoLock Lock(m_csLogs);

		LOG_ITER pos = m_listLogs.begin();
		LOG_ITER end = m_listLogs.end();

		for (; pos != end; ++pos)
		{
			FLLog* pTemp = (*pos);
			SAFE_DELETE(pTemp);
		}

		m_listLogs.clear();
	}

	FLLogEventPoolDestroy();
}

void	FLLogFacade::Start()
{
	FLVERIFY(m_cContext.Start());
}

void	FLLogFacade::Stop()
{
	m_cContext.Stop();
}

bool	FLLogFacade::AddNetworkLog(const TCHAR* szName)
{
	if (Add(szName) == false)
	{
		return false;
	}

	FLLog* pLog = Search(szName);
	if (pLog == NULL)
	{
		return false;
	}

	SetNetworkLogName(pLog->GetName());
	return true;
}

bool	FLLogFacade::Add(const TCHAR* szName)
{
	FLLog* pLog = Search(szName);
	if (pLog == NULL)
	{
		pLog = new FLLog();
		if (pLog->Create(&m_cContext, szName, &m_cPubFactory) == false)
		{
			pLog->Destroy();
			SAFE_DELETE(pLog);
			return false;
		}

		CMclAutoLock Lock(m_csLogs);
		m_listLogs.push_back(pLog);
	}

	return true;
}

void	FLLogFacade::AddPublisher(const TCHAR* szName, FLLogPublisher* pPublisher)
{
	FLLog* pLog = SearchAndCreate(szName);
	if (pLog != NULL)
	{
		pLog->AddPublisher(pPublisher);
	}
}

void	FLLogFacade::DeletePublisher(const TCHAR* szName, FLLogPublisher* pPublisher)
{
	FLLog* pLog = SearchAndCreate(szName);
	if (pLog != NULL)
	{
		pLog->DeletePublisher(pPublisher);
	}
}

int		FLLogFacade::ChangeLevel(const TCHAR* szName, int nLevel)
{
	FLLog* pLog = SearchAndCreate(szName);
	if (pLog != NULL)
	{
		return pLog->SetLevel(nLevel);
	}

	return FLLOG_ALL;
}

void	FLLogFacade::Push(const TCHAR* szName, int nLevel, const TCHAR* szFunction, const TCHAR* szFile, int nLine, const TCHAR* szFormat, ...)
{
	if (szName == NULL)
	{
		return;
	}

	va_list args;
	va_start(args, szFormat);

	FLLogEvent* pEvent = FLLogEvent::Alloc();
	pEvent->Set(nLevel, szFunction, szFile, nLine);
	pEvent->FormatV(szFormat, args);

	va_end(args);

	if (Push(szName, pEvent) == false)
	{
		FLLogEvent::Free(pEvent);
	}
}

bool	FLLogFacade::Push(const TCHAR* szName, FLLogEvent* pEvent)
{
	if (szName == NULL)
	{
		return false;
	}

	FLLog* pLog = SearchAndCreate(szName);
	if (pLog != NULL)
	{
		pLog->Push(pEvent);
		return true;
	}

	return false;
}

void	FLLogFacade::Flush()
{
	m_cContext.Flush();
}

FLLogFacade::FLLog* FLLogFacade::SearchAndCreate(const TCHAR* szName)
{
	FLLog* pLog = Search(szName);
	if (pLog == NULL)
	{
		FLVERIFY(Add(szName));
		pLog = Search(szName);
	}

	return pLog;
}

FLLogFacade::FLLog* FLLogFacade::Search(const TCHAR* szName)
{
	FLLog* pLog = NULL;
	if (m_pLastHit != NULL && m_pLastHit->IsEqual(szName) == true)
	{
		pLog = m_pLastHit;
	}
	else
	{
		CMclAutoLock Lock(m_csLogs);

		LOG_ITER pos = m_listLogs.begin();
		LOG_ITER end = m_listLogs.end();

		for (; pos != end; ++pos)
		{
			FLLog* pTemp = (*pos);
			if (pTemp != NULL)
			{
				if (pTemp->IsEqual(szName) == true)
				{
					pLog = pTemp;
					m_pLastHit = pLog;
					break;
				}
			}
		}
	}

	return pLog;
}

#include <shlwapi.h>
#pragma comment( lib, "shlwapi.lib" )


FLLogPubGeneric::FLLogPubGeneric()
{
	m_pFormater = NULL;
}

FLLogPubGeneric::~FLLogPubGeneric()
{
	Destroy();
}

bool	FLLogPubGeneric::Create(const TCHAR* szName, const TCHAR* szFolder, const TCHAR* szFormat, size_t nMaxLogFileSize)
{
	if (szName == NULL || szFormat == NULL)
	{
		return false;
	}

	if (::_tcsicmp(szFormat, _T("Generic")) == 0)
	{
		m_pFormater = new FLLogGenericFormat();
	}
	else if (::_tcsicmp(szFormat, _T("CSV")) == 0)
	{
		m_pFormater = new FLLogCSVFormat();
	}

	if (m_pFormater == NULL)
	{
		return false;
	}

	if (m_cLogFileName.SetInfo(szFolder, szName) == false)
	{
		return false;
	}

	if (m_cPubFile.Create(&m_cLogFileName, m_pFormater, nMaxLogFileSize) == false)
	{
		return false;
	}

	return true;
}

void	FLLogPubGeneric::Destroy()
{
	m_cPubFile.Destroy();

	SAFE_DELETE(m_pFormater);
}

void	FLLogPubGeneric::DoPublish(const FLLogEvent* pEvent)
{
#ifdef	_DEBUG
	m_cPubDebugString.Publish(pEvent);
#endif
	m_cPubFile.Publish(pEvent);
}

//////////////////////////////////////////////////////////////////////////

FLLogGenericPubFactory::FLLogGenericPubFactory()
{
	strcpy_s(m_szFormat, _countof(m_szFormat), _T("Generic"));

	TCHAR szModuleFullPath[MAX_PATH] = { 0, };
	::GetModuleFileName(NULL, szModuleFullPath, _countof(szModuleFullPath));
	::PathRemoveFileSpec(szModuleFullPath);
	::PathAppend(szModuleFullPath, _T("\\Log"));
	strcpy_s(m_szFolder, _countof(m_szFolder), szModuleFullPath);

	m_nMaxLogFileSize = MAX_LOGFILE_SIZE;
}

FLLogGenericPubFactory::~FLLogGenericPubFactory()
{
}

FLLogPublisher* FLLogGenericPubFactory::DoCreate(const TCHAR* szName)
{
	FLLogPubGeneric* pPublisher = new FLLogPubGeneric();
	if (pPublisher != NULL)
	{
		if (pPublisher->Create(szName, m_szFolder, m_szFormat, m_nMaxLogFileSize) == true)
		{
			return pPublisher;
		}

		SAFE_DELETE(pPublisher);
	}

	return NULL;
}

void	FLLogGenericPubFactory::DoDestroy(FLLogPublisher* pPublisher)
{
	SAFE_DELETE(pPublisher);
}

void	FLLogGenericPubFactory::SetFormater(const TCHAR* szFormat)
{
	strcpy_s(m_szFormat, _countof(m_szFormat), szFormat);
}

void	FLLogGenericPubFactory::SetFolder(const TCHAR* szFolder)
{
	FLVERIFY(::GetFullPathName(szFolder, _countof(m_szFolder), m_szFolder, NULL) != 0);
}

void	FLLogGenericPubFactory::SetMaxLogFileSize(size_t nMaxLogFileSize)
{
	m_nMaxLogFileSize = nMaxLogFileSize;
}


FLLogPoster::FLLogPoster(int nLevel, const TCHAR* szFunction, const TCHAR* szFile, int nLine)
	: m_nLevel(nLevel)
	, m_szFunction(szFunction)
	, m_szFile(szFile)
	, m_nLine(nLine)
{
}

/*void	FLLogPoster::operator()(const TCHAR* szFormat, ...)
{

	const TCHAR* szName = PROGRAM_NAME;

	va_list args;
	va_start(args, szFormat);

	FLLogEvent* pEvent = FLLogEvent::Alloc();
	pEvent->Set(m_nLevel, m_szFunction, m_szFile, m_nLine);
	pEvent->FormatV(szFormat, args);

	va_end(args);

	if (g_cLogFacade->Push(szName, pEvent) == false)
	{
		FLLogEvent::Free(pEvent);
	}
}*/

void NOOP_FUNC(...)
{

}

FLLogPubFactory::~FLLogPubFactory()
{
}

FLLogPublisher* FLLogPubFactory::Create(const TCHAR* szName)
{
	return DoCreate(szName);
}

void	FLLogPubFactory::Destroy(FLLogPublisher* pPublisher)
{
	DoDestroy(pPublisher);
}


namespace
{
	const int LOG_COLUMN_COUNT = 5;
	const TCHAR	LOG_LEVEL_STRING[][10] =
	{
		_T("ALL"),
		_T("DEBUG"),
		_T("TRACE"),
		_T("INFO"),
		_T("WARNING"),
		_T("ERROR"),
		_T("FAULT"),
		_T("NONE"),
	};

#define	FLLOG_DIALOG_LOGGING_MESSAGE	WM_USER+1
}

/*
#define IDC_FLRESOURCE_LOGGING_LIST     1001
#define IDC_FLRESOURCE_LOGGING_COMBO    1002
#define	FLRESOURCE_LOGGING_DIALOG_ID	_T( "IDD_FLRESOURCE_LOGGING_DIALOG" )

FLLogPubLoggingDialog::FLLogPubLoggingDialog()
{
	m_hResDll = NULL;
}

FLLogPubLoggingDialog::~FLLogPubLoggingDialog()
{
	Destroy();
}

bool	FLLogPubLoggingDialog::Create(const TCHAR* szName, HWND hParent, const TCHAR* szResDllPath)
{
	if (szResDllPath == NULL)
	{
		return false;
	}

	m_hResDll = ::LoadLibrary(szResDllPath);
	if (m_hResDll == NULL)
	{
		return false;
	}
	if (FLDialog::Create(FLRESOURCE_LOGGING_DIALOG_ID, hParent, m_hResDll) == false)
		return false;

	TCHAR szTitle[128] = { 0, };
	if (szName != NULL)
	{
		sprintf_s(szTitle, _countof(szTitle), _T("%s Logging Dialog"), szName);
	}
	else
	{
		strcpy_s(szTitle, _countof(szTitle), _T("Logging Dialog"));
	}

	SetTitle(szTitle);

	m_cLevelFilter.SetLevel(FLLOG_INFO);
	SetShowLevel(FLLOG_INFO);
	return true;
}

void	FLLogPubLoggingDialog::Destroy()
{
	FLDialog::Destroy();

	if (m_hResDll != NULL)
	{
		::FreeLibrary(m_hResDll);
		m_hResDll = NULL;
	}

	{
		CMclAutoLock kLock(m_kListLock);

		LOGGING_LIST_ITER pos = m_listLoggingMessage.begin();
		LOGGING_LIST_ITER end = m_listLoggingMessage.end();

		for (; pos != end; ++pos)
		{
			T_LOGGING_MESSAGE_PARAM* pMessage = *pos;
			if (pMessage != NULL)
			{
				delete pMessage;
				pMessage = NULL;
			}
		}

		m_listLoggingMessage.clear();
	}
}

int		FLLogPubLoggingDialog::SetShowLevel(int nLevel)
{
	m_cComboBox.SetCurSel(nLevel);
	return m_cLevelFilter.SetLevel(nLevel);
}

void	FLLogPubLoggingDialog::DoPublish(const FLLogEvent* pEvent)
{
	if (pEvent != NULL && m_hWnd != NULL)
	{
		if (m_cLevelFilter.IsPublish(pEvent) == true)
		{
			T_LOGGING_MESSAGE_PARAM* pParam = new T_LOGGING_MESSAGE_PARAM;
			if (pParam != NULL)
			{
				pParam->nLevel = pEvent->nLevel;
				pParam->szFunction = pEvent->szFunction;
				pParam->szFile = pEvent->szFile;
				pParam->nLine = pEvent->nLine;
				pParam->tTime = pEvent->tTime;
				pParam->strText = pEvent->szText;

				{
					CMclAutoLock kLock(m_kListLock);
					m_listLoggingMessage.push_back(pParam);
				}

				::PostMessage(m_hWnd, FLLOG_DIALOG_LOGGING_MESSAGE, 0, 0);
			}
		}
	}
}

INT_PTR	FLLogPubLoggingDialog::MessageHandler(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	switch (uMsg)
	{
		case WM_INITDIALOG:					OnInitDialog(hWnd, wParam, lParam);		break;
		case WM_COMMAND:					OnCommand(hWnd, wParam, lParam);			break;
		case FLLOG_DIALOG_LOGGING_MESSAGE:	OnLoggingMessage(hWnd, wParam, lParam);	break;
	}

	return FALSE;
}

INT_PTR	FLLogPubLoggingDialog::OnInitDialog(HWND hWnd, WPARAM wParam, LPARAM lParam)
{
	(hWnd);
	(wParam);
	(lParam);

	MoveUnderOfParent();
	if (InitListView() == false)
	{
		return FALSE;
	}

	if (InitComboBox() == false)
	{
		return FALSE;
	}

	return TRUE;
}

void	FLLogPubLoggingDialog::MoveUnderOfParent()
{
	if (m_hWnd != NULL && m_hParent != NULL)
	{
		RECT tMyRect, tParentRealRect;
		::GetClientRect(m_hWnd, &tMyRect);
		::GetWindowRect(m_hParent, &tParentRealRect);

		int nCaption = ::GetSystemMetrics(SM_CYCAPTION);
		int nWidth = tMyRect.right - tMyRect.left;
		int nHeight = tMyRect.bottom - tMyRect.top;

		int nX = tParentRealRect.left;
		if (nX < 0)
		{
			nX = 0;
		}
		int nY = tParentRealRect.bottom;
		if (nY < 0)
		{
			nY = 0;
		}

		::MoveWindow(m_hWnd, nX, nY, nWidth, nHeight + nCaption, TRUE);
	}
}

bool	FLLogPubLoggingDialog::InitListView()
{
	// 리스트 초기화
	if (m_cListView.Create(m_hWnd, IDC_FLRESOURCE_LOGGING_LIST) == false)
	{
		return false;
	}

	m_cListView.SetStyle(LVS_EX_FULLROWSELECT);

	RECT tViewSize;
	m_cListView.GetRect(&tViewSize);

	static const TCHAR* cColNames[LOG_COLUMN_COUNT] =
	{
		_T("Date"),
		_T("Level"),
		_T("Function"),
		_T("Line"),
		_T("Text")
	};
	static const int nColWitdh[LOG_COLUMN_COUNT] =
	{
		125,
		75,
		200,
		50,
		480
		//static_cast< int >( tViewSize.right*0.15 ),
		//static_cast< int >( tViewSize.right*0.10 ),
		//static_cast< int >( tViewSize.right*0.20 ),
		//static_cast< int >( tViewSize.right*0.05 ),
		//static_cast< int >( tViewSize.right*0.50 )
	};

	m_cListView.SetColumn(LOG_COLUMN_COUNT, cColNames, nColWitdh);
	return true;
}

bool	FLLogPubLoggingDialog::InitComboBox()
{
	if (m_cComboBox.Create(m_hWnd, IDC_FLRESOURCE_LOGGING_COMBO) == false)
	{
		return false;
	}

	for (int i = 0; i < _countof(LOG_LEVEL_STRING); ++i)
	{
		m_cComboBox.AddItem(LOG_LEVEL_STRING[i]);
	}

	return true;
}

INT_PTR	FLLogPubLoggingDialog::OnCommand(HWND hWnd, WPARAM wParam, LPARAM lParam)
{
	(hWnd);
	(lParam);

	switch (LOWORD(wParam))
	{
		case IDOK:		::EndDialog(m_hWnd, IDOK);		return TRUE;
		case IDCANCEL:	::EndDialog(m_hWnd, IDCANCEL);	return TRUE;

		default:
		{
			if (LOWORD(wParam) == IDC_FLRESOURCE_LOGGING_COMBO)
			{
				if (HIWORD(wParam) == CBN_SELCHANGE)
				{
					OnComboBoxSelChange();
				}
			}
		}
		break;
	}

	return TRUE;
}

void	FLLogPubLoggingDialog::OnComboBoxSelChange()
{
	int nSelect = static_cast<int>(m_cComboBox.GetCurSel());
	m_cLevelFilter.SetLevel(nSelect);
}

INT_PTR	FLLogPubLoggingDialog::OnLoggingMessage(HWND hWnd, WPARAM wParam, LPARAM lParam)
{
	(hWnd);
	(wParam);
	(lParam);

	LOGGING_LIST listSwap;
	{
		CMclAutoLock kLock(m_kListLock);
		listSwap.swap(m_listLoggingMessage);
	}

	LOGGING_LIST_ITER pos = listSwap.begin();
	LOGGING_LIST_ITER end = listSwap.end();

	for (; pos != end; ++pos)
	{
		T_LOGGING_MESSAGE_PARAM* pMessage = *pos;
		if (pMessage != NULL)
		{
			TCHAR szDate[128] = { 0, };
			TCHAR szLine[32] = { 0, };

			sprintf_s(szDate, _countof(szDate),
				_T("%04d-%02d-%02d %02d:%02d:%02d"),
				pMessage->tTime.wYear, pMessage->tTime.wMonth, pMessage->tTime.wDay,
				pMessage->tTime.wHour, pMessage->tTime.wMinute, pMessage->tTime.wSecond);

			sprintf_s(szLine, _countof(szLine), _T("%d"), pMessage->nLine);

			InsertLog(szDate, GetLogLevelString(pMessage->nLevel), pMessage->szFunction, szLine, pMessage->strText.c_str());

			delete pMessage;
			pMessage = NULL;
		}
	}

	return TRUE;
}

void	FLLogPubLoggingDialog::InsertLog(const TCHAR* szDate, const TCHAR* szLevel, const TCHAR* szFunction, const TCHAR* szLine, const TCHAR* szMessage)
{
	const TCHAR* szItems[LOG_COLUMN_COUNT] = { NULL, };
	szItems[0] = szDate;
	szItems[1] = szLevel;
	szItems[2] = szFunction;
	szItems[3] = szLine;
	szItems[4] = szMessage;

	m_cListView.InsertItem(LOG_COLUMN_COUNT, szItems);
	m_cListView.EnsureVisible(m_cListView.GetCount() - 1);
}



//////////////////////////////////////////////////////////////////////////
INT_PTR CALLBACK	FLDialog::DefaultDialogProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	if (uMsg == WM_INITDIALOG && ::GetWindowLongPtr(hWnd, GWLP_USERDATA) == 0)
	{
		::SetWindowLongPtr(hWnd, GWLP_USERDATA, lParam);
		FLDialog* pDlg = reinterpret_cast<FLDialog*>(::GetWindowLongPtr(hWnd, GWLP_USERDATA));
		if (pDlg != NULL)
		{
			pDlg->m_hWnd = hWnd;
		}
	}

	FLDialog* pDlg = reinterpret_cast<FLDialog*>(::GetWindowLongPtr(hWnd, GWLP_USERDATA));
	if (pDlg != NULL)
	{
		return pDlg->MessageHandler(hWnd, uMsg, wParam, lParam);
	}

	return FALSE;
}
//////////////////////////////////////////////////////////////////////////


FLDialog::FLDialog()
{
	m_hParent = NULL;
	m_hWnd = NULL;
}

FLDialog::~FLDialog()
{
	m_hParent = NULL;
	m_hWnd = NULL;
}

INT_PTR	FLDialog::Modal(const TCHAR* szResourceID, HWND hParent, HINSTANCE hInstance)
{
	m_hParent = hParent;

	INT_PTR nResult = DialogBoxParam(hInstance, szResourceID, m_hParent, DefaultDialogProc, reinterpret_cast<LPARAM>(this));

	m_hWnd = NULL;
	m_hParent = NULL;

	return nResult;
}

bool	FLDialog::Create(const TCHAR* szResourceID, HWND hParent, HINSTANCE hInstance)
{
	if (m_hWnd == NULL)
	{
		m_hParent = hParent;
		if (CreateDialogParam(hInstance, szResourceID, m_hParent, DefaultDialogProc, reinterpret_cast<LPARAM>(this)) != NULL)
		{
			return true;
		}
	}

	return false;
}

void	FLDialog::Destroy()
{
	if (m_hWnd != NULL)
	{
		::DestroyWindow(m_hWnd);
		m_hWnd = NULL;
		m_hParent = NULL;
	}
}

void	FLDialog::SetTitle(const TCHAR* szTitle)
{
	if (m_hWnd != NULL)
	{
		::SetWindowText(m_hWnd, szTitle);
	}
}

void	FLDialog::Show()
{
	if (m_hWnd != NULL)
	{
		::ShowWindow(m_hWnd, SW_SHOW);
	}
}

void	FLDialog::Hide()
{
	if (m_hWnd != NULL)
	{
		::ShowWindow(m_hWnd, SW_HIDE);
	}
}

void	FLDialog::MoveCenterOfParent()
{
	if (m_hWnd != NULL && m_hParent != NULL)
	{
		RECT tMyRect, tParentRect, tParentRealRect;
		::GetClientRect(m_hWnd, &tMyRect);
		::GetClientRect(m_hParent, &tParentRect);
		::GetWindowRect(m_hParent, &tParentRealRect);

		int nCaption = ::GetSystemMetrics(SM_CYCAPTION);
		int nWidth = tMyRect.right - tMyRect.left;
		int nHeight = tMyRect.bottom - tMyRect.top;

		int nX = tParentRealRect.left + ((tParentRect.right - tParentRect.left) / 2) - (nWidth / 2);
		if (nX < 0)
		{
			nX = 0;
		}
		int nY = tParentRealRect.top + ((tParentRect.bottom - tParentRect.top) / 2) - (nHeight / 2);
		if (nY < 0)
		{
			nY = 0;
		}

		::MoveWindow(m_hWnd, nX, nY, nWidth, nHeight + nCaption, TRUE);
	}
}

*/