#pragma once
#include "Constants/Constants.h"
#include "TalkObject.h"
#include <string>

class C_UIManager;
class HitBase;

// 会話の開始条件と台詞をまとめる。表示・カメラ制御はUIへ依頼する。
class Event
{
public:
    void Init(C_UIManager* ui, const HitBase* player, C_Camera* camera, C_Map* map);
    void Draw() const;
    void DrawWorld() const;
    void Update(GameState gameState, int stage, bool acceptsInput = true);
    void Release();

    // イベント開始時に一度だけ呼ぶ。話者は会話が終わるまで保持する。
    bool ShowDialogue(const HitBase& actor, const std::string& message,
        const std::string& speaker = "", const std::string& portraitPath = "",
        float zoom = 1.8f);
    void CloseDialogue();
    bool IsDialogueOpen() const;

private:
    bool ShowTutorialDialogue();
	bool ShowTeleportDialogue();
    C_UIManager* m_ui = nullptr;
    const HitBase* m_player = nullptr;
    C_Map* m_map = nullptr;
    TalkObject m_tutorialSpeaker;
    bool m_speakerVisible = false;
    bool m_showTalkHint = false;
    bool m_interactWasDown = false;
    bool m_wasInGame = false;
    int m_stage = -1;
};
