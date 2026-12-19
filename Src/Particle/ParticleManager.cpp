#include "ParticleManager.h"

C_ParticleManager::C_ParticleManager()
	: m_pMap(nullptr)
	, m_pPlayer(nullptr)
	, m_pCamera(nullptr) {
}

void C_ParticleManager::Init(C_GameStateManager* a_pGame, C_Map* a_pMap, C_PlayerBase* a_pPlayer, C_Camera* a_pCamera)
{
	srand(timeGetTime());
	m_pGame = a_pGame;
	m_pMap = a_pMap;
	m_pPlayer = a_pPlayer;
	m_pCamera = a_pCamera;
	//m_pBossManager = a_pBossManager;
	//m_pBossManager->SetBoss(1);
	//m_pBoss = m_pBossManager->GetBoss();
	m_pEffect = m_pPlayer->GetEffect();

	std::string path = "Src/Particle/Texture/";
	m_chipTex.Load(path + "MapChip.png");
	m_atkUpTex.Load(path + "atkUp.png");
	m_defUpTex.Load(path + "defUp.png");
	m_burnTex.Load(path + "burn.png");
	m_smokeTex.Load(path + "smoke.png");
	m_portalTex.Load(path + "portal.png");
	m_healTex.Load(path + "heal.png");
	m_grainTex.Load(path + "grain.png");
	m_starTex.Load(path + "star.png");
	m_glowTex.Load(path + "grow.png");
	m_portal1Tex.Load(path + "portal1.png");
	m_portal2Tex.Load(path + "portal2.png");
	m_circleTex.Load(path + "circle.png");
	m_fireTex.Load(path + "fire.png");
	m_lightningTex.Load(path + "lightning.png");
	m_rockTex.Load(path + "rock.png");
	m_auraTex.Load(path + "aura.png");
	m_bubbleTex.Load(path + "bubble.png");

	LoadConfig();

	m_playerHandle = PublishHandle();
	RebuildPortal();
}

