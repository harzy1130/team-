#pragma once
#include "GearBase.h"

class C_Gear5 : public C_GearBase
{
public:

	C_Gear5() : C_GearBase("Src/Player/Gear/ArmoryTexture/gear5.png") {};
	~C_Gear5() {};

	static const int Number = 5;
	void Init(C_PlayerBase* a_pPlayer, C_UIManager* a_pUIManager)override;
	void Draw()override;

	void OnceActiveGear()override;
	void WhileActiveGear()override;
	void EndActiveGear()override;

private:


};