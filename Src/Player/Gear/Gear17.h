#pragma once
#include "GearBase.h"

class C_Gear17 : public C_GearBase
{
public:
	C_Gear17() : C_GearBase("Src/Player/Gear/ArmoryTexture/gear17.png") {};
	~C_Gear17();
	static const int Number = 17;
	virtual void Init(C_PlayerBase* a_pPlayer, C_UIManager* a_pUIManager)override;
	virtual void WhilePassiveGear()override;
	virtual bool PassiveTiming()override;
	virtual void OncePassiveGear()override;
	virtual void EndPassiveGear()override;

private:
	static constexpr float m_defStatus = 20;
	static constexpr float m_atkStatus = 20;

	int m_defUpCnt = 0;
};