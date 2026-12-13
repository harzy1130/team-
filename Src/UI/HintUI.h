#pragma once
#include "Pch.h"

class C_Camera;
class C_PlayerBase;
class EnemyManager;

class HintUI
{
public:
    void Init(C_PlayerBase* player, C_Camera* camera, const EnemyManager* enemies = nullptr);
    void Update(bool inGame, int stage);
    void Draw() const;
    void DrawTalkPrompt(const Math::Vector2& worldPosition) const;
    void Release();

private:
    KdTexture m_panel;

    // 移動・ジャンプ・ダッシュ（A/D・方向キー・Space・Shift）。
    void UpdateMovementHints(bool acceptsInput);
    void DrawMovementHints(int centerX, int y, bool includeDash = true) const;
    void DrawJumpDashHints(int centerX, int y) const;
    void UpdateTutorialPhase(bool inGame);
    void DrawTutorialCombatHints(int centerX, int y, bool includeSkills) const;
    KdTexture m_keyA;
    KdTexture m_keyD;
    KdTexture m_keySpace;
    KdTexture m_keyShift;
    float m_leftPress = 0.0f;
    float m_rightPress = 0.0f;
    float m_jumpPress = 0.0f;
    float m_dashPress = 0.0f;

    // 攻撃・防御（マウス左・右）。
    void UpdateCombatHints(bool acceptsInput);
    void DrawCombatHints(int centerX, int y) const;
    KdTexture m_mouse;
    KdTexture m_mouseRight;
    float m_attackPress = 0.0f;
    float m_defensePress = 0.0f;

    // 装備スキル（Q・E）。
    void UpdateSkillHints(bool acceptsInput);
    void DrawSkillHints(int centerX, int y) const;
    KdTexture m_keyQ;
    KdTexture m_keyE;
    float m_skillOnePress = 0.0f;
    float m_skillTwoPress = 0.0f;

    // インタラクト（F）。
    void UpdateInteractionHint(bool acceptsInput);
    void DrawInteractionHint(int centerX, int y) const;
    KdTexture m_keyF;
    KdTexture m_compactPanel;
    float m_interactPress = 0.0f;

    C_PlayerBase* m_player = nullptr;
    C_Camera* m_camera = nullptr;
    const EnemyManager* m_enemies = nullptr;
    bool m_visible = false;
    bool m_tutorialMode = false;
    enum class TutorialPhase { MoveJump, JumpDash, AfterGap, Weapon, WeaponSkill, Completed };
    TutorialPhase m_tutorialPhase = TutorialPhase::MoveJump;
    bool m_tutorialGapCleared = false;
};
