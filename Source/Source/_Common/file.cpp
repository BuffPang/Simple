#include "stdafx.h"
#include <string.h>
#include <stdio.h>
#include "file.h"
#include "xutil.h"
#ifdef __SECURITY_0628
#ifdef __CLIENT
#include "definetext.h"
#endif	// __CLIENT
#endif	// __SECURITY_0628
#ifdef __SECURITY_FLYFFA_
#include <fstream>
#endif
#include "tools.h"

#ifdef __AES
#define ENC_KEY 88,25,60,9,200,232,125,13,132,15,69,80,75,210,44,175,5,250,222,66,99,57,192,67
#define ENC_EXT ".spf"
#endif
/////////////////////////////////////////////////////////////////////////////
// CFileIO

BOOL CFileIO::Close(void)
{
	if( fp ) 
	{ 
		fclose( fp ); 
		fp = 0; 
		return TRUE; 
	}
	return FALSE;
}

BOOL CFileIO::Open( LPCTSTR fileName, TCHAR* mode )
{
	fp = _tfopen( fileName, mode );
	if( fp )
		return TRUE;
	return FALSE;
}

LPVOID CFileIO::Read(void)
{
	long size = GetLength();
	LPVOID ptr = new BYTE[ size ];
	if( !ptr ) 
		return NULL;

	fseek( fp, 0, SEEK_SET );
	if( fread( ptr, size, 1, fp ) ) 
	{ 
		return ptr;
	}
	safe_delete_array( ptr ); 
	return NULL;
}
int CFileIO::PutWideString( LPCTSTR lpszString )
{
	wchar_t wszBuff[ 1024 ];
	int nLen = strlen( lpszString );

	ATL::_mbstowcsz(wszBuff, lpszString,nLen + 1 );

	return Write( wszBuff, wcslen( wszBuff ) * 2 );
}

#if defined( __CLIENT )
/////////////////////////////////////////////////////////////////////////////
// CResFile
CMapStringToPtr CResFile::m_mapResource;

#ifdef __SECURITY_0628
char	CResFile::m_szResVer[100];
map<string, string>	CResFile::m_mapAuth;
#endif	// __SECURITY_0628

#ifdef __SECURITY_FLYFFA_
BOOL CResFile::m_bFileFound;
char *CResFile::m_szMd5;
#endif

#ifdef __AES
AES CResFile::m_crypt;
#endif

CResFile::CResFile( LPCTSTR lpszFileName, TCHAR *mode ) 
{ 
	m_bResouceInFile = FALSE;
	m_nFileSize = 0;
	m_nFileBeginPosition = 0;
	m_nFileCurrentPosition = 0;
	m_nFileEndPosition = 0;
	m_bEncryption = FALSE;  
	ZeroMemory( m_szFileName, sizeof( m_szFileName ) );
	Open( lpszFileName, mode ); 
}
CResFile::CResFile() 
{ 
	m_bResouceInFile = FALSE;
	m_nFileSize = 0;
	m_nFileBeginPosition = 0;
	m_nFileCurrentPosition = 0;
	m_nFileEndPosition = 0;
	m_bEncryption = FALSE;  
	ZeroMemory( m_szFileName, sizeof( m_szFileName ) );
}
 
BOOL CResFile::Close( void )
{
	if( !m_bResouceInFile )
		return CFileIO::Close();
	else
	{
		if( INVALID_HANDLE_VALUE != ( HANDLE )m_File.m_hFile )
			m_File.Close();
		return TRUE;
	}
}



