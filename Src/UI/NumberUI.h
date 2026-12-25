#pragma once
#include"Pch.h"
#include"Constants/Constants.h"

class C_Camera;
class C_NumberUI
{
public:
	C_NumberUI() {};
	~C_NumberUI() {};

	//void Init(C_Camera* a_pCamera);
	void Init(C_Camera* a_pCamera, float a_number, Math::Vector2 a_pos, Math::Vector2 a_moveSpeed, Math::Vector2 a_size,
		float a_angle, Math::Color a_color, Math::Color a_frameColor, float a_lifespan,
		bool a_movingDirectionX, bool a_floatFlag, bool a_percentFlag,
		E_iconTypeNUI a_iconType, E_DrawModeNUI a_drawMode, E_MoveModeNUI a_moveMode, E_CameraModeNUI a_cameraMode,
		KdTexture* a_pNumberTex, KdTexture* a_pFrameTex, KdTexture* a_pIconNUITex);
	
	void Update();
	void UpdateDecimal();
	void UpdateLeftAlignment();
	void Draw();
	void DrawDecimal();
	void Release();
	void MoveDamage();
	void MoveEffectDamage();
	void MoveRecovery();

	//数字の生成
	void Generate(int a_number, Math::Vector2 a_pos,Math::Vector2 a_moveSpeed, Math::Vector2 a_size,float a_angle, Math::Color a_color, Math::Color a_frameColor, float a_lifespan,bool a_movingDirectionX);
	void GenerateDecimal(float a_number, Math::Vector2 a_pos, Math::Vector2 a_moveSpeed, Math::Vector2 a_size, float a_angle, Math::Color a_color, Math::Color a_frameColor, float a_lifespan, bool a_movingDirectionX, bool a_floatFlag, bool a_percent);

	//ゲッター
	Math::Vector2 GetPos() { return m_pos; }
	Math::Vector2 GetDrawPos() { return m_drawPos; }
	Math::Vector2 GetSize() { return m_size; }
	float GetAngle() { return m_angle; }
	bool GetDrawFlg() { return m_drawFlg; }
	float GetAlpha() { return m_alpha; }

	//セッター
	void SetPos(Math::Vector2 a_pos) { m_pos = a_pos; }
	void SetAngle(float a_angle) { m_angle = a_angle; }
	void SetNumberTexture(KdTexture* a_pNumberTex) { m_pNumberTex = a_pNumberTex; }
	void SetFrameTexture(KdTexture* a_pFrameTex) { m_pFrameTex = a_pFrameTex; }

private:
	
	//数字のテクスチャ
	//KdTexture m_numberTex;

	E_MoveModeNUI m_moveMode;
	E_CameraModeNUI m_cameraMode;
	E_DrawModeNUI m_drawMode;
	E_iconTypeNUI m_iconType;

	//数字の描画情報
	bool m_drawFlg = false;	//描画するかどうか
	int m_number;	//表示する数字
	float m_decimal;	//小数点以下の数字
	int m_thousand;	//千の位
	int m_hundred;	//百の位
	int m_ten;		//十の位
	int m_one;		//一の位
	int m_decimalOne;	//小数点以下の十の位
	bool m_minus;//負の値かどうか
	bool m_floatFlag = false;	//小数点以下の数字を表示するかどうか
	bool m_percentFlag = false;	//パーセント表示するかどうか
	//Math::Vector2 m_minusGap;	//マイナスの間隔
	Math::Vector2 m_thousandGap;//数字の間隔(千)
	Math::Vector2 m_hundredGap;	//数字の間隔(百)
	Math::Vector2 m_tenGap;	//数字の間隔(十)
	Math::Vector2 m_oneGap;	//数字の間隔(一)
	Math::Vector2 m_decimalOneGap;	//数字の間隔(小数点以下の十)
	Math::Vector2 m_decimalGap;	//数字の間隔(小数点)
	Math::Vector2 m_minusGap;	//数字の間隔(マイナス)
	Math::Vector2 m_percentGap;	//数字の間隔(パーセント)
	Math::Vector2 m_iconGap;	//アイコンの間隔

	//数字の描画位置
	Math::Vector2 m_pos;
	Math::Vector2 m_drawPos;
	Math::Vector2 m_moveSpeed;
	bool m_movingDirectionX;//移動方向(x)true:+方向　,false:ー方向
	float m_moveAngle;//sinカーブ用
	Math::Vector2 m_size;//数字の大きさ
	Math::Color m_color;//数字の色
	Math::Color m_frameColor;//数字の枠の色
	float m_lifespan;//有効期間
	float m_lifespanTimer;//有効期間のタイマー
	float m_alpha;//透明度
	float m_alphaSpeed;//透明度の変化速度
	static const int m_numbersTexWidth = 28;	//数字のテクスチャの幅
	static const int m_iconsTexWidth = 34;	//アイコンのテクスチャの幅
	static const int m_dotTexWidth = 10;	//アイコンのテクスチャの高さ

	//画像用変数
	Math::Matrix m_iconMat;//アイコン用
	Math::Matrix m_minusMat;//マイナスの記号用
	Math::Matrix m_percentMat;//パーセントの記号用
	Math::Matrix m_decimalMat;//小数点の記号用
	Math::Matrix m_thousandMat;//千の位
	Math::Matrix m_hundredMat;//百の位
	Math::Matrix m_tenMat;//十の位
	Math::Matrix m_oneMat;//一の位
	Math::Matrix m_decimalOneMat;//小数点以下位
	
	Math::Matrix m_transMat;
	Math::Matrix m_scaleMat;
	Math::Matrix m_rotMat;
	KdTexture* m_pNumberTex;
	KdTexture* m_pFrameTex;
	//KdTexture m_IconTex;
	KdTexture *m_pIconNUITex;
	float m_angle;

	//参照クラスポインタ
	C_Camera* m_pCamera = nullptr;

	void UpdateMatrix();

	Math::Vector2 NextPos(Math::Vector2 a_pos, float a_angle, float a_distance);

	void UpdateGapNormal();

	void UpdateGapRightAlignment();
};

