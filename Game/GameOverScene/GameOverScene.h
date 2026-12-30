#pragma once

#include "Game/GamePlayScene/TileMap.h"

// クラスの前方宣言
class Game;

class GameOverScene
{
	// このシーンを含むゲームオブジェクトへのポインタ
	Game* m_pGame;

	// タイルセットの絵のグラフィックハンドル
	int m_ghTileset;

	// タイルマップ
	TileMap m_tileMap;

public:

	// コンストラクタ
	GameOverScene(Game* pGame);

	// デストラクタ
	~GameOverScene();

	// 初期化処理
	void Initialize();

	// 更新処理
	void Update(int keyTrigger);

	// 描画処理
	void Render();

	// 終了処理
	void Finalize();
};

