#include "Pch.h"
#include "Event.h"
#include "UI/UIManager.h"

void Event::Init(C_UIManager* ui, const HitBase* player, C_Camera* camera, C_Map* map)
{
    Release();
    m_ui = ui;
    m_player = player;
    m_map = map;
    if (!m_tutorialSpeaker.Init(camera, "Src/Event/Texture/Libra_Idle_3.png", 3, 144, 63, 146.0f / 256.0f))
        OutputDebugStringA("Event: failed to load talk object Src/Event/Texture/Libra_Idle_3.png.\n");
}

// チュートリアル用の話者を配置し、近距離でFを押した瞬間だけ会話を開始する。
void Event::Update(GameState gameState, int stage, bool acceptsInput)
{
    const bool interactDown = (GetAsyncKeyState('F') & 0x8000) != 0;
    const bool interactPressed = interactDown && !m_interactWasDown;
    m_interactWasDown = interactDown;
    const bool inGame = gameState == GameState::Game;
    const bool enteredStage = inGame && (!m_wasInGame || m_stage != stage);
    m_wasInGame = inGame;
    m_stage = stage;
    m_showTalkHint = false;
    const bool speakerWasVisible = m_speakerVisible;
    m_speakerVisible = inGame && stage == StageNum::Tutorial && m_player != nullptr;
    if (speakerWasVisible && !m_speakerVisible) CloseDialogue();
    if (!inGame)
    {
        CloseDialogue();
        return;
    }
    if (!m_speakerVisible) return;
    if (enteredStage) m_tutorialSpeaker.PlaceNear(*m_player, m_map);
    else m_tutorialSpeaker.Update(*m_player);

    const HWND window = GetActiveWindow();
    const bool focused = window != nullptr && GetForegroundWindow() == window;
    const bool guiInput = ImGui::GetCurrentContext() != nullptr && ImGui::GetIO().WantCaptureKeyboard;
    m_showTalkHint = acceptsInput && focused && !guiInput && !IsDialogueOpen()
        && m_tutorialSpeaker.IsInTalkRange(*m_player);
    // 入場に使ったFの押しっぱなしでは開始しない。一度離してから押す。
    if (m_showTalkHint && !enteredStage && interactPressed)
    {
        if (ShowTutorialDialogue()) m_showTalkHint = false;
    }
}

void Event::Draw() const
{
    if (!m_speakerVisible) return;
    DrawWorld();
    if (m_showTalkHint && m_ui != nullptr && m_player != nullptr)
        m_ui->DrawTalkPrompt(Math::Vector2(m_player->GetPos().x, m_player->GetHitTop() + 24.0f));
}

// 過場用テクスチャにも通常画面と同じNPCを描き、操作UIは含めない。
void Event::DrawWorld() const
{
    if (m_speakerVisible) m_tutorialSpeaker.Draw();
}

bool Event::ShowDialogue(const HitBase& actor, const std::string& message,
    const std::string& speaker, const std::string& portraitPath, float zoom)
{
    return m_ui != nullptr && m_ui->ShowDialogueFor(actor, message, speaker, portraitPath, zoom);
}

void Event::CloseDialogue()
{
    if (m_ui != nullptr) m_ui->CloseDialogue();
}

bool Event::IsDialogueOpen() const
{
    return m_ui != nullptr && m_ui->IsDialogueOpen();
}

// 話者を削除する前に、Sceneからこの関数を呼ぶ。
void Event::Release()
{
    CloseDialogue();
    m_ui = nullptr;
    m_player = nullptr;
    m_map = nullptr;
    m_speakerVisible = false;
    m_showTalkHint = false;
    m_interactWasDown = false;
    m_tutorialSpeaker.Release();
    m_wasInGame = false;
    m_stage = -1;
}

bool Event::ShowTutorialDialogue()
{
    if (m_player == nullptr) return false;
    return ShowDialogue(m_tutorialSpeaker,
        /*"初カキコ…ども…\f"
        "俺みたいな中3でグロ見てる腐れ野郎、\n"
        "他に、いますかっていねーか、はは\f"
        "今日のクラスの会話\f"
        "あの流行りの曲かっこいい　とか　\n"
        "あの服ほしい　とか\f"
        "ま、それが普通ですわな\f"
        "かたや俺は電子の砂漠で死体を見て、\n"
        "呟くんすわ\f"
        "it’a true wolrd．狂ってる？\f"
        "それ、誉め言葉ね。\n"
        "好きな音楽　eminem\f"
        "尊敬する人間\n"
        "アドルフ・ヒトラー（虐殺行為はNO）\f"
        "なんつってる間に4時っすよ(笑)\n"
        "あ～あ、義務教育の辛いとこね、これ\n"*/
        "星座たちが、暴れ始めた……\f"
        "救世主よ。\f"
        "彼らの怒りを鎮め、\n"
        "その力を一つに束ねよ。\f"
        "そして、この世界を救うのだ。",
        "ローブの男", "Src/Event/Texture/LibraPortrait.png", 1.8f);
}
//bool Event::ShowTeleportDialogue()
//{
//	if (m_player == nullptr) return false;
//	return ShowDialogue(m_tutorialSpeaker,
//		"先へ進みますか?\n",
//		"", m_tutorialSpeaker.GetTexturePath(), 1.8f);
//}





