#ifndef __FUNCTEXTCMD_H
#define __FUNCTEXTCMD_H
#pragma once

struct TextCmdFunc
{
	BOOL (&m_pFunc)( CScanner& scanner );
	TCHAR* m_pCommand;  
	TCHAR* m_pAbbreviation;  
	DWORD  m_nServer; // 0 = client, 1 = server, 2 = ตัดู 
	DWORD m_dwAuthorization;
	TCHAR* m_pszDesc;
};
extern TextCmdFunc m_textCmdFunc[];

#endif
