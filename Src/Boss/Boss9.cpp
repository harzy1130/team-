#include "Boss9.h"
#include "Boss/BossManager.h"
#include "Map/Map.h"
#include"Particle/ParticleManager.h"

namespace
{
    constexpr float TwinScale = 1.5f;
    constexpr float TwinCenter = 200.0f;
    const Math::Color KnightColor(1.0f, 0.84f, 0.18f, 1);
    const Math::Color MageColor(0.32f, 0.77f, 1.0f, 1);
    const Math::Color White(1, 1, 1, 1);
    constexpr int HalfHeight = 72;
    constexpr float SpawnX = 1500.0f;
    constexpr float KnightRange = CHIP_SIZE * 2.0f;
    constexpr float MageRetreatRange = CHIP_SIZE * 4.0f;
    constexpr float MageRange = CHIP_SIZE * 6.0f;

    // 合体技の時間はワールドの更新回数。予告48、詠唱90、振り下ろし18、硬直120。
    constexpr int ComboBind = 48;
    constexpr int ComboSwing = ComboBind + 90;
    constexpr int ComboHit = ComboSwing + 12;
    constexpr int ComboRecover = ComboSwing + 18;
    constexpr int ComboEnd = ComboRecover + 120;
    constexpr int ComboCooldown = 600;
    constexpr float SealRadius = 88.0f;
    // 足元の描画だけを下げる。拘束と斬撃の判定位置は変えない。
    constexpr float SealGroundOffset = 12.0f;
    constexpr float ImpactDustOffset = 18.0f;

    // 各コマの体の中心 X と足元 Y（画像左上基準）。
    struct Anchor { int x, y; };
    // 踏み出す足と次の着地を合わせるため、各段の最後のコマを入れ替える。
    constexpr int KnightWalkOrder[] = { 0, 1, 2, 7, 4, 5, 6, 3 };
    constexpr Anchor KnightFeet[] = {
        { 244,411 },{ 244,411 },{ 245,411 },{ 245,411 },
        { 244,413 },{ 244,413 },{ 245,412 },{ 244,413 }
    };
    constexpr Anchor MageFloatAnchors[] = {
        { 252,506 },{ 220,506 },{ 220,506 },{ 252,506 },{ 220,506 },{ 220,506 }
    };

    bool InMap(C_Map& map, const std::pair<int, int>& tile)
    {
        return tile.first >= 0 && tile.first < map.GetWidth() && tile.second >= 0 && tile.second < map.GetHeight();
    }
}

void C_Boss9::Init(C_Hit* hit, C_Camera* camera, C_PlayerBase* player, C_UIManager* ui, Math::Vector2 a_spawnPos)
{
    CancelCombo();
    C_BossBase::Init(hit, camera, player, ui, a_spawnPos);
    m_comboCooldown = 180;
    m_comboTestKeyDown = false;
    const bool knight = m_role == Role::Knight;
    m_mainBoss = knight;
    m_impactDust.Reset();
    m_swapTimer = m_swapCooldown = 0;
    m_atk = knight ? 18 : 12;
    m_attackFrame = -1;
    m_cooldown = m_boltLife = m_boltBurst = 0;
    m_maxHp = m_hp = 1000;
    m_gaugeY = 280.0f;
    m_gauge.Update(*this, true);
    m_invincibleFrames = 0;
    m_pos.x = SpawnX + (knight ? 0.0f : CHIP_SIZE * 4.0f);
    m_moveSpeed = knight ? 2.5f : 2.0f;
    m_lr = -1;
    m_scale = { 1.0f, 1.0f };
    m_gap = { 0.0f, -static_cast<float>(HalfHeight) };
    m_walking = false;
    m_bHitRect = {};
    const int halfWidth = knight ? 32 : 22;
    SetRect(halfWidth, HalfHeight);
    m_hitRange = 84.0f;
    m_obbObjects.clear();
    NewObbObjects({ 0, 0 }, halfWidth, HalfHeight);

    const auto path = BOSS_TEX_PATH + (knight ? "Gemini/Knight_" : "Gemini/Mage_");
    if (!m_attackTexture.Load(path + "Attack.png") ||
        !m_texture.Load(path + (knight ? "Idle.png" : "Float.png")) ||
        (knight && !m_walkTexture.Load(path + "Walk.png")))
    {
        OutputDebugStringA("Boss9: Gemini sprite load failed.\n");
        m_bAlive = false;
        return;
    }
    // ゲージは剣士、共有の魔法陣と魔法演出は魔法使いが持つ。
    if (knight) {
        C_EnemyDustParticles::PreloadTexture();
        if (!m_gaugeIcons.Load(BOSS_TEX_PATH + "Gemini/GaugeIcons.png", false, false, true))
            OutputDebugStringA("Boss9: gauge icons unavailable.\n");
    }
    else {
        if (!m_swapCircle.Load(BOSS_TEX_PATH + "Gemini/SwapCircle_Mid.png", false, false, true))
            OutputDebugStringA("Boss9: swap circle unavailable.\n");
        if (!m_boltTexture.Load(path + "Bolt.png", false, false, true))
            OutputDebugStringA("Boss9: bolt texture unavailable.\n");
        m_comboChain.Load(path + "Chain.png", false, false, true);
        m_comboStar.Load("Src/Particle/Texture/star.png", false, false, true);
        m_breakHint.Load("Src/UI/Texture/HintUI/MouseLeft.png", false, false, true);
    }

    m_knightHandle = PARTICLE.PublishHandle();
    m_mageHandle = PARTICLE.PublishHandle();

    MatrixUpdate();
}

