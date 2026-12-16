#include "Pch.h"
#include "Enemy2.h"
#include "Hit/Hit.h"
#include "Map/Map.h"
#include "Player/PlayerBase.h"
#include <algorithm>
#include <cmath>
#include "Constants/Constants.h"

namespace
{
    constexpr int SpriteWidth = 96;
    constexpr int SpriteHeight = 80;
    constexpr int FootPadding = 4;
    constexpr int IdleStart = 12; // 歩行・攻撃・死亡の各4コマに続く待機モーション
    constexpr int IdleFrames = 8;
    constexpr int IdleFrameTicks = 10;
    constexpr int AtlasHeight = SpriteHeight * ((IdleStart + IdleFrames) / 4);

    // 尾の付け根を支点に毒針を揺らし、少し遅れてハサミを開閉する。脚は動かさない。
    void BuildIdleFrames(std::vector<unsigned char>& pixels)
    {
        struct Pose { float tail; int claw, shell; };
        constexpr Pose poses[IdleFrames] = {
            {0.0f,0,0}, {0.06f,0,1}, {0.11f,1,1}, {0.08f,2,1},
            {0.02f,2,1}, {-0.04f,1,0}, {-0.07f,0,0}, {-0.05f,0,0}
        };
        constexpr int stride = SpriteWidth * 4;
        for (int i = 0; i < IdleFrames; ++i)
        {
            const auto& pose = poses[i];
            const float cs = std::cos(pose.tail), sn = std::sin(pose.tail);
            const int origin = (IdleStart + i) / 4 * SpriteHeight * stride + i % 4 * SpriteWidth;
            for (int y = 0; y < SpriteHeight; ++y)
                for (int x = 0; x < SpriteWidth; ++x)
                {
                    int sx = x, sy = y;
                    if (y < 38 || (x >= 73 && y < 43))
                    {
                        const int dx = x - 82, dy = y - 42;
                        sx = 82 + static_cast<int>(std::round(cs * dx + sn * dy));
                        sy = 42 + static_cast<int>(std::round(cs * dy - sn * dx)) + pose.shell;
                    }
                    else
                    {
                        const float claw = std::max(0.0f, std::min(1.0f, (28 - x) / 12.0f));
                        const float body = std::max(0.0f, std::min(1.0f, (69 - y) / 7.0f));
                        sy += static_cast<int>(std::round(pose.claw * claw + pose.shell * body));
                    }
                    if (sx < 0 || sx >= SpriteWidth || sy < 0 || sy >= SpriteHeight) continue;
                    const int src = sy * stride + sx;
                    std::copy_n(pixels.data() + src * 4, 4, pixels.data() + (origin + y * stride + x) * 4);
                }
        }
    }

    struct SpritePixels
    {
        int width = 0, height = 0;
        int left = 0, top = 0, right = 0, bottom = 0;
        std::vector<unsigned char> rgba;
    };

