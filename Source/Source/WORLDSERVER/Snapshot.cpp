#include "stdafx.h"
#include "Snapshot.h"

#ifdef __LatencyChanges
#ifdef __WORLDSERVER
#include "dpsrvr.h"
extern CDPSrvr g_DPSrvr;
#endif
#endif

CSnapshot::CSnapshot()
{
	dpidCache	= dpidUser	= DPID_UNKNOWN;
	cb	= 0;
}

CSnapshot::~CSnapshot()
{
	ar.Flush();
}

void CSnapshot::Flush()
{
	dpidCache = dpidUser = DPID_UNKNOWN;
	ar.Flush();
	cb = 0;
}

/**
 *	@brief	Sets the snapshot initial information
 *	@param	objid	The main player Object id.
 *	@param	dwHdr	The Packet that handles the snapshot data
 */
void CSnapshot::SetSnapshot(const OBJID objid, const unsigned long dwHdr)
{
	ASSERT( DPID_UNKNOWN != dpidUser );
	cb	= 0;
	ar.Flush();

	ar << dpidUser;

#ifdef __fixes
	if (!dwHdr)
		ar << Snapshot_Packet;
	else
#endif
		ar << dwHdr;

	ar << objid << cb;
}

#if defined(__LatencyChanges) || defined(__fixes)
//#ifdef __fixes // maybe use this code later or remove later.
bool CSnapshot::AddSnapshot(const unsigned long objid, const unsigned short SnapShot_Hdr)
{
	cb++;

	ar << objid << SnapShot_Hdr;
	return true;
}

UINT_PTR CSnapshot::Send()
{
	static auto uOffset = sizeof(DPID) + sizeof(DWORD) + sizeof(OBJID) + sizeof(short);
	if (cb > 0)
	{
		int nBufSize;
		unsigned char* lpBuf = ar.GetBuffer(&nBufSize);

		// Set cb to the new one
		*reinterpret_cast<UNALIGNED unsigned short*>(lpBuf + sizeof(DPID) + sizeof(DWORD) + sizeof(OBJID)) = cb;
		g_DPSrvr.Send(lpBuf, nBufSize, dpidCache);

		// Now set snapshot
		*reinterpret_cast<UNALIGNED unsigned long*>(lpBuf + sizeof(DPID)) = Snapshot_Packet;

		// Resets the buffer to the point of uOffset
		ar.ReelIn(uOffset);

		// reset counter to 0
		cb = 0;

		// return size of buffer sent
		return nBufSize;
	}
	return 0;

}
#endif


#ifdef __LatencyChanges
void Snapshot_Packet_Queue::ResetBackup()
{
	if (Backup_Set)
	{
		ar.SetCurrentBuffer(backup_offset_ptr);
		Backup_Set = false;
	}
}

bool Snapshot_Packet_Queue::AddSnapshot(const unsigned long objid, const unsigned short SnapShot_Hdr)
{	
	ResetBackup();
	if (const auto iter = Packets_In_Snapshot.find(SnapShot_Hdr); iter != Packets_In_Snapshot.end())
	{
		if (const auto IdToPtr = iter->second.find(objid); IdToPtr != iter->second.end())
		{
			SetBackup(ar.GetCurrentBuffer());
			ar.SetCurrentBuffer(IdToPtr->second);
		}
		else
		{
			CSnapshot::AddSnapshot(objid, SnapShot_Hdr);
			iter->second[objid] = ar.GetCurrentBuffer();
		}
	}
	else
	{
		CSnapshot::AddSnapshot(objid, SnapShot_Hdr);
		Packets_In_Snapshot[SnapShot_Hdr][objid] =  ar.GetCurrentBuffer();
	}
	return true;
}



// TODO: PACKETTYPE_SNAPSHOT2
UINT_PTR Snapshot_Packet_Queue::Send()
{
	const auto val = CSnapshot::Send();
	if (val > 0)
		Packets_In_Snapshot.clear();

	return val;
}
#endif