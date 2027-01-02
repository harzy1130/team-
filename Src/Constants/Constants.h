#pragma once
//画面定数=======================================
const float SCREEN_HEIGHT = 720;
const float SCREEN_WIDTH = 1280;
const float TOP_EDGE = SCREEN_HEIGHT / 2;
const float BOTTOM_EDGE = -SCREEN_HEIGHT / 2;
const float RIGHT_EDGE = SCREEN_WIDTH / 2;
const float LEFT_EDGE = -SCREEN_WIDTH / 2;

//画像読み込み情報==============================
struct S_TextureInfo
{
	std::string path;
	std::string nickName;	
};

//GameState定数=================================
const float SCENETRANS_TIME = 60.0f;
const float LOAD_TIME = 60.0f;
const float TRANS_MIN_SCALE = 1.0f;
const float TRANS_MAX_SCALE = 10.0f;
const float TRANS_MAX_ANGLE = 100.0f;
const float TRANS_ZOOM_SIZE = 3.0f;
const float TRANS_ZOOM_TIME = 25.0f;
const float tileHeight = 16.0f;
const float tileWidth = 16.0f;

const enum GameState
{
	Title = 0,
	Select = 1,
	Game = 2,
	Result = 3
};

const enum TransInfo
{
	NotTrans = 0,
	Close = 1,
	Wait = 2,
	Open = 3
};

struct S_StageProgress
{
	bool unlock;
	bool clear;
};

struct S_TriggerState
{
	bool trigger;
	bool spawn;
};

const enum BossNumber
{
	Capricorn = 1,
	Pisces = 2,
	Scorpio = 3,
	Aquarius = 4,
	Leo = 5,
	Cancer = 6,
	Aries = 7,
	Taurus = 8,
	Gemini = 9,
	Virgo = 10,
	Sagittarius = 11,
	Libra = 12
};

struct S_RenderTarget
{
	float x;
	float y;
	float scale;
	float angle;
	Math::Matrix sMat;
	Math::Matrix rMat;
	Math::Matrix tMat;
	Math::Matrix mat;
};

//マップ定数====================================
const int		  CHIP_SIZE = 64;
const int		  CHIP_RADIUS = CHIP_SIZE / 2;
const int		  DECO_SPAWN_RATE = 70;
const std::string NEXT_ROW = "NEXT_ROW";

struct S_ChipData
{
	Math::Matrix mat;
	Math::Vector2 pos;
	Math::Vector2 draw;
	int data;
};

struct S_Decoration
{
	int type;            // 草(低)、草(高)、木など
	Math::Vector2 pos;   // 根元のワールド座標
	Math::Vector2 draw;
	Math::Matrix mat;   // 描画用行列
	float scale;         // 大きさのばらつき
	bool flip;           // 左右反転
};

struct S_DecorationInfo
{
	Math::Rectangle rect;
	float sink; // 地面に沈む量
	int weight; // 出やすさ
};

const S_DecorationInfo DECO_INFO[] =
{
	{ { 0, 0, 80,  64 }, 0.0f, 70 }, // 低い草
	{ { 80, 0, 80, 64 }, 0.0f, 30 }, // 高い草
};

const enum MapChip
{
	none = 0,
	dirt = 1,
	topWall = 2,
	stone = 3,
	topLeft = 4,
	topRight = 5,
	bottomLeft = 6,
	bottomRight = 7,
	leftWall = 8,
	rightWall = 9,
	topLeftCorner = 10,
	topRightCorner = 11,
	bottomLeftCorner = 12,
	bottomRightCorner = 13,
	bottomWall = 14,
	gate1 = 50,
	gate2 = 51,
	gate3 = 52,
	gate4 = 53,
	gateTutorial = 54,
	exitGate = 60,
	transWall = 100,
	enemySpawnPoint1 = 200, // やぎ（巡回）
	enemySpawnPoint2 = 201, // やぎ（待機）
	enemySpawnPoint3 = 202, // サソリ（巡回）
	enemySpawnPoint4 = 203, // サソリ（待機）
	enemySpawnPoint5 = 204,
	enemySpawnPoint6 = 205,
	//ボストリガー チップ
	boss1TriggerPoint = 401,	//山羊座
	boss2TriggerPoint = 402,	//うお座
	boss3TriggerPoint = 403,	//蠍座
	boss4TriggerPoint = 404,	//水瓶座
	boss5TriggerPoint = 405, //しし座
	boss6TriggerPoint = 406,	//かに座
	boss7TriggerPoint = 407,	//牡羊座
	boss8TriggerPoint = 408,	//おうし座
	boss9TriggerPoint = 409,	//ふたご座
	boss10TriggerPoint = 410,	//おとめ座
	boss11TriggerPoint = 411,	//いて座
	boss12TriggerPoint = 412,	//てんびん座
	//出現位置チップ
	boss1SpawnPoint = 501,	//山羊座
	boss2SpawnPoint = 502,	//うお座
	boss3SpawnPoint = 503,	//蠍座
	boss4SpawnPoint = 504,	//水瓶座
	boss5SpawnPoint = 505, //しし座
	boss6SpawnPoint = 506,	//かに座
	boss7SpawnPoint = 507,	//牡羊座
	boss8SpawnPoint = 508,	//おうし座
	boss9SpawnPoint = 509,	//ふたご座
	boss10SpawnPoint = 510,	//おとめ座
	boss11SpawnPoint = 511,	//いて座
	boss12SpawnPoint = 512	//てんびん座
};

