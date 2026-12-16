#include "Pch.h"
#include "HintUI.h"
#include "../Enemy/EnemyManager.h"
#include "Camera/Camera.h"
#include "Constants/Constants.h"
#include "Player/PlayerBase.h"
#include <cmath>

namespace
{
    constexpr int CardWidth = 204;
    constexpr int CardHeight = 54;
    constexpr int CardSpacing = 10;
    constexpr int RowSpacing = 10;
    constexpr int GroupWidth = CardWidth * 4 + CardSpacing * 3;
    const float HeadGap = 15.0f + SCREEN_HEIGHT / 4.0f;
    constexpr int TopMargin = 8;
    constexpr int SideMargin = 8;
    constexpr int KeyTravel = 5;
    // Stage5.csv の最初の山（0始まり18列目）の一歩手前で表示を切り替える。
    const float TutorialJumpDashStartX = LEFT_EDGE + CHIP_SIZE * 17.0f;
    // 対岸の山は34列目、戦闘用の平地は42列目から始まる。
    const float TutorialLandingStartX = LEFT_EDGE + CHIP_SIZE * 34.0f - CHIP_RADIUS;
    const float TutorialCombatStartX = LEFT_EDGE + CHIP_SIZE * 42.0f;
    // 敵集団の手前へ到達した時だけ追加し、後退しても表示を戻さない。
    const float TutorialSkillStartX = LEFT_EDGE + CHIP_SIZE * TutorialCombat::SkillStartColumn;

    const Math::Rectangle PanelSource{59, 171, 2054, 371};
    const Math::Rectangle KeyASource{233, 259, 812, 774};
    const Math::Rectangle KeyDSource{211, 229, 832, 824};
    const Math::Rectangle MouseSource{278, 213, 626, 900};
    const Math::Rectangle KeyFSource{235, 262, 808, 767};
    const Math::Rectangle KeySpaceSource{73, 142, 1875, 510};
    const Math::Rectangle MouseRightSource{280, 215, 622, 894};
    const Math::Rectangle KeyQSource{234, 262, 810, 767};
    const Math::Rectangle KeyESource{235, 262, 808, 768};
    const Math::Rectangle KeyShiftSource{72, 141, 1878, 511};
    const Math::Rectangle CompactPanelSource{246, 259, 836, 660};
    const Math::Color White{1.0f, 1.0f, 1.0f, 1.0f};
    const Math::Color Label{0.96f, 0.98f, 1.0f, 1.0f};
    const Math::Color MovePressTint{0.62f, 0.87f, 1.0f, 1.0f};
    const Math::Color AttackPressTint{1.0f, 0.79f, 0.56f, 1.0f};
    const Math::Color JumpPressTint{0.73f, 1.0f, 0.71f, 1.0f};
    const Math::Color InteractPressTint{1.0f, 0.91f, 0.58f, 1.0f};
    const Math::Color DefensePressTint{0.74f, 0.81f, 1.0f, 1.0f};

    float AnimatePress(float value, bool pressed)
    {
        constexpr float Step = 0.34f;
        return pressed ? std::min(1.0f, value + Step) : std::max(0.0f, value - Step);
    }

    void DrawButton(const KdTexture& texture, const Math::Rectangle& source,
        int x, int y, int width, int height, float press, const Math::Color& pressedTint)
    {
        const int offset = static_cast<int>(std::lround(KeyTravel * press));
        const Math::Color tint = Math::Color::Lerp(White, pressedTint, press);
        SHADER.m_spriteShader.DrawTex(&texture, x, y - offset, width, height,
            &source, &tint, {0.5f, 0.5f});
    }

    void DrawPanel(const KdTexture& panel, int x, int y)
    {
        SHADER.m_spriteShader.DrawTex(&panel, x, y, CardWidth, CardHeight,
            &PanelSource, &White, {0.5f, 0.5f});
    }
}

