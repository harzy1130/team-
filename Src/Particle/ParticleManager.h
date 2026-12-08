#pragma once
#include "Pch.h"
#include "Constants/Constants.h"
#include "Map/Map.h"
#include "Player/PlayerBase.h"
#include "Camera/Camera.h"
#include "Effect/effect.h"
#include <algorithm>
#include <vector>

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
    rock = 12,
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
};

struct S_Emitter
{
    ParticleType type;
    Math::Vector2 pos;
    //経過時間
    int elapsedTime;
    //生成間隔時間
    int generateIntervalTime;
    float sourceAngle;
    bool IsActive;
    bool IsRepeat;
    bool IsFollow;
};

struct S_Particle
{
    ParticleType type;
    Math::Color color;
    Math::Vector2 pos;
    Math::Vector2 BasePos;
    Math::Vector2 move;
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
    float alpha;
    float lifeSpan;
    bool IsActive;
    bool flipX;
};

class C_Map;
class C_PlayerBase;
class C_Camera;
class C_Effect;

class C_ParticleManager
{
public:
    C_ParticleManager();
    ~C_ParticleManager() = default;

    void Init(C_Map* a_pMap, C_PlayerBase* a_pPlayer, C_Camera* a_pCamera);
    void Update();
    void FrontDrawParticle();
    void BackDrawParticle();

    int Getparticle() { return m_particles.size(); }

    void SetTexture(KdTexture* a_pChipTex, KdTexture* a_pGrainTex, KdTexture* a_pAtkUpTex, KdTexture* a_pDefUpTex, KdTexture* a_pSmokeTex, KdTexture* a_pHealTex, KdTexture* a_pBurnTex);

private:
    C_Map* m_pMap;
    C_PlayerBase* m_pPlayer;
    C_Camera* m_pCamera;
    C_Effect* m_pEffect;

    KdTexture* m_pChipTex;
    KdTexture* m_pGrainTex;
    KdTexture* m_pAtkUpTex;
    KdTexture* m_pDefUpTex;
    KdTexture* m_pSmokeTex;
    KdTexture* m_pHealTex;
    KdTexture* m_pBurnTex;

    std::vector< S_Config> m_config;
    std::vector< S_Emitter> m_emitter;
    std::vector< S_Particle> m_particles;
    std::vector< ParticleType> m_playedTypes;

    void LoadConfig();

    void UpdatePlayer();

    void startEmitter(ParticleType a_type, Math::Vector2 a_pos, float direction);
    void spawnParticle(ParticleType a_type, Math::Vector2 a_pos, float direction);
    void UpdateParticle();
    void UpdateEmitter();
    //Emitterの生成要求を受け取る関数
    void UpdateEmitterRequest(ParticleType a_type, bool IsRequested, Math::Vector2 a_pos, Math::Vector2 a_move, float direction);

    void DrawParticle(S_Particle particle);

    int GetUnderChip(Math::Vector2 a_pos);
    bool GetLandingFlg(C_PlayerBase* player);
    float GetPlayerDirection();

    void ToAmplitudeX(S_Particle& particle);
    void ToAmplitudeY(S_Particle& particle);
    bool IsPlaying(ParticleType a_type);
    const S_Config* GetConfig(ParticleType a_type);
    void EraseParticle(std::vector<S_Particle>& a_grain);
    float Rnd();

    //デバッグ用　　　消す
    const int Dtime = 180;
    int count = Dtime;
    bool debug = false;
};