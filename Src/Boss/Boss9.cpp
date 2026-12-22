#include "Boss9.h"
#include "Boss/BossManager.h"
#include "Map/Map.h"

namespace
{
    constexpr float TwinScale = 1.5f;
    constexpr float TwinCenter = 200.0f;
    const Math::Color KnightColor(1.0f, 0.84f, 0.18f, 1);
    const Math::Color MageColor(0.32f, 0.77f, 1.0f, 1);
    constexpr int HalfHeight = 72;
    constexpr float SpawnX = 1500.0f;
    constexpr float KnightRange = CHIP_SIZE * 2.0f;
    constexpr float MageRetreatRange = CHIP_SIZE * 4.0f;
    constexpr float MageRange = CHIP_SIZE * 6.0f;

    // 各コマの体の中心 X と足元 Y（画像左上基準）。
    struct Anchor { int x, y; };
    constexpr Anchor KnightFeet[] = {
        {272,477}, {272,477}, {272,474}, {272,477}, {272,477}, {272,477}
    };
    constexpr Anchor MageFloatAnchors[] = {
        {252,506}, {220,506}, {220,506}, {252,506}, {220,506}, {220,506}
    };
}

void C_Boss9::Init(C_Hit* hit, C_Camera* camera, C_PlayerBase* player, C_UIManager* ui)
{
    C_BossBase::Init(hit, camera, player, ui);
    const bool knight = m_role == Role::Knight;
    m_mainBoss = knight;
    m_maxHp = m_hp = 1000;
    m_gaugeY = 280.0f;
    m_gauge.Update(*this, true);
    m_invincibleFrames = 0;
    m_pos.x = SpawnX + (knight ? 0.0f : CHIP_SIZE * 4.0f);
    m_moveSpeed = knight ? 2.5f : 2.0f;
    m_lr = -1;
    m_scale = {1.0f, 1.0f};
    m_gap = {0.0f, -static_cast<float>(HalfHeight)};
    m_walking = false;
    m_bHitRect = {};
    const int halfWidth = knight ? 32 : 22;
    SetRect(halfWidth, HalfHeight);
    m_hitRange = 84.0f;
    m_obbObjects.clear();
    NewObbObjects({0, 0}, halfWidth, HalfHeight);

    const auto path = BOSS_TEX_PATH + (knight ? "Gemini/Knight_" : "Gemini/Mage_");
    if (!m_texture.Load(path + (knight ? "Idle.png" : "Float.png")) ||
        (knight && !m_walkTexture.Load(path + "Walk.png")))
    {
        OutputDebugStringA("Boss9: Gemini sprite load failed.\n");
        m_bAlive = false;
        return;
    }
    // ゲージを描画する剣士だけがアイコンを読み込む。
    if (knight && !m_gaugeIcons.Load(BOSS_TEX_PATH + "Gemini/GaugeIcons.png", false, false, true))
        OutputDebugStringA("Boss9: gauge icons unavailable.\n");
    MatrixUpdate();
}

void C_Boss9::Update()
{
    if (!m_bAlive) return;
    if (m_invincibleFrames > 0) --m_invincibleFrames;
    const float oldX = m_pos.x;
    Move();
    Gravity();
    MapCollision();
    // 壁に当たっているときは歩行を止める。
    const bool moving = fabsf(m_pos.x - oldX) > 0.01f && m_bHitRect.bottom;
    // 魔法使いは待機と移動で同じ浮遊アニメを使い、再生速度だけを変える。
    if (m_role == Role::Knight && moving != m_walking)
    {
        m_animationCnt = 0;
        m_animationFrame = 0;
    }
    m_walking = moving;
    m_animationMaxFrame = (m_role == Role::Mage || m_walking) ? 6 : 4;
    m_animationWait = 15;
    // 浮遊中は後退時も同じ順で再生する。
    Animation(m_walking ? 2.0f : 1.0f);
}

