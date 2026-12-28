#pragma once
#include "GearBase.h"
#include "hit/HitBase.h"
#include "Enemy/EnemyBase.h"
#include "Boss/BossBase.h"
#include "Player/PlayerAttack.h"

class C_Camera;
class C_Map;
class C_Gear15 : public C_GearBase
{
public:
	C_Gear15() : C_GearBase("Src/Player/Gear/ArmoryTexture/gear15.png") {};
	~C_Gear15()
	{
		if (m_bWhileActive)
		{
			m_pPlayer->SetPos(m_bodyCopy.GetPos().x, m_bodyCopy.GetPos().y);
		}
		EndActiveGear();
		GearEnd();
	};
	static  constexpr int Number = 15;
	void Init(C_PlayerBase* a_pPlayer, C_UIManager* a_pUIManager)override;
	void ResetStage()override;
	void OpeningActiveGear()override;
	void OnceActiveGear()override;
	void WhileActiveGear()override;
	void EndActiveGear()override;
	void Draw()override;

private:
	int m_handle;

	void JumpUpdate();
	void SlamPointUpdate();
	void SlamUpdate();
	void GearEnd();
	void CauseEarthquake(float a_range, float a_time, float a_speed);

	enum State
	{
		Jump,
		Select,
		Slam,
		End,
	};
	State m_state = Jump;
	int m_moveCnt = 0;
	float m_aoeSize = 0;
	void Climb();
	HitBase m_bodyCopy;
	C_Camera* m_pCamera;
	C_Map* m_pMap;
	C_PlayerAttack m_slamAttack;
	vector<unique_ptr<C_Earthquake>> m_earthquakes;
};