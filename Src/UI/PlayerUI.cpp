#include "PlayerUI.h"
#include "UIManager.h"
#include "Application/TextureLoader.h"

void C_PlayerUI::Init(C_PlayerBase* a_pPlayer, C_UIManager* a_pUIManager)
{
	std::string path = "Src/UI/Texture/PlayerUI/";
	m_pPlayer = a_pPlayer;
	m_pUIManager = a_pUIManager;
	m_playerHpBaseTex.Load(path + "PlayerHpBase.png");
	m_playerHpFrameTex.Load(path + "PlayerHpFrame.png");
	m_playerHpGaugeTex.Load(path + "PlayerHpGauge.png");
	m_playerHpTailTex.Load(path + "PlayerHpTail.png");
	m_playerHpHeadTex.Load(path + "PlayerHpHead.png");
	m_slashTex.Load(path + "Slash.png");

	m_playerSkillFrameTex.Load(path + "PlayerSkillFrame.png");
	m_playerSkillBaseTex.Load(path + "PlayerSkillBase.png");
	m_playerSkillCDTex.Load(path + "PlayerSkillCD.png");
	m_playerSkillGaugeTex.Load(path + "PlayerSkillGauge.png");
	m_pPlayerSkillIconTex = a_pPlayer->GetSkillIconTex();
	m_playerSkillQKeyUITex.Load(path + "PlayerSkillQUI.png");
	m_playerSkillEKeyUITex.Load(path + "PlayerSkillEUI.png");
	m_playerSkillShiftKeyUITex.Load(path + "PlayerSkillShiftUI.png");

	m_growTex.Load(path + "Grow.png");

	m_renderTex.CreateRenderTarget(1280, 720);
}

void C_PlayerUI::Update()
{
	UpdateGrowEffect();
	UpdatePlayerHpGauge();
}

void C_PlayerUI::Draw()
{
	DrawGrowEffect();
	DrawPlayerHpGauge();
	DrawPlayerSkill();
	for(int i = 0; i < PLAYER_GEAR_NUM; i++)
	{
		if(m_pPlayer->GetPlayerGearOpen(i)) DrawPlayerGear(*(m_pPlayer->GetGear(i)), m_gearPosArray[i]);
	}
	DrawPlayerStatusBar();
}