void C_Boss9::Update()
{
    if (!m_bAlive) return;
    if (m_invincibleFrames > 0) --m_invincibleFrames;
    
    C_BossBase::Update();

    const bool knight = m_role == Role::Knight;
    if (knight) {
        m_impactDust.Update();
        UpdateCombo();
    }
    else if (!m_partner || m_partner->m_comboFrame < 0) {
        // 剣士の硬直が解けるまで位置交換を待つ。
        UpdateSwap();
    }
    const bool inCombo = ComboFrame() >= 0;
    const bool busy = inCombo || SwapTimer() != 0;
    const float oldX = m_pos.x;
    if (!busy && m_attackFrame < 0) Move();
    else m_move.x = 0;
    Gravity();
    MapCollision();
    // 壁に当たっているときは歩行を止める。
    const bool moving = fabsf(m_pos.x - oldX) > 0.01f && m_bHitRect.bottom;
    if (knight && moving != m_walking) {
        m_animationCnt = 0;
        m_animationFrame = 0;
    }
    m_walking = moving;
    if (!knight) UpdateBolt();
    if (!busy) UpdateAttack();
    // 合体技の詠唱中も魔法使いの通常攻撃の待ち時間を進める。
    else if (!knight && inCombo && m_cooldown > 0) --m_cooldown;
    // 魔法使いは共通の浮遊アニメ、剣士は歩行時のみ8コマ。
    const bool walkingKnight = knight && moving;
    m_animationMaxFrame = knight ? (moving ? 8 : 4) : 6;
    m_animationWait = walkingKnight ? 12 : 15;
    Animation(moving ? 2.0f : 1.0f);
}

void C_Boss9::FaceX(float x)
{
    if (x != m_pos.x) m_lr = x > m_pos.x ? 1 : -1;
    m_scale.x = -m_size * m_lr; // 原画は左向き
}

void C_Boss9::Move()
{
    m_move.x = 0;
    if (!HasPlayer()) return;
    const float x = m_pPlayer->GetPos().x;
    FaceX(x);
    const float range = m_role == Role::Knight ? KnightRange : MageRange;
    const float distance = fabsf(x - m_pos.x);
    if (distance > range) {
        m_move.x = m_lr * m_moveSpeed;
        return;
    }

    // 魔法使いはプレイヤーを向いたまま後退し、4～6マスの間では待機する。
    if (m_role != Role::Mage || distance >= MageRetreatRange || !m_bHitRect.bottom) return;
    auto* map = GetMap();
    if (!map || map->GetHeight() <= 0) return;

    // 後ろ足の一歩先に床がなければ、足場の端で止まる。
    const float step = -m_lr * std::min(m_moveSpeed, MageRetreatRange - distance);
    const float footX = (step < 0 ? GetHitLeft() : GetHitRight()) + step;
    const auto tile = map->GetIndex(footX, GetHitBottom() - 1.0f);
    if (InMap(*map, tile) && map->GetCollisionFlg(tile.second, tile.first)) m_move.x = step;
}

namespace
{
    constexpr int StrikeFrame = 30;
    constexpr int AttackEnd = 54;
    constexpr float BoltRadius = 11.0f;
    constexpr int BoltLifeFrames = 100;
    constexpr int BoltBurstFrames = 16;

    // 飛行中の光輪を弾の奥と手前に分けて描く。時間はワールドの更新に合わせる。
    void DrawBoltOrbit(KdTexture& star, const Math::Matrix& world, int age, bool front)
    {
        if (!star.GetSRView()) return;
        auto& sprite = SHADER.m_spriteShader;
        constexpr float period = 28.0f;
        constexpr int segments = 16;
        const float phase = DirectX::XM_2PI * age / period;
        const auto plane = Math::Matrix::CreateRotationZ(0.55f) * world;
        D3D.SetBlendState(BlendMode::Add);
        for (int i = 0; i < 2; ++i) {
            for (int j = segments - 1; j >= 0; --j) {
                const float t = 1.0f - float(j) / segments;
                const float a = phase + i * DirectX::XM_PI - j * 0.105f;
                const float depth = sinf(a);
                if ((depth > 0) != front) continue;
                const float x = 19.0f * cosf(a), y = -8.0f * depth;
                const float size = (0.55f + 0.45f * t) * (1.0f + depth * 0.18f);
                const float light = t * (0.82f + depth * 0.18f);
                const Math::Color tint = i == 0 ? Math::Color(1.1f, 2.6f, 2.0f, light)
                    : Math::Color(2.2f, 1.2f, 2.1f, light);
                sprite.SetMatrix(Math::Matrix::CreateScale(size, size, 1.0f)
                    * Math::Matrix::CreateTranslation(x, y, 0.0f) * plane);
                const int side = j == 0 ? 21 : 13;
                sprite.DrawTex(&star, 0, 0, side, side, nullptr, &tint);
            }
        }
        D3D.SetBlendState(BlendMode::Alpha);
    }

    // 元画像の左上のコマから、外側の固定光輪を除いた星の部分だけを描く。
    void DrawBoltCore(KdTexture& texture, const Math::Matrix& world)
    {
        auto& sprite = SHADER.m_spriteShader;
        const float scale = BoltRadius / 130.0f;
        sprite.SetMatrix(Math::Matrix::CreateScale(scale, scale, 1.0f) * world);
        // 中心 (330, 314) からの各帯の半幅。上下対称に切り出す。
        constexpr int halfWidths[] = { 48, 70, 92, 105, 120, 130, 130, 130 };
        for (int row = 0; row < 16; ++row) {
            const int half = halfWidths[std::min(row, 15 - row)];
            const int top = 128 - row * 16;
            const Math::Rectangle src(330 - half, 314 - top, half * 2, 16);
            sprite.DrawTex(&texture, 0, top - 8, &src);
        }
    }

