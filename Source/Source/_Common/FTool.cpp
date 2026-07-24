#include "stdafx.h"
#include <string>
#include "MsgHdr.h"
#include "CmnHdr.h" 
#include "defineText.h"
#ifdef __FTOOL
#include "FTool.h"
#include "WndManager.h"
#include "DPClient.h"
extern CDPClient g_DPlay;


CFTool* CFTool::GetInstance(void)
{
	static CFTool	sFTool;
	return &sFTool;
}
void CFTool::Init(void)
{
	for (int j = 0; j < 8; j++) {
		for (int i = 0; i < 9; i++) {
			m_dwTickCount[j][i] = 0;
			m_dwDelay[j][i] = 1000;
			m_bActiv[j][i] = FALSE;
		}
	}
}
void CFTool::CheckKeys(void)
{
	for (int j = 0; j < 8; j++) {
		for (int i = 0; i < 9; i++) {
			if (m_bActiv[j][i]) {
				if (m_dwDelay[j][i] < FTOOL_MIN_DELAY)
					m_dwDelay[j][i] = FTOOL_MIN_DELAY;
				if (m_dwTickCount[j][i] + m_dwDelay[j][i] < GetTickCount()) {
					SendKey(i, j);
				}
			}
		}
	}
}
void CFTool::SendKey(DWORD dwKey, DWORD dwTab)
{
	m_dwTickCount[dwTab][dwKey] = GetTickCount();
	CWndTaskBar* pTaskBar = g_WndMng.m_pWndTaskBar;
	if (!pTaskBar->m_aSlotItem[dwTab][dwKey].IsEmpty())
		//if (pTaskBar->m_aSlotItem[dwTab][dwKey].m_dwShortcut != SHORTCUT_SKILL && pTaskBar->m_aSlotItem[dwTab][dwKey].m_dwShortcut != SHORTCUT_SKILLFUN && pTaskBar->m_aSlotItem[dwTab][dwKey].m_dwShortcut != SHORTCUT_CHAT)
		//	return;

		if (pTaskBar->m_aSlotItem[dwTab][dwKey].m_dwShortcut == SHORTCUT_CHAT) {
			
			if (pTaskBar->m_aSlotItem[dwTab][dwKey].m_szString[0] == '/' && ( _tcsstr(pTaskBar->m_aSlotItem[dwTab][dwKey].m_szString, "shout") || ( pTaskBar->m_aSlotItem[dwTab][dwKey].m_szString[1] == 's' && pTaskBar->m_aSlotItem[dwTab][dwKey].m_szString[2] == ' ' ) ) ) {
				g_DPlay.SendChat(pTaskBar->m_aSlotItem[dwTab][dwKey].m_szString);
			}
		}
		else {
			g_WndMng.ObjectExecutor(pTaskBar->m_aSlotItem[dwTab][dwKey].m_dwShortcut, pTaskBar->m_aSlotItem[dwTab][dwKey].m_dwId, pTaskBar->m_aSlotItem[dwTab][dwKey].m_dwType);
		}	
}
CFTool	g_FTool;
#endif // __FTOOL