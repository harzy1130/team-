#include "ParticleManager.h"

C_ParticleManager::C_ParticleManager()
	: m_pMap(nullptr)
	, m_pPlayer(nullptr)
	, m_pCamera(nullptr)
	, m_pChipTex(nullptr)
	, m_pGrainTex(nullptr)
	, m_pAtkUpTex(nullptr)
	, m_pDefUpTex(nullptr)
	, m_pSmokeTex(nullptr)
{
}

void C_ParticleManager::Init(C_Map* a_pMap, C_PlayerBase* a_pPlayer, C_Camera* a_pCamera)
{
	srand(time(0));
	m_pCamera = a_pCamera;
	m_pMap = a_pMap;
	m_pPlayer = a_pPlayer;
	m_pEffect = m_pPlayer->GetEffect();

	LoadConfig();
}

void C_ParticleManager::Update()
{
	UpdatePlayer();
	UpdateEmitter();
	UpdateParticle();
}

void C_ParticleManager::FrontDrawParticle()
{
	for (auto& particle : m_particles)
	{
		if (particle.drawLayer != 1)continue;
		DrawParticle(particle);
	}
}
void C_ParticleManager::BackDrawParticle()
{
	for (auto& particle : m_particles)
	{
		if (particle.drawLayer != 2)continue;
		DrawParticle(particle);
	}
}

void C_ParticleManager::SetTexture(KdTexture* a_pChipTex, KdTexture* a_pGrainTex, KdTexture* a_pAtkUpTex, KdTexture* a_pDefUpTex, KdTexture* a_pSmokeTex, KdTexture* a_pHealTex, KdTexture* a_pBurnTex)
{
	m_pChipTex = a_pChipTex;
	m_pGrainTex = a_pGrainTex;
	m_pAtkUpTex = a_pAtkUpTex;
	m_pDefUpTex = a_pDefUpTex;
	m_pSmokeTex = a_pSmokeTex;
	m_pHealTex = a_pHealTex;
	m_pBurnTex = a_pBurnTex;
}

void C_ParticleManager::LoadConfig()
{
	std::ifstream ifs("Src/Particle/configData.csv");
	if (ifs.fail())return;
	string text, text2;
	vector<string> vec{};
	getline(ifs, text);
	while (getline(ifs, text))
	{
		istringstream iss(text);
		while (getline(iss, text2, ','))
		{
			vec.push_back(text2);
		}
		KdTexture* tex = nullptr;
		if (vec[1] == "chip")tex = m_pChipTex;
		else if (vec[1] == "grain")tex = m_pGrainTex;
		else if (vec[1] == "atkUp")tex = m_pAtkUpTex;
		else if (vec[1] == "defUp")tex = m_pDefUpTex;
		else if (vec[1] == "smoke")tex = m_pSmokeTex;
		else if (vec[1] == "heal")tex = m_pHealTex;
		else if (vec[1] == "burn")tex = m_pBurnTex;

		BlendMode blend = BlendMode::Alpha;
		if (vec[2] == "Alpha")blend = BlendMode::Alpha;
		else if (vec[2] == "Add")blend = BlendMode::Add;
		else if (vec[2] == "Stencil")blend = BlendMode::Stencil;

		Math::Color color = { stof(vec[3]),stof(vec[4]),stof(vec[5]),1.0f };
		Math::Rectangle rect = { stol(vec[6]),stol(vec[7]),stol(vec[8]),stol(vec[9]) };

		S_Config config;
		config.type = static_cast<ParticleType>(stoi(vec[0]));
		config.tex = tex;
		config.color = color;
		config.size = { stol(vec[8]),stol(vec[9]) };
		config.rect = rect;
		config.blend = blend;
		config.randomOffsetX = { stof(vec[10]),stof(vec[11]) };
		config.randomOffsetY = { stof(vec[12]),stof(vec[13]) };
		config.randomOffsetRiseSpeed = { stof(vec[14]),stof(vec[15]) };
		config.randomOffsetSpeed = { stof(vec[16]),stof(vec[17]) };
		config.randomOffsetAngle = { stof(vec[18]),stof(vec[19]) };
		config.acceleration = { stof(vec[20]),stof(vec[21]) };
		config.initialSpeed = stof(vec[22]);
		config.launchAngle = stof(vec[23]);
		config.drawInitialAngle = stof(vec[24]);
		config.rotateSpeed = stof(vec[25]);
		config.amplitude = stof(vec[26]);
		config.amplitudeSpeed = stof(vec[27]);
		config.alphaStart = stof(vec[28]);
		config.alphaEnd = stof(vec[29]);
		config.scale = { stof(vec[30]),stof(vec[31]) };
		config.randomScale = { stof(vec[32]),stof(vec[33]) };
		config.scaleStart = stof(vec[34]);
		config.scaleEnd = stof(vec[35]);
		config.lifeSpan = stof(vec[36]);
		config.generateNum = stoi(vec[37]);
		config.generateTime = stoi(vec[38]);
		config.generateInterval = stoi(vec[39]);
		config.drawLayer = stoi(vec[40]);
		config.IsFollow = vec[41] == "TRUE" ? true : false;
		config.rotate = vec[42] == "TRUE" ? true : false;
		config.IsRepeat = vec[43] == "TRUE" ? true : false;
		m_config.push_back(config);
		vec.clear();
	}
	ifs.close();
}