void C_Boss9::Move()
{
    m_move.x = 0;
    if (!m_pPlayer || !m_pPlayer->GetAFlg()) return;
    const float dx = m_pPlayer->GetPos().x - m_pos.x;
    if (dx != 0) m_lr = dx > 0 ? 1 : -1;
    m_scale.x = -m_size * m_lr; // 原画は左向き
    const float range = m_role == Role::Knight ? KnightRange : MageRange;
    const float distance = fabsf(dx);
    if (distance > range)
    {
        m_move.x = m_lr * m_moveSpeed;
        return;
    }

    // 魔法使いはプレイヤーを向いたまま後退し、4～6マスの間では待機する。
    if (m_role != Role::Mage || distance >= MageRetreatRange || !m_bHitRect.bottom) return;
    auto* map = m_pHit ? m_pHit->GetMapClass() : nullptr;
    if (!map || map->GetHeight() <= 0) return;

    // 後ろ足の一歩先に床がなければ、足場の端で止まる。
    const float step = -m_lr * std::min(m_moveSpeed, MageRetreatRange - distance);
    const float footX = (step < 0 ? GetHitLeft() : GetHitRight()) + step;
    const int col = static_cast<int>(std::floor((footX - LEFT_EDGE + CHIP_RADIUS) / CHIP_SIZE));
    const int row = static_cast<int>(std::floor((TOP_EDGE - GetHitBottom() + 1.0f + CHIP_RADIUS) / CHIP_SIZE));
    if (col >= 0 && col < map->GetWidth() && row >= 0 && row < map->GetHeight()
        && map->GetCollisionFlg(row, col))
        m_move.x = step;
}

void C_Boss9::Draw()
{
    if (!m_bAlive || (m_invincibleFrames > 0 && (m_invincibleFrames / 4) % 2 == 0)) return;
    const bool knight = m_role == Role::Knight;
    const bool knightIdle = knight && !m_walking;
    const int columns = knightIdle ? 2 : 3;
    const int cell = knightIdle ? 627 : 512;
    const int frame = m_animationFrame;
    const Anchor feet = knightIdle ? Anchor{320,576}
                                   : (knight ? KnightFeet[frame] : MageFloatAnchors[frame]);
    const Math::Rectangle src(frame % columns * cell, frame / columns * cell, cell, cell);
    // DrawTex のピボットは左下基準。待機と歩行の身長を合わせる。
    const Math::Vector2 pivot(static_cast<float>(feet.x) / cell, 1.0f - static_cast<float>(feet.y) / cell);
    const int size = knight ? (m_walking ? 176 : 169) : 166;
    auto& sprite = SHADER.m_spriteShader;
    sprite.SetMatrix(CalcDrawMatrix());
    const Math::Color white(1, 1, 1, 1);
    sprite.DrawTex(knight && m_walking ? &m_walkTexture : &m_texture, 0, 0, size, size, &src,
        &white, pivot);
    sprite.SetMatrix(Math::Matrix::Identity);
}

void C_Boss9::OnDeath()
{
    // 片方を倒しただけではステージクリアにしない。
    if (m_partner && m_partner->GetAlive())
    {
        m_mainBoss = false;
        m_partner->m_mainBoss = true;
    }
}

void C_Boss9::Release()
{
    m_partner = nullptr;
    m_gaugeIcons.Release();
    m_walkTexture.Release();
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
    for (int i = 0; i < manager.GetBossCount(); ++i)
    {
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
    sprite.DrawTex(&m_gaugeIcons,  x, y, 20, 48, &staffSrc, &staff);
}

void C_Boss9::DrawGauge(C_BossUI& ui, const Gauge& gauge, float center, bool mirror, const Math::Color& color) const
{
    if (gauge.maxHp <= 0) return;
    const float width = ui.m_bossHpGaugeTex.GetInfo().Width * TwinScale;
    const float sign = mirror ? -1.0f : 1.0f;
    const float start = center - sign * width * 0.5f;
    const float y = roundf(m_gaugeY);

    // 左右の背景と枠には通常ボスの素材を使う。
    auto strip = [&](KdTexture& body, KdTexture& rim, float flip)
    {
        const float end = (width + rim.GetInfo().Width) * 0.5f;
        DrawTexFromTex(&body, { center, y }, { TwinScale, 1 });
        DrawTexFromTex(&rim, { center - end, y }, { -flip, 1 });
        DrawTexFromTex(&rim, { center + end, y }, { flip, 1 });
    };
    strip(ui.m_bossHpBaseBodyTex, ui.m_bossHpBaseRimTex, 1);
    auto fill = [&](float ratio, const Math::Color& tint)
    {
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
    for (int i = 0; i <= gauge.maxHp; i += 20)
    {
        const int x = static_cast<int>(roundf(start + sign * width * i / gauge.maxHp));
        const bool major = i % 100 == 0;
        sprite.DrawBox(x, static_cast<int>(y) + (major ? 0 : 4), i && i % 500 == 0 ? 2 : 1, major ? 12 : 8, &tick);
    }
    strip(ui.m_bossHpFrameBodyTex, ui.m_bossHpFrameRimTex, -1);
}
