#pragma once
#include "GearBase.h"


class C_Effect;
class C_Gear25 : public C_GearBase
{
public:
	C_Gear25() : C_GearBase("Src/Player/Gear/ArmoryTexture/gear25.png") {};
	~C_Gear25();

	static const int Number = 25;

	void Init(C_PlayerBase* a_pPlayer, C_UIManager* a_pUIManager)override;

	void OnceActiveGear()override;
	void WhileActiveGear()override;
	void EndActiveGear()override;

private:

	float m_msBonus = 30;

	//参照クラスポインタ
	C_Effect* m_pEffect = nullptr;
};

