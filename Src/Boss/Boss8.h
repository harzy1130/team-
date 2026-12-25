#pragma once
#include"BossBase.h"
#include "projectile/Ray.h"

class C_Boss8 : public C_BossBase {
public:
	C_Boss8() {};
	~C_Boss8() {};

	void Init(C_Hit* a_pHit, C_Camera* a_pCamera, C_PlayerBase* a_pPlayer, C_UIManager* a_pUIManager, Math::Vector2 a_spawnPos)override;
	void Release() override;
	void Update()override;
	void CheckRealtimePlayerHits(const Math::Vector2& previousPlayerPosition) override;
	void Move()override;
	void Draw()override;
	void IfHitPlayer(C_PlayerBase* a_pPlayer)override;
private:
	void RayUpdate();
	void OnDeath() override;
	void CauseRay(Math::Vector2 a_playerPos, float a_range, float a_thickness, float a_time, float a_speed);

	void StartWalk();
	void Walk();

	void StartCharge();
	void Charge();

	void StartRay();
	void Ray();

	void StartTired(int a_tiredTime = 60);
	void Tired();

	enum State {
		walk,
		charge,
		ray,
		tired,
	};

	int m_moveCnt;
	int m_useCnt;

	float m_chargeCD;
	float m_rayCD;

	Math::Vector2 m_playerPos{ 0,0 };

	float m_chargeRange = CHIP_SIZE * 6;
	float m_rayRange = CHIP_SIZE * 24;
	std::vector<unique_ptr<C_Ray>> m_ray;
};