struct S_BossPos
{
	MapChip chip;
	int row;
	int column;
};

const enum StageNum
{
	stageSelect = 0,
	stage1 = 1,
	stage2 = 2,
	stage3 = 3,
	stage4 = 4,
	Tutorial = 5,
	Test = 10,
};

// 武器練習と集団戦は地続きなので、ヒントの切替位置を集団戦の左端にも使う。
namespace TutorialCombat
{
	constexpr int SkillStartColumn = 64; // 0始まり
	constexpr int FinalGroup = 1;
}

//プレイヤー定数================================
const float      GRAVITY = 1.0f;
const float      JUMP_POWER = 20.0f;
static const int PTEX_SIZE = 64;
static const int PTEX_RADIUS = PTEX_SIZE / 2;

struct S_Status
{
	//通常ステータス
	int maxHp;
	float def;
	float atk;
	//特殊ステータス
	float lifStl;		//ライフスティール
	float msUP;		//移動速度
	float hpRegene;	//ライフリジェネ
	float crtDmgP;	//クリティカルダメージ
	float crtRate;	//クリティカル率
	float skillHaste;	//スキルヘイスト
	float increasedASP;//増加攻撃速度
	float effectResistance; //状態異常耐性
	float skillDamageIncreaseP; //スキルダメージ軽減


	S_Status operator+(const S_Status& rhs) const
	{
		return {
			maxHp + rhs.maxHp,
			def + rhs.def,
			atk + rhs.atk,
			lifStl + rhs.lifStl,
			msUP + rhs.msUP,
			hpRegene + rhs.hpRegene,
			crtDmgP + rhs.crtDmgP,
			crtRate + rhs.crtRate,
			skillHaste + rhs.skillHaste,
			increasedASP + rhs.increasedASP,
			effectResistance + rhs.effectResistance,
			skillDamageIncreaseP + rhs.skillDamageIncreaseP
		};
	}
	S_Status operator+=(const S_Status& rhs)
	{
		maxHp += rhs.maxHp;
		def += rhs.def;
		atk += rhs.atk;
		lifStl += rhs.lifStl;
		msUP += rhs.msUP;
		hpRegene += rhs.hpRegene;
		crtDmgP += rhs.crtDmgP;
		crtRate += rhs.crtRate;
		skillHaste += rhs.skillHaste;
		increasedASP += rhs.increasedASP;
		effectResistance += rhs.effectResistance;
		skillDamageIncreaseP += rhs.skillDamageIncreaseP;
		return *this;
	}
};
//プレイヤーのギア定数=============================

static const int PLAYER_GEAR_NUM = 8;


//ボス定数======================================

const std::string BOSS_TEX_PATH = "Src/Boss/Texture/";

//HitBase定数=================================
struct S_HitBase
{
	RECT rect;
	bool hitTop;
	bool hitBottom;
	bool hitLeft;
	bool hitRight;
	Math::Vector2 pos;
	Math::Vector2 move;
	float radius;
};

struct S_HitRect
{
	bool left;
	bool top;
	bool right;
	bool bottom;
};

struct S_CircleObjects {
	Math::Vector2 gap;
	float radius;
};

struct S_RectObjects {
	Math::Vector2 gap;
	RECT rect;
};

struct S_ObbObjects {
	Math::Vector2 center;
	Math::Vector2 halfSize;
	float angle;
};
//ナンバーUI定数=============================
enum E_iconTypeNUI
{
	dont_drawNUI,
	drawNUI,
};

enum E_DrawModeNUI
{
	normalNUI,
	RightAlignmentNUI
};

enum E_MoveModeNUI
{
	DntMoveNUI,
	badEffectNUI,
	upNUI,
	dmgNUI,
};

enum E_CameraModeNUI
{
	screenNUI,
	inGameNUI
};

struct S_colorNUI
{
	Math::Color m_criticalColor = { 1,0.27f,0,1 };
	Math::Color m_dmgColor = { 1.0f,0.847f,0.0f,1 };
	Math::Color m_enemyDmgColor = { 0.724f,0,0,1 };
	Math::Color m_gearDmgColor = { 0.333f,0.866f,0.960f,1 };
	Math::Color m_frameColor = { 0,0,0,1 };
};

//カメラ移動定数==============================

static const float CAMERA_SPEED = 0.1f;

enum ZoomMode
{
	AutoMode,
	TimeMode,
	SpeedMode,
};

struct S_ShakeData
{
	float power;
	int time;
};

enum SceneCamera
{
	normalScene = 1,
	appearBoss,
	bossBattle
};

//カーソル定数==============================