void C_ParticleManager::UpdatePlayer()
{
	bool jump = m_pPlayer->GetJumpFlg();
	bool moveRight = m_pPlayer->GetMove().x > 0;
	bool moveLeft = m_pPlayer->GetMove().x < 0;
	bool moveStop = m_pPlayer->GetMove().x == 0;
	bool dush = GetAsyncKeyState(VK_SHIFT) & 0x8000;
	bool landing;
	bool AtkUp = m_pEffect->GetAtkUp();
	//毒状態かどうかではなく、毒にかかった瞬間が欲しい
	bool poisning = m_pEffect->GetPoison();
	bool poisning2 = GetAsyncKeyState('P') & 0x8000;
	bool DefUp = GetAsyncKeyState('I') & 0x8000;
	bool heal = GetAsyncKeyState('H') & 0x8000;
	bool burn = m_pEffect->GetCombustion();
	bool burn2 = GetAsyncKeyState('C') & 0x8000;
	bool AtkDown = GetAsyncKeyState('O') & 0x8000;


	//着地のときのパーティクル
	UpdateEmitterRequest(ParticleType::dust, (moveLeft || moveRight) && !jump, { m_pPlayer->GetPos().x,m_pPlayer->GetPos().y - 60.0f }, m_pPlayer->GetMove(), GetPlayerDirection());
	UpdateEmitterRequest(ParticleType::atkUp, AtkUp, m_pPlayer->GetPos(), { 0,0 }, 0);
	UpdateEmitterRequest(ParticleType::atkUp2, AtkUp, m_pPlayer->GetPos(), { 0,0 }, 0);

	UpdateEmitterRequest(ParticleType::defUp1, DefUp, m_pPlayer->GetPos(), { 0,0 }, 0);
	UpdateEmitterRequest(ParticleType::defUp2, DefUp, m_pPlayer->GetPos(), { 0,0 }, 0);

	UpdateEmitterRequest(ParticleType::poison, poisning, m_pPlayer->GetPos(), { 0,0 }, 0);
	UpdateEmitterRequest(ParticleType::poison2, poisning, m_pPlayer->GetPos(), { 0,0 }, 0);

	//UpdateEmitterRequest(ParticleType::heal, debug, m_pPlayer->GetPos(), { 0,0 }, 0);
	//UpdateEmitterRequest(ParticleType::heal2, debug, { m_pPlayer->GetPos() .x,m_pPlayer->GetPos() .y+20}, {0,0}, 0);
	UpdateEmitterRequest(ParticleType::burn, burn, m_pPlayer->GetPos(), { 0,0 }, 0);

	UpdateEmitterRequest(ParticleType::atkDown, AtkDown, m_pPlayer->GetPos(), { 0,0 }, 0);
	UpdateEmitterRequest(ParticleType::atkDown2, AtkDown, m_pPlayer->GetPos(), { 0,0 }, 0);

	UpdateEmitterRequest(ParticleType::rock, heal, { m_pPlayer->GetPos().x,m_pPlayer->GetPos().y - 60 }, { 0,0 }, 145);
	if (heal)
	{
		debug = true;
	}
	if (debug == true)
	{
		count--;
	}
	if (count <= 0)
	{
		debug = false;
		count = Dtime;
	}


}

