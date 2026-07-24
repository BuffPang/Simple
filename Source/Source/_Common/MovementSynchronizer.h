#pragma once
#include "ar.h"
class CMover;

#ifdef __V21_Movement
class AutoSynchronizer
{
	const D3DXVECTOR3 null_vec3 = {0.0f, 0.0f, 0.0f};
	CMover* m_pMover;
	D3DXVECTOR3 m_vSyncPos;
	float m_fSyncAngle, m_fSyncAngleX;

	D3DXVECTOR3 vSyncPos, vDelta;
	float fAngle, fAngleX;
	bool bEmptyDest;
	unsigned long dwMotion, dwMotionOption;
	int nMotionEx, nLoop;
	unsigned long dwState, dwStateFlag;
	unsigned long m_collisionSynchronizeTime;

	public:
		enum Check_Result { valid, replace, invalid };

		explicit AutoSynchronizer(CMover* pMover);
		~AutoSynchronizer();
	
		void Initialize();
		void Serialize(CAr& ar);
	
		[[nodiscard]] D3DXVECTOR3 GetSyncPos() const { return m_vSyncPos; }
		[[nodiscard]] float GetSyncAngle() const { return m_fSyncAngle; }
		[[nodiscard]] float GetSyncAngleX() const { return m_fSyncAngleX; }
		void CollisionState(bool bCollision);	
#ifdef __CLIENT
		void UpdateGhost();
#endif 

	private:
		void Synchronize();
		void SendSynchronize() const;
#ifdef __WORLDSERVER
		Check_Result CheckValidSynchronize() const;
#endif
#ifdef __CLIENT
		void UpdateGhostPos();
		void UpdateGhostAngle();
#endif


};
#endif