void HintUI::Init(C_PlayerBase* player, C_Camera* camera, const EnemyManager* enemies)
{
    Release();
    const std::string path = "Src/UI/Texture/HintUI/";
    if (!m_panel.Load(path + "Panel.png") || !m_keyA.Load(path + "KeyA.png")
        || !m_keyD.Load(path + "KeyD.png") || !m_mouse.Load(path + "MouseLeft.png")
        || !m_keySpace.Load(path + "KeySpace.png") || !m_keyF.Load(path + "KeyF.png")
        || !m_mouseRight.Load(path + "MouseRight.png")
        || !m_keyShift.Load(path + "KeyShift.png") || !m_keyQ.Load(path + "KeyQ.png")
        || !m_keyE.Load(path + "KeyE.png") || !m_compactPanel.Load(path + "PanelCompact.png"))
    {
        OutputDebugStringA("HintUI: failed to load textures from Src/UI/Texture/HintUI/\n");
        Release();
        return;
    }
    m_player = player;
    m_camera = camera;
    m_enemies = enemies;
}

void HintUI::Release()
{
    m_panel.Release(); m_keyA.Release(); m_keyD.Release(); m_mouse.Release();
    m_keySpace.Release(); m_keyF.Release(); m_mouseRight.Release();
    m_keyShift.Release(); m_keyQ.Release(); m_keyE.Release(); m_compactPanel.Release();
    m_player = nullptr; m_camera = nullptr; m_enemies = nullptr; m_visible = false; m_tutorialMode = false;
    m_tutorialPhase = TutorialPhase::MoveJump;
    m_tutorialGapCleared = false;
    m_leftPress = m_rightPress = m_attackPress = 0.0f;
    m_jumpPress = m_interactPress = m_defensePress = 0.0f;
    m_dashPress = m_skillOnePress = m_skillTwoPress = 0.0f;
}

void HintUI::Update(bool inGame, int stage)
{
    m_tutorialMode = stage == StageNum::Tutorial;
    UpdateTutorialPhase(inGame);
    m_visible = inGame && (stage == StageNum::Test
        || (m_tutorialMode && m_tutorialPhase != TutorialPhase::AfterGap
            && m_tutorialPhase != TutorialPhase::Completed));
    if (!m_visible)
    {
        m_leftPress = m_rightPress = m_attackPress = 0.0f;
        m_jumpPress = m_interactPress = m_defensePress = 0.0f;
        m_dashPress = m_skillOnePress = m_skillTwoPress = 0.0f;
        return;
    }
    const HWND window = GetActiveWindow();
    const bool acceptsInput = window != nullptr && GetForegroundWindow() == window;
    UpdateMovementHints(acceptsInput);
    UpdateCombatHints(acceptsInput);
    UpdateSkillHints(acceptsInput);
    UpdateInteractionHint(acceptsInput);
}

void HintUI::UpdateTutorialPhase(bool inGame)
{
    if (!inGame || !m_tutorialMode || m_player == nullptr)
    {
        m_tutorialGapCleared = false;
        m_tutorialPhase = TutorialPhase::MoveJump;
        return;
    }
    // 集団警戒と同じ出現グループを参照し、武器練習の敵は含めない。
    if (m_enemies != nullptr && m_enemies->GetStage() == StageNum::Tutorial
        && m_enemies->IsGroupDefeated(TutorialCombat::FinalGroup))
        m_tutorialPhase = TutorialPhase::Completed;
    if (m_tutorialPhase == TutorialPhase::Completed) return;

    // 各地点への到達で一段ずつ進め、戦闘中に後退しても前の段階へ戻さない。
    const float x = m_player->GetPos().x;
    if (m_tutorialPhase == TutorialPhase::MoveJump && x >= TutorialJumpDashStartX)
        m_tutorialPhase = TutorialPhase::JumpDash;
    if (x >= TutorialLandingStartX && m_player->GetHitRect().bottom) m_tutorialGapCleared = true;
    if (m_tutorialGapCleared && (m_tutorialPhase == TutorialPhase::MoveJump || m_tutorialPhase == TutorialPhase::JumpDash))
        m_tutorialPhase = TutorialPhase::AfterGap;
    if (m_tutorialPhase == TutorialPhase::AfterGap && x >= TutorialCombatStartX)
        m_tutorialPhase = TutorialPhase::Weapon;
    if (m_tutorialPhase == TutorialPhase::Weapon && x >= TutorialSkillStartX)
    {
        // 集団戦を配置しなかった場合も、移動や武器の練習までは表示する。
        const bool empty = m_enemies && m_enemies->GetStage() == StageNum::Tutorial
            && m_enemies->GetGroupSize(TutorialCombat::FinalGroup) == 0;
        m_tutorialPhase = empty ? TutorialPhase::Completed : TutorialPhase::WeaponSkill;
    }
}

