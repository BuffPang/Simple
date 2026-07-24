#ifndef __SNAPSHOT_H__
#define	__SNAPSHOT_H__

#pragma once

#include "Ar.h"
//#include "BLQueue.h"
#include "mempooler.h"
#include <DPlay.h>
#include <unordered_map>



class CSnapshot
{
	public: 
		DPID dpidCache;
		DPID dpidUser;
		CAr ar;
		short cb;
#ifdef __fixes
		unsigned long Snapshot_Packet = PACKETTYPE_SNAPSHOT;
#endif
	
		CSnapshot();
		virtual	~CSnapshot();
	
#ifdef __fixes
		void SetSnapshot(OBJID objid, unsigned long dwHdr = 0);
#else
		void SetSnapshot( OBJID objid, DWORD dwHdr );
#endif
		virtual bool AddSnapshot(unsigned long objid, unsigned short SnapShot_Hdr); //fixes and latencychanges
		void Flush();

		virtual UINT_PTR Send();

#ifdef __fixes		// add arguments in to ar
		template <typename ...Args> void Emplace(Args... args)
		{
			((ar << args), ...);
		}
#endif
};




class Snapshot_Packet_Queue final : public CSnapshot
{
	using ID_TO_OFFSET = std::unordered_map<unsigned long, const unsigned char*>;
	using PacketMap = std::unordered_map<unsigned short, ID_TO_OFFSET>;
	
	PacketMap Packets_In_Snapshot;
	const unsigned char* backup_offset_ptr = nullptr;
	bool Backup_Set = false;

	public:
		bool AddSnapshot(unsigned long objid, unsigned short SnapShot_Hdr) override;
		UINT_PTR Send() override;

		void SetBackup(const unsigned char* ptr) { backup_offset_ptr = ptr; Backup_Set = true; }
		[[nodiscard]] const unsigned char* GetBackup_Location() const { return backup_offset_ptr; }
		void ResetBackup();
};


#endif	// __SNAPSHOT_H_