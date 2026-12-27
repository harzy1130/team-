#pragma once
#include"GearBase.h"
#include"projectile/Ray.h"

//ƒvƒŒƒCƒ„[‚ÌUŒ‚—Í35%•ª‚ÌŒõü‚ğ•ú‚Â

class C_Cursor;
class C_Gear16 :public C_GearBase
{
public:
	C_Gear16();
	~C_Gear16() {};
	static const int Number = 16;
	void Init(C_PlayerBase* a_pPlayer, C_UIManager* a_pUIManager)override;
	void ResetStage()override;
	void Draw()override;

	void OpeningActiveGear()override;
	void OnceActiveGear()override;
	void WhileActiveGear()override;
	void EndActiveGear()override;

	void RayUpdate();
	void CauseRay(Math::Vector2 a_mousePos, float a_range, float a_thickness, float a_time, float a_speed);
private:
	const float m_bounusAtk = 20;
	const float m_bounusSkillDamageIncreaseP = 0;

	std::vector<unique_ptr<C_Ray>>m_ray;
};
