#pragma once

#include "Game/GamePlayScene/Target.h"

// メータークラス
class Meter
{
private:

	static constexpr int MAX_BLOCK_COUNT = 50;

private:

	// 設置したブロック数
	int m_blockCnt;

	// メーターの絵のグラフィックハンドル
	int m_ghMeter;

public:

	// コンストラクタ
	Meter();

	// デストラクタ
	~Meter();

	// 初期化処理
	void Initialize();

	// 更新処理
	void Update(Target* pTarget);

	// 描画処理
	void Render();

	// 終了処理
	void Finalize();
};

