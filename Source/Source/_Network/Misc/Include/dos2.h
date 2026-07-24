#ifndef __DOS2_H__
#define	__DOS2_H__

#pragma once

#include <map>
#include "mempooler.h"
#ifdef __V21NetLib

typedef struct	_CONNECTIONREQUEST
{
	u_long	ip;
	DWORD	dwHit;
	int		nHit;
	BOOL	b;

} CONNECTIONREQUEST, * PCONNECTIONREQUEST;


#define	MAX_ADDR	1024
#undef MAX_HIT
#define	MAX_HIT		50


class	CDos2 : public std::map< u_long, PCONNECTIONREQUEST >
{
	private:

	enum
	{
		DOS_TIMEOUT = (10 * 60 * 1000),	// 10Ка
	};

	public:

	CDos2();
	~CDos2();

	int		IsOver(u_long addr);

	private:

	void				Add(u_long addr);
	PCONNECTIONREQUEST	Get(u_long addr);
	void				Release();

	private:
	DWORD m_dwStartTick;
	DWORD m_adwAddr[MAX_ADDR];
	int m_nAddr;
	CONNECTIONREQUEST* m_pPool;

};

#else
#include <map>
#include "mempooler.h"

using	namespace	std;

typedef struct	_CONNECTIONREQUEST2
{
	u_long	ip;
	DWORD	dwHit;
	int	nHit;
	BOOL	b;
}
CONNECTIONREQUEST2,	*PCONNECTIONREQUEST2;

#define	MAX_ADDR	1024
#undef MAX_HIT
#define	MAX_HIT		50

class CDos2 : public map<u_long, PCONNECTIONREQUEST2>
{
public:
	CDos2();
	virtual	~CDos2();
	int		IsOver( u_long addr );
private:
	CTimer	m_timer;
	DWORD	m_adwAddr[MAX_ADDR];
	int		m_nAddr;
	MemPooler<CONNECTIONREQUEST2>*	m_pPool;
	void	Add( u_long addr );
	PCONNECTIONREQUEST2		Get( u_long addr );
	void	Release( void );
};

#endif
#endif	// __DOS2_H__
