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
    void Close();
    bool IsOpen() const { return m_dialogueUI.IsOpen(); }

    // 話者の画像や表示名とは別に、カメラが注目する実体を指定する。
    void SetFocusTarget(const HitBase* target) { m_focusTarget = target; }
    const HitBase* GetFocusTarget() const { return m_focusTarget; }
    void SetZoom(float zoom);
    float GetZoom() const { return m_zoom; }

private:
    void EndFocus();
    DialogueUI m_dialogueUI;
    C_Camera* m_camera = nullptr;
    const HitBase* m_focusTarget = nullptr;
    float m_zoom = 1.8f;
    float m_screenY = 110.0f;
    float m_beforeZoom = 1.0f;
    Math::Vector2 m_controlledPosition{0.0f, 0.0f};
    bool m_inGame = false;
    bool m_focusing = false;
    bool m_returning = false;
};