    // 透明な生成ノイズを除去し、各コマの本体だけを抽出する。
    bool ReadSpriteFrames(const wchar_t* path, std::vector<SpritePixels>& frames, int columns = 2, int rows = 2)
    {
        DirectX::ScratchImage original, converted;
        if (FAILED(DirectX::LoadFromWICFile(path, DirectX::WIC_FLAGS_NONE, nullptr, original))) return false;
        const DirectX::Image* image = original.GetImage(0, 0, 0);
        if (image == nullptr) return false;
        if (image->format != DXGI_FORMAT_R8G8B8A8_UNORM)
        {
            if (FAILED(DirectX::Convert(*image, DXGI_FORMAT_R8G8B8A8_UNORM,
                DirectX::TEX_FILTER_DEFAULT, 0.0f, converted))) return false;
            image = converted.GetImage(0, 0, 0);
        }
        if (image == nullptr || image->width < 2 || image->height < 2
            || image->width > 4096 || image->height > 4096
            || image->width % columns != 0 || image->height % rows != 0) return false;
        const int width = static_cast<int>(image->width / columns);
        const int height = static_cast<int>(image->height / rows);
        for (int cell = 0; cell < columns * rows; ++cell)
        {
            SpritePixels frame;
            frame.width = width; frame.height = height;
            frame.left = width; frame.top = height;
            const int originX = (cell % columns) * width;
            const int originY = (cell / columns) * height;
            std::vector<unsigned char> mask(width * height, 0);
            for (int y = 0; y < height; ++y)
                for (int x = 0; x < width; ++x)
                    mask[y * width + x] = image->pixels[(originY + y) * image->rowPitch
                        + (originX + x) * 4 + 3] >= 128 ? 1 : 0;

            // 最大の連結領域を残し、背景に浮いた点を描画しない。
            std::vector<int> largest, pending;
            for (int start = 0; start < width * height; ++start)
            {
                if (!mask[start]) continue;
                pending.clear(); pending.push_back(start); mask[start] = 0;
                for (std::size_t next = 0; next < pending.size(); ++next)
                {
                    const int at = pending[next], x = at % width, y = at / width;
                    const int neighbours[] = { x > 0 ? at - 1 : -1, x + 1 < width ? at + 1 : -1,
                        y > 0 ? at - width : -1, y + 1 < height ? at + width : -1 };
                    for (const int index : neighbours)
                        if (index >= 0 && mask[index]) { mask[index] = 0; pending.push_back(index); }
                }
                if (pending.size() > largest.size()) largest = pending;
            }
            if (largest.empty()) return false;
            frame.rgba.resize(width * height * 4, 0);
            for (const int at : largest)
            {
                const int x = at % width, y = at / width;
                const unsigned char* pixel = image->pixels + (originY + y) * image->rowPitch + (originX + x) * 4;
                std::copy(pixel, pixel + 3, frame.rgba.begin() + at * 4);
                frame.rgba[at * 4 + 3] = 255;
                frame.left = std::min(frame.left, x); frame.top = std::min(frame.top, y);
                frame.right = std::max(frame.right, x + 1); frame.bottom = std::max(frame.bottom, y + 1);
            }
            frames.push_back(std::move(frame));
        }
        return true;
    }

    // 歩行と突進の全コマを同じ倍率・足元で配置し、最近傍で縮小する。
    bool BuildEnemy2Atlas(std::vector<unsigned char>& pixels)
    {
        std::vector<SpritePixels> frames;
        if (!ReadSpriteFrames(L"Src/Enemy/Texture/Enemy2_Walk.png", frames)
            || !ReadSpriteFrames(L"Src/Enemy/Texture/Enemy2_Shoot.png", frames)) return false;
        int maxWidth = 1, maxHeight = 1;
        for (const auto& frame : frames)
        {
            maxWidth = std::max(maxWidth, frame.right - frame.left);
            maxHeight = std::max(maxHeight, frame.bottom - frame.top);
        }
        const float scale = std::min(static_cast<float>(SpriteWidth - 8) / maxWidth,
            static_cast<float>(SpriteHeight - 8) / maxHeight);
        // 死亡画像は別に描かれた4姿勢。同じ倍率で揃え、屈んだ高さの差を保つ。
        std::vector<SpritePixels> deathFrames;
        if (!ReadSpriteFrames(L"Src/Enemy/Texture/Enemy2_Death.png", deathFrames)) return false;
        int deathMaxWidth = 1, deathMaxHeight = 1;
        for (const auto& frame : deathFrames)
        {
            deathMaxWidth = std::max(deathMaxWidth, frame.right - frame.left);
            deathMaxHeight = std::max(deathMaxHeight, frame.bottom - frame.top);
        }
        const float deathScale = std::min(static_cast<float>(SpriteWidth - 8) / deathMaxWidth,
            static_cast<float>(SpriteHeight - 8) / deathMaxHeight);
        const auto normalFrameCount = frames.size();
        for (auto& frame : deathFrames) frames.push_back(std::move(frame));
        const int atlasWidth = SpriteWidth * 4, atlasHeight = AtlasHeight;
        pixels.assign(atlasWidth * atlasHeight * 4, 0);
        for (std::size_t cell = 0; cell < frames.size(); ++cell)
        {
            const auto& frame = frames[cell];
            const int sourceWidth = frame.right - frame.left, sourceHeight = frame.bottom - frame.top;
            const float frameScale = cell < normalFrameCount ? scale : deathScale;
            const int width = std::max(1, static_cast<int>(std::round(sourceWidth * frameScale)));
            const int height = std::max(1, static_cast<int>(std::round(sourceHeight * frameScale)));
            const int originX = static_cast<int>(cell % 4) * SpriteWidth + (SpriteWidth - width) / 2;
            const int originY = static_cast<int>(cell / 4) * SpriteHeight + SpriteHeight - FootPadding - height;
            for (int y = 0; y < height; ++y)
                for (int x = 0; x < width; ++x)
                {
                    const int sourceX = frame.left + x * sourceWidth / width;
                    const int sourceY = frame.top + y * sourceHeight / height;
                    const auto first = frame.rgba.begin() + (sourceY * frame.width + sourceX) * 4;
                    std::copy(first, first + 4, pixels.begin() + ((originY + y) * atlasWidth + originX + x) * 4);
                }
        }
        BuildIdleFrames(pixels);
        return true;
    }