void C_PlayerUI::DrawPlayerHpGauge()
{
	Math::Rectangle gaugeRect = CreateRectFromTex(&m_playerHpGaugeTex);
	Math::Rectangle headRect = CreateRectFromTex(&m_playerHpHeadTex);
	Math::Rectangle tailRect = CreateRectFromTex(&m_playerHpTailTex);
	//ゲージの長さを計算
	float healRatio = m_bufHeal / m_pPlayer->GetMAXHP();
	float dmgRatio = m_bufDmg / m_pPlayer->GetMAXHP();
	float gaugeWidth;
	float gaugeX;
	Math::Vector2 pos;

	//下地
	DrawTexFromTex(&m_playerHpBaseTex, m_hpGaugePos);

	Math::Color gaugeColor;
	//ダメージバッファ描画
	//このゲージは回復には敏感に反応し、ダメージには鈍感に反応する
	m_hpOffset = m_bufHeal > 0 ? headRect.width + tailRect.width : m_hpOffset * 0.9f;
	float gaugeOffset = max(m_hpOffset - tailRect.width, 0.0f);
	gaugeWidth = gaugeRect.width * dmgRatio + gaugeOffset;
	int headOffset = gaugeOffset <= 0 ? headRect.width - m_hpOffset : 0;
	gaugeX = -gaugeRect.width / 2.0f + gaugeWidth / 2.0f - tailRect.width;
	pos = { m_hpGaugePos.x - gaugeRect.width / 2.0f + gaugeWidth + (headRect.width - headOffset) / 2.0f - tailRect.width, m_hpGaugePos.y };
	gaugeColor = m_bufDmg > m_pPlayer->GetHP() ? Math::Color{ 0.7,0,0,1 } : Math::Color{ 0.5, 1.7,0.5,1 };
	//DrawTexFromTex(&m_playerHpHeadTex, pos, { 1.0f, 1.0f }, 0.0f, gaugeColor);
	SHADER.m_spriteShader.SetMatrix(CreateMat(pos));
	SHADER.m_spriteShader.DrawTex(&m_playerHpHeadTex, 0, 0, &Math::Rectangle(headOffset, 0, headRect.width - headOffset, headRect.height), &gaugeColor);
	SHADER.m_spriteShader.SetMatrix(Math::Matrix::CreateTranslation(m_hpGaugePos.x + gaugeX, m_hpGaugePos.y, 0.0f));
	//1ドットずれてしまうので+1
	SHADER.m_spriteShader.DrawTex(&m_playerHpGaugeTex, 0, 0, &Math::Rectangle(0, 0, gaugeWidth + 1, gaugeRect.height), &gaugeColor);

	//回復バッファ描画
	//このゲージはダメージには敏感に反応し、回復には鈍感に反応する
	if (m_pPlayer->GetHP() <= 0)goto DrawGaugeEnd;
	gaugeWidth = gaugeRect.width * healRatio;
	gaugeX = -gaugeRect.width / 2.0f + gaugeWidth / 2.0f;
	//色調整
	gaugeColor = { Clamp((1 - healRatio) * 2, 1, 0), Clamp(healRatio * 2, 1, 0), 0, 1 };

	//ゲージの描画
	pos = { m_hpGaugePos.x - gaugeRect.width / 2.0f - tailRect.width / 2.0f, m_hpGaugePos.y };
	DrawTexFromTex(&m_playerHpTailTex, pos, { 1.0f, 1.0f }, 0.0f, gaugeColor);
	SHADER.m_spriteShader.SetMatrix(Math::Matrix::CreateTranslation(m_hpGaugePos.x + gaugeX, m_hpGaugePos.y, 0.0f));
	//1ドットずれてしまうので+1
	SHADER.m_spriteShader.DrawTex(&m_playerHpGaugeTex, 0, 0, &Math::Rectangle(0, 0, gaugeWidth + 1, gaugeRect.height), &gaugeColor);
	pos = { m_hpGaugePos.x - gaugeRect.width / 2.0f + gaugeWidth + headRect.width / 2.0f, m_hpGaugePos.y };
	DrawTexFromTex(&m_playerHpHeadTex, pos, { 1.0f, 1.0f }, 0.0f, gaugeColor);
DrawGaugeEnd:;
	//ゲージの目盛り描画
	SHADER.m_spriteShader.SetMatrix(Math::Matrix::Identity);
	for (int i = 0; i <= m_pPlayer->GetMAXHP(); i += 10)
	{
		int x = m_hpGaugePos.x - gaugeRect.width / 2.0f + (gaugeRect.width * i / m_pPlayer->GetMAXHP());
		int thic = i % m_hpScaleLine == 0 ? 1 : 1;
		float alpha = i % m_hpScaleLine == 0 ? 0.4f : 0.2f;
		thic = i % m_hpBorderLine == 0 && i != 0 ? 2 : thic;
		int y = thic == 1 && alpha <= 0.2f ? m_hpGaugePos.y + gaugeRect.height / 6 : m_hpGaugePos.y;
		int length = thic == 1 && alpha <= 0.2f ? gaugeRect.height / 3 : gaugeRect.height / 2;
		//alpha = i % m_hpBorderLine == 0 && i != 0 ? 0.6f : alpha;
		SHADER.m_spriteShader.DrawBox(x, y, thic, length, &Math::Color{ 0,0,0,alpha });
	}
	//枠の描画
	DrawTexFromTex(&m_playerHpFrameTex, m_hpGaugePos, { 1.0f, 1.0f }, 0.0f);
	//数字の描画
	if (m_pPlayer->GetHP() >= 100) {
		m_pUIManager->CreateNumberUI("PuiHP", m_pPlayer->GetHP(), {(float)(m_hpGaugePos.x - 55), m_hpGaugePos.y}, {0.6f, 0.6f}, gaugeColor, {0, 0, 0, 1}, 1.0f, false);
	}
	else if (m_pPlayer->GetHP() >= 10) {
		m_pUIManager->CreateNumberUI("PuiHP", m_pPlayer->GetHP(), { (float)(m_hpGaugePos.x - 55 + (28 * 0.6)), m_hpGaugePos.y }, { 0.6f, 0.6f }, gaugeColor, { 0, 0, 0, 1 }, 1.0f, false);

	}
	else {
		m_pUIManager->CreateNumberUI("PuiHP", m_pPlayer->GetHP(), { (float)(m_hpGaugePos.x - 55 + (28 * 0.6 * 2)), m_hpGaugePos.y }, { 0.6f, 0.6f }, gaugeColor, { 0, 0, 0, 1 }, 1.0f, false);
	}
	DrawTexFromTex(&m_slashTex, { m_hpGaugePos.x, m_hpGaugePos.y }, { 0.6f, 0.6f }, 0.0f, gaugeColor);
	m_pUIManager->CreateNumberUI("PuiMaxHP", m_pPlayer->GetMAXHP(), { m_hpGaugePos.x + 15, m_hpGaugePos.y }, { 0.6f, 0.6f }, gaugeColor, { 0, 0, 0, 1 }, 1.0f, false);
}

