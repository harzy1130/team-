#pragma once
#include"GearBase.h"

//プレイヤーの体力が25%以下になった時発動し、効果中1.5秒に一回体力の15%分の体力を回復する

class C_Gear29 : public C_GearBase
{
public:
	C_Gear29() : C_GearBase("src/Player/Gear/ArmoryTexture/gear29.png") {};
	~C_Gear29() {};

	static const int Number = 29;

	void Init(C_PlayerBase* a_pPlayer, C_UIManager* a_pUIManager)override;

	bool PassiveTiming()override;
	void OncePassiveGear()override;
	void WhilePassiveGear()override;
	void EndPassiveGear()override;

private:
	float m_maxHpBonus = 15;
	float m_hpRegeneBonus = 0.1;

	const float m_healInterval = 90.0f; // 回復のクールダウン時間（フレーム数）
	float m_healFrame = 0; // 回復のクールダウンタイマー
	float m_healRatio = 0.15f;
};