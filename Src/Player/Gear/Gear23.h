#include "GearBase.h"
#include "Projectile/Fly.h"

class C_Gear23 : public C_GearBase
{
public:
	C_Gear23() : C_GearBase("Src/Player/Gear/ArmoryTexture/gear23.png") {};
	~C_Gear23() {};

	static  constexpr int Number = 23;
	void Init(C_PlayerBase* a_pPlayer, C_UIManager* a_pUIManager)override;
	void OnceActiveGear()override;

	void WhilePassiveGear()override;
	void Draw()override;

private:
	
	float m_dealt;
	float m_dealtCnt;
	vector<unique_ptr<C_Fly>> m_flies;
};