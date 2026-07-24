#ifndef __WND_PARTY_FIND_H_
#define __WND_PARTY_FIND_H_

#ifdef __PARTY_FIND
#include "Party.h"

class CWndPartyFind : public CWndNeuz 
{
public: 
	CWndPartyFind(); 
	~CWndPartyFind(); 
	
	virtual BOOL Initialize( CWndBase* pWndParent = NULL, DWORD nType = MB_OK ); 
	virtual BOOL OnChildNotify( UINT message, UINT nID, LRESULT* pLResult ); 
	virtual	void OnInitialUpdate(); 
	virtual BOOL OnCommand( UINT nID, DWORD dwMessage, CWndBase* pWndBase ); 
	virtual void OnSize( UINT nType, int cx, int cy ); 
	vector<PARTYFINDER_LIST>	GetPartyList() const;
	void RefreshItemList( );
	vector<PARTYFINDER_LIST>	m_mapItem;

private:
	int						m_nSelected;
	CWndListBox* 			pWndListBox;
	CWndText* 				pWndText;
}; 
#endif //__PARTY_FIND

#endif // __WND_PARTY_FIND_H_