    // 武器の先までの経路と魔法弾の移動先を調べる。
    bool Blocked(C_Map* map, Math::Vector2 from, Math::Vector2 to)
    {
        if (!map || map->GetHeight() <= 0) return false;
        const auto delta = to - from;
        const int steps = 1 + static_cast<int>(delta.Length() / 6.0f);
        for (int i = 1; i <= steps; ++i) {
            const auto tile = map->GetIndex(from + delta * (static_cast<float>(i) / steps));
            if (!InMap(*map, tile) || map->GetCollisionFlg(tile.second, tile.first)) return true;
        }
        return false;
    }
    constexpr float SwapRange = CHIP_SIZE * 2.5f;
    constexpr int SwapWindup = 18;
    constexpr int SwapRecovery = 10;
    constexpr int SwapCooldown = 300;

    // 剣士は魔法使いより幅が広い。入れ替え先の壁と足場を確認する。
    bool CanStandAt(C_Map& map, const RECT& rect, const Math::Vector2& pos)
    {
        const auto upper = map.GetIndex(pos.x + rect.left + 0.1f, pos.y + rect.top - 0.1f);
        const auto lower = map.GetIndex(pos.x + rect.right - 0.1f, pos.y + rect.bottom + 0.1f);
        const auto floor = map.GetIndex(pos.x, pos.y + rect.bottom - 1.0f);
        if (!InMap(map, upper) || !InMap(map, lower) || !InMap(map, floor)) return false;
        for (int y = upper.second; y <= lower.second; ++y)
            for (int x = upper.first; x <= lower.first; ++x)
                if (map.GetCollisionFlg(y, x)) return false;
        return map.GetCollisionFlg(floor.second, floor.first);
    }
}

// 剣士が時計を進め、魔法使いは同じフレームを参照する。
int C_Boss9::ComboFrame() const
{
    if (m_role == Role::Knight) return m_comboFrame;
    // 振り下ろしの演出が終わったら、魔法使いは通常行動に戻る。
    return m_partner && m_partner->m_comboFrame < ComboRecover ? m_partner->m_comboFrame : -1;
}

void C_Boss9::CancelCombo()
{
    if (m_comboFrame < 0) return;
    if (m_pUIManager && m_comboFrame < ComboBind) m_pUIManager->RemoveAoE(reinterpret_cast<int>(this));
    if (m_pPlayer && m_pPlayer->GetBindOwner() == this) m_pPlayer->ReleaseBind();
    m_comboFrame = -1;
    m_comboCooldown = ComboCooldown;
}

// F6は押した瞬間だけ有効。GUI操作中や非アクティブ時には発動しない。
bool C_Boss9::ComboTestPressed()
{
    const bool down = (GetAsyncKeyState(VK_F6) & 0x8000) != 0;
    const bool pressed = down && !m_comboTestKeyDown;
    m_comboTestKeyDown = down;
    if (!pressed || (ImGui::GetCurrentContext() && ImGui::GetIO().WantCaptureKeyboard)) return false;
    const HWND window = GetActiveWindow();
    return window && GetForegroundWindow() == window;
}

bool C_Boss9::CanStartCombo(const Math::Vector2& player) const
{
    if (m_comboCooldown || SwapTimer() || !BothGrounded()) return false;
    if (m_pPlayer->GetBindOwner() || m_pPlayer->IsDashing()) return false;
    if (fabsf(m_pPlayer->GetHitBottom() - GetHitBottom()) > 12.0f) return false;
    if (fabsf(player.x - m_pos.x) > KnightRange + CHIP_SIZE) return false;
    if ((player - m_partner->m_pos).Length() > MageRange + CHIP_SIZE * 3) return false;
    return !Blocked(GetMap(), m_pos, player) && !Blocked(GetMap(), m_partner->m_pos, player);
}

void C_Boss9::UpdateCombo()
{
    const bool forceCast = ComboTestPressed() && PartnerAlive();
    if (!HasPlayer() || !m_pPlayer->GetCanInputFlg() || (!PartnerAlive() && m_comboFrame < ComboRecover))
        return CancelCombo();

    const auto player = m_pPlayer->GetPos();
    if (forceCast) {
        CancelCombo();
        m_partner->m_swapTimer = 0;
        m_comboCooldown = 0;
    }
    if (m_comboFrame < 0) {
        if (m_comboCooldown > 0) --m_comboCooldown;
        if (!forceCast && !CanStartCombo(player)) return;
        // 通常攻撃だけを中断し、発射済みの弾は残す。
        m_attackFrame = m_partner->m_attackFrame = -1;
        m_comboPoint.y = m_pPlayer->GetHitBottom();
    }
    ++m_comboFrame; // 待機中は -1 なので、開始時は 0 になる。
    if (m_comboFrame <= ComboBind) {
        m_comboPoint.x = player.x;
        m_partner->FaceX(player.x);
        // 同じIDの予告を更新。位置はワールド座標、サイズだけズームを反映。
        if (m_pUIManager && m_comboFrame < ComboBind)
            m_pUIManager->CreateAoE(reinterpret_cast<int>(this), m_comboPoint,
                { SealRadius * 2.0f * Zoom(), 32.0f * Zoom() }, AoEType::Circle);
    }
    // 溜め中はプレイヤーを追い、振り下ろし時に確定した着地点へ向く。
    if (m_comboFrame < ComboSwing) FaceX(player.x);
    else if (m_comboFrame == ComboSwing) FaceX(m_comboPoint.x);

    if (m_comboFrame == ComboBind) {
        if (m_pUIManager) m_pUIManager->RemoveAoE(reinterpret_cast<int>(this));
        if (fabsf(m_pPlayer->GetHitBottom() - m_comboPoint.y) <= 16.0f
            && !Blocked(GetMap(), m_partner->m_pos, player))
            m_pPlayer->Bind(this);
    }
    else if (m_comboFrame == ComboHit) {
        // 命中の有無にかかわらず、斬撃の着地点で一度だけ砂煙を上げる。
        for (int side : {-1, 0, 1})
            m_impactDust.EmitLanding(m_comboPoint + Math::Vector2(side * SealRadius * 0.5f, -ImpactDustOffset));
        if (m_pPlayer->GetBindOwner() == this) m_pPlayer->ReleaseBind();
        if (fabsf(player.x - m_comboPoint.x) <= SealRadius
            && m_pPlayer->GetHitBottom() <= m_comboPoint.y + 112.0f
            && m_pPlayer->GetHitTop() > m_comboPoint.y && !Blocked(GetMap(), m_pos, player))
            m_pPlayer->TakeDamage(m_atk * 2.0f, this, 30, { static_cast<float>(m_lr), 0.4f }, 14);
    }
    else if (m_comboFrame >= ComboEnd) CancelCombo();
}