void C_PlayerUI::UpdatePlayerHpGauge()
{
	//HPゲージの更新
	if (m_bufHeal == m_bufDmg && m_bufDmg == m_pPlayer->GetHP())return;
		m_bufDmg = max((m_bufDmg - m_pPlayer->GetHP()) * 0.9f, 0.0f) + float(m_pPlayer->GetHP());
		m_bufHeal = min((m_bufHeal - m_pPlayer->GetHP()) * 0.9f, 0.0f) + float(m_pPlayer->GetHP());
}

void C_PlayerUI::DrawPlayerSkill()
{
	//クールダウンゲージのサイズを計算
	float skillCDGauge = m_pPlayer->GetSkillCD() / m_pPlayer->GetSkillCalcCD();
	skillCDGauge = Clamp(skillCDGauge, 1.0f, 0.0f);
	float cdNum = m_pPlayer->GetSkillCD() / 60.0;
	//下地を描画
	DrawTexFromTex(&m_playerSkillBaseTex, m_skillGaugePos);
	//スキルアイコンの色をアクティブかどうかで変える
	Math::Color CDColor = skillCDGauge > 0 ? INVALID_COLOR : VALID_COLOR;
	m_pPlayerSkillIconTex = m_pPlayer->GetSkillIconTex();
	DrawTexFromTex(m_pPlayerSkillIconTex, m_skillGaugePos, { 1.0f, 1.0f }, 0.0f, CDColor);

	Math::Rectangle cdRect = CreateRectFromTex(&m_playerSkillCDTex);
	Math::Matrix mat = CreateMat({ m_skillGaugePos.x, m_skillGaugePos.y - (cdRect.height * (1 - skillCDGauge) / 2.0f) }, { 1,1 }, 180.0f);
	SHADER.m_spriteShader.SetMatrix(mat);
	SHADER.m_spriteShader.DrawTex(&m_playerSkillCDTex, 0, 0, &Math::Rectangle(0, 0, cdRect.width, cdRect.height * skillCDGauge), &Math::Color(1.0f, 1.0f, 1.0f, 0.4f));
	DrawTexFromTex(&m_playerSkillFrameTex, m_skillGaugePos);
	//keyUIの描画
	if (!m_pPlayer->GetGear(0)->get()->GetPassiveOnly())DrawTexFromTex(&m_playerSkillQKeyUITex, { m_gearAPos.x , m_gearAPos.y + 42 });
	if (!m_pPlayer->GetGear(1)->get()->GetPassiveOnly())DrawTexFromTex(&m_playerSkillEKeyUITex, { m_gearBPos.x , m_gearBPos.y + 42 });
	DrawTexFromTex(&m_playerSkillShiftKeyUITex, {m_skillGaugePos.x, m_skillGaugePos.y+42});
	//CDタイマー(数字)の描画
	if (cdNum > 1 && cdNum < 10) {
		m_pUIManager->CreateNumberUI("PuiSkillCD", cdNum, m_skillGaugePos, { 0.7f, 0.7f }, { 0.662, 0.662, 0.662, 1 }, { 0, 0, 0, 1 }, 1.0f, false);
	}
	else if (cdNum > 0)
	{
		m_pUIManager->CreateNumberUI("PuiSkillCD", cdNum, { m_skillGaugePos.x - 11, m_skillGaugePos.y }, { 0.7f, 0.7f }, { 0.662, 0.662, 0.662, 1 }, { 0, 0, 0, 1 }, 1.0f, true);
	}
}

