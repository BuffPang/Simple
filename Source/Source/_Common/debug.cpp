#include "stdafx.h"
#include "Debug.h"
#include <mutex>

#if defined(__fixes) && !defined(__PATCHVER2)
std::mutex pew;
#endif


#ifdef __CLIENT
	static const char g_szERROR[] = "error.log";
	static const char g_szEH[]    = "eh.log";
#else // __CLIENT
	static const char g_szERROR[] = "..\\Program\\Log\\Server\\Error.log";
	static const char g_szEH[]    = "..\\Program\\Log\\Server\\Eh.log";
#endif // __CLIENT

enum LOG_TYPE
{
	LOG_SIMPLE,		
	LOG_DATE,
};

#ifdef __AIO_BULK_FIX_001
static void LogFile( LPCTSTR szString, LPCTSTR szFileName, LOG_TYPE type, int nGameGuard )
#else
static void LogFile( LPCTSTR szString, LPCTSTR szFileName, LOG_TYPE type )
#endif
{
	FILE* fp;
#ifdef __AIO_BULK_FIX_001
	if( nGameGuard == 1 )
		fp = fopen( MakeFileNameDate( szFileName ), "a" );
	else
		fp = fopen( szFileName , "a" );
#else
	fp = fopen( MakeFileNameDate( szFileName ), "a" );
#endif
	if( fp == NULL )
		return;

	if( type == LOG_DATE )
	{
		SYSTEMTIME	time;
		GetLocalTime( &time );

		char szTime[32];
		sprintf( szTime, "[%02d/%02d/%d - %02d:%02d:%02d] ", time.wDay, time.wMonth, time.wYear, time.wHour, time.wMinute, time.wSecond );

		fprintf( fp, szTime );
	}

	fprintf( fp,"%s\n", szString );
	fclose(fp);
}

static void FileOutV( LOG_TYPE logType, LPCTSTR lpszFileName, LPCTSTR lpszFormat, va_list args )
{
	TCHAR szBuffer[4096];

	int n = _vsntprintf(szBuffer, 4095, lpszFormat, args);

	if( n > 0 )
	{
#ifdef __AIO_BULK_FIX_001
		LogFile( szBuffer, lpszFileName, logType, 1 );
#else
		LogFile( szBuffer, lpszFileName, logType );
#endif
	}
}

void DEBUGOUT2( LPCTSTR szString, LPCTSTR szFileName )
{
#ifdef __AIO_BULK_FIX_001
	LogFile( szString, szFileName, LOG_SIMPLE, 1 );
#else
	LogFile( szString, szFileName, LOG_SIMPLE );
#endif
}

void FILEOUT(LPCTSTR lpszFileName,LPCTSTR lpszFormat, ...)
{
	va_list args;
	va_start(args, lpszFormat);

	FileOutV( LOG_SIMPLE, lpszFileName, lpszFormat, args );

	va_end(args);
}


void WriteLog( LPCTSTR lpszFormat, ... )
{
	va_list args;
	va_start(args, lpszFormat);

	FileOutV( LOG_DATE, g_szERROR, lpszFormat, args );

	va_end(args);
}

void WriteError( LPCTSTR lpszFormat, ... )
{
	va_list args;
	va_start(args, lpszFormat);

	FileOutV( LOG_DATE, g_szEH, lpszFormat, args );

	va_end(args);
}

void GameGuardLog( LPCTSTR szString, LPCTSTR szFileName, int nGameGuard )
{
	CString str;
	str.Format("%s\n", szString);
#ifdef __AIO_BULK_FIX_001
	LogFile( str, szFileName, LOG_DATE ,nGameGuard );
#else
	LogFile( str, szFileName, LOG_DATE);
#endif	
}

void OUTPUTDEBUGSTRING( LPCTSTR lpszFormat, ... )
{
	char lpString[1024]		= { 0,};
	va_list	args;
	va_start( args, lpszFormat );
	int n	= _vsntprintf( lpString, 1024, lpszFormat, args );
	va_end( args );
	if( n > 0 )
		::OutputDebugString( lpString );
}

const char* MakeFileNameDate( const char* lpszFileName )
{
//#if defined(__fixes) && !defined(__PATCHVER2)
//	std::scoped_lock lck(pew);
//#endif

	char szFullFileName[_MAX_PATH+_MAX_FNAME] = {};

#ifdef __CLIENT
	::GetCurrentDirectory( _MAX_PATH, szFullFileName );
	strcat_s( szFullFileName, "\\Log\\" );
	::CreateDirectory( szFullFileName, nullptr);
	strcat_s( szFullFileName, lpszFileName );
#else // __CLIENT
	_tcscpy_s( szFullFileName, lpszFileName );
#endif // __CLIENT
	char* ptr = _tcsrchr(szFullFileName, '.');
	if (ptr != nullptr)
	{
		char szExt[5] = {0, };
		_tcscpy( szExt, ptr );
		*ptr = '\0';
		char szDate[10] = {0, };
		SYSTEMTIME	time;
		GetLocalTime( &time );
		_stprintf( szDate, "_%d%02d%02d", time.wYear, time.wMonth, time.wDay );
		_tcscat( szFullFileName, szDate );
		_tcscat( szFullFileName, szExt );

		return szFullFileName;
	}
	return lpszFileName;
}






