#pragma once
#include "GearBase.h"
#include"GearManager.h"

class C_Gear33 : public C_GearBase
{
public:
	C_Gear33() : C_GearBase("Src/Player/Gear/ArmoryTexture/gear33.png") {};
	~C_Gear33() {};

	static const int Number = 33;

	void Init(C_PlayerBase* a_pPlayer, C_UIManager* a_pUIManager)override;
	void ResetStage()override;
	void Draw()override;
	void Update()override;

	void OpeningActiveGear()override;
	void OnceActiveGear()override;
	void WhileActiveGear()override;
	void EndActiveGear()override;
	bool OwnsActivation(const C_GearBase* a_pGear) override
	{
		return C_GearBase::OwnsActivation(a_pGear) || (a_pGear && a_pGear == m_pCopyGear.get());
	}

private:

	std::unique_ptr<C_GearBase> m_pCopyGear = nullptr;
	C_GearManager m_gearManager;
	int m_copyGearNumber = 0;
};