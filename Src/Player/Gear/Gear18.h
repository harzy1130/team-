#include "GearBase.h"

class C_Gear18 : public C_GearBase
{
public:
	C_Gear18() : C_GearBase("Src/Player/Gear/ArmoryTexture/gear18.png") {};
	~C_Gear18();
	static const int Number = 18;
	virtual void Init(C_PlayerBase* a_pPlayer, C_UIManager* a_pUIManager)override;
	virtual void WhilePassiveGear()override;
	virtual bool PassiveTiming()override;
	virtual void OncePassiveGear()override;
	virtual void EndPassiveGear()override;

private:
	static constexpr float m_maxHpStatus = 40;
	static constexpr float m_atkStatus = 8;
	static constexpr float m_msUPStatus = 25;

	int m_atkUpCnt = 0;
};