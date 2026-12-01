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

	S_Config DUST;
	DUST.size = 9;
	DUST.type = ParticleType::dust;
	DUST.draw.tex = m_pChipTex;
	DUST.draw.color = { 1,1,1,1 };
	DUST.draw.rect = { 0,0,0,9 };
	DUST.draw.scale = { 1,1 };
	DUST.draw.rotate = true;
	DUST.draw.blend = BlendMode::Alpha;
	DUST.initialSpeed = 1;
	DUST.launchAngle = 180;
	DUST.randomOffsetX = { 10,-10 };
	DUST.randomOffsetY = { 0,0 };
	DUST.randomOffsetSpeed = { -0.5,1 };
	DUST.randomOffsetAngle = { 0,0 };
	DUST.randomOffsetRiseSpeed = { 0,1 };
	DUST.acceleration = { 0,0 };
	DUST.amplitude = 3;
	DUST.amplitudeSpeed = 6;
	DUST.drawInitialAngle = 0.0f;
	DUST.rotateSpeed = 2.0f;
	DUST.alphaStart = 0.8f;
	DUST.alphaEnd = 0.0f;
	DUST.scaleStart = 1.0f;
	DUST.scaleEnd = 0.0f;
	DUST.randomScale = { 0.8f,1.2f };
	DUST.lifeSpan = 30;
	DUST.IsRepeat = true;
	DUST.generateNum = 2;
	DUST.generateTime = 0;
	DUST.generateInterval = 3;
	DUST.IsFollow = true;
	m_config.push_back(DUST);

	S_Config ATKUP;
	ATKUP.type = ParticleType::atkUp;
	ATKUP.draw.tex = m_pAtkUpTex;
	ATKUP.draw.color = { 1,1,1,1 };
	ATKUP.draw.rect = { 0,0,32,32 };
	ATKUP.draw.scale = { 1,2 };
	ATKUP.draw.rotate = false;
	ATKUP.draw.blend = BlendMode::Add;
	ATKUP.initialSpeed = 3;
	ATKUP.launchAngle = 90;
	ATKUP.randomOffsetX = { 32,-32 };
	ATKUP.randomOffsetY = { 10,-30 };
	ATKUP.randomOffsetSpeed = { 0,0 };
	ATKUP.randomOffsetAngle = { 0,0 };
	ATKUP.randomOffsetRiseSpeed = { 0,0 };
	ATKUP.acceleration = { 0,0 };
	ATKUP.size = 32;
	ATKUP.amplitude = 0;
	ATKUP.amplitudeSpeed = 0;
	ATKUP.drawInitialAngle = 0.0f;
	ATKUP.rotateSpeed = 0.0f;
	ATKUP.randomScale = { 0.0f,0.0f };
	ATKUP.alphaStart = 0.0f;
	ATKUP.alphaEnd = 1.0f;
	ATKUP.scaleStart = 1.0f;
	ATKUP.scaleEnd = 0.0f;
	ATKUP.lifeSpan = 45;
	ATKUP.IsRepeat = true;
	ATKUP.generateNum = 1;
	ATKUP.generateTime = 50;
	ATKUP.generateInterval = 5;
	ATKUP.IsFollow = true;
	m_config.push_back(ATKUP);

	S_Config ATKUP2;
	ATKUP2.type = ParticleType::atkUp2;
	ATKUP2.draw.tex = m_pAtkUpTex;
	ATKUP2.draw.color = { 1,1,1,1 };
	ATKUP2.draw.rect = { 32,0,32,32 };
	ATKUP2.draw.scale = { 2.5f,4.0f };
	ATKUP2.draw.rotate = false;
	ATKUP2.draw.blend = BlendMode::Add;
	ATKUP2.initialSpeed = 0.3;
	ATKUP2.launchAngle = 90;
	ATKUP2.randomOffsetX = { 0,0 };
	ATKUP2.randomOffsetY = { 0,0 };
	ATKUP2.randomOffsetSpeed = { 0,0 };
	ATKUP2.randomOffsetAngle = { 0,0 };
	ATKUP2.randomOffsetRiseSpeed = { 0,0 };
	ATKUP2.acceleration = { 0,0 };
	ATKUP2.size = 32;
	ATKUP2.amplitude = 0;
	ATKUP2.amplitudeSpeed = 0;
	ATKUP2.drawInitialAngle = 0.0f;
	ATKUP2.rotateSpeed = 0.0f;
	ATKUP2.randomScale = { 0.0f,0.0f };
	ATKUP2.alphaStart = 0.333333f;
	ATKUP2.alphaEnd = 0.0f;
	ATKUP2.scaleStart = 1.0f;
	ATKUP2.scaleEnd = 1.0f;
	ATKUP2.lifeSpan = 60;
	ATKUP2.IsRepeat = false;
	ATKUP2.generateNum = 1;
	ATKUP2.generateTime = 1;
	ATKUP2.generateInterval = 0;
	ATKUP2.IsFollow = true;
	m_config.push_back(ATKUP2);

	S_Config DEFUP;
	DEFUP.type = ParticleType::defUp1;
	DEFUP.draw.tex = m_pDefUpTex;
	DEFUP.draw.color = { 1,1,0.7,1 };
	DEFUP.draw.rect = { 0,0,32,32 };
	DEFUP.draw.scale = { 1,2 };
	DEFUP.draw.rotate = false;
	DEFUP.draw.blend = BlendMode::Add;
	DEFUP.initialSpeed = 3;
	DEFUP.launchAngle = 90;
	DEFUP.randomOffsetX = { 32,-32 };
	DEFUP.randomOffsetY = { 10,-30 };
	DEFUP.randomOffsetSpeed = { 0,0 };
	DEFUP.randomOffsetAngle = { 0,0 };
	DEFUP.randomOffsetRiseSpeed = { 0,0 };
	DEFUP.acceleration = { 0,0 };
	DEFUP.size = 32;
	DEFUP.amplitude = 0;
	DEFUP.amplitudeSpeed = 0;
	DEFUP.drawInitialAngle = 0.0f;
	DEFUP.rotateSpeed = 0.0f;
	DEFUP.randomScale = { 0.0f,0.0f };
	DEFUP.alphaStart = 0.8f;
	DEFUP.alphaEnd = 0.0f;
	DEFUP.scaleStart = 1.0f;
	DEFUP.scaleEnd = 0.0f;
	DEFUP.lifeSpan = 45;
	DEFUP.IsRepeat = true;
	DEFUP.generateNum = 1;
	DEFUP.generateTime = 60;
	DEFUP.generateInterval = 5;
	DEFUP.IsFollow = true;
	m_config.push_back(DEFUP);

	S_Config DEFUP2;
	DEFUP2.type = ParticleType::defUp2;
	DEFUP2.draw.tex = m_pDefUpTex;
	DEFUP2.draw.color = { 1,1,1,1 };
	DEFUP2.draw.rect = { 32,0,32,32 };
	DEFUP2.draw.scale = { 1,1 };
	DEFUP2.draw.rotate = true;
	DEFUP2.draw.blend = BlendMode::Add;
	DEFUP2.initialSpeed = 3;
	DEFUP2.launchAngle = 90;
	DEFUP2.randomOffsetX = { 32,-32 };
	DEFUP2.randomOffsetY = { 10,-30 };
	DEFUP2.randomOffsetSpeed = { 0,0 };
	DEFUP2.randomOffsetAngle = { 0,0 };
	DEFUP2.randomOffsetRiseSpeed = { 0,0 };
	DEFUP2.acceleration = { 0,0 };
	DEFUP2.size = 32;
	DEFUP2.amplitude = 0;
	DEFUP2.amplitudeSpeed = 0;
	DEFUP2.drawInitialAngle = 0.0f;
	DEFUP2.rotateSpeed = 5.0f;
	DEFUP2.randomScale = { 0.0f,0.0f };
	DEFUP2.alphaStart = 0.833333f;
	DEFUP2.alphaEnd = 0.0f;
	DEFUP2.scaleStart = 1.0f;
	DEFUP2.scaleEnd = 0.0f;
	DEFUP2.lifeSpan = 45;
	DEFUP2.IsRepeat = true;
	DEFUP2.generateNum = 1;
	DEFUP2.generateTime = 60;
	DEFUP2.generateInterval = 5;
	DEFUP2.IsFollow = true;
	m_config.push_back(DEFUP2);

	S_Config POISON;
	POISON.type = ParticleType::poison;
	POISON.draw.tex = m_pGrainTex;
	POISON.draw.color = { 0.27f, 0.94f, 0.00f,1 };
	POISON.draw.rect = { 0,0,16,16 };
	POISON.draw.scale = { 1,1 };
	POISON.draw.rotate = false;
	POISON.draw.blend = BlendMode::Add;
	POISON.initialSpeed = 2;
	POISON.launchAngle = 90;
	POISON.randomOffsetX = { 24,-24 };
	POISON.randomOffsetY = { -20,-30 };
	POISON.randomOffsetSpeed = { 0,0 };
	POISON.randomOffsetAngle = { 0,0 };
	POISON.randomOffsetRiseSpeed = { 0,0 };
	POISON.acceleration = { 0,0 };
	POISON.size = 16;
	POISON.amplitude = 4;
	POISON.amplitudeSpeed = 10.0f;
	POISON.drawInitialAngle = 0.0f;
	POISON.rotateSpeed = 0.0f;
	POISON.randomScale = { 0.0f,0.0f };
	POISON.alphaStart = 0.8f;
	POISON.alphaEnd = 0.0f;
	POISON.scaleStart = 1.0f;
	POISON.scaleEnd = 0.0f;
	POISON.lifeSpan = 60;
	POISON.IsRepeat = true;
	POISON.generateNum = 2;
	POISON.generateTime = 60;
	POISON.generateInterval = 20;
	POISON.IsFollow = true;
	m_config.push_back(POISON);

	S_Config POISON2;
	POISON2.type = ParticleType::poison2;
	POISON2.draw.tex = m_pSmokeTex;
	POISON2.draw.color = { 0.27f, 0.50f, 0.00f,1 };
	POISON2.draw.rect = { 0,0,64,64 };
	POISON2.draw.scale = { 1.5f,1.5f };
	POISON2.draw.rotate = true;
	POISON2.draw.blend = BlendMode::Alpha;
	POISON2.initialSpeed = 1.0f;
	POISON2.launchAngle = 90;
	POISON2.randomOffsetX = { 24,-24 };
	POISON2.randomOffsetY = { 5,-20 };
	POISON2.randomOffsetSpeed = { 0,1.5f };
	POISON2.randomOffsetAngle = { 0,0 };
	POISON2.randomOffsetRiseSpeed = { 0,0 };
	POISON2.acceleration = { 0,0 };
	POISON2.size = 64;
	POISON2.amplitude = 0;
	POISON2.amplitudeSpeed = 0;
	POISON2.drawInitialAngle = 0.0f;
	POISON2.rotateSpeed = 3.0f;
	POISON2.randomScale = { 0.8f,1.3f };
	POISON2.alphaStart = 0.5f;
	POISON2.alphaEnd = 0.0f;
	POISON2.scaleStart = 1.0f;
	POISON2.scaleEnd = 0.0f;
	POISON2.lifeSpan = 45;
	POISON2.IsRepeat = false;
	POISON2.generateNum = 4;
	POISON2.generateTime = 0;
	POISON2.generateInterval = 0;
	POISON2.IsFollow = true;
	m_config.push_back(POISON2);

	S_Config HEAL;
	HEAL.type = ParticleType::heal;
	HEAL.draw.tex = m_pHealTex;
	HEAL.draw.color = { 1,1,1,1 };
	HEAL.draw.rect = { 0,0,32,32 };
	HEAL.draw.scale = { 1,1 };
	HEAL.draw.rotate = false;
	HEAL.draw.blend = BlendMode::Add;
	HEAL.initialSpeed = 2;
	HEAL.launchAngle = 90;
	HEAL.randomOffsetX = { 10,-10 };
	HEAL.randomOffsetY = { -20,-40 };
	HEAL.randomOffsetSpeed = { 0,0 };
	HEAL.randomOffsetAngle = { 0,0 };
	HEAL.randomOffsetRiseSpeed = { 0,0 };
	HEAL.acceleration = { 0,0 };
	HEAL.size = 32;
	HEAL.amplitude = 30;
	HEAL.amplitudeSpeed = 10.0f;
	HEAL.drawInitialAngle = 0.0f;
	HEAL.rotateSpeed = 0;
	HEAL.randomScale = { 0.0f,0.0f };
	HEAL.alphaStart = 0.8f;
	HEAL.alphaEnd = 0.0f;
	HEAL.scaleStart = 1.0f;
	HEAL.scaleEnd = 0.0f;
	HEAL.lifeSpan = 60;
	HEAL.IsRepeat = true;
	HEAL.generateNum = 1;
	HEAL.generateTime = 45;
	HEAL.generateInterval = 5;
	HEAL.IsFollow = true;
	m_config.push_back(HEAL);

	S_Config BURN;
	BURN.type = ParticleType::burn;
	BURN.draw.tex = m_pBurnTex;
	BURN.draw.color = { 1,1,1,1 };
	BURN.draw.rect = { 0,0,16,16 };
	BURN.draw.scale = { 2.0f,2.5f };
	BURN.draw.rotate = false;
	BURN.draw.blend = BlendMode::Add;
	BURN.initialSpeed = 2.0f;
	BURN.launchAngle = 90;
	BURN.randomOffsetX = { 20,-20 };
	BURN.randomOffsetY = { 0,-40 };
	BURN.randomOffsetSpeed = { 0,0 };
	BURN.randomOffsetAngle = { 0,0 };
	BURN.randomOffsetRiseSpeed = { 0,0 };
	BURN.acceleration = { 0,0.02 };
	BURN.size = 16;
	BURN.amplitude = 8.0f;
	BURN.amplitudeSpeed = 5.0f;
	BURN.drawInitialAngle = 0.0f;
	BURN.rotateSpeed = 0.0f;
	BURN.randomScale = { 25.0f,0.0f };
	BURN.alphaStart = 0.20f;
	BURN.alphaEnd = 0.0f;
	BURN.scaleStart = 1.0f;
	BURN.scaleEnd = 0.0f;
	BURN.lifeSpan = 60;
	BURN.IsRepeat = true;
	BURN.generateNum = 1;
	BURN.generateTime = 60;
	BURN.generateInterval = 0;
	BURN.IsFollow = true;
	m_config.push_back(BURN);

	S_Config ATKDOWN;
	ATKDOWN.type = ParticleType::atkDown;
	ATKDOWN.draw.tex = m_pAtkUpTex;
	ATKDOWN.draw.color = { 0.5f,0.6f,0.6f,1 };
	ATKDOWN.draw.rect = { 0,0,32,32 };
	ATKDOWN.draw.scale = { 1,2 };
	ATKDOWN.draw.rotate = false;
	ATKDOWN.draw.blend = BlendMode::Add;
	ATKDOWN.initialSpeed = 3;
	ATKDOWN.launchAngle = 270;
	ATKDOWN.randomOffsetX = { 32,-32 };
	ATKDOWN.randomOffsetY = { 30,-10 };
	ATKDOWN.randomOffsetSpeed = { 0,0 };
	ATKDOWN.randomOffsetAngle = { 0,0 };
	ATKDOWN.randomOffsetRiseSpeed = { 0,0 };
	ATKDOWN.acceleration = { 0,0 };
	ATKDOWN.size = 32;
	ATKDOWN.amplitude = 0;
	ATKDOWN.amplitudeSpeed = 0;
	ATKDOWN.drawInitialAngle = 0.0f;
	ATKDOWN.rotateSpeed = 0.0f;
	ATKDOWN.randomScale = { 0.0f,0.0f };
	ATKDOWN.alphaStart = 0.833333f;
	ATKDOWN.alphaEnd = 0.0f;
	ATKDOWN.scaleStart = 1.0f;
	ATKDOWN.scaleEnd = 0.0f;
	ATKDOWN.lifeSpan = 45;
	ATKDOWN.IsRepeat = true;
	ATKDOWN.generateNum = 1;
	ATKDOWN.generateTime = 50;
	ATKDOWN.generateInterval = 5;
	ATKDOWN.IsFollow = true;
	m_config.push_back(ATKDOWN);

	S_Config ATKDOWN2;
	ATKDOWN2.type = ParticleType::atkDown2;
	ATKDOWN2.draw.tex = m_pAtkUpTex;
	ATKDOWN2.draw.color = { 0.5f,0.6f,0.6f,1 };
	ATKDOWN2.draw.rect = { 32,0,32,32 };
	ATKDOWN2.draw.scale = { 2.5f, 4.0f };
	ATKDOWN2.draw.rotate = false;
	ATKDOWN2.draw.blend = BlendMode::Add;
	ATKDOWN2.initialSpeed = 0.3;
	ATKDOWN2.launchAngle = 270;
	ATKDOWN2.randomOffsetX = { 0,0 };
	ATKDOWN2.randomOffsetY = { 0,0 };
	ATKDOWN2.randomOffsetSpeed = { 0,0 };
	ATKDOWN2.randomOffsetAngle = { 0,0 };
	ATKDOWN2.randomOffsetRiseSpeed = { 0,0 };
	ATKDOWN2.acceleration = { 0,0 };
	ATKDOWN2.size = 32;
	ATKDOWN2.amplitude = 0;
	ATKDOWN2.amplitudeSpeed = 0;
	ATKDOWN2.drawInitialAngle = 0.0f;
	ATKDOWN2.rotateSpeed = 0.0f;
	ATKDOWN2.randomScale = { 0.0f,0.0f };
	ATKDOWN2.alphaStart = 0.3f;
	ATKDOWN2.alphaEnd = 0.0f;
	ATKDOWN2.scaleStart = 1.0f;
	ATKDOWN2.scaleEnd = 1.0f;
	ATKDOWN2.lifeSpan = 60;
	ATKDOWN2.IsRepeat = false;
	ATKDOWN2.generateNum = 1;
	ATKDOWN2.generateTime = 1;
	ATKDOWN2.generateInterval = 0;
	ATKDOWN2.IsFollow = true;
	m_config.push_back(ATKDOWN2);
}

