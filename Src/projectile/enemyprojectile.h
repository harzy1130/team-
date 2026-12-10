#pragma once
#include "hit/HitBase.h"

class C_Map;
class C_PlayerBase;

// 直進弾と重力付きの放物弾。移動経路で最初に触れた地形を判定する。
class C_EnemyProjectile : public HitBase
{
public:
    bool Init(const Math::Vector2& position, const Math::Vector2& direction,
        float speed, float damage, int lifetimeFrames = 120, float poisonSeconds = 0.0f);
    // 重力で落下する弾。地面への着地だけを通知し、接触ダメージは与えない。
    bool InitLob(const Math::Vector2& position, const Math::Vector2& velocity,
        float gravity = 0.4f, int lifetimeFrames = 180);
    void Update(C_Map* map, C_PlayerBase* player);
    void Draw(C_Camera* camera, KdTexture* texture) const;
    // 弾を進めず、通常速度のプレイヤーの移動経路だけを判定する。
    void CheckPlayerMovement(C_PlayerBase* player, const Math::Vector2& previousPlayerPosition);
    bool GetAlive() const { return m_alive; }
    bool HasLanded() const { return m_landed; }

private:
    void HitPlayer(C_PlayerBase& player);
    Math::Vector2 m_velocity{0.0f, 0.0f};
    float m_damage = 0.0f;
    float m_poisonSeconds = 0.0f;
    float m_angle = 0.0f;
    int m_frames = 0;
    bool m_alive = false;
    float m_gravity = 0.0f;
    bool m_landed = false;
};
