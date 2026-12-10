#pragma once
#include "Pch.h"
#include "Constants/Constants.h"

class DialogueUI
{
public:
    bool Init();
    void Update(GameState gameState, int stage);
    void Draw() const;
    void Release();

    // 改行は \n、ページ区切りは \f。顔画像は呼び出し側で所有する。
    void Show(const std::string& message, const std::string& speaker = "",
        const KdTexture* portrait = nullptr);
    void Close();
    bool IsOpen() const { return m_open; }

private:
    KdTexture m_panel;
    KdTexture m_tutorialPortrait;
    const KdTexture* m_portrait = nullptr;
    std::string m_message;
    std::vector<std::string> m_pages;
    size_t m_pageIndex = 0;
    std::string m_speaker;
    bool m_open = false;
    bool m_wasInGame = false;
    bool m_confirmWasDown = false;
    int m_stage = -1;
};