void C_ParticleManager::Update()
{
	UpdatePlayer();
	UpdateEmitter();
	UpdateParticle();
}

void C_ParticleManager::Draw()
{
	for (auto& particle : m_particles)
	{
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

void C_ParticleManager::UpdatePlayer()
{
	bool jump = m_pPlayer->GetJumpFlg();
	bool moveRight = m_pPlayer->GetMove().x > 0;
	bool moveLeft = m_pPlayer->GetMove().x < 0;
	bool moveStop = m_pPlayer->GetMove().x == 0;
	bool dush = GetAsyncKeyState(VK_SHIFT) & 0x8000;
	bool landing;
	bool AtkUp = m_pPlayer->GetGearA()->get()->GetWhileActive() == true;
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
	UpdateEmitterRequest(ParticleType::poison2, poisning2, m_pPlayer->GetPos(), { 0,0 }, 0);

	UpdateEmitterRequest(ParticleType::heal, debug, m_pPlayer->GetPos(), { 0,0 }, 0);
	UpdateEmitterRequest(ParticleType::burn, burn, m_pPlayer->GetPos(), { 0,0 }, 0);

	UpdateEmitterRequest(ParticleType::atkDown, AtkDown, m_pPlayer->GetPos(), { 0,0 }, 0);
	UpdateEmitterRequest(ParticleType::atkDown2, AtkDown, m_pPlayer->GetPos(), { 0,0 }, 0);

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
	emitter.IsFollowPlayer = config->IsFollow;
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
			particle.age++;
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
			particle.lifeSpan--;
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
		}
	}
	EraseParticle(m_particles);
}

