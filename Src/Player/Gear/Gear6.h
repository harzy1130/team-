#pragma once
#include "GearBase.h"

class C_Gear6 : public C_GearBase
{
public:

	C_Gear6() : C_GearBase("Src/Player/Gear/ArmoryTexture/gear6.png") {};
	~C_Gear6() {};

	static const int Number = 6;
	void Init(C_PlayerBase* a_pPlayer, C_UIManager* a_pUIManager)override;
	void Draw()override;

	void OnceActiveGear()override;
	void WhileActiveGear()override;
	void EndActiveGear()override;

private:


};