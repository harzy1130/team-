#include "Pch.h"
#include "DialogueManager.h"
#include "Camera/Camera.h"
#include "Hit/HitBase.h"
#include <cmath>

void DialogueManager::Init(const HitBase* defaultSpeaker, C_Camera* camera)
{
    Release();
    m_camera = camera;
    // 現在はUIManagerから渡されたプレイヤーを既定の話者にする。
    m_focusTarget = defaultSpeaker;
    m_dialogueUI.Init();
}

void DialogueManager::SetZoom(float zoom)
{
    if (std::isfinite(zoom) && zoom > 0.0f) m_zoom = zoom;
}

void DialogueManager::Show(const std::string& message, const std::string& speaker, const KdTexture* portrait)
{
    m_dialogueUI.Show(message, speaker, portrait);
    m_newSpeakerDialogue = false;
    RestoreSpeaker();
}

// 話者の実体をカメラ対象にし、画像はマネージャー側で所有する。
bool DialogueManager::ShowFor(const HitBase& actor, const std::string& message,
    const std::string& speaker, const std::string& portraitPath, float zoom)
{
    if (!std::isfinite(zoom) || zoom <= 0.0f) return false;

    std::unique_ptr<KdTexture> portrait;
    if (!portraitPath.empty())
    {
        portrait = std::make_unique<KdTexture>();
        if (!portrait->Load(portraitPath))
        {
            OutputDebugStringA(("DialogueManager: failed to load portrait: " + portraitPath + "\n").c_str());
            return false;
        }
    }

    m_dialogueUI.Show(message, speaker, portrait.get());
    if (!m_dialogueUI.IsOpen()) return false;
    if (!m_speakerOverride)
    {
        m_previousFocusTarget = m_focusTarget;
        m_previousZoom = m_zoom;
        m_speakerOverride = true;
    }
    m_loadedPortrait = std::move(portrait);
    m_focusTarget = &actor;
    m_zoom = zoom;
    m_newSpeakerDialogue = true;
    return true;
}

// 会話前の話者設定へ戻し、読み込んだ顔画像を解放する。
void DialogueManager::RestoreSpeaker()
{
    if (!m_speakerOverride) return;
    m_focusTarget = m_previousFocusTarget;
    m_zoom = m_previousZoom;
    m_previousFocusTarget = nullptr;
    m_loadedPortrait.reset();
    m_speakerOverride = false;
}

void DialogueManager::Close()
{
    m_dialogueUI.Close();
    EndFocus();
    m_newSpeakerDialogue = false;
    RestoreSpeaker();
}

void DialogueManager::Update(GameState gameState, int stage)
{
    m_inGame = gameState == GameState::Game;
    const bool keepRequested = m_newSpeakerDialogue;
    m_newSpeakerDialogue = false;
    m_dialogueUI.Update(gameState, stage, keepRequested);
    if (!m_inGame || !m_dialogueUI.IsOpen() || (stage != m_stage && !keepRequested))
    {
        EndFocus();
        RestoreSpeaker();
    }
    m_stage = stage;
}

void DialogueManager::EndFocus()
{
    if (!m_focusing) return;
    if (m_camera != nullptr) m_camera->Zoom(m_beforeZoom);
    m_focusing = false;
    m_returning = m_camera != nullptr;
}

void DialogueManager::UpdateCamera()
{
    if (m_camera == nullptr) return;
    const bool focus = m_inGame && m_dialogueUI.IsOpen() && m_focusTarget != nullptr;
    if (focus && !m_focusing)
    {
        m_beforeZoom = m_camera->GetDestZoomSize();
        m_controlledPosition = m_camera->GetPos();
        m_focusing = true;
        m_returning = false;
    }
    if (!focus) EndFocus();
    if (m_focusing) m_camera->Zoom(m_zoom);

    // 通常のカメラ更新は毎フレーム一度だけ行う。
    m_camera->Update();

    if (m_focusing)
    {
        m_camera->Zoom(m_zoom);
        const float zoom = m_camera->GetZoomSize();
        const auto target = m_focusTarget->GetPos() - Math::Vector2(0.0f, m_screenY / zoom);
        m_controlledPosition += (target - m_controlledPosition) * CAMERA_SPEED;
        m_camera->SetPos(m_controlledPosition);
    }
    else if (m_returning)
    {
        const auto target = m_camera->GetFollowPosition();
        m_controlledPosition += (target - m_controlledPosition) * CAMERA_SPEED;
        if ((target - m_controlledPosition).LengthSquared() < 0.01f)
        {
            m_controlledPosition = target;
            m_returning = false;
        }
        m_camera->SetPos(m_controlledPosition);
    }
}

void DialogueManager::Release()
{
    EndFocus();
    if (m_camera != nullptr && m_returning) m_camera->SetPos(m_camera->GetFollowPosition());
    m_dialogueUI.Release();
    RestoreSpeaker();
    m_previousFocusTarget = nullptr;
    m_loadedPortrait.reset();
    m_newSpeakerDialogue = false;
    m_stage = -1;
    m_camera = nullptr;
    m_focusTarget = nullptr;
    m_inGame = false;
    m_focusing = false;
    m_returning = false;
}