void CResFile::AddResource( TCHAR* lpszResName )
{
	//m_mapResource.Add( )
	int nFileHeaderSize = 0;
	int nFileNumber = 0;
	short	nFileNameLength = 0;
	TCHAR szFullFileName[ MAX_PATH ] = "";
	int nFileSize = 0;
	int nFilePosition = 0;
	bool bEncryption;
#ifndef __AES
	char szFileName[_MAX_FNAME] = "";
	TCHAR drive[_MAX_DRIVE], dir[_MAX_DIR], name[ _MAX_FNAME ], ext[_MAX_EXT];
	_splitpath( lpszResName, drive, dir, name, ext );
#endif
	
	CFile file;
	if( file.Open( lpszResName, CFile::modeRead ) == FALSE )
		return;
	//file.Read( &byEncryptionKey, sizeof( byEncryptionKey ) );
	file.Read( &bEncryption, sizeof( bEncryption ) );
	file.Read( &nFileHeaderSize, sizeof( int ) );
	
#ifdef __AES
	char *pHeader = NULL;
	if( bEncryption )
	{
		int nBlockHeaderSize = ((nFileHeaderSize + 15) & (~15) );
		pHeader = new char[ nBlockHeaderSize ];
		char *pCryptHeader = new char[ nBlockHeaderSize ];
		file.Read( pCryptHeader, nBlockHeaderSize );

		for( int i = 0; i < nBlockHeaderSize / 16; ++i )
		{
			m_crypt.DecryptBlock(reinterpret_cast<const unsigned char*>(pCryptHeader + i * 16), reinterpret_cast<unsigned char*>(pHeader + i * 16));
		}
		safe_delete_array(pCryptHeader);
	}else
	{
		pHeader = new char[nFileHeaderSize];
		file.Read(pHeader,nFileHeaderSize);
	}

#else
	char *pHeader = new char[ nFileHeaderSize ];
	// 해더는 암호 기본 
	//if( m_bEncryption ) // 암호화 되었다면
	{
		char *pCryptHeader = new char[ nFileHeaderSize ];
		file.Read( pCryptHeader, nFileHeaderSize );
		
		for( int i = 0; i < nFileHeaderSize; i++ )
		{
			pHeader[i] = Decryption( byEncryptionKey, pCryptHeader[ i ] );
		}
		
		safe_delete_array( pCryptHeader );
	}
#endif
	//else // 암호화 안되었다면
	//{
	//	m_File.Read( pHeader, nFileHeaderSize );
	//}
	int nHeaderPosition = 0;
#ifndef __AES
	char strVersion[8] ="";
	memcpy( strVersion, &pHeader[ nHeaderPosition ], 7 ); nHeaderPosition += 7;
#endif
	
	memcpy( &nFileNumber, &pHeader[ nHeaderPosition ], sizeof( short ) ); nHeaderPosition += sizeof( short );
#ifdef __AES
	long time_;
#else
	DWORD time_;
#endif
	BOOL bFind = FALSE;
	for( int i = 0; i < nFileNumber; i++ )
	{
		memcpy( &nFileNameLength, &pHeader[ nHeaderPosition ], sizeof( short ) ); nHeaderPosition += sizeof( short );
#ifdef __AES
		memcpy( szFullFileName, &pHeader[ nHeaderPosition ], nFileNameLength ); nHeaderPosition += nFileNameLength;
#else
		memcpy( szFileName, &pHeader[ nHeaderPosition ], nFileNameLength ); nHeaderPosition += nFileNameLength;
#endif
		memcpy( &nFileSize, &pHeader[ nHeaderPosition ], sizeof( int ) ); nHeaderPosition += sizeof( int );
#ifdef __AES
		memcpy( &time_, &pHeader[ nHeaderPosition ], sizeof( long ) ); nHeaderPosition += sizeof( long );
#else
		memcpy( &time_, &pHeader[ nHeaderPosition ], sizeof( DWORD ) ); nHeaderPosition += sizeof( DWORD );
#endif
		memcpy( &nFilePosition, &pHeader[ nHeaderPosition ], sizeof( int ) ); nHeaderPosition += sizeof( int );
		RESOURCE* lpRes = new RESOURCE;
		ZeroMemory( lpRes, sizeof( RESOURCE ) );
		lpRes->dwOffset = nFilePosition;
		lpRes->dwFileSize = nFileSize;
		lpRes->byEncryptionKey = 0;
		lpRes->bEncryption = bEncryption;
		strcpy( lpRes->szResourceFile, lpszResName );
		strlwr( lpRes->szResourceFile );

#ifndef __AES
		strcat( szFullFileName, szFileName );
#endif
		strlwr( szFullFileName );


#ifdef __CLIENT
#ifdef __SECURITY_0628
		CString strFullFileName	= szFullFileName;
		if( strFullFileName.Find( "\\", 0 ) < 0 )
		{
			RESOURCE* ptr;
			if( m_mapResource.Lookup( szFullFileName, (void*&)ptr ) )
			{
				::Error( "killed by CResFile::AddResource() %s, %s, 1", prj.GetText(TID_GAME_RESOURCE_MODIFIED), szFullFileName );
				ExitProcess( -1 );
			}
		}
#endif	// __SECURITY_0628
#endif	// __CLIENT
		m_mapResource.SetAt( szFullFileName, lpRes );

		/*
		// 찾았다면
		if( 0 == strcmpi( lpszFileName, szFileName ) )
		{
			bFind = TRUE;
			//strcpy( m_szFileName, szFileName );
			//m_nFileSize = nFileSize;
			//m_nFileBeginPosition = nFilePosition;
			//m_nFileCurrentPosition = nFilePosition;
			//m_nFileEndPosition = nFilePosition + nFileSize;
			//m_File.Seek( m_nFileCurrentPosition, CFile::begin );
			break;
		}
		*/
#ifdef __AES
		ZeroMemory( szFullFileName, sizeof(szFullFileName) );
#else
		ZeroMemory( szFileName, sizeof( szFileName ) );
#endif
	}
	file.Close();

#ifdef __CLIENT
#ifdef __SECURITY_FLYFFA_
	char szMd5[512];
	ZeroMemory(szMd5,512);
	md5(szMd5,"data");
	if(strcmp(name,szMd5) != 0)
	{
		::Error("Killed by CResFile::This Data is out of date!");
				ExitProcess(0);
	}
   
	if(strcmp(name,szMd5) == 0)
	{
		m_bFileFound = TRUE;
		std::ifstream in;
		in.open(lpszResName,ios_base::binary | ios_base::in);
		if(!in.is_open())
		{
			m_bFileFound = FALSE;
		}else{
			in.seekg(0,ios_base::end);
			int nSize = in.tellg();
			in.seekg(0, ios_base::beg);
			char *pCont = new char[nSize];
			in.read(pCont,nSize);
			md5(szMd5,pCont);
			in.close();
			in.open("flyff.a",ios_base::in);
			if(!in.is_open())
			{
				::Error("Killed by CResFile::Security flyff.a not found");
				ExitProcess(0);
			}
			in.seekg(0,ios_base::end);
			nSize = in.tellg();
			in.seekg(0,ios_base::beg);
			char *pMd5 = new char[nSize+1];
			ZeroMemory(pMd5,sizeof(pMd5));
			in.read(pMd5,nSize);
			in.close();
			pMd5[nSize] = 0;
			if(strcmp(pMd5,szMd5)!=0)
			{
				::Error("Killed by CResFile::Security flyff.a not found");
				ExitProcess(0);
			}
			m_szMd5 = new char[strlen(pMd5)+1];
			ZeroMemory(m_szMd5,sizeof(m_szMd5));
			memcpy(m_szMd5,pMd5,strlen(pMd5));
			m_szMd5[strlen(pMd5)] = 0;
			OutputDebugString(m_szMd5);
		}
	}
#endif // __SECURITY_FLYFFA_
#endif
	safe_delete_array( pHeader );
}

