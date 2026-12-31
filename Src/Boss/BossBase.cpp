#include "BossBase.h"

void C_BossBase::SetPlayerClass(C_PlayerBase* a_pPlayer)
{
	m_pPlayer = a_pPlayer;
}

void C_BossBase::LoadTextureArray(const std::string& a_path)
{
	int i = 0;
	while (1)
	{
		int j = 0;
		vector<unique_ptr<KdTexture>> tempRow;
		while (1)
		{
			unique_ptr<KdTexture> tex = std::make_unique<KdTexture>();
			if(!tex->Load(a_path + "[" + std::to_string(i) + "][" + std::to_string(j) + "].png")) break;
			tempRow.push_back(std::move(tex));
			j++;
		}
		if(tempRow.empty()) break;
		m_textureArray.push_back(std::move(tempRow));
		i++;
	}
}

void C_BossBase::MatrixUpdate()
{
	m_pos += m_move;
	m_move.x = 0;

	m_mat = CalcDrawMatrix();
}

void C_BossBase::Gravity()
{
	m_move.y -= GRAVITY;
}

void C_BossBase::MapCollision()
{
	//if (m_move.y > CHIP_SIZE)m_move.y = CHIP_SIZE;
	if (m_pHit != nullptr) m_pHit->MapHitCheck(this);
	MatrixUpdate();
}

void C_BossBase::Update()
{
	m_effect.Update();
}

void C_BossBase::Draw()
{
	if (!m_bAlive)return;
	Math::Color color = { 1,1,1,1 };
	if (m_invincibleFrames > 0)color = { 0.5, 0.3, 0.3, 1 };

	m_mat = CalcDrawMatrix();
	if (m_textureArray.empty())
	{
		// 既存のボス・部位は従来の横並び画像をそのまま使用する。
		SHADER.m_spriteShader.SetMatrix(m_mat);
		SHADER.m_spriteShader.DrawTex(&m_texture, 0,0,
			&Math::Rectangle(m_texWidth * m_animationFrame, 0, m_texWidth, m_texHeight), &color);
	}
	else
	{
		// 配列の範囲外なら先頭のパターン・フレームを使う。
		const int pattern = m_animationPattern >= 0 && m_animationPattern < static_cast<int>(m_textureArray.size())
			? m_animationPattern : 0;
		const auto& frames = m_textureArray[pattern];
		if (!frames.empty())
		{
			const int frame = m_animationFrame >= 0 && m_animationFrame < static_cast<int>(frames.size())
				? m_animationFrame : 0;
			DrawTexFromTex(frames[frame].get(), m_mat, color);
		}
	}
	//DrawHitBox();
}

void C_BossBase::DrawAttackWarning(KdTexture* icon, bool mirrorWithFacing)
{
	if (!m_bAlive || m_hp <= 0 || icon == nullptr) return;
	const auto& info = icon->GetInfo();
	if (info.Width == 0 || info.Height == 0) return;

	const auto camera = m_pCamera != nullptr ? m_pCamera->GetPos() : Math::Vector2(0.0f, 0.0f);
	const float zoom = m_pCamera != nullptr ? m_pCamera->GetZoomSize() : 1.0f;
	constexpr int IconSize = 84;
	const Math::Color color(1.0f, 1.0f, 1.0f, 1.0f);
	// 呼び出し元が指定した画像だけを向きに合わせて反転する。
	const float mirror = mirrorWithFacing && m_lr < 0 ? -1.0f : 1.0f;
	const auto matrix = Math::Matrix::CreateScale(zoom * mirror, zoom, 1.0f)
		* Math::Matrix::CreateTranslation(
			(m_pos.x + (m_rect.right + 8.0f) * m_lr - camera.x) * zoom,
			(GetHitTop() + 34.0f - camera.y) * zoom, 0.0f);
	auto& sprite = SHADER.m_spriteShader;
	sprite.SetMatrix(matrix);
	const Math::Rectangle source(0, 0, static_cast<int>(info.Width), static_cast<int>(info.Height));
	// 攻撃に対応する画像一枚だけを描画し、共通の驚嘆符や図形は重ねない。
	sprite.DrawTex(icon, 0, 0, IconSize, IconSize, &source, &color, {0.5f, 0.5f});
	sprite.SetMatrix(Math::Matrix::Identity);
}

