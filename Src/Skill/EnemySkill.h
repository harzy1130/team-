#pragma once
#include "hit/HitBase.h"
#include "Particle/PoisonSwampParticles.h"
#include "projectile/enemyprojectile.h"

// 敵専用の開幕攻撃。使用状態は敵ごとに個別に保持する。
// プレイヤー用の SkillBase とは独立して管理する。
class C_EnemySkill
{
public:
    struct DashSettings
    {
        float speed = 14.0f;           // 固定更新 1 回あたりの移動量（ピクセル）
        int windupFrames = 24;
        int dashFrames = 20;
        float activationRange = 320.0f;
        float damageMultiplier = 1.0f;
    };

    void Init(const DashSettings& settings);
    void ResetEncounter();             // 戦闘終了やステージ切り替え時に使用状態をリセットする。
    void Cancel();                     // 中断しても、同じ戦闘中は再使用できない。
    bool Update(const HitBase& owner, const HitBase* target,
        bool engaged, bool grounded, float& horizontalMove);
    bool TryHit(const HitBase& owner, const Math::Vector2& previousPos, const HitBase& target);
    void StopAtWall();

    bool HasUsedOpening() const { return m_used; }
    bool IsWindingUp() const { return m_state == State::Windup; }
    bool IsDashing() const { return m_damageActive; }
    int GetDirection() const { return m_direction; }
    float GetSpeed() const { return m_settings.speed; }
    float GetDamageMultiplier() const { return m_settings.damageMultiplier; }

private:
    enum class State { Ready, Windup, Dashing, Spent };
    DashSettings m_settings;
    State m_state = State::Ready;
    int m_frames = 0;
    int m_direction = 1;
    bool m_used = false;
    bool m_hit = false;
    bool m_damageActive = false;
};


// 戦闘開始後、初めて接近された時だけ使う後方跳躍。通常攻撃とは独立した技能。
class C_EnemyBackstepSkill
{
public:
    struct Settings
    {
        float triggerRange = 160.0f;
        float horizontalSpeed = 16.0f;
        float jumpSpeed = 12.0f;
        int windupFrames = 6;
        int horizontalFrames = 18;
    };
    void Init(const Settings& settings);
    void ResetEncounter();
    void Cancel();
    bool Update(const HitBase& owner, const HitBase* target, bool engaged, bool grounded,
        float& horizontalMove, float& jumpSpeed);
    bool HasUsed() const { return m_used; }
    bool IsActive() const { return m_state == State::Windup || m_state == State::Jumping; }
private:
    enum class State { Ready, Windup, Jumping, Spent };
    Settings m_settings;
    State m_state = State::Ready;
    int m_frames = 0;
    int m_direction = 1;
    bool m_used = false;
};


class C_Map;
class C_PlayerBase;

// 後方跳躍中に毒弾を放ち、着地地点に毒沼を作る。中毒処理はプレイヤーに任せる。
class C_EnemyPoisonSwampSkill
{
public:
    struct Settings
    {
        int durationFrames = 300;
        float poisonSeconds = 2.0f;
    };

    static bool PreloadTextures();
    void Init(const Settings& settings);
    bool ThrowBall(const HitBase& owner, const HitBase& target);
    void Update(C_Map* map, C_PlayerBase* player);
    void CheckPlayerContact(C_PlayerBase* player);
    void Draw(const Math::Vector2& cameraPosition, float zoom = 1.0f) const;
    void Reset();

    bool IsBallFlying() const { return m_ball.GetAlive(); }
    bool IsActive() const { return m_lifetime > 0; }
    float GetWidth() const { return m_width; }
    Math::Vector2 GetPosition() const { return m_position; }

private:
    bool PlacePool(const Math::Vector2& impact, C_Map* map);
    Settings m_settings;
    C_EnemyProjectile m_ball;
    float m_ballPoolWidth = 0.0f;
    int m_lifetime = 0;
    Math::Vector2 m_position{0.0f, 0.0f};
    float m_width = 0.0f;
    C_PoisonSwampParticles m_pParticles;
};