void C_ParticleManager::startEmitter(ParticleType a_type, Math::Vector2 a_pos, float direction)
{
	const auto* config = GetConfig(a_type);
	if (config == nullptr)return;

	S_Emitter emitter;
	emitter.type = config->type;
	emitter.pos = a_pos;
	emitter.elapsedTime = 0;
	emitter.sourceAngle = direction;
	emitter.generateIntervalTime = 0;
	emitter.IsActive = true;
	emitter.IsRepeat = config->IsRepeat;
	emitter.IsFollow = config->IsFollow;
	m_emitter.push_back(emitter);
}

void C_ParticleManager::spawnParticle(ParticleType a_type, Math::Vector2 a_pos, float direction)
{
	const auto* config = GetConfig(a_type);

	float randomOffsetX = (config->randomOffsetX.second + Rnd() * (config->randomOffsetX.first - config->randomOffsetX.second));
	float randomOffsetY = (config->randomOffsetY.second + Rnd() * (config->randomOffsetY.first - config->randomOffsetY.second));
	float randomOffsetSpeed = (config->randomOffsetSpeed.first + Rnd() * (config->randomOffsetSpeed.second - config->randomOffsetSpeed.first));
	float randomOffsetAngle = (config->randomOffsetAngle.first + Rnd() * (config->randomOffsetAngle.second - config->randomOffsetAngle.first));
	float randomOffsetRiseSpeed = (config->randomOffsetRiseSpeed.first + Rnd() * (config->randomOffsetRiseSpeed.second - config->randomOffsetRiseSpeed.first));
	float speed = config->initialSpeed + randomOffsetSpeed;
	float angle = config->launchAngle + randomOffsetAngle + direction;

	S_Particle particle;
	particle.type = a_type;
	particle.pos = { a_pos.x + randomOffsetX,   a_pos.y + randomOffsetY };
	particle.BasePos = particle.pos;
	particle.move = { speed * cos(DirectX::XMConvertToRadians(angle)),speed * sin(DirectX::XMConvertToRadians(angle)) + randomOffsetRiseSpeed };
	particle.size = config->size;
	particle.currentAcceleration = config->acceleration;
	particle.angle = config->drawInitialAngle;
	particle.angleSpeed = config->rotateSpeed;
	particle.alpha = config->alphaStart;
	particle.lifeSpan = config->lifeSpan;
	particle.scale = config->scaleStart;
	particle.IsActive = true;
	particle.data = 0;
	particle.age = 0;
	particle.drawLayer = config->drawLayer;
	particle.startPhase = Rnd() * 360;

	m_particles.push_back(particle);
}

void C_ParticleManager::UpdateEmitter()
{
	for (auto& emitter : m_emitter)
	{
		const auto config = GetConfig(emitter.type);
		if (!emitter.IsActive)continue;


		emitter.generateIntervalTime--;
		if (emitter.generateIntervalTime <= 0)
		{
			for (int i = 0;i < config->generateNum;i++)
			{
				spawnParticle(emitter.type, emitter.pos, emitter.sourceAngle);
			}
			emitter.generateIntervalTime = config->generateInterval;
		}

		emitter.elapsedTime++;
		if (emitter.elapsedTime >= config->generateTime)
		{
			if (!emitter.IsRepeat)emitter.IsActive = false;
		}
	}
}