void C_ParticleManager::Update()
{
	UpdatePlayer();
	UpdatePortal();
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
void C_ParticleManager::MiddleDrawParticle()
{
	DrawPortal();
	for (auto& particle : m_particles)
	{
		if (particle.drawLayer != 2)continue;
		DrawParticle(particle);
	}
}
void C_ParticleManager::BackDrawParticle()
{
	for (auto& particle : m_particles)
	{
		if (particle.drawLayer != 3)continue;
		DrawParticle(particle);
	}
}

void C_ParticleManager::Getparticle()
{
	return;

	ImGui::SetNextWindowPos(ImVec2(600, 20), ImGuiSetCond_Once);
	ImGui::SetNextWindowSize(ImVec2(200, 100), ImGuiSetCond_Once);
	if (ImGui::Begin(u8"particle"))
	{
		ImGui::Text(u8"パーティクルの数%d", m_particles.size());
	}
	ImGui::End();
}

void C_ParticleManager::Release()
{
	m_chipTex.Release();
	m_atkUpTex.Release();
	m_defUpTex.Release();
	m_burnTex.Release();
	m_smokeTex.Release();
	m_portalTex.Release();
	m_healTex.Release();
	m_grainTex.Release();
	m_starTex.Release();
	m_glowTex.Release();
	m_portal1Tex.Release();
	m_portal2Tex.Release();
	m_circleTex.Release();
	m_fireTex.Release();
	m_lightningTex.Release();
	m_rockTex.Release();
	m_auraTex.Release();
	m_bubbleTex.Release();
}

void C_ParticleManager::ClearParticle()
{
	m_emitter.clear();
	m_particles.clear();
	m_playedTypes.clear();
}

void C_ParticleManager::ClearByHandle(int a_handle)
{
	m_particles.erase(
		std::remove_if(m_particles.begin(), m_particles.end(),
			[a_handle](const S_Particle& p)
			{
				return p.handle == a_handle;
			}),
		m_particles.end());

	m_emitter.erase(
		std::remove_if(m_emitter.begin(), m_emitter.end(),
			[a_handle](const S_Emitter& e)
			{
				return e.handle == a_handle;
			}),
		m_emitter.end());

	m_playedTypes.erase(
		std::remove_if(m_playedTypes.begin(), m_playedTypes.end(),
			[a_handle](const std::pair<ParticleType, int>& p)
			{
				return p.second == a_handle;
			}),
		m_playedTypes.end());
}

void C_ParticleManager::ResetBossParticle(int a_handle)
{
	UpdateEmitterRequest(ParticleType::dushChargeStance, a_handle, false, { 0,0 }, { 0,0 }, 0, make_pair(1.0f, 1.0f), nullptr);
	UpdateEmitterRequest(ParticleType::meteorStrikeTrail, a_handle, false, { 0,0 }, { 0,0 }, 0, make_pair(1.0f, 1.0f), nullptr);
	UpdateEmitterRequest(ParticleType::meteorStrikeSmoke, a_handle, false, { 0,0 }, { 0,0 }, 0, make_pair(1.0f, 1.0f), nullptr);
	UpdateEmitterRequest(ParticleType::deadBoss, a_handle, false, { 0,0 }, { 0,0 }, 0, make_pair(1.0f, 1.0f), nullptr);
	UpdateEmitterRequest(ParticleType::meteorStrikeFall, a_handle, false, { 0,0 }, { 0,0 }, 0, make_pair(1.0f, 1.0f), nullptr);
	UpdateEmitterRequest(ParticleType::meteorStrikeFallShok, a_handle, false, { 0,0 }, { 0,0 }, 0, make_pair(1.0f, 1.0f), nullptr);
	UpdateEmitterRequest(ParticleType::surfingTrail, a_handle, false, { 0,0 }, { 0,0 }, 0, make_pair(1.0f, 1.0f), nullptr);
	UpdateEmitterRequest(ParticleType::puddle, a_handle, false, { 0,0 }, { 0,0 }, 0, make_pair(1.0f, 1.0f), nullptr);
}

void C_ParticleManager::UpdatePortal()
{
	const bool inSelect = m_pMap->GetStageNum() == StageNum::stageSelect;
	const bool inGame = m_pMap->GetStageNum() != StageNum::stageSelect;

	//ポータルをだんだん大きくして目標のサイズで止める
	for (auto& portal : m_portal)
	{
		if (inSelect)
		{
			portal.isActive = m_pGame->GetUnlockStage(portal.stageNum);
			portal.drawPos = portal.pos - m_pCamera->GetPos();
			UpdateEmitterRequest(ParticleType::portalGrain, portal.handle, portal.isActive, portal.pos, { 0,0 }, 0, make_pair(1.0f, 1.0f), nullptr);
			UpdateEmitterRequest(ParticleType::grow, portal.handle, portal.isActive, portal.pos, { 0,0 }, 0, make_pair(1.0f, 1.0f), nullptr);
			UpdateEmitterRequest(ParticleType::portal1, portal.handle, portal.isActive, portal.pos, { 0,0 }, 0, make_pair(1.0f, 1.0f), nullptr);
			UpdateEmitterRequest(ParticleType::portal2, portal.handle, portal.isActive, portal.pos, { 0,0 }, 0, make_pair(1.0f, 1.0f), nullptr);
		}
		else if (inGame)
		{
			portal.isActive = m_pGame->GetClearStage(portal.stageNum);
			portal.drawPos = portal.pos - m_pCamera->GetPos();
			UpdateEmitterRequest(ParticleType::portalGrain, portal.handle, portal.isActive, portal.pos, { 0,0 }, 0, make_pair(1.0f, 1.0f), nullptr);
			UpdateEmitterRequest(ParticleType::grow, portal.handle, portal.isActive, portal.pos, { 0,0 }, 0, make_pair(1.0f, 1.0f), nullptr);
			UpdateEmitterRequest(ParticleType::portal1, portal.handle, portal.isActive, portal.pos, { 0,0 }, 0, make_pair(1.0f, 1.0f), nullptr);
			UpdateEmitterRequest(ParticleType::portal2, portal.handle, portal.isActive, portal.pos, { 0,0 }, 0, make_pair(1.0f, 1.0f), nullptr);
		}

		if (!portal.isActive)continue;
		portal.scale += (Math::Vector2{ 1.0f,1.0f } - portal.scale) * 0.05f;
		if (portal.scale.x > 0.99f)portal.scale.x = 1.0f;
		if (portal.scale.y > 0.99f)portal.scale.y = 1.0f;
		Math::Matrix sMat = Math::Matrix::CreateScale(1.0f * portal.scale.x * m_pCamera->GetZoomSize(), 1.0f * portal.scale.y * m_pCamera->GetZoomSize(), 0);
		Math::Matrix tMat = Math::Matrix::CreateTranslation(portal.drawPos.x * m_pCamera->GetZoomSize(), portal.drawPos.y * m_pCamera->GetZoomSize(), 0);
		portal.mat = sMat * tMat;
	}
}

void C_ParticleManager::DrawPortal()
{
	for (auto& portal : m_portal)
	{
		if (!portal.isActive)continue;
		SHADER.m_spriteShader.SetMatrix(portal.mat);
		SHADER.m_spriteShader.DrawTex(&m_portalTex, 0, 0, &portal.rect, &portal.color);
	}
}

void C_ParticleManager::CreatePortal(MapChip a_chip, StageNum a_stage, Math::Vector2 a_pos)
{
	S_Portal portal;
	portal.gateChip = static_cast<MapChip>(a_chip);
	portal.stageNum = a_stage;
	portal.handle = PublishHandle();
	portal.scale = Math::Vector2{ 0.0f, 0.0f };
	portal.color = { 1,1,1,1 };
	portal.rect = { 0,0,96,96 };
	portal.pos = a_pos;
	portal.drawPos = portal.pos - m_pCamera->GetPos();
	portal.isActive = false;
	m_portal.push_back(portal);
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
		if (vec[1] == "chip")tex = &m_chipTex;
		else if (vec[1] == "grain")tex = &m_grainTex;
		else if (vec[1] == "atkUp")tex = &m_atkUpTex;
		else if (vec[1] == "defUp")tex = &m_defUpTex;
		else if (vec[1] == "smoke")tex = &m_smokeTex;
		else if (vec[1] == "heal")tex = &m_healTex;
		else if (vec[1] == "burn")tex = &m_burnTex;
		else if (vec[1] == "star")tex = &m_starTex;
		else if (vec[1] == "grow")tex = &m_glowTex;
		else if (vec[1] == "portal1")tex = &m_portal1Tex;
		else if (vec[1] == "portal2")tex = &m_portal2Tex;
		else if (vec[1] == "circle")tex = &m_circleTex;
		else if (vec[1] == "fire")tex = &m_fireTex;
		else if (vec[1] == "lightning")tex = &m_lightningTex;
		else if (vec[1] == "rock")tex = &m_rockTex;
		else if (vec[1] == "aura")tex = &m_auraTex;
		else if (vec[1] == "bubble")tex = &m_bubbleTex;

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
		config.IsAnime = vec[44] == "TRUE" ? true : false;
		config.mode = static_cast<AnimeMode>(stoi(vec[45]));
		config.animeSpeed = stof(vec[46]);
		config.columnFrames = stoi(vec[47]);
		m_config.push_back(config);
		vec.clear();
	}
	ifs.close();
}

