#include "Pch.h"
#include "TalkObject.h"
#include "Map/Map.h"
#include <cmath>

bool TalkObject::Init(C_Camera* camera, const std::string& texturePath)
{
    Release();
    SetCameraClass(camera);
    SetRect(PTEX_RADIUS, PTEX_RADIUS);
    if (!m_texture.Load(texturePath)) return false;
    m_texturePath = texturePath;
    return true;
}

// プレイヤーの隣に置き、足元に近い床の上端へ高さを合わせる。
void TalkObject::PlaceNear(const HitBase& player, C_Map* map, float offsetX)
{
    const float x = player.GetPos().x + offsetX;
    float footY = player.GetHitBottom();
    if (map != nullptr && map->GetWidth() > 0 && map->GetHeight() > 0)
    {
        const int col = map->GetIndex(x, footY).first;
        if (col >= 0 && col < static_cast<int>(map->GetWidth()))
        {
            for (int row = 0; row < static_cast<int>(map->GetHeight()); ++row)
            {
                if (!map->GetCollisionFlg(row, col)) continue;
                const float top = map->GetPosition(row, col).y + CHIP_RADIUS;
                if (top > footY + CHIP_RADIUS) continue;
                footY = top;
                break;
            }
        }
    }
    SetPos(x, footY - m_rect.bottom);
}

bool TalkObject::IsInTalkRange(const HitBase& player) const
{
    return m_texture.GetInfo().Width > 0
        && (player.GetPos() - GetPos()).LengthSquared() <= m_talkRange * m_talkRange;
}

// 地形と同じカメラ座標・ズームを使って描画する。
void TalkObject::Draw() const
{
    if (m_pCamera == nullptr) return;
    const auto info = m_texture.GetInfo();
    if (info.Width == 0 || info.Height == 0) return;
    const float zoom = m_pCamera->GetZoomSize();
    const auto position = (GetPos() - m_pCamera->GetPos()) * zoom;
    const Math::Rectangle source{0, 0, static_cast<long>(info.Width), static_cast<long>(info.Height)};
    const Math::Color white{1.0f, 1.0f, 1.0f, 1.0f};
    auto& sprite = SHADER.m_spriteShader;
    sprite.SetMatrix(Math::Matrix::Identity);
    sprite.DrawTex(&m_texture, static_cast<int>(std::lround(position.x)), static_cast<int>(std::lround(position.y)),
        static_cast<int>(std::lround(PTEX_SIZE * zoom)), static_cast<int>(std::lround(PTEX_SIZE * zoom)),
        &source, &white, {0.5f, 0.5f});
}

void TalkObject::Release()
{
    m_texture.Release();
    m_texturePath.clear();
    SetCameraClass(nullptr);
}
