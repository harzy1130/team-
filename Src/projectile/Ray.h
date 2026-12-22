//#pragma once
//#include "Hit/HitBase.h"
//
//class C_Hit;
//class C_PlayerBase;
//class C_BossBase;
//class C_Ray : HitBase
//{
//public:
//	C_Ray() {};
//	~C_Ray() {};
//
//	void Init(C_Camera* a_pCamera, HitBase* a_pCollor, C_Hit* a_pHit, Math::Vector2 a_startPos, Math::Vector2 playerPos, const float a_maxRange, int a_lifeTime);
//	bool Update();
//	void CheckRealtimePlayerHits(C_PlayerBase* player);
//	void Draw();
//	void Release();
//
//	void IfHitPlayer(C_PlayerBase* a_pPlayer)override;
//	//void IfHitBoss(C_BossBase* a_pBoss)override;
//	//void IfHitEnemy(EnemyBase* a_pEnemy)override;
//private:
//	bool HitBoxUpdate();
//
//	float m_maxRange;
//	Math::Vector2 m_startPos;
//	Math::Matrix m_mat;
//	int m_hitResetTimer = 0;
//	bool m_bActive = true;
//
//	HitBase* m_pColler;
//	C_PlayerBase* m_pPlayer;
//};