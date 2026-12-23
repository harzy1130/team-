#pragma once
#include "GearBase.h"
#include "projectile/Wool.h"
#include "Cursor/Cursor.h"
class C_Gear14 : public C_GearBase
{
public :
	C_Gear14() : C_GearBase("Src/Player/Gear/ArmoryTexture/gear14.png") {};
	~C_Gear14() {};
	static constexpr int Number = 14;
	void Init(C_PlayerBase* a_pPlayer, C_UIManager* a_pUIManager)override;
	void ResetStage()override;
	void Draw()override;
	void OnceActiveGear()override;
	void WhilePassiveGear()override;

private:
	C_Cursor& m_pCursor = C_Cursor::GetInstance();
	vector<unique_ptr<C_Wool>> m_wools;

	float  m_atkStatus = 20;
	float   m_defStatus = 30;
	float   m_skillHaste = 500;
};