// 魔法使いが一度だけ描画する。魔法陣は予告地点、鎖は拘束中のプレイヤーに追従。
void C_Boss9::DrawCombo(int frame)
{
    if (!m_pPlayer || !m_partner) return;
    const auto point = m_partner->m_comboPoint;
    const float zoom = Zoom();
    const auto camera = CameraPos();
    auto px = [zoom](float n) { return static_cast<int>(roundf(n * zoom)); };
    auto x = [&](float n) { return px(n - camera.x); };
    auto y = [&](float n) { return px(n - camera.y); };
    auto& sprite = SHADER.m_spriteShader;
    sprite.SetMatrix(Math::Matrix::Identity);
    const Math::Color ice(0.45f, 0.96f, 1.0f, 1);
    const Math::Color gold(1.0f, 0.84f, 0.25f, 1);
    const bool warning = frame < ComboBind;
    const float pulse = 0.8f + 0.2f * cosf(frame * 0.28f);
    auto sparkle = [&](int sx, int sy, float size, const Math::Color& tint) {
        if (!m_comboStar.GetSRView()) return;
        const int side = std::max(1, px(size));
        sprite.DrawTex(&m_comboStar, sx, sy, side, side, nullptr, &tint);
        };
    const bool bound = m_pPlayer->GetBindOwner() == m_partner;
    const auto focus = bound ? m_pPlayer->GetPos() : point;
    const auto staff = m_pos + (warning ? Math::Vector2(40.f * m_lr, 73.f) : Math::Vector2(86.f * m_lr, 26.f));
    // 星の暗い縁が武器や鎖に重ならないように加算合成する。
    const Math::Color starBlue(1.2f, 2.5f, 2.0f, 1);
    const Math::Color starGold(4.0f, 2.35f, 0.26f, 1);
    if (frame < ComboHit) {
        D3D.SetBlendState(BlendMode::Add);
        for (int i = 0; i < 14; ++i) {
            const float u = (i + (frame % 8) / 8.0f) / 14.0f;
            auto star = staff + (focus - staff) * u;
            star.y += 16 * sinf(u * DirectX::XM_PI);
            sparkle(x(star.x), y(star.y), i % 3 == 0 ? 24.0f : 13.0f, starBlue);
        }
        D3D.SetBlendState(BlendMode::Alpha);
    }
    // 拘束前の地面表示はUIManagerの予告円のみ。
    if (warning) return;

    const auto ground = point - Math::Vector2(0.0f, SealGroundOffset);
    if (m_swapCircle.GetSRView()) {
        const Math::Color tint(1, 1, 1, pulse);
        sprite.DrawTex(&m_swapCircle, x(ground.x), y(ground.y), px(SealRadius * 2.2f), px(60), nullptr, &tint);
    }
    // 地面の両端が判定範囲。斬撃の残り時間を中央へ縮む線で示す。
    const int width = px(SealRadius);
    const float remaining = std::max(0.0f, float(ComboHit - frame) / (ComboHit - ComboBind));
    sprite.DrawBox(x(ground.x), y(ground.y + 2), width, px(2), &MageColor);
    sprite.DrawBox(x(ground.x), y(ground.y + 2), px(SealRadius * remaining), px(3), &gold);
    for (int sign : {-1, 1})
        sprite.DrawBox(x(ground.x) + sign * width, y(ground.y + 9), px(2), px(9), &gold);

    if (frame >= ComboHit) {
        const int age = frame - ComboHit;
        for (int i = -4; i <= 4; ++i) {
            const float top = (i % 2 == 0 ? 104.0f : 63.0f) - age * 7.0f;
            sprite.DrawTriangle(x(ground.x + i * 15 - 12), y(ground.y),
                x(ground.x + i * 15 + 12), y(ground.y),
                x(ground.x + i * 23), y(ground.y + top), i % 2 == 0 ? &gold : &White, true);
        }
        return;
    }

    D3D.SetBlendState(BlendMode::Add);
    const auto sword = m_partner->m_pos + Math::Vector2(-64.f * m_partner->m_lr, 73.f);
    for (int i = 0; i < 8; ++i) {
        const float a = frame * 0.11f + i * DirectX::XM_PIDIV4;
        const float radius = 12 + 44 * remaining;
        const auto star = sword + Math::Vector2(cosf(a), sinf(a)) * radius;
        sparkle(x(star.x), y(star.y), 34.0f, starGold);
    }
    // 光輪は画像を使わず、濃さの違う同心円と回転する星で表現。
    const auto center = point + Math::Vector2(0, 55);
    const int cx = x(center.x), cy = y(center.y);
    const float radius = 64 + remaining * 24 + pulse * 3;
    const Math::Color halo(0.1f, 0.8f, 1.0f, 0.09f * pulse);
    sprite.DrawCircle(cx, cy, px(radius), &halo, true);
    for (int i = -4; i <= 4; ++i) {
        const Math::Color glow(0.17f, 0.86f, 1.0f, pulse * (0.36f - fabsf(float(i)) * 0.07f));
        sprite.DrawCircle(cx, cy, px(radius) + i, &glow, false);
    }
    for (int i = 0; i < 6; ++i) {
        const float a = frame * 0.035f + i * DirectX::XM_PI / 3;
        const int sx = cx + px(radius * cosf(a)), sy = cy + px(radius * sinf(a));
        sparkle(sx, sy, 34.0f * pulse, starBlue);
    }
    D3D.SetBlendState(BlendMode::Alpha);
    if (!bound) return;

    // 通常攻撃一回につき鎖が一本切れる。
    const int hits = m_pPlayer->GetBindHits();
    for (int i = hits; i < 2; ++i) {
        const int sign = i == 0 ? -1 : 1;
        const auto from = ground + Math::Vector2(sign * 74.0f, 4.0f);
        const auto to = focus + Math::Vector2(-sign * 22.0f, 28.0f);
        const Math::Vector2 dir = to - from;
        const Math::Vector2 mid = (from + to) * 0.5f;
        if (m_comboChain.GetSRView()) {
            const auto transform = Math::Matrix::CreateRotationZ(atan2f(dir.y, dir.x))
                * Math::Matrix::CreateTranslation(float(x(mid.x)), float(y(mid.y)), 0);
            sprite.SetMatrix(transform);
            const Math::Rectangle src(0, 224, 2172, 288);
            sprite.DrawTex(&m_comboChain, 0, 0, px(dir.Length()), px(16), &src, &White);
            sprite.SetMatrix(Math::Matrix::Identity);
        }
        else sprite.DrawLine(x(from.x), y(from.y), x(to.x), y(to.y), &ice);
        // 鎖の星は画像と分けて点滅させる。
        D3D.SetBlendState(BlendMode::Add);
        for (int j = 0; j < 3; ++j) {
            const auto star = from + dir * (0.12f + 0.36f * j);
            const float light = 0.5f + 0.5f * sinf(frame * 0.19f + j * 2 + i);
            sparkle(x(star.x), y(star.y), 14 + 20 * light, Math::Color(2, 2, 2, light));
        }
        D3D.SetBlendState(BlendMode::Alpha);
    }
    const Math::Rectangle mouse(278, 213, 626, 900);
    if (m_breakHint.GetSRView())
        for (int i = hits; i < 2; ++i)
            sprite.DrawTex(&m_breakHint, x(focus.x + (i - 0.5f) * 26), y(focus.y + 86),
                px(20), px(28), &mouse, &White);
}