bool CompareExt( LPCTSTR szName, LPCTSTR szExt )
{
	int nExt = strlen( szExt );
	int n = strlen( szName );
	if( n < nExt )
		return false;
	return ( memcmp( szName + n - nExt, szExt, nExt ) == 0 );
}

void CResFile::ScanResource( LPCTSTR lpszRootPath )
{
	TCHAR szPath[ MAX_PATH ];
	TCHAR szPathTemp[ MAX_PATH ];
	struct _finddata_t c_file;
	long hFile;

#ifdef __AES
	unsigned char szKey[24] = { ENC_KEY };
	m_crypt.SetParameters(192);
	m_crypt.StartDecryption(szKey);
#endif

	strcpy( szPathTemp, lpszRootPath );
	strcat( szPathTemp, "*.*" );
	if( ( hFile = _findfirst( szPathTemp, &c_file ) ) != -1L )
	{
		do
		{
			strlwr( c_file.name );
			strcpy( szPath, lpszRootPath );
			if( c_file.attrib & _A_SUBDIR )//if( CFile::GetStatus( name, fileStatus) == TRUE )
			{
				if( strcmp( c_file.name, "." ) && strcmp( c_file.name, ".." ) 
#ifdef __INTERNALSERVER
					&& strcmp( c_file.name, ".svn" )
#endif // __INTERNALSERVER
					)
				{
					strcat( szPath, c_file.name );
					strcat( szPath, "\\" );
					ScanResource( szPath );
				}
			}
			else
			//if( strstr( c_file.name, ".res" ) != 0 )
#ifdef __AES
			if( CompareExt( c_file.name, ENC_EXT ) )
#else
			if( CompareExt( c_file.name, ".flyff" ) )
#endif // __AES
			{
				strcat( szPath, c_file.name );
				AddResource( szPath  );
			}
		}
		while( _findnext( hFile, &c_file ) == 0 );
			
		_findclose( hFile );
	}	
}


