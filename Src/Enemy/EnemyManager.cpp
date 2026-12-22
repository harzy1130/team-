#include "Pch.h"
#include "EnemyManager.h"
#include "Map/Map.h"
#include "Constants/Constants.h"
#include <algorithm>
#include <cmath>

bool EnemyManager::Init(C_Hit* hit, C_Camera* camera, C_Map* map)
{
    Release();
    m_hit = hit;
    m_camera = camera;
    m_map = map;
    if (m_hit == nullptr || m_camera == nullptr || m_map == nullptr) return false;
    // 初回のステージ更新を止めないよう、タイトル表示前に画像を準備する。
    if (!Enemy1::PreloadSprites() || !Enemy2::PreloadSprites())
    {
        OutputDebugStringA("Enemy sprite preload failed.\n");
        return false;
    }
    if (!m_questionIcon.Load("Src/Enemy/Texture/EnemyState_Question.png")
        || !m_alertIcon.Load("Src/Enemy/Texture/EnemyState_Alert.png")
        || !m_attackIcon.Load("Src/Enemy/Texture/EnemyState_Attack.png"))
    {
        OutputDebugStringA("Enemy state icon load failed.\n");
        Release();
        return false;
    }
    return true;
}

void EnemyManager::Update(C_PlayerBase* player, bool active)
{
    // 両キーの押下状態を確認し、組み合わせが成立した瞬間だけ召喚する。
    const bool spawnDown = (GetAsyncKeyState('E') & 0x8000) != 0
        && (GetAsyncKeyState('1') & 0x8000) != 0;
    const bool spawnPressed = spawnDown && !m_debugSpawnWasDown;
    m_debugSpawnWasDown = spawnDown;
	if (m_debugSpawnWasDown)SpawnEnemy3({ m_camera->GetPos().x, m_camera->GetPos().y, 1 });
    if (!active || m_map == nullptr || m_hit == nullptr || m_camera == nullptr)
    {
        if (m_wasActive) ClearEnemies();
        m_wasActive = false;
        m_stage = -1;
        return;
    }
    if (!m_wasActive || m_stage != m_map->GetStageNum())
    {
        LoadStage();
        m_stage = m_map->GetStageNum();
        m_wasActive = true;
    }
    // ステージ読み込みと参照先の確認を終えてから生成する。
    if (spawnPressed)
    {
        const auto pos = m_camera->GetPos();
        SpawnEnemy1(pos.x, pos.y);
    }
    const EnemyBase* debugEnemy = GetEnemy(m_debugEnemy);
    std::vector<DeathEvent> deathEvents;
    for (std::size_t i = 0; i < m_enemies1.size(); ++i)
    {
        m_enemies1[i]->SetDamageTestEnabled(m_enemies1[i].get() == debugEnemy);
        m_enemies1[i]->Update(player, true);
        if (m_enemies1[i]->ConsumeDeathEvent())
            deathEvents.push_back({ 1, m_enemies1[i]->GetDeathPosition(), m_enemies1[i]->GetDeathDirection() });
    }
    for (const auto& enemy : m_enemies2)
    {
        enemy->SetDamageTestEnabled(enemy.get() == debugEnemy);
        enemy->Update(player, true);
        if (enemy->ConsumeDeathEvent())
            deathEvents.push_back({ 2, enemy->GetDeathPosition(), enemy->GetDeathDirection() });
    }
    for (const auto& enemy : m_enemies3)
    {
        //enemy->SetDamageTestEnabled(enemy.get() == debugEnemy);
        enemy->Update();
        if (enemy->ConsumeDeathEvent())
            deathEvents.push_back({ 3, enemy->GetDeathPosition(), enemy->GetDeathDirection() });
    }
    // 死亡アニメーション終了後、非所有ポインターを先に外してから本体を解放する。
    // 死亡演出後に本体を消しても、どの生成個体を倒したかは失わない。
    for (auto& spawn : m_spawnProgress)
    {
        if (spawn.enemy != nullptr && !spawn.enemy->GetAlive())
        {
            spawn.defeated = true;
            spawn.enemy = nullptr;
        }
    }
    UpdateGroupAlerts();

    m_pAllEnemies.erase(std::remove_if(m_pAllEnemies.begin(), m_pAllEnemies.end(),
        [](const EnemyBase* pEB) {
            return pEB->CanRemove();
        }),
        m_pAllEnemies.end());

	m_enemies1.erase(std::remove_if(m_enemies1.begin(), m_enemies1.end(),
        [](const std::unique_ptr<Enemy1>& enemy) {
            if (!enemy->CanRemove())return false;
			enemy->Release();
			return true;
        }),
		m_enemies1.end());
    m_enemies2.erase(std::remove_if(m_enemies2.begin(), m_enemies2.end(),
        [](const std::unique_ptr<Enemy2>& enemy) {
            if (!enemy->CanRemove()) return false;
            enemy->Release(); return true;
        }), m_enemies2.end());
    if (m_debugEnemy >= m_pAllEnemies.size())
    {
        m_debugEnemy = 0;
    }
    // 座標・向きのコピーだけを通知する。敵が消えてもエフェクト側で再生を続けられる。
    // 登録側が敵を追加しても配列の走査を壊さないよう、更新と削除を終えてから呼ぶ。
    const auto callback = m_deathEffectCallback;
    if (callback) for (const auto& event : deathEvents) callback(event);
}

