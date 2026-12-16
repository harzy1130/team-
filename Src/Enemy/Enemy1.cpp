#include "Pch.h"
#include "Enemy1.h"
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
    constexpr int IdleFrameTicks = 12;
    constexpr int AtlasHeight = SpriteHeight * ((IdleStart + IdleFrames) / 4);
    constexpr float WalkFrameDistance = 12.0f;
    constexpr int WalkMinFrameTicks = 5; // 速い追跡でも最低5更新は各ポーズを見せる。
    constexpr int NormalWindupFrames = 12;
    constexpr int NormalStrikeFrames = 4;
    constexpr int NormalRecoveryFrames = 14;
    constexpr int NormalCooldownFrames = 30;
    constexpr float NormalReach = 12.0f;
    // 距離は両者の当たり判定の端から測り、後退時間に上限を設ける。
    constexpr float RetreatGap = 96.0f;
    constexpr float RetreatSpeed = 3.5f;
    constexpr int RetreatMaxFrames = 36;

    // 歩行の3コマ目は四肢が接地している。足を固定し、胸と頭、尾びれを別々に動かす。
    void BuildIdleFrames(std::vector<unsigned char>& pixels)
    {
        struct Pose { int head, chest, fin; };
        constexpr Pose poses[IdleFrames] = {
            {0,0,0}, {1,0,-1}, {2,1,-2}, {3,2,-1},
            {3,2,0}, {2,1,2}, {1,1,3}, {0,0,2}
        };
        constexpr int stride = SpriteWidth * 4;
        for (int i = 0; i < IdleFrames; ++i)
        {
            const auto& pose = poses[i];
            const int origin = (IdleStart + i) / 4 * SpriteHeight * stride + i % 4 * SpriteWidth;
            for (int y = 0; y < SpriteHeight; ++y)
                for (int x = 0; x < SpriteWidth; ++x)
                {
                    const float head = std::max(0.0f, std::min(1.0f, (46 - x) / 17.0f));
                    const float fin = std::max(0.0f, std::min(1.0f, (x - 64) / 18.0f));
                    const float chest = std::max(0.0f, std::min(1.0f, (68 - x) / 25.0f));
                    const float lift = pose.head * head + pose.chest * (1 - head) * chest + pose.fin * fin;
                    const float weight = std::max(0.0f, std::min(1.0f, (65 - y) / 12.0f));
                    const int sy = y + static_cast<int>(std::round(lift * weight));
                    if (sy < 0 || sy >= SpriteHeight) continue;
                    const int src = sy * stride + 2 * SpriteWidth + x;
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
    bool ReadSpriteFrames(const wchar_t* path, std::vector<SpritePixels>& frames)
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
            || image->width % 2 != 0 || image->height % 2 != 0) return false;
        const int width = static_cast<int>(image->width / 2);
        const int height = static_cast<int>(image->height / 2);
        for (int cell = 0; cell < 4; ++cell)
        {
            SpritePixels frame;
            frame.width = width; frame.height = height;
            frame.left = width; frame.top = height;
            const int originX = (cell % 2) * width;
            const int originY = (cell / 2) * height;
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
    bool BuildEnemy1Atlas(std::vector<unsigned char>& pixels)
    {
        std::vector<SpritePixels> frames;
        if (!ReadSpriteFrames(L"Src/Enemy/Texture/Enemy1_Walk.png", frames)
            || !ReadSpriteFrames(L"Src/Enemy/Texture/Enemy1_Dash.png", frames)) return false;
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
        if (!ReadSpriteFrames(L"Src/Enemy/Texture/Enemy1_Death.png", deathFrames)) return false;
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
    const std::vector<unsigned char>& CachedEnemy1Atlas()
    {
        static std::vector<unsigned char> cached;
        if (cached.empty())
        {
            std::vector<unsigned char> prepared;
            if (BuildEnemy1Atlas(prepared)) cached.swap(prepared);
        }
        return cached;
    }

    bool LoadEnemy1Atlas(KdTexture& texture)
    {
        const auto& pixels = CachedEnemy1Atlas();
        if (pixels.empty()) return false;
        D3D11_SUBRESOURCE_DATA data = {};
        data.pSysMem = pixels.data(); data.SysMemPitch = SpriteWidth * 4 * 4;
        return texture.Create(SpriteWidth * 4, AtlasHeight,
            DXGI_FORMAT_R8G8B8A8_UNORM, 1, &data);
    }
}

bool Enemy1::PreloadSprites()
{
    return !CachedEnemy1Atlas().empty() && C_EnemyDustParticles::PreloadTexture();
}


// 種類ごとの既定値を使う初期化。配置データを渡す場合は下のオーバーロードを使う。
bool Enemy1::Init(C_Hit* a_pHit, C_Camera* a_pCamera, C_Map* map)
{
    return Init(a_pHit, a_pCamera, map, SpawnSettings{});
}

bool Enemy1::Init(C_Hit* a_pHit, C_Camera* a_pCamera, C_Map* map, const SpawnSettings& spawn)
{
    if (!EnemyBase::Init(a_pHit, a_pCamera, spawn.x, spawn.y, 2.0f, "Texture/Chara.png", spawn.patrol))
    {

        OutputDebugStringA("Enemy1 initialization texture load failed: Texture/Chara.png\n");
        return false;
    }
    // 元画像やアトラスの大きさに関係なく、既存の 64x64 の当たり判定を保つ。
    SetRect(PTEX_RADIUS, PTEX_RADIUS);
    // チーム版の複合当たり判定にも、既存の 64x64 の本体を登録する。
    NewObbObjects({ 0.0f, 0.0f }, GetRect().right, GetRect().top, 0.0f);
    m_hitRange = std::sqrt(2.0f) * PTEX_RADIUS;
    ResetHitRect();
    if (!LoadEnemy1Atlas(GetSpriteTexture()) || !C_EnemyDustParticles::PreloadTexture())
    {
        OutputDebugStringA("Enemy1 animation atlas load failed.\n");
        Release();
        return false;
    }
    // 3行目の4コマを約0.8秒かけて一度再生してから、Manager が削除する。
    DeathAnimationSettings death;
    death.firstFrame = 8;
    death.framesPerFrame = 12;
    if (!UseSpriteAtlasForDeath(death)) { Release(); return false; }
    m_dust.Reset();
    m_walkDistance = 0.0f; m_walkFrame = 0; m_walkFrameTicks = 0;
    SetHp(100);
    SetAtk(10);
    SetMoveSpeed(2.0f);
    SetVision(320.0f, 60.0f, 560.0f);
    SetChaseSpeed(4.0f);
    SetVisionMap(map);
    m_map = map;
    m_wasActive = false;
    m_stage = -1;

    C_EnemySkill::DashSettings dash;
    dash.speed = 14.0f;
    dash.windupFrames = 24;
    dash.dashFrames = 20;
    dash.activationRange = 320.0f;
    dash.damageMultiplier = 1.0f;
    m_openingSkill.Init(dash);
    m_player = nullptr;
    m_damageTestEnabled = true;
    m_testHitWasDown = false;
    CalcMat();
    return true;
}

// ゲーム画面が選択されている間、H キーを押した瞬間に被ダメージをテストし、敵の共通更新を呼び出す。
void Enemy1::Update()
{
    const bool focused = GetActiveWindow() != nullptr
        && GetForegroundWindow() == GetActiveWindow();
    const bool hitDown = focused && (GetAsyncKeyState('H') & 0x8000) != 0;
    if (m_damageTestEnabled && hitDown && !m_testHitWasDown)
        TakeDamage(25, GetPos().x - 100.0f, true);
    m_testHitWasDown = hitDown;
    if (!GetAlive())
    {
        m_openingSkill.Cancel();
        CancelNormalAttack();
        ResetCombatSpacing();
        m_dust.Reset();
        m_player = nullptr;
        SetTarget(nullptr);
        EnemyBase::Update();
        return;
    }
    if (GetAlive() && m_normalCooldown > 0) --m_normalCooldown;
    if (!GetAlive() || IsHurt())
    {
        const bool interrupted = m_openingSkill.IsWindingUp() || m_openingSkill.IsDashing()
            || m_normalState != NormalState::Ready;
        m_openingSkill.Cancel();
        CancelNormalAttack();
        if (GetAlive() && interrupted) BeginRetreat();
    }
    if (GetAlive()) m_dust.Update(); else m_dust.Reset();
    const auto previousPos = GetPos();
    const bool wasGrounded = IsGrounded();
    EnemyBase::Update();
    // 蓄力・通常移動・空中では出さず、地面を実際に突進した足元だけに砂煙を残す。
    const float dashMove = GetPos().x - previousPos.x;
    if (GetAlive() && IsGrounded() && m_openingSkill.IsDashing() && std::abs(dashMove) > 0.01f)
    {
        const int direction = dashMove < 0.0f ? -1 : 1;
        m_dust.EmitDash({GetPos().x - direction * GetRect().right * 0.6f, GetHitBottom()}, direction);
    }

    if (!IsChasing() || m_player == nullptr || !m_player->GetAFlg())
    {
        m_openingSkill.ResetEncounter();
        CancelNormalAttack();
        ResetCombatSpacing();
    }
    else if (GetAlive() && !IsHurt())
    {
        if (m_openingSkill.IsDashing())
        {
            if (m_openingSkill.TryHit(*this, previousPos, *m_player))
                m_player->TakeDamage(GetAtk() * m_openingSkill.GetDamageMultiplier(), this);
            if (std::abs(GetPos().x - previousPos.x) + 0.01f < m_openingSkill.GetSpeed())
            {
                m_openingSkill.StopAtWall();
                BeginRetreat();
            }
        }
        // 一度の通常攻撃では一度だけ命中を調べる。離脱・跳躍・背後への回避が可能。
        if (m_normalHitPending && !m_normalAttackHit && m_pHit != nullptr
            && m_pHit->CheckAttackHit(*this, *m_player, NormalReach, m_normalDirection))
        {
            m_normalAttackHit = true;
            m_player->TakeDamage(static_cast<float>(GetAtk()), this);
        }
    }
    // 後退先が壁なら追跡へ戻さず、その場で次の攻撃を待つ。
    if (m_spacingState == SpacingState::Retreat && m_retreatFrames > 0
        && wasGrounded && IsGrounded()
        && std::abs(GetPos().x - previousPos.x) < 0.01f)
        m_spacingState = SpacingState::Wait;
    m_normalHitPending = false;
    UpdateAnimation(previousPos);
}


void Enemy1::CheckRealtimePlayerHits(C_PlayerBase* player, const Math::Vector2&)
{
    if (!GetAlive() || IsHurt() || !IsChasing() || player == nullptr || !player->GetAFlg()) return;
    if (m_openingSkill.IsDashing() && m_openingSkill.TryHit(*this, GetPos(), *player))
        player->TakeDamage(GetAtk() * m_openingSkill.GetDamageMultiplier(), this);
    if (m_normalState == NormalState::Strike && !m_normalAttackHit && m_pHit != nullptr
        && m_pHit->CheckAttackHit(*this, *player, NormalReach, m_normalDirection))
    {
        m_normalAttackHit = true;
        player->TakeDamage(static_cast<float>(GetAtk()), this);
    }
}

void Enemy1::Update(C_PlayerBase* target, bool active)
{
    if (!active)
    {
        m_wasActive = false;
        m_dust.Reset();
        ResetAwareness();
        m_openingSkill.ResetEncounter();
        CancelNormalAttack();
        ResetCombatSpacing();
        m_player = nullptr;
        return;
    }

    // 死亡中は初回の地面再配置や通常アニメーションを行わない。
    if (!GetAlive()) { Update(); return; }
    // 通常の入場・再入場・GUI からの直接ステージ切り替えに対応する。
    if (m_map != nullptr && (!m_wasActive || m_stage != m_map->GetStageNum()))
    {
        if (!PlaceOnMap(m_map))
            OutputDebugStringA("Enemy spawn failed: no ground below spawn column.\n");
        m_openingSkill.ResetEncounter();
        CancelNormalAttack();
        ResetCombatSpacing();
        m_dust.Reset();
        m_walkDistance = 0.0f; m_walkFrame = 0; m_walkFrameTicks = 0;
        m_stage = m_map->GetStageNum();
    }
    m_wasActive = true;
    m_player = target != nullptr && target->GetAFlg() ? target : nullptr;
    SetTarget(m_player);
    Update();
}
bool Enemy1::GetActionMove(float& horizontalMove)
{
    const bool openingWasActive = m_openingSkill.IsWindingUp() || m_openingSkill.IsDashing();
    // 開幕の突進は一度だけ行い、終了後は通常攻撃と同じ距離調整へ移る。
    if (m_openingSkill.Update(*this, m_player, IsChasing(), IsGrounded(), horizontalMove))
    {
        CancelNormalAttack();
        FaceDirection(m_openingSkill.GetDirection());
        return true;
    }
    if (m_player == nullptr || !m_player->GetAFlg() || !IsChasing())
    {
        CancelNormalAttack();
        ResetCombatSpacing();
        return false;
    }
    if (openingWasActive) BeginRetreat();
    if (m_normalState == NormalState::Ready)
    {
        if (UpdateSpacingMove(horizontalMove)) return true;
        // クールダウン中は基底の追跡移動へ戻さない。
        if (m_normalCooldown > 0)
        {
            horizontalMove = 0.0f;
            return true;
        }
        if (!IsGrounded() || !InNormalAttackRange()) return false;
        m_normalDirection = m_player->GetPos().x < GetPos().x ? -1 : 1;
        FaceDirection(m_normalDirection);
        m_normalState = NormalState::Windup;
        m_normalFrames = NormalWindupFrames;
    }
    horizontalMove = 0.0f;
    if (--m_normalFrames <= 0)
    {
        if (m_normalState == NormalState::Windup)
        {
            m_normalState = NormalState::Strike;
            m_normalFrames = NormalStrikeFrames;
            m_normalHitPending = true;
            m_normalAttackHit = false;
        }
        else if (m_normalState == NormalState::Strike)
        {
            m_normalState = NormalState::Recovery;
            m_normalFrames = NormalRecoveryFrames;
        }
        else
        {
            m_normalState = NormalState::Ready;
            BeginRetreat();
        }
    }
    return true;
}

void Enemy1::BeginRetreat()
{
    m_spacingState = SpacingState::Retreat;
    m_retreatFrames = 0;
    const float dx = m_player != nullptr ? m_player->GetPos().x - GetPos().x : 0.0f;
    m_retreatDirection = std::abs(dx) > 0.01f ? (dx > 0.0f ? -1 : 1) : -m_normalDirection;
    m_normalCooldown = std::max(m_normalCooldown, NormalCooldownFrames);
}

void Enemy1::ResetCombatSpacing()
{
    m_spacingState = SpacingState::Approach;
    m_retreatFrames = 0;
    m_retreatDirection = -1;
    m_normalCooldown = 0;
}

bool Enemy1::UpdateSpacingMove(float& horizontalMove)
{
    if (m_spacingState == SpacingState::Approach) return false;
    horizontalMove = 0.0f;
    const float dx = m_player->GetPos().x - GetPos().x;
    if (std::abs(dx) > 0.01f) FaceDirection(dx > 0.0f ? 1 : -1);
    if (m_spacingState == SpacingState::Retreat)
    {
        const float gap = std::max(m_player->GetHitLeft() - GetHitRight(),
            GetHitLeft() - m_player->GetHitRight());
        if (++m_retreatFrames > RetreatMaxFrames || gap >= RetreatGap)
            m_spacingState = SpacingState::Wait;
        else if (IsGrounded())
        {
            const float step = m_retreatDirection * std::min(RetreatSpeed, RetreatGap - gap);
            // 崖際や壁で距離を取れない場合も、後退を延々と繰り返さない。
            if (HasRetreatGround(step)) horizontalMove = step;
            else m_spacingState = SpacingState::Wait;
        }
        return true;
    }
    if (m_normalCooldown > 0) return true;
    m_spacingState = SpacingState::Approach;
    return false;
}

bool Enemy1::HasRetreatGround(float horizontalMove) const
{
    if (m_map == nullptr) return true;
    const float x = (horizontalMove < 0.0f ? GetHitLeft() : GetHitRight()) + horizontalMove;
    const float y = GetHitBottom() - 1.0f;
    const int col = static_cast<int>(std::floor((x - LEFT_EDGE + CHIP_RADIUS) / CHIP_SIZE));
    const int row = static_cast<int>(std::floor((TOP_EDGE - y + CHIP_RADIUS) / CHIP_SIZE));
    return col >= 0 && col < m_map->GetWidth() && row >= 0 && row < m_map->GetHeight()
        && m_map->GetCollisionFlg(row, col);
}

bool Enemy1::InNormalAttackRange() const
{
    return m_player != nullptr && m_player->GetAFlg() && m_pHit != nullptr
        && m_pHit->CheckAttackHit(*this, *m_player, NormalReach);
}

void Enemy1::CancelNormalAttack()
{
    if (m_normalState != NormalState::Ready)
        m_normalCooldown = std::max(m_normalCooldown, NormalCooldownFrames);
    m_normalState = NormalState::Ready;
    m_normalFrames = 0;
    m_normalHitPending = false;
    m_normalAttackHit = false;
}

void Enemy1::UpdateAnimation(const Math::Vector2& previousPos)
{
    const bool windup = m_openingSkill.IsWindingUp() || m_normalState == NormalState::Windup;
    const bool charge = m_openingSkill.IsDashing() || m_normalState == NormalState::Strike;
    const bool action = windup || charge || m_normalState == NormalState::Recovery;
    const float movedX = GetPos().x - previousPos.x;
    const bool walking = std::abs(movedX) > 0.01f && IsGrounded();
    if (action || !GetAlive() || IsHurt())
    {
        m_walkDistance = 0.0f; m_walkFrame = 0; m_walkFrameTicks = 0;
    }
    if (action != m_wasVisualAction || windup != m_wasVisualWindup) m_animationTicks = 0;
    if (m_wasVisualAction && !action) m_visualRecovery = 8;
    m_wasVisualAction = action;
    m_wasVisualWindup = windup;
    if (!GetAlive() || IsHurt())
    {
        m_spriteFrame = 0; m_animationTicks = 0; m_visualRecovery = 0;
    }
    else if (windup) m_spriteFrame = 4;
    else if (charge)
        m_spriteFrame = m_normalState == NormalState::Strike ? 6 : 5 + (m_animationTicks++ / 4) % 2;
    else if (m_normalState == NormalState::Recovery || (m_visualRecovery > 0 && !walking))
    {
        m_spriteFrame = 7;
        if (m_visualRecovery > 0) --m_visualRecovery;
    }
    else if (walking)
    {
        // 速度に合わせて足を動かし、後退中はコマの順序も逆にする。
        // 攻撃後の静止ポーズを移動中に残さず、滑って見える時間をなくす。
        m_visualRecovery = 0;
        m_walkDistance += std::abs(movedX);
        ++m_walkFrameTicks;
        if (m_walkDistance >= WalkFrameDistance && m_walkFrameTicks >= WalkMinFrameTicks)
        {
            const int frameDirection = movedX * GetDirection() < 0.0f ? -1 : 1;
            m_walkFrame = (m_walkFrame + frameDirection + 4) % 4;
            // 高速移動分を後から一気に再生せず、常に1コマずつ進める。
            m_walkDistance = std::fmod(m_walkDistance, WalkFrameDistance);
            m_walkFrameTicks = 0;
        }
        m_spriteFrame = m_walkFrame;
    }
    else
    {
        if (IsGrounded())
        {
            if (m_spriteFrame < IdleStart) m_animationTicks = 0;
            m_spriteFrame = IdleStart + m_animationTicks / IdleFrameTicks;
            m_animationTicks = (m_animationTicks + 1) % (IdleFrames * IdleFrameTicks);
        }
        else { m_spriteFrame = 0; m_animationTicks = 0; }
        m_walkDistance = 0.0f; m_walkFrame = 0; m_walkFrameTicks = 0;
    }
}

void Enemy1::Draw()
{
    if (!GetAlive())
    {
        DrawDeathAnimation(Math::Rectangle((m_spriteFrame % 4) * SpriteWidth,
            (m_spriteFrame / 4) * SpriteHeight, SpriteWidth, SpriteHeight),
            SpriteWidth, SpriteHeight, true, FootPadding);
        return;
    }
    m_dust.Draw(m_pCamera != nullptr ? m_pCamera->GetPos() : Math::Vector2(0,0),
        m_pCamera != nullptr ? m_pCamera->GetZoomSize() : 1.0f);
    const Math::Rectangle source((m_spriteFrame % 4) * SpriteWidth,
        (m_spriteFrame / 4) * SpriteHeight, SpriteWidth, SpriteHeight);
    DrawSpriteFrame(source, SpriteWidth, SpriteHeight, true, FootPadding);
}

void Enemy1::Release()
{
    m_dust.Reset();
    m_openingSkill.ResetEncounter();
    m_normalState = NormalState::Ready;
    m_normalFrames = 0; m_normalCooldown = 0; m_normalHitPending = false;
    ResetCombatSpacing();
    m_spriteFrame = 0; m_animationTicks = 0; m_visualRecovery = 0;
    m_wasVisualAction = false; m_wasVisualWindup = false;
    m_walkDistance = 0.0f; m_walkFrame = 0; m_walkFrameTicks = 0;
    m_player = nullptr; m_map = nullptr; m_wasActive = false; m_stage = -1;
    EnemyBase::Release();
}
