#include "Pch.h"
#include "DialogueUI.h"
#include <cmath>

namespace
{
    // 本体は画面幅の90%、高さの1/3。顔枠の突出部分は高さに含めない。
    const int PanelWidth = static_cast<int>(SCREEN_WIDTH * 0.9f);
    const int PanelHeight = static_cast<int>(SCREEN_HEIGHT / 3.0f);
    const int PanelBottom = static_cast<int>(BOTTOM_EDGE) + 24;
    const Math::Rectangle PanelSource{60, 40, 2052, 556};
    constexpr int BodySourceHeight = 422;
    const int ImageHeight = static_cast<int>(std::lround(PanelHeight * 556.0f / BodySourceHeight));
    const Math::Color White{1.0f, 1.0f, 1.0f, 1.0f};
    const Math::Vector4 NameColor{0.72f, 0.92f, 1.0f, 1.0f};
    const Math::Vector4 TextColor{0.97f, 0.96f, 1.0f, 1.0f};
    const Math::Vector4 HintColor{0.76f, 0.80f, 0.90f, 1.0f};
}

bool DialogueUI::Init()
{
    Release();
    if (!m_panel.Load("Src/UI/Texture/DialogueUI/Panel.png"))
    {
        OutputDebugStringA("DialogueUI: failed to load panel texture.\n");
        return false;
    }
    return true;
}

void DialogueUI::Show(const std::string& message, const std::string& speaker, const KdTexture* portrait)
{
    if (m_panel.GetInfo().Width == 0) return;
    // 明示的なページ区切りで分割する。空のメッセージも1ページとして扱う。
    m_pages.clear();
    size_t start = 0;
    for (;;)
    {
        const size_t end = message.find('\f', start);
        m_pages.push_back(message.substr(start, end == std::string::npos ? end : end - start));
        if (end == std::string::npos) break;
        start = end + 1;
    }
    m_pageIndex = 0;
    m_message = m_pages.front();
    m_speaker = speaker;
    m_portrait = portrait;
    m_open = true;
    // 開いた瞬間に押されていたEnterでは閉じない。
    m_confirmWasDown = (GetAsyncKeyState(VK_RETURN) & 0x8000) != 0;
}

void DialogueUI::Close()
{
    m_open = false;
    m_portrait = nullptr;
    m_message.clear();
    m_pages.clear();
    m_pageIndex = 0;
    m_speaker.clear();
}

void DialogueUI::Update(GameState gameState, int stage, bool preserveNewDialogue)
{
    const bool inGame = gameState == GameState::Game;
    // 入場直後に明示された会話は、既定の会話で上書きしない。
    const bool keepRequested = inGame && preserveNewDialogue && m_open;
    if (!inGame || (stage != m_stage && !keepRequested)) Close();
    m_stage = stage;


    const bool confirmDown = (GetAsyncKeyState(VK_RETURN) & 0x8000) != 0;
    const HWND window = GetActiveWindow();
    const bool focused = window != nullptr && GetForegroundWindow() == window;
    if (inGame && m_open && focused && confirmDown && !m_confirmWasDown)
    {
        if (m_pageIndex + 1 < m_pages.size()) m_message = m_pages[++m_pageIndex];
        else Close();
    }
    m_confirmWasDown = confirmDown;
}

void DialogueUI::Draw() const
{
    if (!m_open) return;
    auto& sprite = SHADER.m_spriteShader;
    // カメラ位置・ズームから独立したスクリーン座標で描画する。
    sprite.SetMatrix(Math::Matrix::Identity);
    sprite.DrawTex(&m_panel, 0, PanelBottom + ImageHeight / 2,
        PanelWidth, ImageHeight, &PanelSource, &White, {0.5f, 0.5f});

    if (m_portrait != nullptr)
    {
        const auto info = m_portrait->GetInfo();
        if (info.Width > 0 && info.Height > 0)
        {
            // 正方形の顔枠の内側に、画像の縦横比を保って収める。
            const float scale = std::min(140.0f / info.Width, 140.0f / info.Height);
            const Math::Rectangle source{0, 0, static_cast<long>(info.Width), static_cast<long>(info.Height)};
            sprite.DrawTex(m_portrait, -461, -103,
                static_cast<int>(std::lround(info.Width * scale)),
                static_cast<int>(std::lround(info.Height * scale)), &source, &White, {0.5f, 0.5f});
        }
    }

    const int textX = -PanelWidth / 2 + 232;
    const int panelTop = PanelBottom + PanelHeight;
    if (!m_speaker.empty()) sprite.DrawString(textX, panelTop - 24, m_speaker.c_str(), NameColor);
    sprite.DrawString(textX, panelTop - 78, m_message.c_str(), TextColor);
    const char* confirmHint = m_pageIndex + 1 < m_pages.size() ? "ENTER : NEXT" : "ENTER : CLOSE";
    sprite.DrawString(PanelWidth / 2 - 292, PanelBottom + 54, confirmHint, HintColor);
}

void DialogueUI::Release()
{
    Close();
    m_panel.Release();
    m_confirmWasDown = false;
    m_stage = -1;
}
