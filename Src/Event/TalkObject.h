#pragma once
#include "Hit/HitBase.h"
#include <string>

class C_Map;

// 攻撃や移動を行わず、会話の話者として配置するオブジェクト。
class TalkObject : public HitBase
{
public:
    bool Init(C_Camera* camera, const std::string& texturePath,
        int frameCount = 1, int drawSize = PTEX_SIZE, int footOffset = PTEX_RADIUS,
        float pivotX = 0.5f);
    void Update(const HitBase& player);
    void PlaceNear(const HitBase& player, C_Map* map, float offsetX = 96.0f);
    void Draw() const;
    bool IsInTalkRange(const HitBase& player) const;
    const std::string& GetTexturePath() const { return m_texturePath; }
    void Release();

private:
    KdTexture m_texture;
    std::string m_texturePath;
    static constexpr int IdleFrameTicks = 30;
    int m_frameCount = 1;
    int m_drawSize = PTEX_SIZE;
    int m_idleTick = 0;
    float m_pivotX = 0.5f;
    bool m_faceRight = false;
    float m_talkRange = 120.0f;
};
