#pragma once
#include "hit/HitBase.h"
#include "UI/UIManager.h"
#include"Effect/effect.h"

class C_Map;
class C_PlayerBase;

// 左右に巡回する敵。共通の当たり判定データは HitBase を使用する。
class EnemyBase  : public HitBase
{
public:

    EnemyBase();
	EnemyBase(C_UIManager* a_pUIManager);
    enum class AwarenessState { None, Suspicious, Alert, Attack };
    // 描画用の状態だけを返し、索敵や攻撃のタイミングは変更しない。
    AwarenessState GetAwarenessState() const;
    virtual bool IsAttackWarningActive() const { return false; }

    // speed は固定更新 1 回あたりの移動量（ピクセル）を表す。
    // テクスチャの読み込みに失敗した場合は false を返す。
    bool Init(C_PlayerBase* a_pPlayer, C_Hit* a_pHit = nullptr, C_Camera* a_pCamera = nullptr, float x = 0.0f, float y = 0.0f,
        float speed = 2.0f, const char* texturePath = "Texture/Chara.png", bool patrol = true);
    void Update();
    void CalcMat();
    virtual void Draw();
    virtual void CheckRealtimePlayerHits(C_PlayerBase* player, const Math::Vector2& previousPlayerPosition) {}
    virtual void Release();

    // 生存中のターゲットを設定する。プレイヤーが死亡した場合は nullptr を渡す。
    void SetTarget(const HitBase* target) { m_target = target; }
    void SetVisionMap(C_Map* map) { m_visionMap = map; }
    void SetVision(float range, float fullAngleDegrees, float loseDistance);
    void SetChaseSpeed(float speed) { m_chaseSpeed = std::max(0.0f, speed); }
    bool IsChasing() const { return m_chasing; }
    // 仲間からの知らせで振り向く。壁越しや追跡範囲外では反応しない。
    void AlertFromAlly()
    {
        if (m_bAlive && !m_chasing && m_target && HasLineOfSight(*m_target, m_loseDistance))
            m_chasing = true;
    }
    void ResetAwareness()
    {
        m_target = nullptr;
        m_chasing = false;
    }
    void DrawVision();
    // 現在のステージの地面上へ再配置し、以前の落下速度をリセットする。
    bool PlaceOnMap(C_Map* map);

    // 死亡中・無敵中・ダメージが 0 以下の場合は false を返す。
    // 受傷後の無敵付与は現在無効。第3引数と計時処理は再有効化に備えて残す。
    float TakeDamage(int damage, float attackFromX, bool m_bIsCritical, bool m_bIsGearDamage, bool a_bInvincible = true);
    bool IsInvincible() const { return m_invincibleFrames > 0; }
    bool IsHurt() const { return m_hurtFrames > 0; }

    void SetHp(int hp);
    void SetAtk(int atk);
    void SetMoveSpeed(float speed);

    int GetHp() const { return m_hp; }
    int GetAtk() const { return m_atk; }
    float GetMoveSpeed() const { return m_moveSpeed; }
    bool GetAlive() const { return m_bAlive; }
    bool IsDying() const { return m_deathState == DeathState::Playing; }
    bool CanRemove() const { return !m_bAlive && !IsDying(); }
    Math::Vector2 GetDeathPosition() const { return m_deathPosition; }
    int GetDeathDirection() const { return m_deathDirection; }
    bool ConsumeDeathEvent();
    struct DeathAnimationSettings
    {
        int frameWidth = 96;
        int frameHeight = 80;
        int frameCount = 4;
        int firstFrame = 0;
        int framesPerFrame = 6;
        bool sourceFacesLeft = true;
        int bottomPadding = 4;
    };
    bool LoadDeathAnimation(const char* texturePath, const DeathAnimationSettings& settings);
    bool UseSpriteAtlasForDeath(const DeathAnimationSettings& settings);
    bool IsBehind(float worldX) const { return (worldX - m_pos.x) * m_direction < 0.0f; }
	int GetDirection() const { return m_direction; }

	// 状態異常の管理
	C_Effect& GetEffect() { return m_effect; }

protected:
    // 表示だけを共通化し、種類ごとのコマ選択は派生クラスに任せる。
    KdTexture& GetSpriteTexture() { return m_texture; }
    void DrawSpriteFrame(const Math::Rectangle& source, int width, int height,
        bool sourceFacesLeft, int bottomPadding);
    void DrawDeathAnimation(const Math::Rectangle& fallbackSource, int width, int height,
        bool sourceFacesLeft, int bottomPadding);
    // 固有行動の移動も、共通の重力・地形衝突処理で補正する。
    // 基底クラス自体には攻撃スキルを持たせない。
    virtual bool GetActionMove(float& horizontalMove) { return false; }
    // 固有技能の跳躍と射線確認だけを共通の地形処理へ接続する。
    void StartJump(float speed);
    virtual bool IsBossSummonActive() const { return false; }
    bool HasLineOfSight(const HitBase& target, float range) const;
    bool IsGrounded() const { return m_bHitRect.bottom; }
    void FaceDirection(int direction) { m_direction = direction < 0 ? -1 : 1; }
	void SetUIManager(C_UIManager* uiManager) { m_pUIManager = uiManager; }

private:
    enum class DeathState { None, Playing, Finished };
    void BeginDeath();
    void UpdateDeathAnimation();
    DeathState m_deathState = DeathState::None;
    Math::Vector2 m_deathPosition{ 0.0f, 0.0f };
    int m_deathDirection = 1;
    bool m_deathEventPending = false;
    bool m_deathFirstUpdate = false;
    int m_deathTicks = 0;
    int m_deathTotalFrames = 30;
    KdTexture m_deathTexture;
    bool m_deathUsesSpriteAtlas = false;
    DeathAnimationSettings m_deathSettings;
    // 重力と地形衝突を処理して移動を一度だけ適用し、横方向の衝突結果を返す。
    bool MoveWithCollision(float horizontalMove);
    float TraceVision(float directionX, float directionY, float distance) const;
    bool CanSeeTarget() const;
    const HitBase* m_target = nullptr;
    C_Map* m_visionMap = nullptr;
	C_UIManager* m_pUIManager = nullptr;
    bool m_chasing = false;
    float m_visionRange = 320.0f;
    float m_visionHalfAngle = 0.523598776f; // 視野の全角は 60 度
    float m_loseDistance = 560.0f;
    float m_chaseSpeed = 4.0f;
    KdTexture m_texture;

    Math::Matrix m_mat;
    bool m_bAlive = false;
    bool m_patrol = true;
    float m_spawnX = 0.0f;
    float m_spawnSearchY = 0.0f; // この高さより下にある地面を探す。
    float m_leftX = 0.0f;
    float m_rightX = 0.0f;
    int m_hp = 100;
    int m_atk = 10;
    float m_moveSpeed = 2.0f;
    int m_direction = 1; // 1: 右向き、-1: 左向き
    int m_invincibleFrames = 0;
    int m_hurtFrames = 0;
    float m_knockbackX = 0.0f;
    float m_velocityY = 0.0f;

	//状態異常の管理
    C_Effect m_effect;

    //参照ポインタ
	C_PlayerBase* m_pPlayer = nullptr;
};