    // CPU 側の完成済みアトラスを共有し、個体の解放では破棄しない。
    const std::vector<unsigned char>& CachedEnemy2Atlas()
    {
        static std::vector<unsigned char> cached;
        if (cached.empty())
        {
            std::vector<unsigned char> prepared;
            if (BuildEnemy2Atlas(prepared)) cached.swap(prepared);
        }
        return cached;
    }

    bool LoadEnemy2Atlas(KdTexture& texture)
    {
        const auto& pixels = CachedEnemy2Atlas();
        if (pixels.empty()) return false;
        D3D11_SUBRESOURCE_DATA data = {};
        data.pSysMem = pixels.data(); data.SysMemPitch = SpriteWidth * 4 * 4;
        return texture.Create(SpriteWidth * 4, AtlasHeight,
            DXGI_FORMAT_R8G8B8A8_UNORM, 1, &data);
    }
    // 毒針も最初に一度だけ抽出し、32x12 の描画用データを保持する。
    const std::vector<unsigned char>& CachedNeedlePixels()
    {
        static std::vector<unsigned char> cached;
        if (!cached.empty()) return cached;
        std::vector<SpritePixels> frames;
        if (!ReadSpriteFrames(L"Src/Enemy/Texture/Enemy2_Needle.png", frames, 1, 1)) return cached;
        const auto& frame = frames.front();
        const int sourceWidth = frame.right - frame.left, sourceHeight = frame.bottom - frame.top;
        const float scale = std::min(30.0f / sourceWidth, 10.0f / sourceHeight);
        const int width = std::max(1, static_cast<int>(std::round(sourceWidth * scale)));
        const int height = std::max(1, static_cast<int>(std::round(sourceHeight * scale)));
        cached.assign(32 * 12 * 4, 0);
        for (int y = 0; y < height; ++y)
            for (int x = 0; x < width; ++x)
            {
                const int sourceX = frame.left + x * sourceWidth / width;
                const int sourceY = frame.top + y * sourceHeight / height;
                const auto first = frame.rgba.begin() + (sourceY * frame.width + sourceX) * 4;
                const int at = (((12 - height) / 2 + y) * 32 + (32 - width) / 2 + x) * 4;
                std::copy(first, first + 4, cached.begin() + at);
                // 毒針の明暗を残して、毒沼と同じ緑色へ変換する。
                const int light = std::max({cached[at], cached[at + 1], cached[at + 2]});
                const int dark = std::min({cached[at], cached[at + 1], cached[at + 2]});
                cached[at] = static_cast<unsigned char>(dark + (light - dark) * 0.22f);
                cached[at + 1] = static_cast<unsigned char>(light);
                cached[at + 2] = static_cast<unsigned char>(dark + (light - dark) * 0.08f);
            }
        return cached;
    }

    bool LoadNeedleTexture(KdTexture& texture)
    {
        const auto& pixels = CachedNeedlePixels();
        if (pixels.empty()) return false;
        D3D11_SUBRESOURCE_DATA data = {};
        data.pSysMem = pixels.data(); data.SysMemPitch = 32 * 4;
        return texture.Create(32, 12, DXGI_FORMAT_R8G8B8A8_UNORM, 1, &data);
    }
}

