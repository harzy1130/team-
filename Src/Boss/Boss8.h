#pragma once
#include"BossBase.h"

class C_Boss8 : public C_BossBase {
public:
	C_Boss8() {};
	~C_Boss8() {};

	void Init(C_Hit* a_pHit, C_Camera* a_pCamera, C_PlayerBase* a_pPlayer, C_UIManager* a_pUIManager)override;
	void Release() override;
	void Update()override;
	void Move()override;
	void Draw()override;
	void IfHitPlayer(C_PlayerBase* a_pPlayer)override;
private:
	void RayUpdate();
	void CauseRay();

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

	float m_chargeRange = CHIP_SIZE * 6;
	float m_rayRange = CHIP_SIZE * 15;
};
