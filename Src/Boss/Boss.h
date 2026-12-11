#pragma once
#include"BossBase.h"
#include"projectile/Earthquake.h"

class C_Boss : public C_BossBase {
public:
	C_Boss() {};
	~C_Boss() {};

	void Init(C_Hit* a_pHit, C_Camera* a_pCamera,C_PlayerBase* a_pPlayer)override;
	void Update()override;
    void CheckRealtimePlayerHits(const Math::Vector2& previousPlayerPosition) override;
	void Move()override;
	void Draw()override;
	void IfHitPlayer(C_PlayerBase* a_pPlayer)override;

private:
	void BossUpdate();

	void EarthquakeUpdate();
	void CauseEarthquake(float a_range, float a_time, float a_speed);
	void OnDeath() override;
	void ChangeChargeStance();
	void ChargeStance();

	void StartWalk();
	void Walk();

	void StartDashCharge();
	void DashCharge();

	void StartJumpCharge();
	void JumpCharge();

	void StartEarthquake();
	void Earthquake();

	void StartLandShake();
	void LandShake();

	void StartMeteorStrike();
	void MeteorStrike();

	void StartTired();
	void Tired();

	static const enum State {
		stance,
		walk,
		jumpCharge,
		dashCharge,
		earthquake,
		landShake,
		meteorStrike,
		tired,
	};
	//スキル使用頻度
	int m_moveCnt;
	
	//クールダウン
	float m_chargeCD;
	float m_earthquakeCD;
	float m_landShakeCD;
	float m_meteorStrikeCD;

	//移動状態
	float m_backStep;
	bool m_bSlam;

	//行動パターン
	float m_chargeRange = CHIP_SIZE * 10;
	float m_quakeRange = CHIP_SIZE * 15;
	float m_landShakeRange = CHIP_SIZE * 6;
	std::vector<unique_ptr<C_Earthquake>> m_quake;
};
