#pragma once
#include"Constants/Constants.h"
#include"Camera/Camera.h"
#include<utility>

class C_Camera;
class C_Map
{
public:
	C_Map() {};
	~C_Map() {};

	void Init(C_Camera* a_pCamera);
	void Update();
	void Draw();
	void Load();
	void Create();

	void SetTexture(KdTexture* a_pTex) { m_pTex = a_pTex; }
	void SetStageNum(int a_stageNum) { m_stageNum = a_stageNum; }

	Math::Vector2 GetPosition(int h, int w);
	bool GetCollisionFlg(int h, int w);
	int GetData(int h, int w) { return m_dataList[h][w]; }
	unsigned int GetRevision() const { return m_revision; }
	int GetStageNum() { return m_stageNum; }

	//firstが横、secondが縦
	float GetHeight() { return m_dataList.size(); }
	float GetWidth() { return m_dataList.begin()->size(); }

	std::pair<int, int> GetIndex(Math::Vector2 a_pos);
	std::pair<int, int> GetIndex(float x, float y);
	std::pair<int, int> GetIdxMaxMin() { return std::make_pair(GetWidth() - 1, GetHeight() - 1); }

	const std::vector<S_BossPos>& GetTriggerPoint()const { return triggerPoint; }
	const std::vector<S_BossPos>& GetSpawnPoint()const { return spawnPoint; }

private:

	KdTexture* m_pTex;
	KdTexture* m_pDecoTex = nullptr;

	std::vector<std::vector<Math::Vector2>> m_posList;
	std::vector<std::vector<Math::Vector2>> m_drawList;
	std::vector<std::vector<Math::Matrix>> m_matList;
	std::vector<std::vector<bool>> m_collusionFlgList;
	std::vector<std::vector<int>>  m_dataList;
	// デコレーションの情報を保持する配列
	std::vector<S_Decoration> m_decorations;

	std::vector<S_BossPos>triggerPoint;
	std::vector<S_BossPos>spawnPoint;

	int m_stageNum;
	unsigned int m_revision = 0; // 同じステージの再生成も識別する。

	int SelectDecoType(int atotalWeight);

	//参照する別クラスのポインタ
	C_Camera* m_pCamera;
};