void EnemyManager::LoadStage()
{
    ClearEnemies();
    const int height = static_cast<int>(m_map->GetHeight());
    if (height == 0) return;
    const int width = static_cast<int>(m_map->GetWidth());
    int exitCol = -1, exitRow = -1;
    // マップに配置された敵の出現列と足場を、移動を始める前に記録する。
    for (int col = 0; col < width; ++col)
    {
        for (int row = 0; row < height; ++row)
        {
            const int chip = m_map->GetData(row, col);
            if (chip == MapChip::exitGate)
            {
                exitCol = col;
                exitRow = row;
                continue;
            }
            if (chip < MapChip::enemySpawnPoint1 || chip > MapChip::enemySpawnPoint4) continue;
            const auto pos = m_map->GetPosition(row, col);
            bool spawned = false;
            switch (chip)
            {
            case MapChip::enemySpawnPoint1: // 山羊
            case MapChip::enemySpawnPoint2:
                spawned = SpawnEnemy1({pos.x, pos.y, chip == MapChip::enemySpawnPoint1});
                break;
            case MapChip::enemySpawnPoint3: // サソリ
            case MapChip::enemySpawnPoint4:
                spawned = SpawnEnemy2({pos.x, pos.y, chip == MapChip::enemySpawnPoint3});
                break;
            }
            if (spawned)
            {
                auto& spawn = m_spawnProgress.back();
                spawn.column = col;
                spawn.floorRow = FindFloorRow(col, row);
            }
        }
    }

    // ステージごとのグループ設定。出口のある足場のうち、スキル練習エリアだけを対象にする。
    if (m_map->GetStageNum() == StageNum::Tutorial)
    {
        const int start = TutorialCombat::SkillStartColumn;
        if (exitCol < 0) { exitCol = start; exitRow = 0; }
        RegisterPlatformGroup(TutorialCombat::FinalGroup, exitCol, exitRow, start);
    }
}

int EnemyManager::FindFloorRow(int col, int row) const
{
    const int height = static_cast<int>(m_map->GetHeight());
    for (; row < height; ++row)
        if (m_map->GetCollisionFlg(row, col)) return row;
    return -1;
}

bool EnemyManager::RegisterPlatformGroup(int groupId, int col, int row, int minCol, int maxCol)
{
    if (!m_map || m_map->GetHeight() == 0 || col < 0 || row < 0) return false;
    const int width = static_cast<int>(m_map->GetWidth());
    if (maxCol < 0) maxCol = width - 1;
    if (minCol < 0 || col < minCol || col > maxCol || maxCol >= width) return false;
    const int floor = FindFloorRow(col, row);
    if (floor <= 0) return false;

    // 床が途切れる位置、または頭上に壁がある位置で区切る。
    const auto walkable = [&](int x) {
        return m_map->GetCollisionFlg(floor, x) && !m_map->GetCollisionFlg(floor - 1, x);
    };
    if (!walkable(col)) return false;
    int left = col, right = col;
    while (left > minCol && walkable(left - 1)) --left;
    while (right < maxCol && walkable(right + 1)) ++right;

    auto& members = m_groups[groupId];
    members.clear();
    for (std::size_t i = 0; i < m_spawnProgress.size(); ++i)
    {
        const auto& spawn = m_spawnProgress[i];
        if (spawn.floorRow == floor && left <= spawn.column && spawn.column <= right)
            members.push_back(i);
    }
    return true;
}