bool C_Boss9::CanSwap()
{
    if (!HasPlayer() || !PartnerAlive() || !BothGrounded()) return false;
    auto* map = GetMap();
    if (!map || map->GetHeight() <= 0) return false;
    const auto player = m_pPlayer->GetPos();
    return (player - m_partner->m_pos).Length() >= (player - m_pos).Length() + CHIP_SIZE
        && !Blocked(map, m_pos, player)
        && CanStandAt(*map, m_partner->GetRect(), m_pos)
        && CanStandAt(*map, GetRect(), m_partner->m_pos);
}

// タイマーは魔法使いだけが進める。正は予告、負は入れ替え後の硬直。
void C_Boss9::UpdateSwap()
{
    if (m_swapCooldown > 0) --m_swapCooldown;
    if (m_swapTimer < 0)
    {
        PARTICLE.UpdateEmitterRequest(ParticleType::geminiSwap, m_knightHandle, false, { 0,0 });
        PARTICLE.UpdateEmitterRequest(ParticleType::geminiSwap, m_mageHandle, false, { 0,0 });
        ++m_swapTimer;
        return;
    }
    if (m_swapTimer == 0) {
        if (m_swapCooldown || !m_pPlayer || (m_pPlayer->GetPos() - m_pos).Length() > SwapRange || !CanSwap()) return;
        m_swapTimer = SwapWindup;

        PARTICLE.UpdateEmitterRequest(ParticleType::geminiSwap, m_knightHandle, true, { m_partner->m_pos.x,m_partner->m_pos.y + (HalfHeight / 2.0f) }, { 0,0 }, 0, 0, make_pair(0.6f, 0.6f), &Math::Color{ 0.9f,0.8f,0.0f,1.0f });
        PARTICLE.UpdateEmitterRequest(ParticleType::geminiSwap, m_mageHandle, true, { m_pos.x,m_pos.y + (HalfHeight / 2.0f) }, { 0,0 }, 0, 0, make_pair(0.6f, 0.6f), &Math::Color{ 0.0f,0.7f,1.0f,1.0f });

        PARTICLE.UpdateEmitterRequest(ParticleType::geminiSwap, m_knightHandle, false, { 0,0 });
        PARTICLE.UpdateEmitterRequest(ParticleType::geminiSwap, m_mageHandle, false, { 0,0 });

        // 詠唱中の攻撃は解除し、発射済みの弾はそのまま飛ばす。
        m_attackFrame = m_partner->m_attackFrame = -1;
        return;
    }
    if (--m_swapTimer != 0) return;
    if (!CanSwap())
    {
        PARTICLE.UpdateEmitterRequest(ParticleType::geminiSwap, m_knightHandle, false, { 0,0 });
        PARTICLE.UpdateEmitterRequest(ParticleType::geminiSwap, m_mageHandle, false, { 0,0 });
        m_swapCooldown = 30; return;
    }

    std::swap(m_pos, m_partner->m_pos);

    for (C_Boss9* twin : { this, m_partner }) {
        twin->m_move = { 0, 0 };
        twin->m_bHitRect = {};
        twin->m_bHitRect.bottom = true;
        twin->m_lr = -1; // 同じX座標なら従来どおり左向き
        twin->FaceX(m_pPlayer->GetPos().x);
        twin->MatrixUpdate();
    }
    m_swapTimer = -SwapRecovery;
    m_swapCooldown = SwapCooldown;
}