void CResFile::FreeResource()
{
	CString strNameName;
	RESOURCE* lpRes;
	POSITION pos;
	pos = m_mapResource.GetStartPosition();
	while( pos )
	{
		m_mapResource.GetNextAssoc( pos, strNameName, (void*&) lpRes );
		safe_delete( lpRes );
	}
}
BOOL CResFile::Open( LPCTSTR lpszFileName, TCHAR *mode )
{
//	TRACE("CResFile::Open( %s )\n", lpszFileName );
	char szSerchPath[MAX_PATH];
	GetCurrentDirectory( sizeof( szSerchPath ), szSerchPath );
	TCHAR drive[_MAX_DRIVE], dir[_MAX_DIR], name[ _MAX_FNAME ], ext[_MAX_EXT];
	_splitpath( lpszFileName, drive, dir, name, ext );
	
	TCHAR szFileName[ MAX_PATH ];
	RESOURCE* lpRes;
	strcpy( szFileName, lpszFileName );
	strlwr( szFileName );
	m_bResouceInFile = FALSE;
	if( m_mapResource.Lookup( szFileName, (void*&) lpRes ) )
	{
		CFileException fileExc;
		if( m_File.Open( lpRes->szResourceFile, CFile::modeRead | CFile::shareDenyNone, &fileExc ) )
		{
			m_nFileSize = lpRes->dwFileSize;
			m_nFileBeginPosition = lpRes->dwOffset;
			m_nFileCurrentPosition = lpRes->dwOffset;
			m_nFileEndPosition = lpRes->dwOffset + m_nFileSize;
			m_byEncryptionKey = lpRes->byEncryptionKey;
			m_bEncryption = lpRes->bEncryption;
			m_File.Seek( m_nFileCurrentPosition, CFile::begin );
			m_bResouceInFile = TRUE;
#ifdef __SECURITY_0628
			lstrcpy( m_szFileName, szFileName );
#endif	// __SECURITY_0628
			//m_File.Close();
			return TRUE;
		}
		
		TCHAR szCause[255];
		fileExc.GetErrorMessage(szCause, 255);

		::Error( "CResFile Open Error %s FileName = %s, Resource = %s, CurrentDir = %s\n", 
			szCause,
			szFileName, 
			lpRes->szResourceFile, 
			szSerchPath );

		return FALSE;
	}else if( CFileIO::Open( lpszFileName, mode ) == TRUE )
	{
#ifdef __SECURITY_0628
#ifndef _DEBUG
#ifdef __MAINSERVER
		CString strFileName		= lpszFileName;
		if( strFileName.Find( "\\", 0 ) < 0 )
		{
			::Error( "killed by CResFile::Open() %s, %s, 2", prj.GetText(TID_GAME_RESOURCE_MODIFIED), lpszFileName );
			ExitProcess( -1 );
		}
#endif	// __MAINSERVER
#endif	// _DEBUG
#endif	// __SECURITY_0628
		return TRUE;
	}
	return FALSE;
}
LPVOID CResFile::Read( void )
{
	if( !m_bResouceInFile )
		return CFileIO::Read();
	else
	{
		LONG size = m_nFileSize;
		LPVOID ptr = new BYTE[ size ];
		if( !ptr ) 
			return NULL;
		//m_File.Seek( m_nFileCurrentPosition, CFile::begin );
		//m_nFileCurrentPosition 
#ifdef __AES
		if( IsEncryption() )
		{
			int nReadCount = (m_nFileCurrentPosition - sizeof(int) - sizeof(bool)) % 16;
			int nEncSize = ((size + nReadCount) + 15) & (~15);
			char *szBlockBuffer = new char[nEncSize];
			char *szEncBuffer = new char[nEncSize];
			m_File.Seek(m_nFileCurrentPosition-nReadCount,CFile::begin);
			m_File.Read(szEncBuffer, nEncSize);
			for( int i = 0; i < nEncSize / 16; ++i )
			{
				m_crypt.DecryptBlock(reinterpret_cast<const unsigned char*>(szEncBuffer + i * 16),reinterpret_cast<unsigned char*>(szBlockBuffer + i * 16));
			}
			memcpy(ptr,szBlockBuffer+nReadCount,size);
			safe_delete_array(szBlockBuffer);
			safe_delete_array(szEncBuffer);
			m_nFileCurrentPosition += size;
			m_File.Seek(m_nFileCurrentPosition,CFile::begin);
		}else
		{
			m_File.Read(ptr,size);
			m_nFileCurrentPosition += size;
		}
#else
		m_File.Read( ptr, size );
		m_nFileCurrentPosition += size;
		// 암호화일 경우 암호를 푼다.
		if( IsEncryption() )
		{
			for( int i = 0; i < size;  i++ )
				((BYTE*)ptr)[ i ] = Decryption( m_byEncryptionKey, ((BYTE*)ptr)[ i ] );
		}
#endif
		return ptr;
	}
}