void HintUI::UpdateMovementHints(bool acceptsInput)
{
    const bool left = acceptsInput && ((GetAsyncKeyState('A') & 0x8000) || (GetAsyncKeyState(VK_LEFT) & 0x8000));
    const bool right = acceptsInput && ((GetAsyncKeyState('D') & 0x8000) || (GetAsyncKeyState(VK_RIGHT) & 0x8000));
    const bool jump = acceptsInput && (GetAsyncKeyState(VK_SPACE) & 0x8000);
    m_leftPress = AnimatePress(m_leftPress, left);
    m_rightPress = AnimatePress(m_rightPress, right);
    m_jumpPress = AnimatePress(m_jumpPress, jump);
    const bool dash = acceptsInput && (GetAsyncKeyState(VK_SHIFT) & 0x8000);
    m_dashPress = AnimatePress(m_dashPress, dash);
}

void HintUI::UpdateCombatHints(bool acceptsInput)
{
    const bool attack = acceptsInput && (GetAsyncKeyState(VK_LBUTTON) & 0x8000);
    const bool defense = acceptsInput && (GetAsyncKeyState(VK_RBUTTON) & 0x8000);
    m_attackPress = AnimatePress(m_attackPress, attack);
    m_defensePress = AnimatePress(m_defensePress, defense);
}

void HintUI::UpdateSkillHints(bool acceptsInput)
{
    const bool skillOne = acceptsInput && (GetAsyncKeyState('Q') & 0x8000);
    const bool skillTwo = acceptsInput && (GetAsyncKeyState('E') & 0x8000);
    m_skillOnePress = AnimatePress(m_skillOnePress, skillOne);
    m_skillTwoPress = AnimatePress(m_skillTwoPress, skillTwo);
}

void HintUI::UpdateInteractionHint(bool acceptsInput)
{
    const bool interact = acceptsInput && (GetAsyncKeyState('F') & 0x8000);
    m_interactPress = AnimatePress(m_interactPress, interact);
}

