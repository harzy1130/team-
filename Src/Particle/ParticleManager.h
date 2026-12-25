#pragma once
#include "Pch.h"
#include "Constants/Constants.h"
#include "GameStateManager/GameStateManager.h"
#include "Map/Map.h"
#include "Player/PlayerBase.h"
#include "Camera/Camera.h"
#include "Effect/effect.h"
#include <algorithm>
#include <vector>

class C_GameStateManager;
class C_Map;
class C_PlayerBase;
class C_Camera;
class C_Effect;
class C_BossManager;
class C_BossBase;

class C_ParticleManager
{
public:

    void Init(C_GameStateManager* a_pGame, C_Map* a_pMap, C_PlayerBase* a_pPlayer, C_Camera* a_pCamera);
    void Update();
    void FrontDrawParticle();
    void MiddleDrawParticle();
    void BackDrawParticle();
    void RebuildPortal();

    //Emitterの生成要求を受け取る関数
    void UpdateEmitterRequest(ParticleType a_type, int a_handle, bool IsRequested, Math::Vector2 a_pos, Math::Vector2 a_move = { 0,0 }, float direction = 0, float drawAngle = 0, std::pair<float, float> a_scale = { 1,1 }, const Math::Color* a_color = nullptr);
    int PublishHandle() { return handleCnt++; }

    void SpawnEnemyDeath(Math::Vector2 pos, int dir, int handle, int enemyType);

    void Getparticle();

    void Release();
    void ClearParticle();
    void ClearByHandle(int a_handle);

    void ResetBossParticle(int a_handle);

    float Rnd();

    C_ParticleManager(const C_ParticleManager&) = delete;
    C_ParticleManager& operator=(const C_ParticleManager&) = delete;
    C_ParticleManager(C_ParticleManager&&) = delete;
    C_ParticleManager& operator=(C_ParticleManager&&) = delete;

    static C_ParticleManager& GetInstance()
    {
        static C_ParticleManager instance;
        return instance;
    }

private:
    C_ParticleManager();
    ~C_ParticleManager() = default;

    C_GameStateManager* m_pGame;
    C_Map* m_pMap;
    C_PlayerBase* m_pPlayer;
    C_Camera* m_pCamera;
    C_Effect* m_pEffect;
    C_BossManager* m_pBossManager;

    KdTexture m_chipTex;
    KdTexture m_grainTex;
    KdTexture m_atkUpTex;
    KdTexture m_defUpTex;
    KdTexture m_smokeTex;
    KdTexture m_healTex;
    KdTexture m_burnTex;
    KdTexture m_portalTex;
    KdTexture m_starTex;
    KdTexture m_glowTex;
    KdTexture m_portal1Tex;
    KdTexture m_portal2Tex;
    KdTexture m_circleTex;
    KdTexture m_fireTex;
    KdTexture m_lightningTex;
    KdTexture m_rockTex;
    KdTexture m_dushTex;
    KdTexture m_auraTex;
    KdTexture m_bubbleTex;
    KdTexture m_rayTex;
    KdTexture m_geminiSwapTex;

    std::vector<S_Portal> m_portal;
    //ここにcolor入れる
    void CreatePortal(MapChip a_chip, StageNum a_stage, Math::Vector2 a_pos);
    void UpdatePortal();
    void StopPortalEmitter();
    void DrawPortal();

    std::vector< S_Config> m_config;
    std::vector< S_Emitter> m_emitter;
    std::vector< S_Particle> m_particles;
    std::vector< std::pair<ParticleType, int>> m_playedTypes;

    int handleCnt = 1;
    int m_playerHandle;
    int m_bossHandle;

    void LoadConfig();

    void UpdatePlayer();

    void startEmitter(ParticleType a_type, int a_handle, Math::Vector2 a_pos, float direction, float a_drawAngle, std::pair<float, float> scale = { 1,1 }, const Math::Color* color = nullptr);
    void spawnParticle(ParticleType a_type, int a_handle, Math::Vector2 a_pos, float direction, const S_Emitter& emitter);
    void UpdateParticle();
    void UpdateEmitter();

    void DrawParticle(S_Particle particle);

    int GetUnderChip(Math::Vector2 a_pos);
    bool GetLandingFlg(C_PlayerBase* player);
    float GetPlayerDirection();

    void ToAmplitudeX(S_Particle& particle);
    void ToAmplitudeY(S_Particle& particle);
    bool IsPlaying(ParticleType a_type, int a_handle);
    const S_Config* GetConfig(ParticleType a_type);
    void EraseParticle(std::vector<S_Particle>& a_grain);

    //デバッグ用　　　消す
    const int Dtime = 180;
    int count = Dtime;
    bool debug = false;
};

#define PARTICLE C_ParticleManager::GetInstance()