size_t CResFile::Read( void *ptr, size_t size, size_t n /* = 1  */ )
{
	if( !m_bResouceInFile )
		return CFileIO::Read( ptr, size, n );
	else
	{
		//m_File.Seek( m_nFileCurrentPosition, CFile::begin );
#ifdef __AES
		size_t size_;
		if( IsEncryption() )
		{
			int nReadCount = (m_nFileCurrentPosition - sizeof(int) - sizeof(bool)) % 16;
			int nEncSize = (((size * n + nReadCount) + 15) & (~15));
			char *szBlockBuffer = new char[nEncSize];
			char *szEncBuffer = new char[nEncSize];

			m_File.Seek(m_nFileCurrentPosition - nReadCount, CFile::begin);

			size_ = m_File.Read(szEncBuffer,nEncSize);
			for( int i = 0; i < nEncSize / 16; ++i )
			{
				m_crypt.DecryptBlock(reinterpret_cast<const unsigned char*>(szEncBuffer + i * 16), reinterpret_cast<unsigned char*>(szBlockBuffer + i * 16));
			}
			memcpy(ptr,szBlockBuffer+nReadCount,size*n);
			safe_delete_array(szBlockBuffer);
			safe_delete_array(szEncBuffer);
			m_nFileCurrentPosition += (size_ - nReadCount < size*n ? size_ - nReadCount : size*n);
			m_File.Seek(m_nFileCurrentPosition,CFile::begin);
		}else
		{
			size_ = m_File.Read(ptr, size * n);
			m_nFileCurrentPosition += size_;
		}
#else
		size_t size_  = m_File.Read( ptr, size * n );
		m_nFileCurrentPosition += size_;
		// 암호화일 경우 암호를 푼다.
		if( IsEncryption() )
		{
			for( int i = 0; i < (int)( size_ );  i++ )
				((BYTE*)ptr)[ i ] = Decryption( m_byEncryptionKey, ((BYTE*)ptr)[ i ] );
		}
#endif
#ifdef __SECURITY_0628
		CString strResFile	= m_File.GetFileName();
		CString strFile	= m_szFileName;
		if( strFile.Find( "\\", 0 ) < 0 )
		{
			char sFile[100]	= { 0,};
			char sData[100]	= { 0,};
			md5( sFile, m_szFileName );
			md5( sData, (BYTE*)ptr, size );
			map<string, string>::iterator i	= CResFile::m_mapAuth.find( sFile );
			if( i != CResFile::m_mapAuth.end() )
			{
				if( lstrcmp( sData, i->second.data() ) != 0 )
				{
//					TRACE( "%s is modified\n", m_szFileName );
					::Error( "killed by CResFile::Read() %s, 3", m_szFileName );
					ExitProcess( -1 );
				}
			}
			/*
			else
			{
				TRACE( "%s:%s not found\n", m_szFileName, sFile );
				MessageBox( g_Neuz.GetSafeHwnd(), "resource not found", "error", MB_OK );
				ExitProcess( -1 );
			}
			*/
		}
#endif	// __SECURITY_0628
		return size_;
	}
}

