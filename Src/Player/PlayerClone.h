#pragma once
#include "Hit/HitBase.h"

class C_Map;

// 双子座の分身。地形との当たり判定だけを行い、プレイヤーの入力や被弾処理は持たない。
class C_PlayerClone : public HitBase
{
public:
    void Launch(C_PlayerBase& player, const Math::Vector2& target);
    void Update(float mouseWorldX);
    void Draw(KdTexture& flight, KdTexture& playerTexture);
    bool IsPresent() const;
    bool CanCast() const { return IsPresent() && m_state == State::Idle; }
    void Clear();

private:
    enum class State { Inactive, Flying, Falling, Idle };

    void Fly();
    void Materialize();
    bool MoveAxis(float x, float y);

    State m_state = State::Inactive;
    Math::Vector2 m_target{};
    RECT m_body{};
    C_Map* m_map = nullptr;
    unsigned int m_mapRevision = 0;
    float m_fallVelocity = 0;
    int m_direction = 1;
    int m_idleTick = 0;
};