bool Enemy2::PreloadSprites()
{
    return !CachedEnemy2Atlas().empty() && !CachedNeedlePixels().empty()
        && C_EnemyPoisonSwampSkill::PreloadTextures() && C_EnemyDustParticles::PreloadTexture();
}

bool Enemy2::Init(C_Hit* hit, C_Camera* camera, C_Map* map)
{
    return Init(hit, camera, map, SpawnSettings{});
}

bool Enemy2::Init(C_Hit* hit, C_Camera* camera, C_Map* map, const SpawnSettings& spawn)
{
    if (!EnemyBase::Init(hit, camera, spawn.x, spawn.y,
        1.5f, "Texture/Chara.png", spawn.patrol)) return false;
    SetRect(32, 24);
    NewObbObjects({0.0f, 0.0f}, GetRect().right, GetRect().top, 0.0f);
    m_hitRange = 40.0f;
    if (!LoadEnemy2Atlas(GetSpriteTexture()) || !LoadNeedleTexture(m_needleTexture)
        || !C_EnemyPoisonSwampSkill::PreloadTextures() || !C_EnemyDustParticles::PreloadTexture())
    { Release(); return false; }
    SetHp(80); SetAtk(12); SetMoveSpeed(1.5f); SetChaseSpeed(3.0f);
    SetVision(520.0f, 100.0f, 760.0f); SetVisionMap(map);
    m_map = map;
    // 3行目の4コマを約0.8秒かけて一度再生してから、Manager が削除する。
    DeathAnimationSettings death;
    death.firstFrame = 8;
    death.framesPerFrame = 12;
    if (!UseSpriteAtlasForDeath(death)) { Release(); return false; }
    m_dust.Reset(); m_needleTrail.Reset(); m_backstepLandingPending = false;
    m_retreat.Init(C_EnemyBackstepSkill::Settings{});
    m_poisonSwamp.Init(C_EnemyPoisonSwampSkill::Settings{});
    SetAttackSettings(AttackSettings{});
    return true;
}

void Enemy2::SetAttackSettings(const AttackSettings& settings)
{
    m_attack = settings;
    m_attack.range = std::isfinite(settings.range) ? std::max(0.0f, settings.range) : 480.0f;
    m_attack.projectileSpeed = std::isfinite(settings.projectileSpeed)
        ? std::max(1.0f, std::min(settings.projectileSpeed, 128.0f)) : 10.0f;
    m_attack.windupFrames = std::max(1, settings.windupFrames);
    m_attack.releaseFrames = std::max(1, settings.releaseFrames);
    m_attack.recoveryFrames = std::max(1, settings.recoveryFrames);
    m_attack.cooldownFrames = std::max(1, settings.cooldownFrames);
    CancelShot(); m_cooldown = 0;
}