long CResFile::GetLength( void )
{
	if( !m_bResouceInFile )
		return CFileIO::GetLength();
	else
		return m_nFileSize;
}

int CResFile::Seek( long offset, int whence )
{
	if( !m_bResouceInFile )
		return CFileIO::Seek( offset, whence );
	else
	{
		if( whence == SEEK_SET )
		{
			m_nFileCurrentPosition = m_nFileBeginPosition + offset;
			m_File.Seek( m_nFileCurrentPosition, CFile::begin );
		}
		else 
		if( whence == SEEK_END )
		{
			m_nFileCurrentPosition = m_nFileEndPosition - offset;
			m_File.Seek( m_nFileCurrentPosition, CFile::end );//CFile::current );
		}
		else 
		if( whence == SEEK_CUR )
		{
			m_nFileCurrentPosition += offset;
			//m_File.GetPosition() + offset
			int n = (int)( m_File.GetPosition() );
			m_File.Seek( offset, CFile::current );
		}
		else
			return -1;
		return m_nFileCurrentPosition;
	}
}

long CResFile::Tell()
{
	if( !m_bResouceInFile )
		return CFileIO::Tell();
	else
		return m_nFileCurrentPosition - m_nFileBeginPosition;
}

char CResFile::GetC( void )
{
	if( !m_bResouceInFile )
		return CFileIO::GetC();
	else
	{
		char c;
#ifdef __AES
		Read(&c,1);
#else
		m_File.Read( &c, 1 );
		m_nFileCurrentPosition += sizeof( c );
		// 암호화일 경우 암호를 푼다.
		if( IsEncryption() )
			c = Decryption( m_byEncryptionKey, c );
#endif
		return c;
	}
}