std::size_t EnemyManager::GetGroupSize(int groupId) const
{
    const auto it = m_groups.find(groupId);
    return it == m_groups.end() ? 0 : it->second.size();
}

bool EnemyManager::IsGroupDefeated(int groupId) const
{
    const auto it = m_groups.find(groupId);
    if (it == m_groups.end() || it->second.empty()) return false;
    return std::all_of(it->second.begin(), it->second.end(),
        [this](std::size_t i) { return IsSpawnDefeated(i); });
}

void EnemyManager::UpdateGroupAlerts()
{
    for (const auto& group : m_groups)
    {
        const auto& members = group.second;
        const bool alerted = std::any_of(members.begin(), members.end(), [this](std::size_t i) {
            const auto* enemy = m_spawnProgress[i].enemy;
            return enemy && enemy->IsChasing();
        });
        if (!alerted) continue;
        for (const auto i : members)
            if (auto* enemy = m_spawnProgress[i].enemy) enemy->AlertFromAlly();
    }
}

bool EnemyManager::SpawnEnemy1(Enemy1::SpawnSettings a_spawn)
{
    auto enemy = std::make_unique<Enemy1>();
    if (!enemy->Init(m_hit, m_camera, m_map, a_spawn) || !enemy->PlaceOnMap(m_map))
    {
        OutputDebugStringA("Enemy spawn failed: texture or ground unavailable.\n");
        return false;
    }
    EnemyBase* enemyBase = enemy.get();
    m_enemies1.push_back(std::move(enemy));
    m_pAllEnemies.push_back(enemyBase);
    m_spawnProgress.push_back({enemyBase, false});
    return true;
}

bool EnemyManager::SpawnEnemy1(float a_x, float a_y)
{
    return SpawnEnemy1({a_x, a_y});
}

bool EnemyManager::SpawnEnemy3(const Enemy3::SpawnSettings& spawn)
{
	auto enemy = std::make_unique<Enemy3>();
    if (!enemy->Init(m_hit, m_camera, m_map, spawn) || !enemy->PlaceOnMap(m_map))
    {
        OutputDebugStringA("Enemy spawn failed: texture or ground unavailable.\n");
        return false;
    }
    EnemyBase* enemyBase = enemy.get();
    m_enemies3.push_back(std::move(enemy));
    m_pAllEnemies.push_back(enemyBase);
    m_spawnProgress.push_back({ enemyBase, false });
    return true;
}

void EnemyManager::DrawVision()
{
    if (!m_showVision) return;
    for (auto* enemy : m_pAllEnemies) enemy->DrawVision();
}

void EnemyManager::Draw()
{
    for (const auto& allenemy : m_pAllEnemies)allenemy->Draw();
    DrawStatusIndicators();
}

void EnemyManager::DrawStatusIndicators()
{
    const auto camera = m_camera != nullptr ? m_camera->GetPos() : Math::Vector2(0.0f, 0.0f);
    const  auto zoom = m_camera != nullptr ? m_camera->GetZoomSize() : 1.0f;
    const Math::Color color(1.0f, 1.0f, 1.0f, 1.0f);
    for (const auto* enemy : m_pAllEnemies)
    {
        KdTexture* icon = nullptr;
        int size = 32;
        switch (enemy->GetAwarenessState())
        {
        case EnemyBase::AwarenessState::Suspicious: icon = &m_questionIcon; break;
        case EnemyBase::AwarenessState::Alert: icon = &m_alertIcon; break;
        case EnemyBase::AwarenessState::Attack: icon = &m_attackIcon; size = 40; break;
        default: continue;
        }
        const auto& info = icon->GetInfo();
        if (info.Width == 0 || info.Height == 0) continue;
        // 敵の向きで反転せず、ワールド座標の右上からカメラ位置を一度だけ引く。
        const auto matrix = Math::Matrix::CreateScale(zoom, zoom, 1) *
            Math::Matrix::CreateTranslation(
                (enemy->GetPos().x + ((enemy->GetRect().right + 8) * enemy->GetDirection()) - camera.x) * zoom,
                (enemy->GetHitTop() + 24.0f - camera.y) * zoom, 0.0f);
        SHADER.m_spriteShader.SetMatrix(matrix);
        const Math::Rectangle source(0, 0, static_cast<int>(info.Width), static_cast<int>(info.Height));
        SHADER.m_spriteShader.DrawTex(icon, 0, 0, size, size, &source, &color, { 0.5f, 0.5f });
    }
    SHADER.m_spriteShader.SetMatrix(Math::Matrix::Identity);
}

