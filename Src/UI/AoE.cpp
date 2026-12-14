#include "AoE.h"

void C_AoEUI::Init(C_Camera* a_pCamera)
{
	m_pCamera = a_pCamera;
	m_circleAoETex.Load("Src/UI/Texture/AoEUI/AoE.png");
}

void C_AoEUI::Update()
{
	if (GetAsyncKeyState('0'))
	{
		AddAoE({ 0, -300 }, { 300, 10 }, AoEType::Circle, 60);
	}
	for (auto itr = m_aoeDataList.begin();itr != m_aoeDataList.end();)
	{
		S_AoEData m_aoe = (*itr);
		m_aoe.timer--;
		if (m_aoe.timer <= 0)
		{
			itr = m_aoeDataList.erase(itr);
		}
		else
		{
			(*itr).timer = m_aoe.timer;
			++itr;
		}
	}
}

void C_AoEUI::Draw()
{
	D3D.SetBlendState(BlendMode::Add);
	for (auto& aoe : m_aoeDataList)
	{
		Math::Vector2 pos = (aoe.pos - m_pCamera->GetPos()) * m_pCamera->GetZoomSize();
		Math::Vector2 size = aoe.size;
		DrawTexFromTex(&m_circleAoETex, pos, size);
	}
	for (auto& aoe : m_aoeDataMap)
	{
		Math::Vector2 pos = (aoe.second.pos - m_pCamera->GetPos()) * m_pCamera->GetZoomSize();
		Math::Vector2 size = aoe.second.size;
		DrawTexFromTex(&m_circleAoETex, pos, size);
	}
	D3D.SetBlendState(BlendMode::Alpha);
}

void C_AoEUI::Release()
{
	m_circleAoETex.Release();
}
