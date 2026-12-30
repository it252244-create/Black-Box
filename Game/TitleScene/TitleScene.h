#pragma once

#include "Game/GamePlayScene/TileMap.h"
#include "Game/GamePlayScene/Player.h"
#include "Game/GamePlayScene/Meter.h"

// クラスの前方宣言
class Game;

// タイトルシーン
class TitleScene
{
private:

	// このシーンを含むゲームオブジェクトへのポインタ
	Game* m_pGame;

	// タイルセットの絵のグラフィックハンドル
	int m_ghTileset;

	// タイルマップ
	TileMap m_tileMap;

	// プレイヤー
	Player m_player;

	// ターゲット
	Target m_target;

public:

	// コンストラクタ
	TitleScene(Game* pGame);
	
	// デストラクタ
	~TitleScene();

	// 初期化処理
	void Initialize();

	// 更新処理
	void Update(int keyCondition, int keyTrigger);

	// 描画処理
	void Render();

	// 終了処理
	void Finalize();

};