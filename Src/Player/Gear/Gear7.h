#pragma once
#include "GearBase.h"

class C_Gear7 : public C_GearBase
{
public:

	C_Gear7() : C_GearBase("Src/Player/Gear/ArmoryTexture/gear7.png") {};
	~C_Gear7() {};

	static const int Number = 7;
	void Init(C_PlayerBase* a_pPlayer, C_UIManager* a_pUIManager)override;
	void Draw()override;

	void OnceActiveGear()override;
	void WhileActiveGear()override;
	void EndActiveGear()override;

private:


};