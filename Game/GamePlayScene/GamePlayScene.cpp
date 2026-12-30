#include "GamePlayScene.h"
#include "Game/Game.h"
#include "Game/Screen.h"

// コンストラクタ
GamePlayScene::GamePlayScene(Game* pGame)
	: m_pGame{ pGame }
	, m_tileMap{}
	, m_player{}
	, m_target{}
	, m_slideEnemy{}
	, m_jumpEnemy{}
	, m_meter{}
	, m_ghTileset{ -1 }
	, m_keyBuf{}
{
}

// デストラクタ
GamePlayScene::~GamePlayScene()
{
}

// 初期化処理
void GamePlayScene::Initialize(int number)
{
	// タイルセットの絵を読み込む
	m_ghTileset = LoadGraph(L"Resources/Textures/BlackBoxTile.png");

	// ステージ選択
	// マップデータを読み込む
	switch (number)
	{
	case 0:
		m_tileMap.LoadMapData(L"Resources/MapData/stage1.csv");		// 第１ステージ
		break;

	case 1:
		m_tileMap.LoadMapData(L"Resources/MapData/stage2.csv");		// 第２ステージ
		break;

	case 2:
		m_tileMap.LoadMapData(L"Resources/MapData/stage3.csv");		// 第３ステージ
		break;

	default:
		break;
	}

	// ターゲットの初期化
	m_target.Initialize();

	// プレイヤーの初期化
	m_player.Initialize();

	// プレイヤーの位置を設定する
	m_player.SetPosition(m_tileMap.GetPlayerPosition());

	// スライドエネミーの初期化
	m_slideEnemy.Initialize();

	// スライドエネミーの位置を設定する
	m_slideEnemy.SetPosition(m_tileMap.GetSlideEnemyPosition());

	// ジャンプエネミーの初期化
	m_jumpEnemy.Initialize();

	// ジャンプエネミーの位置を設定する
	m_jumpEnemy.SetPosition(m_tileMap.GetJumpEnemyPosition());

	// メーターの初期化
	m_meter.Initialize();

	// 文字サイズを設定する
	SetFontSize(30);
}

// 更新処理
void GamePlayScene::Update(int keyCondition, int keyTrigger)
{
	// 未ゴール?
	if (!IsGameClear())
	{
		// 死んだらゲームオーバーシーンへ
		if (!m_player.IsActive()) m_pGame->RequestSceneChange(Game::SceneID::GAMEOVER);

		// 全てのキーの状態を取得する
		GetHitKeyStateAll(m_keyBuf);

		if (m_keyBuf[KEY_INPUT_R] == 1)
		{
			m_pGame->RequestSceneChange(Game::SceneID::GAMEPLAY);
		}

		// ターゲットの更新
		m_target.Update(&m_tileMap);

		// プレイヤーの更新
		m_player.Update(keyCondition, &m_tileMap, &m_target);

		// スライドエネミーの更新
		m_slideEnemy.Update(&m_tileMap, &m_target);

		// ジャンプエネミーの更新
		m_jumpEnemy.Update(&m_tileMap, &m_target);

		// メーターの更新
		m_meter.Update(&m_target);

		// プレイヤーと敵の衝突判定
		CheckPlayerColliedWithEnemy();
	}
	else
	{
		// ステージのリセット
		m_tileMap.Reset();

		// 次のステージに変更
		m_pGame->NextStage();

		// クリア画面へ
		m_pGame->RequestSceneChange(Game::SceneID::CLEAR);
	}
}

// 描画処理
void GamePlayScene::Render()
{
	// タイルマップの描画
	m_tileMap.Render(m_ghTileset);

	// ターゲットの描画
	m_target.Render();

	// プレイヤーの描画
	m_player.Render();

	// スライドエネミーの描画
	m_slideEnemy.Render();

	// ジャンプエネミーの描画
	m_jumpEnemy.Render();

	// メーターの描画
	m_meter.Render();

}

// 終了処理
void GamePlayScene::Finalize()
{
	// 読み込んだ絵の解放
	DeleteGraph(m_ghTileset);

	// 文字の大きさを元に戻す
	SetFontSize(10);

	// ターゲットの終了処理
	m_target.Finalize();

	// プレイヤーの終了処理
	m_player.Finalize();

	// スライドエネミーの終了処理
	m_slideEnemy.Finalize();

	// ジャンプエネミーの終了処理
	m_jumpEnemy.Finalize();

	// メーターの終了処理
	m_meter.Finalize();

}

// ゲームクリアか調べる関数
bool GamePlayScene::IsGameClear()
{
	// プレイヤーがゴールに辿りついたら
	if (m_tileMap.GetTile(m_player.GetPosition()) == Tile::Type::Goal)
	{
		return true;
	}

	return false;
}

bool GamePlayScene::IsColliding(RECT a, RECT b)
{
	if ((a.right > b.left)
		&& (a.left < b.right)
		&& (a.bottom > b.top)
		&& (a.top < b.bottom)
		)
	{
		return true;
	}
	return false;
}

// プレイヤーと敵の衝突判定
void GamePlayScene::CheckPlayerColliedWithEnemy()
{
	// プレイヤーと敵が重なり合ったら
	if (IsColliding(m_player.GetCollidingBox(), m_slideEnemy.GetCollidingBox())
	 || IsColliding(m_player.GetCollidingBox(), m_jumpEnemy.GetCollidingBox()))
	{
		m_player.OnHit();
	}
}