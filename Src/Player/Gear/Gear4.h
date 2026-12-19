#pragma once
#include "GearBase.h"

class C_Gear4 : public C_GearBase
{
public:
	
	C_Gear4() : C_GearBase("Src/Player/Gear/ArmoryTexture/gear4.png") {};
	~C_Gear4() {};

	static const int Number = 4;
	void Init(C_PlayerBase* a_pPlayer, C_UIManager* a_pUIManager)override;
	void Draw()override;

	void OnceActiveGear()override;
	void WhileActiveGear()override;
	void EndActiveGear()override;

private:
	

};