enum E_CursorMode
{
	normal,
	hand,
	grasp,
	inGame,
};

//UI用定数====================================

static const Math::Color VALID_COLOR = Math::Color{ 1.0, 1.0, 1.0, 1.0f };
static const Math::Color INVALID_COLOR = Math::Color{ 0.4, 0.4, 0.4, 1.0f };

static const int lightNum = 8;
struct S_Light
{
	Math::Vector2 scale = Math::Vector2{ 1.0f, 1.0f };
	float deg;
	Math::Color color;
	Math::Matrix mat;
};
struct S_Grow
{
	S_Light light[lightNum];
	Math::Vector2 pos;
	float size;
	float destSize;
};

struct S_StatusChip
{
	std::shared_ptr<KdTexture*> pTex;
	float* maxTime;
	float* time;
	int* cnt;
};
//パーティクル定数=============================

enum ParticleType
{
	dust = 0,
	atkUp = 1,
	atkUp2 = 2,
	defUp1 = 3,
	defUp2 = 4,
	heal = 5,
	heal2 = 6,
	poison = 7,
	poison2 = 8,
	burn = 9,
	atkDown = 10,
	atkDown2 = 11,
	star = 12,
	portalGrain = 13,
	grow = 14,
	portal1 = 15,
	portal2 = 16,
	dush = 17,
	landingDust = 18,
	dead = 19,
	ripples = 20,
	landingRipples = 21,
	heal3 = 22,
	dushChargeStance = 23,
	meteorStrikeTrail = 24,
	meteorStrikeSmoke = 25,
	deadBoss = 26,
	meteorStrikeFall = 27,
	meteorStrikeFallShok = 28,
	earthquakeRock = 29,
	surfingTrail = 30,
	puddle = 31,
	feel = 32,
	sunfireAura = 33,
	sunfireAuraMiddle = 34,
	sunfireAuraHigh = 35,
	bubblePop = 36,
	ray = 37,
	geminiSwap = 38
};

enum AnimeMode
{
	Once = 0,
	Loop = 1
};

struct S_Config
{
	ParticleType type;
	KdTexture* tex;
	BlendMode blend;
	Math::Color color;
	std::pair<long, long> size;
	Math::Rectangle rect;
	std::pair<float, float> randomOffsetX;
	std::pair<float, float> randomOffsetY;
	std::pair<float, float> randomOffsetRiseSpeed;
	std::pair<float, float> randomOffsetSpeed;
	std::pair<float, float> randomOffsetAngle;
	Math::Vector2 acceleration;
	float initialSpeed;
	float launchAngle;
	float drawInitialAngle;
	float rotateSpeed;
	float amplitude;
	float amplitudeSpeed;
	float alphaStart;
	float alphaEnd;
	Math::Vector2 scale;
	std::pair<float, float> randomScale;
	float scaleStart;
	float scaleEnd;
	float lifeSpan;
	//生成数
	int generateNum;
	//連続生成時間
	int generateTime;
	//生成間隔
	int generateInterval;
	int drawLayer;
	//追従するか
	bool IsFollow;
	bool rotate;
	bool IsRepeat;
	bool IsAnime;
	AnimeMode mode;
	float animeSpeed;
	int columnFrames;
};

struct S_Emitter
{
	ParticleType type;
	int handle;
	Math::Vector2 pos;
	Math::Vector2 displacePos;
	std::pair<float, float> renderScale = { 1,1 };
	bool hasColor = false;
	Math::Color color = { 1,1,1,1 };
	//経過時間
	int elapsedTime;
	//生成間隔時間
	int generateIntervalTime;
	float sourceAngle;
	float drawAngle;
	bool IsActive;
	bool IsRepeat;
	bool IsFollow;
};

struct S_Particle
{
	ParticleType type;
	int handle;
	Math::Color color;
	Math::Vector2 pos;
	Math::Vector2 BasePos;
	Math::Vector2 move;
	Math::Vector2 BaseMove;
	Math::Vector2 currentAcceleration;
	std::pair<long, long> size;
	int age;
	int data;
	int drawLayer;
	float startPhase;
	float angle;
	float angleSpeed;
	float scale;
	float randomScale;
	std::pair<float, float> renderScale = { 1,1 };
	float alpha;
	float lifeSpan;
	bool IsActive;
};

struct S_Portal
{
	MapChip gateChip;
	StageNum stageNum;
	int handle;
	Math::Vector2 scale = Math::Vector2{ 1.0f, 1.0f };
	Math::Vector2 pos;
	Math::Vector2 drawPos;
	Math::Color color;
	Math::Rectangle rect;
	Math::Matrix mat;
	bool isActive;
};

//AoE定数========================================
enum AoEType
{
	Circle,
	Square,
	Line,
};

struct S_AoEData
{
	Math::Vector2 pos;
	AoEType type;
	Math::Vector2 size;
	float timer;
};

//Projectile定数=================================

const enum FlyResult
{
	End,
	Hit,
	None,
};
const enum FlyState
{
	Idle,
	Attack,
	Fly,
};