void EnemyManager::CheckRealtimePlayerHits(C_PlayerBase* player,
    const Math::Vector2& previousPlayerPosition)
{
    if (m_map == nullptr || m_stage != m_map->GetStageNum()) return;
    for (auto* enemy : m_pAllEnemies)
        if (enemy != nullptr && enemy->GetAlive()) enemy->CheckRealtimePlayerHits(player, previousPlayerPosition);
}

bool EnemyManager::HasEngagedEnemy() const
{
    for (const auto* enemy : m_pAllEnemies)
        if (enemy != nullptr && enemy->GetAlive() && enemy->IsChasing()) return true;
    return false;
}

std::size_t EnemyManager::GetAliveCount() const
{
    std::size_t count = 0;
    for (const auto* enemy : m_pAllEnemies) if (enemy->GetAlive()) ++count;
    return count;
}

EnemyBase* EnemyManager::GetEnemy(std::size_t index)
{
    return index < m_pAllEnemies.size() ? m_pAllEnemies[index] : nullptr;
}

const EnemyBase* EnemyManager::GetEnemy(std::size_t index) const
{
    return index < m_pAllEnemies.size() ? m_pAllEnemies[index] : nullptr;
}

Enemy1* EnemyManager::GetEnemy1(std::size_t index)
{
    return index < m_enemies1.size() ? m_enemies1[index].get() : nullptr;
}

const Enemy1* EnemyManager::GetEnemy1(std::size_t index) const
{
    return index < m_enemies1.size() ? m_enemies1[index].get() : nullptr;
}

void EnemyManager::SetDebugEnemy(std::size_t index)
{
    m_debugEnemy = index < m_pAllEnemies.size() ? index : 0;
}

void EnemyManager::ClearEnemies()
{
    m_groups.clear();
    m_spawnProgress.clear();
    m_pAllEnemies.clear();
    for (const auto& enemy : m_enemies1) enemy->Release();
    m_enemies1.clear();
    for (const auto& enemy : m_enemies2) enemy->Release();
    m_enemies2.clear();
    m_debugEnemy = 0;
}

void EnemyManager::Release()
{
    ClearEnemies();
    m_deathEffectCallback = nullptr;
    m_hit = nullptr;
    m_camera = nullptr;
    m_map = nullptr;
    m_stage = -1;
    m_wasActive = false;
    m_debugSpawnWasDown = false;
    m_showVision = false;
    m_questionIcon.Release();
    m_alertIcon.Release();
    m_attackIcon.Release();
}

Enemy2* EnemyManager::GetEnemy2(std::size_t index)
{
    return index < m_enemies2.size() ? m_enemies2[index].get() : nullptr;
}

const Enemy2* EnemyManager::GetEnemy2(std::size_t index) const
{
    return index < m_enemies2.size() ? m_enemies2[index].get() : nullptr;
}

bool EnemyManager::SpawnEnemy2(const Enemy2::SpawnSettings& spawn)
{
    auto enemy = std::make_unique<Enemy2>();
    if (!enemy->Init(m_hit, m_camera, m_map, spawn) || !enemy->PlaceOnMap(m_map))
    {
        OutputDebugStringA("Enemy2 spawn failed: texture or ground unavailable.\n");
        return false;
    }
    EnemyBase* base = enemy.get();
    m_enemies2.push_back(std::move(enemy));
    m_pAllEnemies.push_back(base);
    m_spawnProgress.push_back({base, false});
    return true;
}
bool EnemyManager::IsSpawnDefeated(std::size_t spawnIndex) const
{
    if (spawnIndex >= m_spawnProgress.size()) return false;
    const auto& spawn = m_spawnProgress[spawnIndex];
    // プレイヤーの攻撃で倒れた直後も、次の敵更新を待たずに反映する。
    return spawn.defeated || (spawn.enemy != nullptr && !spawn.enemy->GetAlive());
}