int C_Boss9::SwapTimer() const
{
    if (!PartnerAlive()) return 0;
    return m_role == Role::Mage ? m_swapTimer : m_partner->m_swapTimer;
}

void C_Boss9::DrawSwap(int timer)
{
    const auto* mage = m_role == Role::Mage ? this : m_partner;
    if (!mage || !mage->m_swapCircle.GetSRView()) return;

    // 地面を基準に横長に描画し、入れ替え後は広がりながら消える。
    constexpr float width = 212.0f;
    constexpr float height = 72.0f;
    constexpr float groundOffset = 8.0f;
    const float zoom = Zoom();
    const auto camera = CameraPos();
    const auto center = (Math::Vector2(m_pos.x, GetHitBottom() - groundOffset) - camera) * zoom;
    const float t = timer > 0 ? 1.0f - float(timer) / SwapWindup : 1.0f + float(timer) / SwapRecovery;
    const float scale = zoom * (timer > 0 ? 0.75f + 0.25f * t : 1.0f + 0.25f * t);
    const float alpha = timer > 0 ? std::min(1.0f, 0.45f + 1.2f * t) : 1.0f - t;
    const Math::Color tint(1, 1, 1, alpha);
    auto& sprite = SHADER.m_spriteShader;
    sprite.SetMatrix(Math::Matrix::Identity);
    sprite.DrawTex(&mage->m_swapCircle, static_cast<int>(roundf(center.x)), static_cast<int>(roundf(center.y)),
        static_cast<int>(roundf(width * scale)), static_cast<int>(roundf(height * scale)), nullptr, &tint);
}

void C_Boss9::UpdateAttack()
{
    if (!HasPlayer()) {
        m_attackFrame = -1;
        m_boltLife = 0;
        return;
    }
    const auto player = m_pPlayer->GetPos();
    const bool knight = m_role == Role::Knight;
    if (m_cooldown > 0) --m_cooldown;
    if (m_attackFrame < 0) {
        if (m_cooldown || !m_bHitRect.bottom || m_boltLife) return;
        const auto delta = player - m_pos;
        const bool inRange = knight
            ? fabsf(delta.x) <= KnightRange && fabsf(delta.y) <= 100.0f
            : fabsf(delta.x) <= MageRange && fabsf(delta.y) <= 240.0f && !m_walking;
        if (!inRange || Blocked(GetMap(), m_pos, player)) return;
        m_target = player;
        m_attackFrame = 0;
        return;
    }

    // 構えで狙いを固定。攻撃判定は一度だけ。
    ++m_attackFrame;
    if (m_attackFrame >= AttackEnd) {
        m_attackFrame = -1;
        m_cooldown = knight ? 48 : 84;
    }
    if (m_attackFrame != StrikeFrame) return;
    if (knight) {
        const float tip = m_pos.x + m_lr * 158.0f;
        const bool inReach = m_pPlayer->GetHitRight() >= std::min(m_pos.x, tip)
            && m_pPlayer->GetHitLeft() <= std::max(m_pos.x, tip);
        const bool inHeight = m_pPlayer->GetHitTop() >= GetHitBottom()
            && m_pPlayer->GetHitBottom() <= m_pos.y + 60.0f;
        if (inReach && inHeight && !Blocked(GetMap(), m_pos, player))
            m_pPlayer->TakeDamage(static_cast<float>(m_atk), this, 30, { static_cast<float>(m_lr), 0.25f }, 10);
        return;
    }

    // 杖先が壁を越えている場合は発射しない。
    m_boltPos = m_pos + Math::Vector2(86.0f * m_lr, 26.0f);
    if (Blocked(GetMap(), m_pos, m_boltPos)) return;
    m_boltVelocity = m_target - m_boltPos;
    if (m_boltVelocity.x * m_lr < 1.0f) m_boltVelocity.x = static_cast<float>(m_lr);
    m_boltVelocity.Normalize();
    m_boltVelocity *= 7.0f;
    m_boltLife = BoltLifeFrames;
}

void C_Boss9::UpdateBolt()
{
    if (m_boltBurst > 0) --m_boltBurst;
    if (!m_boltLife || !HasPlayer()) return;
    const auto next = m_boltPos + m_boltVelocity;
    if (Blocked(GetMap(), m_boltPos, next)) {
        m_boltLife = 0;
        return;
    }
    m_boltPos = next;
    --m_boltLife;
    const float x = std::max(m_pPlayer->GetHitLeft(), std::min(m_boltPos.x, m_pPlayer->GetHitRight()));
    const float y = std::max(m_pPlayer->GetHitBottom(), std::min(m_boltPos.y, m_pPlayer->GetHitTop()));
    if ((m_boltPos - Math::Vector2(x, y)).LengthSquared() <= BoltRadius * BoltRadius) {
        // 接触点で弾の判定を消し、以降は演出のみを再生する。
        m_boltLife = 0;
        m_boltPos = { x, y };
        m_boltBurst = BoltBurstFrames;
        m_pPlayer->TakeDamage(static_cast<float>(m_atk), this, 30, { m_boltVelocity.x / 7.0f, 0.15f }, 5);
    }
}