void HintUI::Draw() const
{
    if (!m_visible || m_player == nullptr || m_camera == nullptr || !m_player->GetAFlg()) return;
    const auto camera = m_camera->GetPos();
    const float zoom = m_camera->GetZoomSize();
    // 操作カードの大きさは画面上で一定。頭上の基準位置だけをワールド座標から変換する。
    if ((m_player->GetHitRight() - camera.x) * zoom < LEFT_EDGE
        || (m_player->GetHitLeft() - camera.x) * zoom > RIGHT_EDGE
        || (m_player->GetHitTop() - camera.y) * zoom < BOTTOM_EDGE
        || (m_player->GetHitBottom() - camera.y) * zoom > TOP_EDGE) return;
    const int groupWidth = m_tutorialMode
        ? (m_tutorialPhase == TutorialPhase::Weapon ? CardWidth : CardWidth * 2 + CardSpacing)
        : GroupWidth;
    const float playerX = (m_player->GetPos().x - camera.x) * zoom;
    const int x = static_cast<int>(std::lround(std::max(
        static_cast<float>(LEFT_EDGE + groupWidth / 2 + SideMargin),
        std::min(playerX, static_cast<float>(RIGHT_EDGE - groupWidth / 2 - SideMargin)))));
    const bool tutorialCombat = m_tutorialMode
        && (m_tutorialPhase == TutorialPhase::Weapon || m_tutorialPhase == TutorialPhase::WeaponSkill);
    const float preferredY = (m_player->GetHitTop() - camera.y) * zoom + HeadGap + CardHeight / 2
        + (tutorialCombat ? CardHeight + RowSpacing : 0);
    const int y = static_cast<int>(std::lround(std::min(preferredY,
        static_cast<float>(TOP_EDGE - CardHeight / 2 - TopMargin))));
    SHADER.m_spriteShader.SetMatrix(Math::Matrix::Identity);
    if (m_tutorialMode)
    {
        switch (m_tutorialPhase)
        {
        case TutorialPhase::MoveJump: DrawMovementHints(x, y, false); break;
        case TutorialPhase::JumpDash: DrawJumpDashHints(x, y); break;
        case TutorialPhase::Weapon: DrawTutorialCombatHints(x, y, false); break;
        case TutorialPhase::WeaponSkill: DrawTutorialCombatHints(x, y, true); break;
        case TutorialPhase::AfterGap:
        case TutorialPhase::Completed: break;
        }
        return;
    }
    DrawMovementHints(x - (CardWidth + CardSpacing) / 2, y);
    DrawSkillHints(x - CardWidth - CardSpacing, y - CardHeight - RowSpacing);
    DrawCombatHints(x + CardWidth + CardSpacing, y - CardHeight - RowSpacing);
    DrawInteractionHint(x + (CardWidth + CardSpacing) * 3 / 2, y);
}

void HintUI::DrawMovementHints(int centerX, int y, bool includeDash) const
{
    const int moveX = centerX - (includeDash ? CardWidth + CardSpacing : (CardWidth + CardSpacing) / 2);
    const int jumpX = centerX + (includeDash ? 0 : (CardWidth + CardSpacing) / 2);
    const int dashX = centerX + CardWidth + CardSpacing;
    DrawPanel(m_panel, moveX, y);
    DrawButton(m_keyA, KeyASource, moveX - 20, y + 2, 34, 34, m_leftPress, MovePressTint);
    DrawButton(m_keyD, KeyDSource, moveX + 20, y + 2, 34, 34, m_rightPress, MovePressTint);
    DrawPanel(m_panel, jumpX, y);
    DrawButton(m_keySpace, KeySpaceSource, jumpX, y + 2, 80, 28, m_jumpPress, JumpPressTint);
    if (includeDash)
    {
        DrawPanel(m_panel, dashX, y);
        DrawButton(m_keyShift, KeyShiftSource, dashX, y + 2, 80, 28, m_dashPress, MovePressTint);
    }
}

void HintUI::DrawJumpDashHints(int centerX, int y) const
{
    const int jumpX = centerX - (CardWidth + CardSpacing) / 2;
    const int dashX = centerX + (CardWidth + CardSpacing) / 2;
    DrawPanel(m_panel, jumpX, y);
    DrawButton(m_keySpace, KeySpaceSource, jumpX, y + 2, 80, 28, m_jumpPress, JumpPressTint);
    DrawPanel(m_panel, dashX, y);
    DrawButton(m_keyShift, KeyShiftSource, dashX, y + 2, 80, 28, m_dashPress, MovePressTint);
}