WORD CResFile::GetW( void )
{
	if( !m_bResouceInFile )
		return CFileIO::GetW();
	else
	{
		WORD w;
#ifdef __AES
		Read(&w,sizeof(w));
#else
		m_File.Read( &w, sizeof( w ) );
		m_nFileCurrentPosition += sizeof( w );
		if( IsEncryption() )
		{
			BYTE h, l;
			h = Decryption( m_byEncryptionKey, w >> 8 );
			l = Decryption( m_byEncryptionKey, w & 0x00ff );
			return h << 8 | l;
		}
#endif
		return w;
	}
}

#pragma warning( disable : 4700 ) // CResFile::GetDW 함수내의 초기화 warning을 무시합니다.

DWORD CResFile::GetDW( void )
{
	if( !m_bResouceInFile )
		return CFileIO::GetDW();
	else
	{
		DWORD dw;
#ifdef __AES
		Read(&dw,sizeof(dw));
#else
		m_File.Read(&dw, sizeof(dw));
		m_nFileCurrentPosition += sizeof(dw);
		if (IsEncryption())
		{
			const unsigned char a = Decryption(m_byEncryptionKey, (dw & 0xff000000) >> 24);
			const unsigned char b = Decryption(m_byEncryptionKey, (dw & 0x00ff0000) >> 16);
			const unsigned char c = Decryption(m_byEncryptionKey, (dw & 0x0000ff00) >> 8);
			const unsigned char d = Decryption(m_byEncryptionKey, (dw & 0x000000ff));
			return a << 24 | b << 16 | c << 8 | d;
		}
		return dw;
#endif
		return dw;
	}
}
#pragma warning( default : 4700 ) // 다시 되돌립니다.


int	CResFile::Flush( void )
{
	if( !m_bResouceInFile )
		return CFileIO::Flush();
	else
	{
		m_File.Flush();
		return 0;
	}
}
#endif	// __CLIENT

CFileFinder::CFileFinder()
{
	m_pos = 0;
	m_lHandle = 0;
	m_bResFile = FALSE;
}
CFileFinder::~CFileFinder()
{
}

BOOL CFileFinder::WildCmp( LPCTSTR lpszWild, LPCTSTR lpszString ) 
{
	char* wild = (char*)lpszWild;
    char* string = (char*)lpszString;
	char* cp,* mp;

	while ((*string) && (*wild != '*')) 
	{
		if ((*wild != *string) && (*wild != '?')) 
		{
			return 0;
		}
		wild++;
		string++;
	}
	while (*string) 
	{
		if (*wild == '*') 
		{
			if (!*++wild) 
			{
				return 1;
			}
			mp = wild;
			cp = string+1;
		} 
		else 
		if ((*wild == *string) || (*wild == '?')) 
		{
			wild++;
			string++;
		} 
		else 
		{
			wild = mp;
			string = cp++;
		}
	}
	while (*wild == '*') 
	{
		wild++;
	}
	return !*wild;
}