void C_BossBase::Init(C_Hit* a_pHit, C_Camera* a_pCamera, C_PlayerBase* a_pPlayer, C_UIManager* a_pUIManager, Math::Vector2 a_spawnPos)
{
	m_pos = a_spawnPos;
	m_move = { 0,0 };
	m_draw = { 0,0 };
	m_mainBoss = false;
	m_bAlive = true;
	m_angle = 0;
	m_animationCnt = 0;
	m_size = 1;
	m_lr = 1;
	m_animationCnt = 0;
	m_pUIManager = a_pUIManager;
	m_animationFrame = 0;
	m_animationPattern = 0;
	m_mainBoss = false;
	m_mat = CalcDrawMatrix();
	ResetAlreadyHit();
	SetHitClass(a_pHit);
	SetCameraClass(a_pCamera);
	SetPlayerClass(a_pPlayer);
	m_effect.Init(this, a_pUIManager);
}

void C_BossBase::Release()
{
	m_pos = { 0,0 };
	m_move = { 0,0 };
	m_draw = { 0,0 };
	m_bAlive = true;
	m_angle = 0;
	m_animationCnt = 0;
	m_size = 0;
	m_lr = 0;
	m_mat = Math::Matrix::Identity;
	m_hp = 0;
	m_atk = 0;
	m_invincibleFrames = 0;
	m_moveState = 0;
	m_moveSpeed = 5;
	m_pCamera = nullptr;
	m_pHit = nullptr;
	m_pPlayer = nullptr;
	m_texture.Release();
	m_animationCnt = 0;
	m_animationFrame = 0;
	m_animationPattern = 0;
	for (auto& col : m_textureArray)
	{
		for (auto& row : col)
		{
			if (row != nullptr) row->Release();
			row.reset();
		}
		col.clear();
	}
	m_textureArray.clear();
	for(auto parent : m_parents)
	{
		if(parent != nullptr) parent->Release();
		parent = nullptr;
	}
	m_parents.clear();
}

void C_BossBase::Animation(float a_speed, bool a_loop)
{
	float speed = fabsf(a_speed);
	int sign = GetSign(a_speed);
	int maxAnimationFrame = m_animationMaxFrame;
	if (!m_textureArray.empty())
	{
		if (m_animationPattern < 0 || m_animationPattern >= static_cast<int>(m_textureArray.size())) return;
		maxAnimationFrame = static_cast<int>(m_textureArray[m_animationPattern].size());
	}
	if (maxAnimationFrame <= 0) return;
	m_animationCnt += speed;
	if(m_animationCnt >= m_animationWait)
	{
		m_animationCnt = 0;
		m_animationFrame += sign;
		if(m_animationFrame >= maxAnimationFrame) m_animationFrame = a_loop ? 0 : maxAnimationFrame - 1;
		if (m_animationFrame < 0)
			m_animationFrame = a_loop ? maxAnimationFrame - 1 : 0;
	}
}

float C_BossBase::TakeDamage(int a_damage, bool a_bIsCritical, bool a_bIsGearDamage)
{
	if (!m_bAlive || a_damage <= 0|| m_pPlayer == nullptr)return 0;
	float damage =a_damage;
	if (a_bIsGearDamage) {
		damage = m_pPlayer->SkillDmageCalc(a_damage);
		m_pPlayer->OnSkillDamageGear(this, damage);
	}
	m_pPlayer->AddDealtDamage(damage);
	if (TryBlockIncomingHit())damage = 0;
	SetHp(m_hp - std::min((int)damage, m_hp));
	Math::Vector2 randomOffset = { static_cast<float>(rand() % 100 - 50), 0 };
	if (a_bIsGearDamage)m_pUIManager->CreateGearDamageUI(damage, m_pos + randomOffset + Math::Vector2{ 0, 48 }, m_pos.x - m_pPlayer->GetPos().x > 0 ? true : false , a_bIsCritical);
	else m_pUIManager->CreateDamageUI(damage, m_pos + randomOffset, m_pos.x - m_pPlayer->GetPos().x > 0 ? true : false, a_bIsCritical);
	m_invincibleFrames = 5;
	m_pPlayer->AddDealtDamage(damage);
	return damage;
}

bool C_BossBase::AddParent(C_BossBase* a_pParent)
{
	if (a_pParent == nullptr)return false;
	m_parents.push_back(a_pParent);
	return true;
}

void C_BossBase::SetHp(int a_hp)
{
	m_hp = std::max(0, a_hp);
	if (m_hp == 0)
	{
		const bool wasAlive = m_bAlive;
		m_bAlive = false;
		SetMove(0.0f, 0.0f);
		if (wasAlive) OnDeath();
	}
}