void HintUI::DrawTutorialCombatHints(int centerX, int y, bool includeSkills) const
{
    const int leftX = centerX - (includeSkills ? (CardWidth + CardSpacing) / 2 : 0);
    const int rightX = centerX + (CardWidth + CardSpacing) / 2;
    const int keysY = y - CardHeight - RowSpacing;
    DrawPanel(m_panel, leftX, y);
    DrawPanel(m_panel, leftX, keysY);
    DrawButton(m_mouse, MouseSource, leftX - 18, keysY + 2, 28, 38, m_attackPress, AttackPressTint);
    DrawButton(m_mouseRight, MouseRightSource, leftX + 18, keysY + 2, 28, 38, m_defensePress, DefensePressTint);
    if (includeSkills)
    {
        DrawPanel(m_panel, rightX, y);
        DrawPanel(m_panel, rightX, keysY);
        DrawButton(m_keyQ, KeyQSource, rightX - 20, keysY + 2, 34, 34, m_skillOnePress, DefensePressTint);
        DrawButton(m_keyE, KeyESource, rightX + 20, keysY + 2, 34, 34, m_skillTwoPress, DefensePressTint);
    }
    auto& sprite = SHADER.m_spriteShader;
    sprite.End();
    sprite.DrawStringCentered(leftX, y + 17, "WEAPON", Label);
    if (includeSkills) sprite.DrawStringCentered(rightX, y + 17, "SKILL", Label);
    sprite.Begin();
    sprite.SetMatrix(Math::Matrix::Identity);
}

void HintUI::DrawCombatHints(int centerX, int y) const
{
    const int keysX = centerX - (CardWidth + CardSpacing) / 2;
    const int labelX = centerX + (CardWidth + CardSpacing) / 2;
    DrawPanel(m_panel, keysX, y);
    DrawButton(m_mouse, MouseSource, keysX - 18, y + 2, 28, 38, m_attackPress, AttackPressTint);
    DrawButton(m_mouseRight, MouseRightSource, keysX + 18, y + 2, 28, 38, m_defensePress, DefensePressTint);
    DrawPanel(m_panel, labelX, y);
    auto& sprite = SHADER.m_spriteShader;
    sprite.End();
    sprite.DrawStringCentered(labelX, y + 17, "WEAPON", Label);
    sprite.Begin();
    sprite.SetMatrix(Math::Matrix::Identity);
}

void HintUI::DrawSkillHints(int centerX, int y) const
{
    const int keysX = centerX - (CardWidth + CardSpacing) / 2;
    const int labelX = centerX + (CardWidth + CardSpacing) / 2;
    DrawPanel(m_panel, keysX, y);
    DrawButton(m_keyQ, KeyQSource, keysX - 20, y + 2, 34, 34, m_skillOnePress, DefensePressTint);
    DrawButton(m_keyE, KeyESource, keysX + 20, y + 2, 34, 34, m_skillTwoPress, DefensePressTint);
    DrawPanel(m_panel, labelX, y);
    auto& sprite = SHADER.m_spriteShader;
    sprite.End();
    sprite.DrawStringCentered(labelX, y + 17, "SKILL", Label);
    sprite.Begin();
    sprite.SetMatrix(Math::Matrix::Identity);
}

void HintUI::DrawInteractionHint(int centerX, int y) const
{
    SHADER.m_spriteShader.DrawTex(&m_compactPanel, centerX, y, 60, CardHeight,
        &CompactPanelSource, &White, {0.5f, 0.5f});
    DrawButton(m_keyF, KeyFSource, centerX, y + 2, 34, 34, m_interactPress, InteractPressTint);
}

// 会話オブジェクトにも、既存のFキー画像・切り抜き・押下表現を共用する。
void HintUI::DrawTalkPrompt(const Math::Vector2& worldPosition) const
{
    if (m_camera == nullptr || m_keyF.GetInfo().Width == 0) return;
    const auto position = (worldPosition - m_camera->GetPos()) * m_camera->GetZoomSize();
    SHADER.m_spriteShader.SetMatrix(Math::Matrix::Identity);
    DrawInteractionHint(static_cast<int>(std::lround(position.x)), static_cast<int>(std::lround(position.y)));
}