void C_PlayerUI::DrawPlayerGear(std::unique_ptr<C_GearBase>& a_pGear, Math::Vector2 a_pos)
{
	if (!a_pGear)return;
	C_GearBase* gear = a_pGear.get();
	string key = "PuiGearCD" + to_string(reinterpret_cast<std::uintptr_t>(gear));
	//クールダウンとアクティブゲージのサイズを計算
	float gearCDGaugeRatio;
	Math::Color CDIconColor;
	float fanRatio;
	float cdNum;
	float effectTimeNum;
	//ギアがパッシブ専用かどうかでゲージの計算を変える
	if (gear->GetPassiveOnly())
	{
		const float cooldownMax = gear->GetCalcPassiveCDMax();
		gearCDGaugeRatio = cooldownMax > 0.0f ? Clamp(gear->GetPassiveCD() / cooldownMax, 1.0f, 0.0f) : 0.0f;
		if (!gear->GetHavePassiveCD())gearCDGaugeRatio = 0;
		CDIconColor = gear->GetPassiveCD() == 0 ? VALID_COLOR : INVALID_COLOR;
		if (!gear->GetHavePassiveCD())CDIconColor = VALID_COLOR;
		const float timerMax = gear->GetPassiveTimerMax();
		fanRatio = timerMax > 0.0f ? Clamp(gear->GetPassiveTimer() / timerMax, 1.0f, 0.0f) : 0.0f;
		effectTimeNum = gear->GetPassiveTimer() / 60.0;
		if (gear->GetPassiveTimerMax() <= 0 && gear->GetWhilePassive())
		{
			fanRatio = 1;
			effectTimeNum = 0;
		}
		cdNum = gear->GetPassiveCD() / 60.0;
	}
	else
	{
		const float cooldownMax = gear->GetCalcActiveCDMax();
		gearCDGaugeRatio = cooldownMax > 0.0f ? Clamp(gear->GetActiveCD() / cooldownMax, 1.0f, 0.0f) : 0.0f;
		CDIconColor = gear->GetActiveCD() > 0 || gear->GetWhileActive() ? INVALID_COLOR : VALID_COLOR;
		if (!gear->GetWaitActiveTimer())CDIconColor = gear->GetActiveCD() == 0 ? VALID_COLOR : INVALID_COLOR;
		const float timerMax = gear->GetActiveTimerMax();
		fanRatio = timerMax > 0.0f ? Clamp(gear->GetActiveTimer() / timerMax, 1.0f, 0.0f) : 0.0f;
		effectTimeNum = gear->GetActiveTimer() / 60.0;
		cdNum = gear->GetActiveCD() / 60.0;
	}

	//枠のの色を計算（加算合成で色が飛ばないように）
	Math::Color frameColor = fanRatio > 0 ? INVALID_COLOR : VALID_COLOR;
	//ギアの発光エフェクトの制御
	int address = reinterpret_cast<std::uintptr_t>(&a_pGear);

	auto itr = m_grow.find(address);
	if (fanRatio > 0)
	{
		//ギアのアドレスを取得して、発光エフェクトのコンテナに登録されているか確認する。
		//されていなければ登録する。されていれば、発光エフェクトの目標サイズを最大にする。	
		if (itr == m_grow.end()) AddGrowEffect(address, a_pos);
		else itr->second.destSize = 1.0f;
	}
	else
	{
		//ギアのアドレスが既に登録されていて、アクティブタイマーの描画がないなら目標サイズを0にして、発光エフェクトを消す
		if (itr != m_grow.end())itr->second.destSize = 0.0f;
	}
	//下地の描画
	DrawTexFromTex(&m_playerSkillBaseTex, a_pos);
	//プレイヤーからもらったギアのアイコンを描画
	DrawTexFromTex(gear->GetGearIconTex(), a_pos, { 1.0f, 1.0f }, 0.0f, CDIconColor);
	//クールダウンゲージの描画
	Math::Rectangle cdRect = CreateRectFromTex(&m_playerSkillCDTex);
	Math::Matrix mat;
	mat = CreateMat({ a_pos.x, a_pos.y - (cdRect.height * (1 - gearCDGaugeRatio) / 2.0f) }, { 1,1 }, 180.0f);
	SHADER.m_spriteShader.SetMatrix(mat);
	SHADER.m_spriteShader.DrawTex(&m_playerSkillCDTex, 0, 0, &Math::Rectangle(0, 0, cdRect.width, cdRect.height * gearCDGaugeRatio), &Math::Color(1.0f, 1.0f, 1.0f, 0.4f));
	//CDタイマー(数字)の描画
	if (effectTimeNum > 0) goto EndCDNum;
	if (cdNum > 1 && cdNum < 10) {
		m_pUIManager->CreateNumberUI(key, cdNum, a_pos, { 0.7f, 0.7f }, { 0.662, 0.662, 0.662, 1 }, { 0, 0, 0, 1 }, 1.0f, false);
	}
	else if (cdNum >= 10)
	{
		m_pUIManager->CreateNumberUI(key, cdNum, { a_pos.x - 11, a_pos.y }, { 0.7f, 0.7f }, { 0.662, 0.662, 0.662, 1 }, { 0, 0, 0, 1 }, 1.0f, false);
	}
	else if (cdNum > 0)
	{
		m_pUIManager->CreateNumberUI(key, cdNum, { a_pos.x - 11, a_pos.y }, { 0.7f, 0.7f }, { 0.662, 0.662, 0.662, 1 }, { 0, 0, 0, 1 }, 1.0f, true);
	}
EndCDNum:;
	//アクティブタイマー(数字)の描画
	if (effectTimeNum > 1 && effectTimeNum < 10)
	{
		m_pUIManager->CreateNumberUI(key, effectTimeNum, a_pos, { 0.7f, 0.7f }, { 1, 0.662, 0, 1 }, { 0, 0, 0, 1 }, 1.0f, false);
	}
	else if(effectTimeNum >= 10)
	{
		m_pUIManager->CreateNumberUI(key, effectTimeNum, { a_pos.x - 11, a_pos.y }, { 0.7f, 0.7f }, { 1, 0.662, 0, 1 }, { 0, 0, 0, 1 }, 1.0f, false);
	}
	else if (effectTimeNum > 0)
	{
		m_pUIManager->CreateNumberUI(key, effectTimeNum, { a_pos.x - 11, a_pos.y }, { 0.7f, 0.7f }, { 1, 0.662, 0, 1 }, { 0, 0, 0, 1 }, 1.0f, true);
	}
	//枠線の描画
	DrawTexFromTex(&m_playerSkillFrameTex, a_pos, { 1.0f, 1.0f }, 0.0f, frameColor);
	//画像の扇形切り取りでアクティブタイマーを表現し、レンダーテクスチャに描画する
	CreateFanTex(&m_playerSkillGaugeTex, &m_renderTex, CreateRectFromTex(&m_playerSkillGaugeTex), 360 * fanRatio);
	//レンダーテクスチャを加算合成で描画する
	D3D.SetBackBuffer();
	D3D.SetBlendState(BlendMode::Add);
	DrawTexFromTex(&m_renderTex, a_pos, { 1.0f, 1.0f }, 0.0f, Math::Color{ 1.0f, 0.5f, 0.0f, 1.0f });
	D3D.SetBlendState(BlendMode::Alpha);
	if(gear->GetUseGearCnt())
	{
		string tag = std::string("gearCnt") + std::to_string(reinterpret_cast<std::uintptr_t>(gear));
		m_pUIManager->CreateGearStatusUI(tag, gear->GetGearCnt(), { a_pos.x + 20, a_pos.y - 20 }, { 0.5f, 0.5f }, { 1.0f, 1.0f, 1.0f, 1 }, { 0, 0, 0, 1 }, 1.0f, false,false);
		m_pUIManager->GetNumberUIMap(tag)->Draw();
		//m_pUIManager->CreateNumberUI(tag, gear->GetGearCnt(), { a_pos.x + 20, a_pos.y - 20 }, { 0.5f, 0.5f }, { 1.0f, 1.0f, 1.0f, 1 }, { 0, 0, 0, 1 }, 1.0f, false);
	}
}


