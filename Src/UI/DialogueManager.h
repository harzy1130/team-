#pragma once
#include "DialogueUI.h"

class C_Camera;
class HitBase;

class DialogueManager
{
public:
    void Init(const HitBase* defaultSpeaker, C_Camera* camera);
    void Update(GameState gameState, int stage);
    void UpdateCamera();
    void Draw() const { m_dialogueUI.Draw(); }
    void Release();

    void Show(const std::string& message, const std::string& speaker = "",
        const KdTexture* portrait = nullptr);
    // 話者・台詞・名前・画像パス・ズーム倍率をまとめて指定する。
    // 話者は会話終了まで生存させ、削除する前に Close() を呼ぶ。
    // 画像を読み込めない場合は false を返し、現在の会話を維持する。
    bool ShowFor(const HitBase& actor, const std::string& message,
        const std::string& speaker = "", const std::string& portraitPath = "",
        float zoom = 1.8f);
    void Close();
    bool IsOpen() const { return m_dialogueUI.IsOpen(); }

    // 話者の画像や表示名とは別に、カメラが注目する実体を指定する。
    void SetFocusTarget(const HitBase* target) { m_focusTarget = target; }
    const HitBase* GetFocusTarget() const { return m_focusTarget; }
    void SetZoom(float zoom);
    float GetZoom() const { return m_zoom; }

private:
    void EndFocus();
    void RestoreSpeaker();
    DialogueUI m_dialogueUI;
    C_Camera* m_camera = nullptr;
    const HitBase* m_focusTarget = nullptr;
    const HitBase* m_previousFocusTarget = nullptr;
    std::unique_ptr<KdTexture> m_loadedPortrait;
    float m_previousZoom = 1.8f;
    int m_stage = -1;
    bool m_speakerOverride = false;
    bool m_newSpeakerDialogue = false;
    float m_zoom = 1.8f;
    float m_screenY = 110.0f;
    float m_beforeZoom = 1.0f;
    Math::Vector2 m_controlledPosition{0.0f, 0.0f};
    bool m_inGame = false;
    bool m_focusing = false;
    bool m_returning = false;
};
