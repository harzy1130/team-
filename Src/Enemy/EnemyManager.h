#pragma once
#include "Enemy1.h"
#include "Enemy2.h"
#include "Enemy3.h"
#include <memory>
#include <vector>
#include <map>
#include <functional>
#include <utility>

class C_UIManager;
// ステージごとの配置データから敵を生成し、更新・描画・解放をまとめて行う。
class EnemyManager
{
public:
    struct DeathEvent
    {
        int enemyType;
        Math::Vector2 position;
        int direction;
    };
    using DeathEffectCallback = std::function<void(const DeathEvent&)>;
    void SetDeathEffectCallback(DeathEffectCallback callback) { m_deathEffectCallback = std::move(callback); }
    bool Init(C_PlayerBase* player, C_Hit* hit, C_Camera* camera, C_Map* map, C_UIManager* uiManager);
    void Update(C_PlayerBase* player, bool active);
    void DrawVision();
    void DrawStatusIndicators();
    // 通常は索敵範囲を隠し、必要な時だけデバッグ表示を有効にする。
    void SetVisionVisible(bool visible) { m_showVision = visible; }
    void Draw();
    void Release();

    std::size_t GetCount() const { return m_pAllEnemies.size(); }
    std::size_t GetAliveCount() const;
    // 生存リストの添字とは別に、生成順の番号をステージ内で維持する。
    int GetStage() const { return m_stage; }
    std::size_t GetSpawnCount() const { return m_spawnProgress.size(); }
    bool IsSpawnDefeated(std::size_t spawnIndex) const;
    // マップの列・行は0始まり。指定マスの下にある足場の敵を登録する。
    // 同じ床の一部だけを使う場合は左右の列を指定する。右端の -1 は制限なし。
    bool RegisterPlatformGroup(int groupId, int col, int row, int minCol = 0, int maxCol = -1);
    std::size_t GetGroupSize(int groupId) const;
    bool IsGroupDefeated(int groupId) const;

    // 生存中の敵が1体でも追跡中なら、交戦状態を維持する。
    bool HasEngagedEnemy() const;
    void CheckRealtimePlayerHits(C_PlayerBase* player, const Math::Vector2& previousPlayerPosition);

    EnemyBase* GetEnemy(std::size_t index);
    const EnemyBase* GetEnemy(std::size_t index)const;

    Enemy1* GetEnemy1(std::size_t index);
    const Enemy1* GetEnemy1(std::size_t index) const;
    Enemy2* GetEnemy2(std::size_t index);
    const Enemy2* GetEnemy2(std::size_t index) const;
    bool SpawnEnemy2(const Enemy2::SpawnSettings& spawn);
    bool SpawnEnemy1(Enemy1::SpawnSettings a_spawn);
    bool SpawnEnemy1(float a_x,float a_y);
    bool SpawnEnemy3(const Enemy3::SpawnSettings& spawn);
    void KillSummonedSheep(const BossSummonGroup& group);
   
private:
    struct SpawnProgress
    {
        EnemyBase* enemy = nullptr;
        bool defeated = false;
        int column = -1; // マップ配置以外の追加召喚はグループに含めない。
        int floorRow = -1;
    };
    std::vector<SpawnProgress> m_spawnProgress;
    // 敵本体が消えても有効な生成記録の番号を保持する。
    std::map<int, std::vector<std::size_t>> m_groups;
    int FindFloorRow(int col, int row) const;
    void UpdateGroupAlerts();
    DeathEffectCallback m_deathEffectCallback;
    void LoadStage();
    void ClearEnemies();
    // テクスチャを持つ敵本体はコピーせず、所有ポインターで保持する。
    std::vector<std::unique_ptr<Enemy1>> m_enemies1;
    std::vector<std::unique_ptr<Enemy2>> m_enemies2;
	std::vector<std::unique_ptr<Enemy3>> m_enemies3;
    C_Hit* m_hit = nullptr;
    C_Camera* m_camera = nullptr;
    C_Map* m_map = nullptr;
	C_UIManager* m_uiManager = nullptr;
	C_PlayerBase* m_pPlayer = nullptr;
    int m_stage = -1;
    bool m_wasActive = false;
    bool m_debugSpawnWasDown = false;
    bool m_showVision = false;
    // ステージ切り替えでは再読込せず、全ての敵が共通の画像を使う。
    KdTexture m_questionIcon;
    KdTexture m_alertIcon;
    KdTexture m_attackIcon;

    // m_enemies が所有し、ここでは EnemyBase として参照する非所有ポインター一覧。
    std::vector<EnemyBase*> m_pAllEnemies;
};
