#pragma once
#include "GearBase.h"
#include"projectile/Bottle.h"

class C_Cursor;
class C_Gear12 : public C_GearBase
{
public:
	
	C_Gear12();
	~C_Gear12() {};
	static const int Number = 12;
	void Init(C_PlayerBase* a_pPlayer, C_UIManager* a_pUIManager)override;
	void ResetStage()override;
	void Draw()override;

	void OpeningActiveGear()override;
	void OnceActiveGear()override;
	void WhileActiveGear()override;
	void EndActiveGear()override;

	//固有アクション地震
	void ThrowBottleUpdate();
	void CauseThrowBottle(float a_range, float a_time, float a_gravity, float a_speed, float a_throwAngle);
	float CalcThrowAngle(float a_destPosX, float dir) const;

private:
	C_Cursor& m_pCursor;

	const float BOTTLE_GRAVITY = 0.5;
	const float BOTTLE_SPEED = 20.0f;

	const float m_atkStatus = 20;
	const float m_crtBonus = 100;
	const float m_atkBonusP = 30;

	const float m_onHitDmg = 10;
	const float m_onHurtDmg = 8;

	float m_throwDestPosX = 100;

	float GetDir();

	//参照クラスポインタ
	//C_Effect* m_pEffect = nullptr;
	std::vector<unique_ptr<C_Bottle>> m_bottle;
};