void C_PlayerUI::DrawPlayerStatusBar()
{
	for(auto itr = m_statusBarOrder.begin(); itr != m_statusBarOrder.end();)
	{
		float fanRatio = *m_statusBar[*itr].time / *m_statusBar[*itr].maxTime;
		if (fanRatio <= 0 || !m_statusBar[*itr].pTex)
		{
			m_statusBar.erase(*itr);
			itr = m_statusBarOrder.erase(itr);
			continue;
		}
		Math::Vector2 pos = { m_statusBarHeadPos.x + (itr - m_statusBarOrder.begin()) * 32, m_statusBarHeadPos.y };
		DrawTexFromTex(*m_statusBar[*itr].pTex.get(), pos, { 0.4f, 0.4f }, 0.0f, Math::Color{ 0.8f, 0.8f, 0.8f, 1.0f });
		CreateFanTex(&m_playerSkillCDTex, &m_renderTex, CreateRectFromTex(&m_playerSkillCDTex), 360 * fanRatio);
		D3D.SetBlendState(BlendMode::Add);
		DrawTexFromTex(&m_renderTex, pos, { 0.4f, 0.4f }, 0.0f, Math::Color{ 1.0f, 1.0f, 1.0f, 0.2f });
		D3D.SetBlendState(BlendMode::Alpha);
		if (m_statusBar[*itr].cnt != nullptr)
		{
			string tag = m_statusBar.find(*itr)->first;
			m_pUIManager->CreateGearStatusUI(tag, *m_statusBar[*itr].cnt, { pos.x + 7, pos.y - 7 }, { 0.3f, 0.3f }, { 1.0f, 1.0f, 1.0f, 1 }, { 0, 0, 0, 1 }, 1.0f, false, false);
			m_pUIManager->GetNumberUIMap(tag)->Draw();
			//m_pUIManager->CreateNumberUI(tag, *m_statusBar[*itr].cnt, { pos.x + 7, pos.y - 7 }, { 0.3f, 0.3f }, { 1.0f, 1.0f, 1.0f, 1 }, { 0, 0, 0, 1 }, 1.0f, false);
		}
		++itr;
	}
}

