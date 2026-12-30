#pragma once

#include "Game/GamePlayScene/TileMap.h"
#include "Game/GamePlayScene/Player.h"
#include "Game/GamePlayScene/SlideEnemy.h"
#include "Game/GamePlayScene/JumpEnemy.h"
#include "Game/GamePlayScene/Meter.h"

// クラスの前方宣言
class Game;

// ゲームプレイシーン
class GamePlayScene
{
// メンバ変数
private:

	// このシーンを含むゲームオブジェクトへのポインタ
	Game* m_pGame;

	// タイルマップ
	TileMap m_tileMap;

	// プレイヤー
	Player m_player;

	// ターゲット
	Target m_target;

	// スライドエネミー
	SlideEnemy m_slideEnemy;

	// ジャンプエネミー
	JumpEnemy m_jumpEnemy;

	// メーター
	Meter m_meter;

	// タイルセットの絵のグラフィックハンドル
	int m_ghTileset;

	// 全てのキーの値を格納する
	char m_keyBuf[256];

// メンバ関数
public:

	// コンストラクタ
	GamePlayScene(Game* pGame);

	// デストラクタ
	~GamePlayScene();

	// 初期化処理
	void Initialize(int number);

	// 更新処理
	void Update(int keyCondition, int keyTrigger);

	// 描画処理
	void Render();

	// 終了処理
	void Finalize();

private:

	// ゲームクリアか調べる関数
	bool IsGameClear();

	// 矩形の衝突判定
	bool IsColliding(RECT a, RECT b);

	// プレイヤーと敵の衝突判定
	void CheckPlayerColliedWithEnemy();
};