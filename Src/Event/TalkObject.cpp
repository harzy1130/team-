#include "Pch.h"
#include "TalkObject.h"
#include "Map/Map.h"
#include <cmath>

bool TalkObject::Init(C_Camera* camera, const std::string& texturePath,
    int frameCount, int drawSize, int footOffset, float pivotX)
{
    Release();
    SetCameraClass(camera);
    if (frameCount < 1 || drawSize < 1 || !m_texture.Load(texturePath)) return false;
    const auto info = m_texture.GetInfo();
    if (info.Width % frameCount != 0 || info.Width / frameCount != info.Height)
    {
        Release();
        return false;
    }
    m_frameCount = frameCount;
    m_drawSize = drawSize;
    m_pivotX = pivotX;
    // リブラの足元は各コマの上端から240/256の位置。
    SetRect(PTEX_RADIUS, footOffset);
    m_texturePath = texturePath;
    return true;
}

// プレイヤーの隣に置き、足元に近い床の上端へ高さを合わせる。
void TalkObject::PlaceNear(const HitBase& player, C_Map* map, float offsetX)
{
    m_idleTick = 0;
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
    m_faceRight = player.GetPos().x > x;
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
    // 3コマの場合は 0 → 1 → 2 → 1 の順で呼吸する。
    const int step = m_idleTick / IdleFrameTicks;
    const int frame = step < m_frameCount ? step : 2 * (m_frameCount - 1) - step;
    const long width = static_cast<long>(info.Width / m_frameCount);
    const Math::Rectangle source{frame * width, 0, width, static_cast<long>(info.Height)};
    const Math::Color white{1.0f, 1.0f, 1.0f, 1.0f};
    auto& sprite = SHADER.m_spriteShader;
    // 足元を軸に左右反転し、カメラのズームは一度だけ適用する。
    const float scaleX = m_faceRight ? -zoom : zoom;
    sprite.SetMatrix(Math::Matrix::CreateScale(scaleX, zoom, 1.0f)
        * Math::Matrix::CreateTranslation(position.x, position.y, 0.0f));
    sprite.DrawTex(&m_texture, 0, 0, m_drawSize, m_drawSize, &source, &white, {m_pivotX, 0.5f});
    sprite.SetMatrix(Math::Matrix::Identity);
}

void TalkObject::Update(const HitBase& player)
{
    // 中心で重なったときは直前の向きを保つ。
    const float dx = player.GetPos().x - GetPos().x;
    if (std::abs(dx) > 2.0f) m_faceRight = dx > 0.0f;

    if (m_frameCount > 1)
        m_idleTick = (m_idleTick + 1) % (2 * (m_frameCount - 1) * IdleFrameTicks);
}

void TalkObject::Release()
{
    m_idleTick = 0;
    m_frameCount = 1;
    m_texture.Release();
    m_texturePath.clear();
    SetCameraClass(nullptr);
}