void Enemy2::Update(C_PlayerBase* player, bool active)
{
    if (!active)
    {
        m_dust.Reset(); m_needleTrail.Reset(); m_backstepLandingPending = false;
        ResetAwareness(); m_retreat.ResetEncounter(); CancelShot();
        m_projectiles.clear(); m_poisonSwamp.Reset(); m_poisonThrowFrames = 0; m_player = nullptr; return;
    }
    m_player = player != nullptr && player->GetAFlg() ? player : nullptr;
    SetTarget(m_player);
    const bool focused = GetActiveWindow() != nullptr && GetForegroundWindow() == GetActiveWindow();
    const bool hitDown = focused && (GetAsyncKeyState('H') & 0x8000) != 0;
    if (m_damageTestEnabled && hitDown && !m_testHitWasDown) TakeDamage(25, GetPos().x - 100.0f, true);
    m_testHitWasDown = hitDown;
    if (!GetAlive())
    {
        m_dust.Reset(); m_needleTrail.Reset(); m_backstepLandingPending = false;
        m_projectiles.clear(); m_poisonSwamp.Reset(); m_poisonThrowFrames = 0;
        m_retreat.Cancel(); CancelShot(); m_player = nullptr; SetTarget(nullptr);
        EnemyBase::Update();
        return;
    }
    m_dust.Update();
    m_needleTrail.Update();
    m_poisonSwamp.Update(m_map, m_player);
    if (m_cooldown > 0) --m_cooldown;
    if (IsHurt()) { m_retreat.Cancel(); m_poisonThrowFrames = 0; CancelShot(); }
    const auto previousPos = GetPos();
    const bool wasGrounded = IsGrounded();
    EnemyBase::Update();
    // 後方跳躍で離陸した後、空中から地面へ戻った瞬間に一度だけ発生させる。
    if (m_backstepLandingPending && !wasGrounded && IsGrounded())
    {
        m_dust.EmitLanding({GetPos().x, GetHitBottom()});
        m_backstepLandingPending = false;
    }
    if (m_poisonThrowFrames > 0)
    {
        if (!IsChasing() || m_player == nullptr || IsHurt() || IsGrounded())
            m_poisonThrowFrames = 0;
        else if (--m_poisonThrowFrames == 0)
            m_poisonSwamp.ThrowBall(*this, *m_player);
    }
    if (!IsChasing() || m_player == nullptr)
    {
        m_retreat.ResetEncounter(); m_poisonThrowFrames = 0; CancelShot(); m_projectiles.clear();
    }
    else
    {
        if (m_firePending && !IsHurt()) FireNeedle();
        m_firePending = false;
        for (auto& projectile : m_projectiles)
        {
            const auto previousProjectilePos = projectile.GetPos();
            projectile.Update(m_map, m_player);
            // 地形・プレイヤーへの命中位置までの実際の経路だけに尾霧を残す。
            m_needleTrail.EmitSegment(previousProjectilePos, projectile.GetPos());
        }
        m_projectiles.erase(std::remove_if(m_projectiles.begin(), m_projectiles.end(),
            [](const C_EnemyProjectile& projectile) { return !projectile.GetAlive(); }), m_projectiles.end());
    }
    UpdateAnimation(previousPos);
}

bool Enemy2::GetActionMove(float& horizontalMove)
{
    float jumpSpeed = 0.0f;
    if (m_retreat.Update(*this, m_player, IsChasing(), IsGrounded(), horizontalMove, jumpSpeed))
    {
        CancelShot();
        if (m_player != nullptr) FaceDirection(m_player->GetPos().x < GetPos().x ? -1 : 1);
        if (jumpSpeed > 0.0f)
        {
            StartJump(jumpSpeed);
            m_backstepLandingPending = true;
            m_poisonThrowFrames = 6;
        }
        return true;
    }
    if (!IsChasing() || m_player == nullptr) { CancelShot(); return false; }
    if (m_shotState == ShotState::Ready)
    {
        // 射撃間隔中も接近しすぎず、射程外では共通の追跡移動に戻る。
        if (!IsGrounded() || !HasLineOfSight(*m_player, m_attack.range)) return false;
        horizontalMove = 0.0f;
        FaceDirection(m_player->GetPos().x < GetPos().x ? -1 : 1);
        if (m_cooldown > 0) return true;
        m_aimPoint = m_player->GetPos();
        m_shotDirection = m_aimPoint.x < GetPos().x ? -1 : 1;
        m_shotState = ShotState::Windup; m_shotFrames = m_attack.windupFrames;
    }
    horizontalMove = 0.0f;
    FaceDirection(m_shotDirection);
    if (--m_shotFrames <= 0)
    {
        if (m_shotState == ShotState::Windup)
        {
            m_firePending = true;
            m_shotState = ShotState::Release; m_shotFrames = m_attack.releaseFrames;
        }
        else if (m_shotState == ShotState::Release)
        {
            m_shotState = ShotState::Recovery; m_shotFrames = m_attack.recoveryFrames;
        }
        else
        {
            m_shotState = ShotState::Ready; m_cooldown = m_attack.cooldownFrames;
        }
    }
    return true;
}

void Enemy2::CancelShot()
{
    if (m_shotState != ShotState::Ready) m_cooldown = std::max(m_cooldown, 15);
    m_shotState = ShotState::Ready; m_shotFrames = 0; m_firePending = false;
}

