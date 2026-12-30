#include "GearBase.h"

class C_Gear23 : public C_GearBase
{
public:
	C_Gear23() : C_GearBase("Src/Player/Gear/ArmoryTexture/gear23.png") {};
	~C_Gear23() {};

	static  constexpr int Number = 23;
	void Init(C_PlayerBase* a_pPlayer, C_UIManager* a_pUIManager)override;
	void OnceActiveGear()override {};


private:
	
};