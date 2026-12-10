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
}

void DialogueManager::Close()
{
    m_dialogueUI.Close();
    EndFocus();
}

void DialogueManager::Update(GameState gameState, int stage)
{
    m_inGame = gameState == GameState::Game;
    m_dialogueUI.Update(gameState, stage);
    if (!m_inGame || !m_dialogueUI.IsOpen()) EndFocus();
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
    m_camera = nullptr;
    m_focusTarget = nullptr;
    m_inGame = false;
    m_focusing = false;
    m_returning = false;
}