void C_ParticleManager::DrawParticle(S_Particle particle)
{
	const auto config = GetConfig(particle.type);
	if (config == nullptr)return;

	Math::Vector2 draw = (particle.pos - m_pCamera->GetPos()) * m_pCamera->GetZoomSize();
	float alpha = config->draw.color.A() * particle.alpha;
	Math::Color color = { config->draw.color.R(),config->draw.color.G(),config->draw.color.B(),alpha };
	Math::Rectangle rect = config->draw.rect;
	if (particle.type == ParticleType::dust)rect = { CHIP_SIZE * particle.data,0,particle.size,particle.size };
	Math::Matrix sMat;
	Math::Matrix rMat;
	Math::Matrix tMat;
	Math::Matrix mat;

	sMat = Math::Matrix::CreateScale(particle.scale * config->draw.scale.x * m_pCamera->GetZoomSize(), particle.scale * config->draw.scale.y * m_pCamera->GetZoomSize(), 1);
	if (config->draw.rotate)rMat = Math::Matrix::CreateRotationZ(DirectX::XMConvertToRadians(particle.angle));
	tMat = Math::Matrix::CreateTranslation(draw.x, draw.y, 0);
	if (config->draw.rotate)mat = sMat * rMat * tMat;
	else mat = sMat * tMat;

	D3D.SetBlendState(config->draw.blend);
	SHADER.m_spriteShader.SetMatrix(mat);
	SHADER.m_spriteShader.DrawTex(config->draw.tex, 0, 0, &rect, &color);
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
