#pragma once
#include <vector>
#include"Hit/HitBase.h"

class C_Player1;
class C_UIManager;
class C_Sword : public HitBase
{
public:
	C_Sword() {};
	~C_Sword() {};

	void Init(C_Player1* player,C_Hit* a_pHit, C_Camera* a_pCamera, C_UIManager* a_pUIManager);
	void Update();
	void MatrixUpdate();
	void Draw(KdTexture*a_pTex); 

	//参照クラスset
	void SetPlayer(C_PlayerBase* player) { m_pPlayer = player; }
	void SetCamera(C_Camera* a_pCamera) { m_pCamera = a_pCamera; }
	void SetHitClass(C_Hit* a_pHit) { m_pHit = a_pHit; }
	void SetUIManagerClass(C_UIManager* a_pUIManager) { m_pUIManager = a_pUIManager; }	

	void IfHitBoss(C_BossBase* a_pBoss);
	void IfHitEnemy(EnemyBase* a_pEnemy);

	void AddGearBossHit(C_BossBase* boss, int damage, Math::Vector2 origin);

	C_PlayerBase& GetPlayer() { return *m_pPlayer; }

private:
	// 同じフレームで命中した剣と分身のダメージをボスごとにまとめる。
	struct BossHit
	{
		C_BossBase* boss;
		int swordDamage = 0;
		bool critical = false;
		int gearDamage = 0;
		Math::Vector2 gearOrigin{ 0, 0 };
	};
	std::vector<BossHit> m_bossHits;
	BossHit& HitFor(C_BossBase* boss);
	void ResolveBossHits();

	Math::Vector2 m_gap;
	bool m_bAtkHit = false;

	Math::Matrix m_AtkMat;
	Math::Matrix m_AtkTransMat;
	Math::Matrix m_AtkScaleMat;

	C_PlayerBase* m_pPlayer = nullptr;
	C_Camera* m_pCamera = nullptr;
	C_Hit* m_pHit = nullptr;
	C_UIManager* m_pUIManager = nullptr;

};

