#include "GearBase.h"
#include "Hit/Hit.h"
#include "Particle/RayParticle.h"
//ギア24 蠍のしっぽ(victor:Eskill)
//アクティブ効果：レーザーが毒を付与するようになり発射間隔が上がる。レーザーの威力はプレイヤーのスキルダメージ増加率に依存する。
//パッシブ効果：レーザーを発射する。レーザーの発射間隔はプレイヤーのスキルヘイストと攻撃速度に依存する。
class C_Gear24 : public C_GearBase
{
public:
	C_Gear24() : C_GearBase("Src/Player/Gear/ArmoryTexture/gear24.png") {};
	~C_Gear24() {};
	static  constexpr int Number = 24;
	void Init(C_PlayerBase* a_pPlayer, C_UIManager* a_pUIManager)override;
	void DrawBackPlayer()override;
	void Draw()override;
	bool PassiveTiming()override;
	void OncePassiveGear()override;
	void WhilePassiveGear()override;

	void OnceActiveGear()override;
	void WhileActiveGear()override;
	void EndActiveGear()override;

	void EmitRayParticle(Math::Vector2 a_pos, Math::Vector2 a_dest, float a_lifeTime);

private:
	float m_basePassiveCDMax = 60 * 3;
	float m_calcPassiveCDMax;
	float m_rayDamage;
	static constexpr float m_skillDamageIncreasePStatus = 10;
	static constexpr float m_increasedASPStatus = 30;
	static constexpr float m_skillHasteStatus = 15;
	KdTexture* m_pTailTex = nullptr;
	KdTexture* m_pNeedleTex = nullptr;
	HitBase* m_pTarget = nullptr;
	C_Hit* m_pHit = nullptr;
	Math::Vector2 m_needleHeadPos;
	vector<C_RayParticle> m_rayParticles;
};