void C_Boss9::DrawBolt()
{
    auto& sprite = SHADER.m_spriteShader;
    sprite.SetMatrix(Math::Matrix::Identity);
    const float zoom = Zoom();
    const auto p = (m_boltPos - CameraPos()) * zoom;
    const int x = static_cast<int>(roundf(p.x)), y = static_cast<int>(roundf(p.y));
    if (!m_boltTexture.GetSRView()) {
        if (m_boltLife > 0) sprite.DrawCircle(x, y, static_cast<int>(BoltRadius * zoom), &MageColor, true);
        return;
    }

    if (m_boltLife > 0) {
        const int age = BoltLifeFrames - m_boltLife;
        const auto world = Math::Matrix::CreateScale(zoom, zoom, 1.0f)
            * Math::Matrix::CreateTranslation(p.x, p.y, 0.0f);
        DrawBoltOrbit(m_comboStar, world, age, false);
        DrawBoltCore(m_boltTexture, world);
        DrawBoltOrbit(m_comboStar, world, age, true);
        sprite.SetMatrix(Math::Matrix::Identity);
        return;
    }

    // 着弾時の爆発、衝撃波、破片。
    const Math::Rectangle frames[] = {
        { 641,14,592,592 },{ 14,629,600,600 },{ 638,630,596,596 }
    };
    auto draw = [&](int frame, float size, float alpha) {
        const int width = std::max(1, static_cast<int>(roundf(size * zoom)));
        const Math::Color color(1, 1, 1, alpha);
        sprite.DrawTex(&m_boltTexture, x, y, width, width, &frames[frame], &color);
        };
    const int age = BoltBurstFrames - m_boltBurst;
    if (age < 6) draw(0, 48.0f + age * 9.0f, 1.0f - age / 6.0f);
    if (age >= 2 && age < 11) draw(1, 26.0f + age * 7.0f, (11 - age) / 9.0f);
    if (age >= 5) draw(2, 50.0f + age * 5.0f, m_boltBurst / 11.0f);
}

int C_Boss9::AttackPose(int combo) const
{
    if (combo < 0) {
        if (m_attackFrame < 12) return 0;
        if (m_attackFrame < StrikeFrame) return 1;
        return m_attackFrame < 40 ? 2 : 3;
    }
    const bool knight = m_role == Role::Knight;
    if (combo < ComboBind) return knight ? 0 : 1;
    if (combo < ComboHit) return knight ? 1 : 2;
    return knight && combo < ComboRecover ? 2 : 3;
}

void C_Boss9::Draw()
{
    if (!m_bAlive) return;
    const bool knight = m_role == Role::Knight;
    const int combo = ComboFrame();
    const int swap = SwapTimer();
    if (m_impactDust.GetCount()) m_impactDust.Draw(CameraPos(), Zoom());
    if (m_boltLife || m_boltBurst) DrawBolt();
    if (swap) DrawSwap(swap);
    if (!knight && combo >= 0) DrawCombo(combo);
    if (m_invincibleFrames > 0 && (m_invincibleFrames / 4) % 2 == 0) return;

    // 全モーションで足元を基準に描画する。画像は左上、ピボットは左下が原点。
    auto draw = [&](KdTexture& tex, int frame, int columns, int w, int h, Anchor feet, int height) {
        const Math::Rectangle src(frame % columns * w, frame / columns * h, w, h);
        const Math::Vector2 pivot(float(feet.x) / w, 1.0f - float(feet.y) / h);
        auto& sprite = SHADER.m_spriteShader;
        sprite.SetMatrix(CalcDrawMatrix());
        sprite.DrawTex(&tex, 0, 0, height * w / h, height, &src, &White, pivot);
        sprite.SetMatrix(Math::Matrix::Identity);
        };
    if (combo >= 0 || m_attackFrame >= 0) {
        constexpr Anchor feet[] = { { 424,488 },{ 356,488 },{ 505,478 },{ 437,478 } };
        const int frame = AttackPose(combo);
        draw(m_attackTexture, frame, 2, 768, 512, knight ? feet[frame] : Anchor{ 373,506 }, knight ? 180 : 166);
    }
    else if (!knight) {
        draw(m_texture, m_animationFrame, 3, 512, 512, MageFloatAnchors[m_animationFrame], 166);
    }
    else if (m_walking) {
        const int frame = KnightWalkOrder[m_animationFrame];
        draw(m_walkTexture, frame, 4, 443, 443, KnightFeet[frame], 168);
    }
    else {
        draw(m_texture, m_animationFrame, 2, 627, 627, { 320,576 }, 169);
    }
}

void C_Boss9::OnDeath()
{
    CancelCombo();
    m_impactDust.Reset();
    if (m_partner && m_partner->m_comboFrame < ComboRecover) m_partner->CancelCombo();
    m_swapTimer = 0;
    if (m_partner) m_partner->m_swapTimer = 0;
    m_boltLife = m_boltBurst = 0;
    m_attackFrame = -1;
    // 片方を倒しただけではステージクリアにしない。
    if (PartnerAlive()) {
        m_mainBoss = false;
        m_partner->m_mainBoss = true;
    }
}

void C_Boss9::Release()
{
    CancelCombo();
    PARTICLE.UpdateEmitterRequest(ParticleType::geminiSwap, m_knightHandle, false, { 0,0 });
    PARTICLE.UpdateEmitterRequest(ParticleType::geminiSwap, m_mageHandle, false, { 0,0 });
    m_impactDust.Reset();
    m_partner = nullptr;
    for (auto* tex : { &m_swapCircle, &m_breakHint, &m_comboChain, &m_comboStar,
                      &m_boltTexture, &m_gaugeIcons, &m_attackTexture, &m_walkTexture })
        tex->Release();
    C_BossBase::Release();
}