void C_PlayerUI::AddStatusChip(string a_tag, KdTexture* a_pTex, float* a_maxTime, float* a_time, int* a_cnt)
{
	if(m_statusBar.find(a_tag) == m_statusBar.end())
	{
		std::shared_ptr<KdTexture*> sharedTex = std::make_shared<KdTexture*>(a_pTex);
		S_StatusChip chip{ sharedTex, a_maxTime, a_time, a_cnt };
		m_statusBar.emplace(a_tag, chip);
		m_statusBarOrder.push_back(a_tag);
	}
}

void C_PlayerUI::RemoveStatusChip(string a_tag)
{
	if (m_statusBar.find(a_tag) != m_statusBar.end())
	{
		m_statusBar.erase(a_tag);
		auto itr = std::find(m_statusBarOrder.begin(), m_statusBarOrder.end(), a_tag);
		if (itr != m_statusBarOrder.end())
		{
			m_statusBarOrder.erase(itr);
		}
	}
}

void C_PlayerUI::DrawGrowEffect()
{
	//発光エフェクトの描画
	D3D.SetBlendState(BlendMode::Add);
	for (auto& g : m_grow)
	{
		for (int i = 0;i < lightNum;i++)
		{
			//各光源の描画
			DrawTexFromTex(&m_growTex, g.second.pos, g.second.light[i].scale * g.second.size, g.second.light[i].deg, g.second.light[i].color);
		}
	}
	D3D.SetBlendState(BlendMode::Alpha);
}