void Enemy2::CheckRealtimePlayerHits(C_PlayerBase* player, const Math::Vector2& previousPlayerPosition)
{
    if (!GetAlive() || player == nullptr || !player->GetAFlg()) return;
    for (auto& projectile : m_projectiles) projectile.CheckPlayerMovement(player, previousPlayerPosition);
    m_poisonSwamp.CheckPlayerContact(player);
}

void Enemy2::FireNeedle()
{
    if (m_projectiles.size() >= 8) return;
    const auto muzzle = GetPos() + Math::Vector2(m_shotDirection * 40.0f, 24.0f);
    C_EnemyProjectile projectile;
    // 準備開始時の位置へ狙いを固定し、プレイヤーが回避できるようにする。
    if (projectile.Init(muzzle, m_aimPoint - muzzle, m_attack.projectileSpeed,
        static_cast<float>(GetAtk()), 120, m_attack.poisonSeconds))
        m_projectiles.push_back(std::move(projectile));
}

void Enemy2::UpdateAnimation(const Math::Vector2& previousPos)
{
    if (m_poisonThrowFrames > 0) m_spriteFrame = 5;
    else if (m_poisonSwamp.IsBallFlying() && IsRetreating()) m_spriteFrame = 6;
    else if (m_shotState == ShotState::Windup)
        m_spriteFrame = m_shotFrames > m_attack.windupFrames / 2 ? 4 : 5;
    else if (m_shotState == ShotState::Release) m_spriteFrame = 6;
    else if (m_shotState == ShotState::Recovery) m_spriteFrame = 7;
    else if (IsRetreating() || std::abs(GetPos().x - previousPos.x) > 0.01f)
    {
        if (m_spriteFrame >= IdleStart) m_animationTicks = 0;
        m_spriteFrame = (m_animationTicks++ / 8) % 4;
    }
    else if (IsGrounded() && !IsHurt())
    {
        if (m_spriteFrame < IdleStart) m_animationTicks = 0;
        m_spriteFrame = IdleStart + m_animationTicks / IdleFrameTicks;
        m_animationTicks = (m_animationTicks + 1) % (IdleFrames * IdleFrameTicks);
    }
    else { m_spriteFrame = 0; m_animationTicks = 0; }
}

void Enemy2::Draw()
{
    if (!GetAlive())
    {
        DrawDeathAnimation(Math::Rectangle((m_spriteFrame % 4) * SpriteWidth,
            (m_spriteFrame / 4) * SpriteHeight, SpriteWidth, SpriteHeight),
            SpriteWidth, SpriteHeight, true, FootPadding);
        return;
    }
    m_poisonSwamp.Draw(m_pCamera != nullptr ? m_pCamera->GetPos() : Math::Vector2(0.0f, 0.0f),
        m_pCamera != nullptr ? m_pCamera->GetZoomSize() : 1.0f);
    m_needleTrail.Draw(m_pCamera != nullptr ? m_pCamera->GetPos() : Math::Vector2(0.0f, 0.0f),
        m_pCamera != nullptr ? m_pCamera->GetZoomSize() : 1.0f);
    m_dust.Draw(m_pCamera != nullptr ? m_pCamera->GetPos() : Math::Vector2(0,0),
        m_pCamera != nullptr ? m_pCamera->GetZoomSize() : 1.0f);
    const Math::Rectangle source((m_spriteFrame % 4) * SpriteWidth,
        (m_spriteFrame / 4) * SpriteHeight, SpriteWidth, SpriteHeight);
    DrawSpriteFrame(source, SpriteWidth, SpriteHeight, true, FootPadding);
    for (const auto& projectile : m_projectiles) projectile.Draw(m_pCamera, &m_needleTexture);
    //DrawHitBox();
}

void Enemy2::Release()
{
    m_dust.Reset(); m_needleTrail.Reset(); m_backstepLandingPending = false;
    m_retreat.ResetEncounter(); m_poisonSwamp.Reset(); m_poisonThrowFrames = 0; CancelShot(); m_cooldown = 0;
    m_projectiles.clear(); m_needleTexture.Release(); m_player = nullptr; m_map = nullptr;
    m_spriteFrame = 0; m_animationTicks = 0; m_testHitWasDown = false;
    EnemyBase::Release();
}
