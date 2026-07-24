#ifndef __COLLECTING_H__
#define	__COLLECTING_H__

typedef	struct	_COLLECTING_ITEM
{
	DWORD	dwItemId;
	DWORD	dwProb;
#ifdef __FL_COLLECTING_INFO
	DWORD	dwChance;
#endif
	_COLLECTING_ITEM()
	{
		dwItemId	= 0;
		dwProb	= 0;
#ifdef __FL_COLLECTING_INFO
		dwChance = 0;
#endif
	}
}	COLLECTING_ITEM;

class CCollectingProperty
{
public:
	CCollectingProperty();
	virtual	~CCollectingProperty();
	static	CCollectingProperty*	GetInstance();
	BOOL	LoadScript( LPCTSTR szFile );

	int		GetCool( int nAbilityOption );
	int		GetMaxBattery( void )	{	return m_nMaxBattery;	}
	DWORD	GetItem( void );
	int		GetEnchantProbability( int nAbilityOption );
	int		GetMaxCollectorLevel( void )	{	return m_anEnchant.size();	}

#ifndef __FL_COLLECTING_INFO
#ifdef __WORLDSERVER
	vector<int>*	GetEnchantProbabilityPtr( void )	{	return &m_anEnchant;		}
	vector<COLLECTING_ITEM>*	GetItemPtr( void )	{	return &m_aItem;	}
#endif	// __WORLDSERVER
#else
#ifdef __WORLDSERVER
	vector<int>*	GetEnchantProbabilityPtr(void)	{ return &m_anEnchant; }
#endif	// __WORLDSERVER
	vector<COLLECTING_ITEM>*	GetItemPtr(void)	{ return &m_aItem; }
#endif

private:
	vector<int>	m_anCool;
	vector<int>	m_anEnchant;
#ifndef __FL_COLLECTING_INFO
	vector<COLLECTING_ITEM>	m_aItem;
#else
public:
	vector<COLLECTING_ITEM>	m_aItem;
private:
#endif
	int		m_nMaxBattery;
};
#endif	// __COLLECTING_H__