void C_Boss9::Gauge::Update(C_BossBase& boss, bool reset)
{
    hp = boss.GetHp();
    if (reset || maxHp != boss.GetMaxHp()) m_hpBuf = static_cast<float>(hp);
    maxHp = boss.GetMaxHp();

    m_hpBuf -= (m_hpBuf - hp) * 0.1f;
    bufHpRatio = maxHp > 0 ? m_hpBuf / static_cast<float>(maxHp) : 0.0f;
    if (fabsf(m_hpBuf - hp) < 1.0f) m_hpBuf = static_cast<float>(hp);
}

// メインが交代しても、退場まで剣士側で一組のゲージを管理する。
C_Boss9* C_Boss9::FindGaugeOwner(C_BossManager& manager)
{
    C_BossBase* selected = nullptr;
    for (int i = 0; i < manager.GetBossCount(); ++i) {
        auto* boss = manager.GetBoss(i);
        if (!boss) continue;
        if (!selected || (!selected->GetAlive() && boss->GetAlive())) selected = boss;
        if (boss->GetAlive() && boss->IsMainBoss()) { selected = boss; break; }
    }
    auto* twin = dynamic_cast<C_Boss9*>(selected);
    if (!twin || !twin->m_partner) return nullptr;
    return twin->m_role == Role::Knight ? twin : twin->m_partner;
}

void C_Boss9::UpdateTwinGauges()
{
    if (!m_partner) return;
    m_gauge.Update(*this, false);
    m_partner->m_gauge.Update(*m_partner, false);
    if (m_bAlive || m_partner->m_bAlive) m_gaugeY = 280.0f;
    else if (m_gauge.m_hpBuf <= 0 && m_partner->m_gauge.m_hpBuf <= 0)
        m_gaugeY += (TOP_EDGE + 48.0f - m_gaugeY) * 0.05f;
}

void C_Boss9::DrawTwinGauges(C_BossUI& ui) const
{
    if (!m_partner || m_gaugeY > TOP_EDGE + 18) return;
    const auto& left = m_gauge;
    const auto& right = m_partner->m_gauge;
    DrawGauge(ui, left, -TwinCenter, false, KnightColor);
    DrawGauge(ui, right, TwinCenter, true, MageColor);

    // 色だけに頼らず、武器でも持ち主を区別する。
    auto& sprite = SHADER.m_spriteShader;
    sprite.SetMatrix(Math::Matrix::Identity);
    const Math::Color inactive(0.37f, 0.38f, 0.46f, 1);
    const auto& sword = left.hp ? KnightColor : inactive;
    const auto& staff = right.hp ? MageColor : inactive;
    const int y = static_cast<int>(roundf(m_gaugeY));
    if (!m_gaugeIcons.GetSRView()) return;
    constexpr int x = 412;
    const Math::Rectangle swordSrc(135, 90, 440, 1100);
    const Math::Rectangle staffSrc(665, 90, 440, 1100);
    sprite.DrawTex(&m_gaugeIcons, -x, y, 20, 48, &swordSrc, &sword);
    sprite.DrawTex(&m_gaugeIcons, x, y, 20, 48, &staffSrc, &staff);
}

void C_Boss9::DrawGauge(C_BossUI& ui, const Gauge& gauge, float center, bool mirror, const Math::Color& color) const
{
    if (gauge.maxHp <= 0) return;
    const float width = ui.m_bossHpGaugeTex.GetInfo().Width * TwinScale;
    const float sign = mirror ? -1.0f : 1.0f;
    const float start = center - sign * width * 0.5f;
    const float y = roundf(m_gaugeY);

    // 左右の背景と枠には通常ボスの素材を使う。
    auto strip = [&](KdTexture& body, KdTexture& rim, float flip) {
        const float end = (width + rim.GetInfo().Width) * 0.5f;
        DrawTexFromTex(&body, { center, y }, { TwinScale, 1 });
        DrawTexFromTex(&rim, { center - end, y }, { -flip, 1 });
        DrawTexFromTex(&rim, { center + end, y }, { flip, 1 });
        };
    strip(ui.m_bossHpBaseBodyTex, ui.m_bossHpBaseRimTex, 1);
    auto fill = [&](float ratio, const Math::Color& tint) {
        if (ratio <= 0) return;
        ratio = std::min(1.0f, ratio);
        const float length = width * ratio;
        DrawTexFromTex(&ui.m_bossHpGaugeTex, { start + sign * length * 0.5f, y }, { sign * TwinScale * ratio, 1 }, 0, tint);
        DrawTexFromTex(&ui.m_bossHpHeadTex, { start + sign * (length + ui.m_bossHpHeadTex.GetInfo().Width * 0.5f), y }, { sign, 1 }, 0, tint);
        DrawTexFromTex(&ui.m_bossHpTailTex, { start - sign * ui.m_bossHpTailTex.GetInfo().Width * 0.5f, y }, { sign, 1 }, 0, tint);
        };
    if (gauge.m_hpBuf > gauge.hp)
        fill(gauge.bufHpRatio, { color.R() * 0.5f, color.G() * 0.5f, color.B() * 0.5f, 1 });
    fill(static_cast<float>(gauge.hp) / gauge.maxHp, color);

    auto& sprite = SHADER.m_spriteShader;
    sprite.SetMatrix(Math::Matrix::Identity);
    const Math::Color tick(0, 0, 0, 0.4f);
    for (int i = 0; i <= gauge.maxHp; i += 20) {
        const int x = static_cast<int>(roundf(start + sign * width * i / gauge.maxHp));
        const bool major = i % 100 == 0;
        sprite.DrawBox(x, static_cast<int>(y) + (major ? 0 : 4), i && i % 500 == 0 ? 2 : 1, major ? 12 : 8, &tick);
    }
    strip(ui.m_bossHpFrameBodyTex, ui.m_bossHpFrameRimTex, -1);
}