void C_ParticleManager::UpdateEmitterRequest(ParticleType a_type, bool IsRequested, Math::Vector2 a_pos, Math::Vector2 a_move, float direction)
{
	const auto config = GetConfig(a_type);
	if (config == nullptr)return;

	// すでに再生中のエミッターがある場合は何もしない
	// ただし、IsRepeatがtrueの場合は再生中でも再度開始する
	// 逆に、IsRepeatがfalseの場合は再生中のエミッターがある場合は何もしない
	if (IsRequested)
	{
		for (auto& emitter : m_emitter)
		{
			if (emitter.type == a_type)
			{
				if (config->IsFollow)emitter.pos = a_pos;
				emitter.sourceAngle = direction;
				if (a_type == ParticleType::dust)
				{
					if (a_move.x > 0)emitter.pos.x -= PTEX_RADIUS;
					else if (a_move.x < 0)emitter.pos.x += PTEX_RADIUS;
				}
			}
		}
		if (config->IsRepeat)
		{
			if (!IsPlaying(a_type))startEmitter(a_type, a_pos, direction);
		}
		else
		{
			if (std::find(m_playedTypes.begin(), m_playedTypes.end(), a_type) == m_playedTypes.end())
			{
				startEmitter(a_type, a_pos, direction);
				m_playedTypes.push_back(a_type);
			}
		}
	}
	else
	{
		for (auto& emitter : m_emitter)
		{
			if (emitter.type == a_type && emitter.IsRepeat)
			{
				emitter.IsActive = false;
			}
		}

		m_playedTypes.erase(std::remove_if(m_playedTypes.begin(), m_playedTypes.end(),
			[a_type](const ParticleType& a_playedTypes)
			{
				return a_playedTypes == a_type;
			}), m_playedTypes.end());
	}
}

void C_ParticleManager::UpdateParticle()
{
	for (auto& particle : m_particles)
	{
		const auto config = GetConfig(particle.type);
		if (config == nullptr)return;

		if (particle.lifeSpan >= 0)
		{
			if (particle.type == ParticleType::dust)particle.data = GetUnderChip(particle.pos);
			particle.move += particle.currentAcceleration;
			particle.pos += particle.move;
			particle.BasePos += particle.move;
			particle.angle += particle.angleSpeed;
			particle.size = config->size;
			float progress = 1.0f - particle.lifeSpan / config->lifeSpan;
			progress = Clamp(progress, 1.0f, 0.0f);
			particle.alpha = config->alphaStart + (config->alphaEnd - config->alphaStart) * progress;
			particle.scale = config->scaleStart + (config->scaleEnd - config->scaleStart) * progress;

			if (particle.type == ParticleType::heal2)
			{
				//particle.pos = m_pPlayer->GetPos();
				float alpha = 0;
				float halfLife = config->lifeSpan / 2.0f;
				if (particle.age <= halfLife)alpha = (particle.age / halfLife) * 0.2f;
				else alpha = (particle.lifeSpan / halfLife) * 0.2f;
				particle.alpha = Clamp(alpha, 0.2f, 0.0f);
			}

			if (particle.type == ParticleType::dust)
			{
				ToAmplitudeY(particle);
			}

			if (particle.type == ParticleType::poison)
			{
				ToAmplitudeX(particle);
			}
			if (particle.type == ParticleType::burn)
			{
				ToAmplitudeX(particle);

			}
			if (particle.type == ParticleType::heal)
			{
				ToAmplitudeX(particle);
			}
			if (particle.type == ParticleType::rock)
			{
				if (particle.age >= 20)particle.move = { 0,0 };
			}
			particle.lifeSpan--;
			particle.age++;
		}
	}
	EraseParticle(m_particles);
}