void C_PlayerUI::UpdateGrowEffect()
{
	//発光エフェクトの更新
	for (auto itr = m_grow.begin(); itr != m_grow.end();)
	{
		//発光エフェクトのサイズを目標サイズに近づける
		itr->second.size = itr->second.destSize + (itr->second.size - itr->second.destSize) * 0.98f;
		if (itr->second.size < 0.5)
		{
			//発光エフェクトのサイズが小さくなったら削除
			itr = m_grow.erase(itr);
			continue;
		}
		for (int i = 0;i < lightNum;i++)
		{
			//各光源の角度を更新
			if (i < lightNum / 2)itr->second.light[i].deg += 1.0f;
			else itr->second.light[i].deg -= i == lightNum - 1 ? 1.0f : 2.0f;
			if (itr->second.light[i].deg > 360.0f)itr->second.light[i].deg -= 360.0f;
			itr->second.light[i].scale.x = 1.0f + sinf(ToRadians(itr->second.light[i].deg)) * 0.2f;
			itr->second.light[i].scale.y = 0.8f;
		}
		//ループ内でコンテナを削除するため、イテレータを進めるのは最後に行う
		++itr;
	}
}

void C_PlayerUI::AddGrowEffect(int a_addres,Math::Vector2 a_pos)
{
	//発光エフェクトを追加する
	//初期化をしたgrowを作成し、コンテナに追加する
	S_Grow grow;
	grow.pos = a_pos;
	grow.size = 0.7f;
	grow.destSize = 1.0f;
	for (int i = 0;i < lightNum;i++)
	{
		grow.light[i].deg = (360.0f / lightNum) * i;
		grow.light[i].scale = { 1.0f, 0.2f };
		grow.light[i].color = Math::Color{1.0f, 0.5f, 0.0f, 1.0f};
	}
	m_grow.emplace(a_addres, grow);
}

void C_PlayerUI::Release()
{
	m_playerHpBaseTex.Release();
	m_playerHpFrameTex.Release();
	m_playerHpGaugeTex.Release();
	m_playerHpHeadTex.Release();
	m_playerHpTailTex.Release();

	m_playerSkillFrameTex.Release();
	m_playerSkillBaseTex.Release();
	m_playerSkillGaugeTex.Release();
	m_growTex.Release();
	m_renderTex.Release();
}