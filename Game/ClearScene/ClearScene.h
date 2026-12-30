#pragma once

#include "Game/GamePlayScene/TileMap.h"

// クラスの前方宣言
class Game;

// クリアシーン
class ClearScene
{
private:

	// このシーンを含むゲームオブジェクトへのポインタ
	Game* m_pGame;

	// タイルセットの絵のグラフィックハンドル
	int m_ghTileset;

	// タイルマップ
	TileMap m_tileMap;

public:

	// コンストラクタ
	ClearScene(Game* pGame);

	// デストラクタ
	~ClearScene();

	// 初期化処理
	void Initialize();

	// 更新処理
	void Update(int keyTrigger);

	// 描画処理
	void Render();

	// 終了処理
	void Finalize();

};