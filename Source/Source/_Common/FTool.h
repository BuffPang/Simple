#ifdef __FTOOL
#ifndef __FTOOL_H
#define __FTOOL_H

#define FTOOL_MIN_DELAY 3000
#define FTOOL_MULTI 1000

class CFTool
{
public:
	static	CFTool* GetInstance(void);
	void Init(void);
	void SendKey(DWORD dwKey, DWORD dwTab);
	void CheckKeys(void);

	DWORD GetDelay(DWORD dwId, DWORD dwTab) { return(m_dwDelay[dwTab][dwId] < FTOOL_MIN_DELAY ? FTOOL_MIN_DELAY : m_dwDelay[dwTab][dwId]); }
	BOOL GetActiv(DWORD dwId, DWORD dwTab) { return m_bActiv[dwTab][dwId]; }

	void SetDelay(DWORD dwDelay, DWORD dwId, DWORD dwTab) { m_dwDelay[dwTab][dwId] = dwDelay; }
	void SetActiv(BOOL bActiv, DWORD dwId, DWORD dwTab ) { m_bActiv[dwTab][dwId] = bActiv; }
private:
	DWORD m_dwTickCount[8][9];
	DWORD m_dwDelay[8][9];
	BOOL m_bActiv[8][9];
};
#endif // __FTOOL_H
#endif // __FTOOL