BOOL CFileFinder::FindFirst( LPCTSTR lpFilespec, struct _finddata_t *fileinfo )
{
#if defined( __CLIENT )
	CHAR filespec[ MAX_PATH ];
	strcpy( filespec, lpFilespec );
	strlwr( filespec );

	CHAR szPath [ MAX_PATH ];
	CHAR szFile[ MAX_PATH ];

	TCHAR drive[_MAX_DRIVE], dir[_MAX_DIR], name[ _MAX_FNAME ], ext[_MAX_EXT];
	_splitpath( lpFilespec, drive, dir, name, ext );

	// 드라이브명이 들어 있으면 완전한 path다. 그러므로 그냥 카피 
	if( drive[ 0 ] )
	{
		_tcscpy( m_szFilespec, lpFilespec );
	}
	// 드리이브명이 없으면 현재 path의 연장이다. 
	else
	{
		::GetCurrentDirectory( MAX_PATH, szPath );
		_tcscpy( m_szFilespec, szPath );
		_tcscat( m_szFilespec, "\\" );
		_tcscat( m_szFilespec, lpFilespec );
	}
	strlwr( m_szFilespec );

	CString strNameName;
	RESOURCE* lpRes;
	m_pos = CResFile::m_mapResource.GetStartPosition();
	while( m_pos )
	{
		CResFile::m_mapResource.GetNextAssoc( m_pos, strNameName, (void*&) lpRes );
		_tcscpy( szFile, szPath );
		_tcscat( szFile, "\\" );
		_tcscat( szFile, strNameName );
		strlwr( szFile );

		if( WildCmp( m_szFilespec, szFile ) )
		{
			_splitpath( strNameName, drive, dir, name, ext );
			strcpy( fileinfo->name, name );
			strcat( fileinfo->name, ext );
			fileinfo->size = lpRes->dwFileSize;
			fileinfo->attrib = _A_NORMAL;
			m_bResFile = TRUE;
			return TRUE;
		}
	}
#endif	// __CLIENT
	m_bResFile = 0;
	m_lHandle = _findfirst( lpFilespec, fileinfo );
	if( m_lHandle == -1 ) 
		return FALSE;
	return TRUE;
}
BOOL CFileFinder::FindNext( struct _finddata_t *fileinfo )
{
#if defined( __CLIENT )
	if( m_bResFile == 1 )
	{
		TCHAR drive[_MAX_DRIVE], dir[_MAX_DIR], name[ _MAX_FNAME ], ext[_MAX_EXT];
		CHAR szPath [MAX_PATH];
		CHAR szFile[MAX_PATH];
		CString strNameName;
		RESOURCE* lpRes;
		::GetCurrentDirectory( MAX_PATH, szPath );

		while( m_pos )
		{
			CResFile::m_mapResource.GetNextAssoc( m_pos, strNameName, (void*&) lpRes );
			_tcscpy( szFile, szPath );
			_tcscat( szFile, "\\" );
			_tcscat( szFile, strNameName );
			strlwr( szFile );

			if( WildCmp( m_szFilespec, szFile ) )
			{
				_splitpath( strNameName, drive, dir, name, ext );
				strcpy( fileinfo->name, name );
				strcat( fileinfo->name, ext );
				fileinfo->size = lpRes->dwFileSize;
				fileinfo->attrib = _A_NORMAL;
				return TRUE;
			}
		}
		return FALSE;
	}
#endif	// __CLIENT
	if( _findnext( m_lHandle, fileinfo ) == 0 )
		return TRUE;
	return FALSE;
}
void CFileFinder::FindClose()
{
	if( m_bResFile == 0 && m_lHandle != -1 )
		_findclose( m_lHandle );
}


#ifdef __SECURITY_0628
#ifdef __CLIENT
void	CResFile::LoadAuthFile( void )
{
	CFile a;
	if( a.Open( "flyff.a", CFile::modeRead ) == FALSE )
		return;
	int nLen	= (int)( a.GetLength() );
	BYTE* ptr	= new BYTE[nLen];
	a.Read( ptr, nLen );
	int nOffset	= 0;
	char sFile[100]	= { 0,};
	char sData[100]	= { 0,};


	while( nOffset < nLen )
	{
		memcpy( sFile, ptr + nOffset, 32 );
		sFile[32]	= '\0';
		nOffset	+= 32;
		memcpy( sData, ptr + nOffset, 32 );
		sData[32]	= '\0';
		nOffset	+= 32;
		TRACE( "%s%s\n", sFile, sData );
		bool bResult	= CResFile::m_mapAuth.insert( map<string, string>::value_type( sFile, sData ) ).second;
	}
	md5( m_szResVer, ptr, nLen );
	safe_delete_array( ptr );
	a.Close();
}
#endif	// __CLIENT
#endif	// __SECURITY_0628