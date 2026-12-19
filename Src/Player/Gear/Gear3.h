#pragma once
#include "GearBase.h"
#include"projectile/Earthquake.h"

class C_Gear3 : public C_GearBase
{
public:
	C_Gear3() : C_GearBase("Src/Player/Gear/ArmoryTexture/gear3.png") {};
	~C_Gear3() {};

	static const int Number = 3;

	void Init(C_PlayerBase* a_pPlayer, C_UIManager* a_pUIManager)override;
	void ResetStage()override;
	void Draw()override;

	void OpeningActiveGear()override;
	void WhileActiveGear()override;
	void EndActiveGear()override;

	//固有アクション地震
	void EarthquakeUpdate();


private:
	void CastFrom(const HitBase& caster, const Math::Vector2& target) override;
	const float m_atkStatus = 20;
	const float m_crtBonus = 100;
	const float m_atkBonusP = 30;

	const float m_onHitDmg = 10;
	const float m_onHurtDmg = 8;

	//参照クラスポインタ
	//C_Effect* m_pEffect = nullptr;
	std::vector<unique_ptr<C_Earthquake>> m_quake;
};