void C_ParticleManager::UpdatePlayer()
{
	static bool jumpAgo = m_pPlayer->GetJumpFlg();
	bool jump = m_pPlayer->GetJumpFlg();
	bool dead = !m_pPlayer->GetAFlg();
	bool moveRight = m_pPlayer->GetMove().x > 0;
	bool moveLeft = m_pPlayer->GetMove().x < 0;
	bool moveStop = m_pPlayer->GetMove().x == 0;
	bool dush = (m_pPlayer->GetMove().x > 20.0f) || (m_pPlayer->GetMove().x < -20.0f);
	bool landing = (jumpAgo == true && m_pPlayer->GetJumpFlg() == false);
	jumpAgo = jump;
	bool AtkUp = m_pEffect->GetAtkUp();
	//毒状態かどうかではなく、毒にかかった瞬間が欲しい
	bool poisning = m_pEffect->GetPoison();
	bool poisning2 = GetAsyncKeyState('P') & 0x8000;
	bool DefUp = GetAsyncKeyState('I') & 0x8000;
	bool heal = GetAsyncKeyState('H') & 0x8000;
	bool burn = m_pEffect->GetCombustion();
	bool burn2 = GetAsyncKeyState('C') & 0x8000;
	bool AtkDown = GetAsyncKeyState('O') & 0x8000;
	bool rock = GetAsyncKeyState('J') & 0x8000;

	//着地のときのパーティクル
	if (m_pGame->GetGameState() == GameState::Game)
	{
		UpdateEmitterRequest(ParticleType::dust, m_playerHandle, (moveLeft || moveRight) && !jump, { m_pPlayer->GetPos().x,m_pPlayer->GetPos().y - 60.0f }, m_pPlayer->GetMove(), GetPlayerDirection(), make_pair(1.0f, 1.0f), nullptr);
		UpdateEmitterRequest(ParticleType::landingDust, m_playerHandle, landing, { m_pPlayer->GetPos().x,m_pPlayer->GetPos().y - 60.0f }, { 0,0 }, 0, make_pair(1.0f, 1.0f), nullptr);
		UpdateEmitterRequest(ParticleType::ripples, m_playerHandle, false, { 0,0 }, { 0,0 }, 0, make_pair(1.0f, 1.0f), nullptr);
		UpdateEmitterRequest(ParticleType::landingRipples, m_playerHandle, false, { 0,0 }, { 0,0 }, 0, make_pair(1.0f, 1.0f), nullptr);
	}
	if (m_pGame->GetGameState() == GameState::Select)
	{
		UpdateEmitterRequest(ParticleType::ripples, m_playerHandle, (moveLeft || moveRight) && !jump, { m_pPlayer->GetPos().x,m_pPlayer->GetPos().y - 60.0f }, { 0,0 }, GetPlayerDirection(), make_pair(1.0f, 1.0f), nullptr);
		UpdateEmitterRequest(ParticleType::landingRipples, m_playerHandle, landing, { m_pPlayer->GetPos().x,m_pPlayer->GetPos().y - 60.0f }, { 0,0 }, 0, make_pair(1.0f, 1.0f), nullptr);

		UpdateEmitterRequest(ParticleType::dust, m_playerHandle, false, { 0,0 }, { 0,0 }, GetPlayerDirection(), make_pair(1.0f, 1.0f), nullptr);
		UpdateEmitterRequest(ParticleType::landingDust, m_playerHandle, false, { 0,0 }, { 0,0 }, 0, make_pair(1.0f, 1.0f), nullptr);
	}

	//UpdateEmitterRequest(ParticleType::feel, m_playerHandle, true, m_pPlayer->GetPos(), {0,0}, -GetPlayerDirection());

	UpdateEmitterRequest(ParticleType::dush, m_playerHandle, dush, m_pPlayer->GetPos(), { 0,0 }, -GetPlayerDirection(), make_pair(1.0f, 1.0f), nullptr);
	UpdateEmitterRequest(ParticleType::dead, m_playerHandle, dead, m_pPlayer->GetPos(), { 0,0 }, 0, make_pair(1.0f, 1.0f), nullptr);

	UpdateEmitterRequest(ParticleType::atkUp, m_playerHandle, AtkUp, m_pPlayer->GetPos(), { 0,0 }, 0, make_pair(1.0f, 1.0f), nullptr);
	UpdateEmitterRequest(ParticleType::atkUp2, m_playerHandle, AtkUp, m_pPlayer->GetPos(), { 0,0 }, 0, make_pair(1.0f, 1.0f), nullptr);

	//UpdateEmitterRequest(ParticleType::defUp1, m_playerHandle, DefUp, m_pPlayer->GetPos(), { 0,0 }, 0);
	//UpdateEmitterRequest(ParticleType::defUp2, m_playerHandle, DefUp, m_pPlayer->GetPos(), { 0,0 }, 0);

	UpdateEmitterRequest(ParticleType::poison, m_playerHandle, poisning, m_pPlayer->GetPos(), { 0,0 }, 0, make_pair(1.0f, 1.0f), nullptr);
	UpdateEmitterRequest(ParticleType::poison2, m_playerHandle, poisning, m_pPlayer->GetPos(), { 0,0 }, 0, make_pair(1.0f, 1.0f), nullptr);

	//UpdateEmitterRequest(ParticleType::heal, m_playerHandle, debug, m_pPlayer->GetPos(), { 0,0 }, 0);
	//UpdateEmitterRequest(ParticleType::heal2, m_playerHandle, debug, { 0,0 }, { 0,0 }, 0);
	//UpdateEmitterRequest(ParticleType::heal3, m_playerHandle, debug, { m_pPlayer->GetPos().x,m_pPlayer->GetPos().y - 60.0f }, { 0,0 }, 0);
	UpdateEmitterRequest(ParticleType::burn, m_playerHandle, burn, m_pPlayer->GetPos(), { 0,0 }, 0, make_pair(1.0f, 1.0f), nullptr);

	//UpdateEmitterRequest(ParticleType::atkDown, m_playerHandle, AtkDown, m_pPlayer->GetPos(), { 0,0 }, 0);
	//UpdateEmitterRequest(ParticleType::atkDown2, m_playerHandle, AtkDown, m_pPlayer->GetPos(), { 0,0 }, 0);

	//UpdateEmitterRequest(ParticleType::star, m_playerHandle, heal, { m_pPlayer->GetPos().x,m_pPlayer->GetPos().y - 60 }, { 0,0 }, 145);
	//UpdateEmitterRequest(ParticleType::earthquakeRock, m_playerHandle, rock, { m_pPlayer->GetPos().x,m_pPlayer->GetPos().y - 60 }, { 0,0 }, 45);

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

void C_ParticleManager::startEmitter(ParticleType a_type, int handle, Math::Vector2 a_pos, float direction, std::pair<float, float> scale, const Math::Color* color)
{
	const auto* config = GetConfig(a_type);
	if (config == nullptr)return;

	S_Emitter emitter;
	emitter.type = config->type;
	emitter.handle = handle;
	emitter.pos = a_pos;
	emitter.elapsedTime = 0;
	emitter.sourceAngle = direction;
	emitter.generateIntervalTime = 0;
	emitter.IsActive = true;
	emitter.IsRepeat = config->IsRepeat;
	emitter.IsFollow = config->IsFollow;
	emitter.displacePos = { 0,0 };
	emitter.renderScale = scale;
	emitter.hasColor = color != nullptr;
	if (color) emitter.color = *color;
	m_emitter.push_back(emitter);
}

void C_ParticleManager::spawnParticle(ParticleType a_type, int a_handle, Math::Vector2 a_pos, float direction, const S_Emitter& emitter)
{
	const auto* config = GetConfig(a_type);
	if (config == nullptr)return;

	float randomOffsetX = (config->randomOffsetX.second + Rnd() * (config->randomOffsetX.first - config->randomOffsetX.second));
	float randomOffsetY = (config->randomOffsetY.second + Rnd() * (config->randomOffsetY.first - config->randomOffsetY.second));
	float randomOffsetSpeed = (config->randomOffsetSpeed.first + Rnd() * (config->randomOffsetSpeed.second - config->randomOffsetSpeed.first));
	float randomOffsetAngle = (config->randomOffsetAngle.first + Rnd() * (config->randomOffsetAngle.second - config->randomOffsetAngle.first));
	float randomOffsetRiseSpeed = (config->randomOffsetRiseSpeed.first + Rnd() * (config->randomOffsetRiseSpeed.second - config->randomOffsetRiseSpeed.first));
	float speed = config->initialSpeed + randomOffsetSpeed;
	float angle = config->launchAngle + randomOffsetAngle + direction;

	S_Particle particle;
	particle.type = a_type;
	particle.handle = a_handle;
	particle.renderScale = emitter.renderScale;
	particle.color = emitter.hasColor ? emitter.color : config->color;
	particle.pos = { a_pos.x + randomOffsetX,   a_pos.y + randomOffsetY };
	particle.BasePos = particle.pos;
	particle.move = { speed * cos(ToRadians(angle)),speed * sin(ToRadians(angle)) + randomOffsetRiseSpeed };
	particle.BaseMove = particle.move;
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

	if (particle.type == ParticleType::portalGrain)
	{
		float angle = ToRadians(Rnd() * 360);
		particle.pos = { particle.pos.x + 46.0f * cos(angle),particle.pos.y + 46.0f * sin(angle) };
		particle.move = { speed * -cos(angle),speed * -sin(angle) };
	}
	if (particle.type == ParticleType::portal2)
	{
		float angle = ToRadians(Rnd() * 360);
		particle.pos = { particle.pos.x + 40.0f * cos(angle),particle.pos.y + 40.0f * sin(angle) };
		particle.move = { speed * cos(angle),speed * sin(angle) };
	}
	if (particle.type == ParticleType::dushChargeStance)
	{
		float angle = ToRadians(Rnd() * 360);
		particle.pos = { particle.pos.x + 160 * cos(angle),particle.pos.y + 100 * sin(angle) };
		particle.move = { speed * -cos(angle),speed * -sin(angle) };
	}
	if (particle.type == ParticleType::deadBoss)
	{
		float angle = ToRadians(Rnd() * 360);
		particle.pos = { particle.pos.x + 30 * cos(angle),particle.pos.y + 30 * sin(angle) };
		particle.BasePos = particle.pos;
	}

	m_particles.push_back(particle);
}

void C_ParticleManager::UpdateEmitter()
{
	for (auto& emitter : m_emitter)
	{
		const auto* config = GetConfig(emitter.type);
		if (config == nullptr)return;
		if (!emitter.IsActive)continue;

		emitter.generateIntervalTime--;
		if (emitter.generateIntervalTime <= 0)
		{
			for (int i = 0;i < config->generateNum;i++)
			{
				spawnParticle(emitter.type, emitter.handle, emitter.pos, emitter.sourceAngle, emitter);
			}
			emitter.generateIntervalTime = config->generateInterval;
		}

		//繰り返しなしのときだけ連続生成時間を使う
		emitter.elapsedTime++;
		if (emitter.elapsedTime >= config->generateTime)
		{
			if (!emitter.IsRepeat)emitter.IsActive = false;
		}
	}
}

void C_ParticleManager::RebuildPortal()
{
	const bool inSelect = m_pMap->GetStageNum() == StageNum::stageSelect;
	const bool inGame = m_pMap->GetStageNum() != StageNum::stageSelect;

	ClearParticle();
	m_portal.clear();

	for (int h = 0; h < m_pMap->GetHeight(); h++)
	{
		for (int w = 0; w < m_pMap->GetWidth(); w++)
		{
			if (inSelect)
			{
				switch (m_pMap->GetData(h, w))
				{
				case MapChip::gate1:
					CreatePortal(MapChip::gate1, StageNum::stage1, { m_pMap->GetPosition(h, w).x,m_pMap->GetPosition(h, w).y + 25.0f });
					break;
				case MapChip::gate2:
					CreatePortal(MapChip::gate2, StageNum::stage2, { m_pMap->GetPosition(h, w).x,m_pMap->GetPosition(h, w).y + 25.0f });
					break;
				case MapChip::gate3:
					CreatePortal(MapChip::gate3, StageNum::stage3, { m_pMap->GetPosition(h, w).x,m_pMap->GetPosition(h, w).y + 25.0f });
					break;
				case MapChip::gate4:
					CreatePortal(MapChip::gate3, StageNum::stage4, { m_pMap->GetPosition(h, w).x,m_pMap->GetPosition(h, w).y + 25.0f });
					break;
				case MapChip::gateTutorial:
					CreatePortal(MapChip::gateTutorial, StageNum::Tutorial, { m_pMap->GetPosition(h, w).x,m_pMap->GetPosition(h, w).y + 25.0f });
					break;
				}
			}
			else if (inGame)
			{
				if (m_pMap->GetData(h, w) == MapChip::exitGate)
				{
					CreatePortal(MapChip::exitGate, static_cast<StageNum>(m_pMap->GetStageNum()), { m_pMap->GetPosition(h, w).x,m_pMap->GetPosition(h, w).y + 25.0f });
				}
			}
		}
	}
}

void C_ParticleManager::UpdateEmitterRequest(ParticleType a_type, int a_handle, bool IsRequested, Math::Vector2 a_pos, Math::Vector2 a_move, float direction, std::pair<float, float> a_scale, const Math::Color* a_color)
{
	const auto config = GetConfig(a_type);
	if (config == nullptr)return;

	std::pair<ParticleType, int> m_playedType{ a_type,a_handle };

	//要求があるとき
	if (IsRequested)
	{
		for (auto& emitter : m_emitter)
		{
			if (emitter.type == a_type && emitter.handle == a_handle)
			{
				emitter.renderScale = a_scale;
				emitter.hasColor = a_color != nullptr;
				if (a_color) emitter.color = *a_color;
				emitter.displacePos = a_pos - emitter.pos;
				if (config->IsFollow)emitter.pos = a_pos;
				emitter.sourceAngle = direction;
				if (a_type == ParticleType::dust)
				{
					if (a_move.x > 0)emitter.pos.x -= PTEX_RADIUS;
					else if (a_move.x < 0)emitter.pos.x += PTEX_RADIUS;
				}
			}
		}
		//繰り返しのとき
		//既存のエミッターが止まってたら再開、なかったら新しく再生
		if (config->IsRepeat)
		{
			for (auto& emitter : m_emitter)
			{
				if (emitter.type == a_type && emitter.handle == a_handle)
				{
					if (!IsPlaying(a_type, a_handle))
					{
						emitter.IsActive = true;
						emitter.generateIntervalTime = config->generateInterval;
					}
				}
			}
			if (!IsPlaying(a_type, a_handle))startEmitter(a_type, a_handle, a_pos, direction, a_scale, a_color);
		}
		//繰り返しなしのとき
		//再生済みリストm_playedTypesになければエミッターを作り記録する
		else
		{
			if (std::find(m_playedTypes.begin(), m_playedTypes.end(), m_playedType) == m_playedTypes.end())
			{
				startEmitter(a_type, a_handle, a_pos, direction, a_scale, a_color);
				m_playedTypes.push_back(m_playedType);
			}
		}
	}
	//要求がない時
	else
	{
		//種類とhandleが一致するものを停止
		for (auto& emitter : m_emitter)
		{
			if (emitter.type == a_type && emitter.IsRepeat && emitter.handle == a_handle)
			{
				emitter.IsActive = false;
			}
		}
		//再生済みリストm_playedTypesをリセット
		//いらなくなった要素の戦闘イテレータを返して、そこから末尾まで削除してる
		m_playedTypes.erase(std::remove_if(m_playedTypes.begin(), m_playedTypes.end(),
			[m_playedType](const std::pair<ParticleType, int>& playedType)
			{
				return playedType == m_playedType;
			}), m_playedTypes.end());
	}
}

void C_ParticleManager::SpawnEnemyDeath(Math::Vector2 pos, int dir, int handle, int enemyType)
{
	ParticleType type;
	switch (enemyType)
	{
		//case 1: type = ParticleType::enemyDeathGoat; break;
		//case 2: type = ParticleType::enemyDeathScorpion; break;
	default: return;
	}
	const float angle = dir < 0 ? 180.0f : 0.0f;
	startEmitter(type, handle, pos, angle);

}

void C_ParticleManager::UpdateParticle()
{
	for (auto& particle : m_particles)
	{
		const auto* config = GetConfig(particle.type);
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
				particle.pos = { m_pPlayer->GetPos().x,m_pPlayer->GetPos().y + 30 };
				float alpha = 0;
				float halfLife = config->lifeSpan / 2.0f;
				if (particle.age <= halfLife)alpha = (particle.age / halfLife) * 0.3f;
				else alpha = (particle.lifeSpan / halfLife) * 0.3f;
				particle.alpha = Clamp(alpha, 0.3f, 0.0f);
			}

			if (particle.type == ParticleType::dust)ToAmplitudeY(particle);
			if (particle.type == ParticleType::poison)ToAmplitudeX(particle);
			if (particle.type == ParticleType::burn)ToAmplitudeX(particle);
			if (particle.type == ParticleType::heal)ToAmplitudeX(particle);
			if (particle.type == ParticleType::dush)ToAmplitudeY(particle);
			if (particle.type == ParticleType::dead)
			{
				if (particle.age < 45)
				{
					particle.pos.x = particle.BasePos.x + Rnd() * 1.0f;
					particle.pos.y = particle.BasePos.y + Rnd() * 1.0f;
					particle.move = { 0,0 };
				}
				else
				{
					particle.move = particle.BaseMove;
					ToAmplitudeX(particle);
				}
			}

			if (particle.type == ParticleType::deadBoss)
			{
				if (particle.age >= 45)
				{
					ToAmplitudeX(particle);
					particle.move = { 0,1 };
				}
			}

			for (auto& emitter : m_emitter)
			{
				if (particle.type == emitter.type && emitter.handle == particle.handle)
				{
					if (ParticleType::sunfireAura == particle.type)
					{
						particle.pos += emitter.displacePos;
						particle.BasePos += emitter.displacePos;
					}
					if (ParticleType::sunfireAuraMiddle == particle.type)
					{
						particle.pos += emitter.displacePos;
						particle.BasePos += emitter.displacePos;
					}
					if (ParticleType::sunfireAuraHigh == particle.type)
					{
						particle.pos += emitter.displacePos;
						particle.BasePos += emitter.displacePos;
					}
				}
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
	float alpha = particle.color.A() * particle.alpha;
	Math::Color color = { particle.color.R(),particle.color.G(),particle.color.B(),alpha };
	Math::Rectangle rect = config->rect;
	if (particle.type == ParticleType::dust)if (particle.data == 0)return;
	if (particle.type == ParticleType::dust)rect = { CHIP_SIZE * particle.data,0,particle.size.first,particle.size.second };
	Math::Matrix sMat;
	Math::Matrix rMat;
	Math::Matrix tMat;
	Math::Matrix mat;

	sMat = Math::Matrix::CreateScale(particle.scale * config->scale.x * particle.renderScale.first * m_pCamera->GetZoomSize(), particle.scale * config->scale.y * particle.renderScale.second * m_pCamera->GetZoomSize(), 1);
	if (config->rotate)rMat = Math::Matrix::CreateRotationZ(ToRadians(particle.angle));
	tMat = Math::Matrix::CreateTranslation(draw.x, draw.y, 0);
	if (config->rotate)mat = sMat * rMat * tMat;
	else mat = sMat * tMat;

	int frame = static_cast<int>(particle.age * config->animeSpeed);

	if (!config->IsAnime)
	{
		D3D.SetBlendState(config->blend);
		SHADER.m_spriteShader.SetMatrix(mat);
		SHADER.m_spriteShader.DrawTex(config->tex, 0, 0, &rect, &color);
		D3D.SetBlendState(BlendMode::Alpha);
	}
	else
	{
		SHADER.m_spriteShader.SetMatrix(mat);

		if (config->mode == 0)frame = Clamp(frame, static_cast<int>(config->columnFrames) - 1, 0);
		else frame %= config->columnFrames;

		D3D.SetBlendState(config->blend);
		rect.x += rect.width * frame;
		SHADER.m_spriteShader.DrawTex(config->tex, 0, 0, &Math::Rectangle(rect.x, rect.y, rect.width, rect.height), &color);
		D3D.SetBlendState(BlendMode::Alpha);
	}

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

bool C_ParticleManager::IsPlaying(ParticleType a_type, int a_handle)
{
	// アクティブなエミッターがあるかどうかを確認する
	return std::any_of(m_emitter.begin(), m_emitter.end(),
		[a_type, a_handle](S_Emitter m_emitter)
		{return m_emitter.type == a_type && m_emitter.handle == a_handle && m_emitter.IsActive == true;});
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
