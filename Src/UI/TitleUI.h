#pragma once
#include "Constants/Constants.h"
#include "System/SaveData/GameProgress.h"
#include <chrono>
#include <wrl/client.h>

class TitleUI
{
public:
    enum class Action { None, Start, Load };
    struct Input
    {
        bool focused = false, mouseInside = false, mouseDown = false;
        bool left = false, right = false, up = false, down = false;
        bool confirm = false, resetStars = false;
        Math::Vector2 mouse{0,0};
    };
    void Init(GameProgress* progress = nullptr);
    void Release();
    void Update(bool visible);
    void Update(bool visible, const Input& input, float seconds);
    void Draw() const;
    Action ConsumeAction();
    void ShowMessage(const std::string& message);
    bool IsSettingsOpen() const { return m_settingsOpen; }
    std::size_t GetConstellationCount() const;
    Math::Vector2 GetConstellationPosition(int zodiac) const;
private:
    Input ReadInput() const;
    bool Enabled(int button) const;
    void Activate(int button);
    void ApplyVolumes();
    void CommitSettings();
    void DrawConstellations() const;
    void DrawSettings(bool textOnly) const;
    KdTexture m_background;
    void DrawUnderline(int x, int y, int halfWidth) const;
    float m_underlineTime = 0.0f;
    bool m_backHovered = false;
    KdTexture m_menuLabels;
    KdTexture m_settingLabels;
    KdTexture m_capricornConstellation;
    KdTexture m_capricornSpirit;
    float m_spiritTime = 0.0f;
    void DrawMist(const Math::Vector2& center, int zodiac, float fade) const;
    float m_mistTime = 0.0f;
    Microsoft::WRL::ComPtr<ID3D11SamplerState> m_linearSampler;
    KdTexture m_softLine;
    KdTexture m_starMist;
    KdTexture m_starGlow;
    GameProgress* m_progress = nullptr;
    Input m_previous;
    Action m_action = Action::None;
    bool m_visible = false, m_focused = false, m_settingsOpen = false;
    int m_selected = 0, m_hovered = -1, m_pressed = -1, m_settingRow = 0;
    float m_phase = 0, m_messageTime = 0;
    std::string m_message;
    using Clock = std::chrono::steady_clock;
    Clock::time_point m_last = Clock::now();
};