void C_ParticleManager::DrawParticle(S_Particle particle)
{
	const auto config = GetConfig(particle.type);
	if (config == nullptr)return;

	Math::Vector2 draw = (particle.pos - m_pCamera->GetPos()) * m_pCamera->GetZoomSize();
	float alpha = config->color.A() * particle.alpha;
	Math::Color color = { config->color.R(),config->color.G(),config->color.B(),alpha };
	Math::Rectangle rect = config->rect;
	if (particle.type == ParticleType::dust)if (particle.data == 0)return;
	if (particle.type == ParticleType::dust)rect = { CHIP_SIZE * particle.data,0,particle.size.first,particle.size.second };
	Math::Matrix sMat;
	Math::Matrix rMat;
	Math::Matrix tMat;
	Math::Matrix mat;

	sMat = Math::Matrix::CreateScale(particle.scale * config->scale.x * m_pCamera->GetZoomSize(), particle.scale * config->scale.y * m_pCamera->GetZoomSize(), 1);
	if (config->rotate)rMat = Math::Matrix::CreateRotationZ(DirectX::XMConvertToRadians(particle.angle));
	tMat = Math::Matrix::CreateTranslation(draw.x, draw.y, 0);
	if (config->rotate)mat = sMat * rMat * tMat;
	else mat = sMat * tMat;

	D3D.SetBlendState(config->blend);
	SHADER.m_spriteShader.SetMatrix(mat);
	SHADER.m_spriteShader.DrawTex(config->tex, 0, 0, &rect, &color);
	D3D.SetBlendState(BlendMode::Alpha);
}

const S_Config* C_ParticleManager::GetConfig(ParticleType a_type)
{
	for (auto& config : m_config)
	{
		if (config.type == a_type)
		{
			return &config;
		}
	}
	return nullptr;
}

int C_ParticleManager::GetUnderChip(Math::Vector2 a_pos)
{
	const auto underChip = m_pMap->GetIndex(a_pos.x + 32, a_pos.y - 92);
	if (underChip.second < m_pMap->GetHeight() && underChip.first < m_pMap->GetWidth() && underChip.second >= 0 && underChip.first >= 0)
	{
		return m_pMap->GetData(underChip.second, underChip.first);
	}
	return 0;
}

float C_ParticleManager::GetPlayerDirection()
{
	float directionAngle = 0;
	if (m_pPlayer->GetMove().x > 1)directionAngle = 0;
	else if (m_pPlayer->GetMove().x < 0)directionAngle = 180;
	return directionAngle;
}

void C_ParticleManager::ToAmplitudeX(S_Particle& particle)
{
	const auto* config = GetConfig(particle.type);
	if (config == nullptr)return;

	float deg = particle.age * config->amplitudeSpeed + particle.startPhase;
	float rad = DirectX::XMConvertToRadians(deg);
	particle.pos.x = particle.BasePos.x + cos(rad) * config->amplitude;
}

void C_ParticleManager::ToAmplitudeY(S_Particle& particle)
{
	const auto* config = GetConfig(particle.type);
	if (config == nullptr)return;

	float deg = particle.age * config->amplitudeSpeed + particle.startPhase;
	float rad = DirectX::XMConvertToRadians(deg);
	particle.pos.y = particle.BasePos.y + sin(rad) * config->amplitude;
}

bool C_ParticleManager::IsPlaying(ParticleType a_type)
{
	// 再生中のエミッターがあるかどうかを確認する
	return std::any_of(m_emitter.begin(), m_emitter.end(),
		[a_type](S_Emitter m_emitter)
		{return m_emitter.type == a_type && m_emitter.IsActive == true;});
}

float C_ParticleManager::Rnd()
{
	return rand() / static_cast<float>(RAND_MAX);
}

void C_ParticleManager::EraseParticle(std::vector<S_Particle>& a_grain)
{
	a_grain.erase(std::remove_if(a_grain.begin(), a_grain.end(),
		[](const S_Particle& a_grain)
		{
			return a_grain.lifeSpan <= 0.0f;
		}), a_grain.end());
}
