#include "TitleScene.h"
#include "Game/Game.h"
#include "Game/Screen.h"

// コンストラクタ
TitleScene::TitleScene(Game* pGame)
	: m_pGame{ pGame }
	, m_ghTileset{}
	, m_tileMap{}
{
}

// デストラクタ
TitleScene::~TitleScene()
{
}

// 初期化処理
void TitleScene::Initialize()
{
	// タイルセットの絵を読み込む
	m_ghTileset = LoadGraph(L"Resources/Textures/BlackBoxTile.png");

	// 背景マップの読み込み
	m_tileMap.LoadMapData(L"Resources/MapData/backGround.csv");

	// ターゲットの初期化
	m_target.Initialize();

	// プレイヤーの初期化
	m_player.Initialize();

	// プレイヤーの位置を設定する
	m_player.SetPosition(m_tileMap.GetPlayerPosition());

	// 文字サイズを設定する
	SetFontSize(30);
}

// 更新処理
void TitleScene::Update(int keyCondition, int keyTrigger)
{
	// スペースキーが押されたら
	if (keyTrigger & PAD_INPUT_10)
	{
		// ゲームプレイに移行
		m_pGame->RequestSceneChange(Game::SceneID::GAMEPLAY);
	}

	// ESCキーが押されたら
	if (keyTrigger & PAD_INPUT_9)
	{
		DxLib_End();
	}

	// ターゲットの更新
	m_target.Update(&m_tileMap);

	// プレイヤーの更新
	m_player.Update(keyCondition, &m_tileMap, &m_target);

}

// 描画処理
void TitleScene::Render()
{
	// タイルマップの描画
	m_tileMap.Render(m_ghTileset);

	// ターゲットの描画
	m_target.Render();

	// プレイヤーの描画
	m_player.Render();

	// 文字を大きくする
	SetFontSize(70);

	// タイトル
	int strLen = static_cast<int>(strlen("BLACK BOX"));
	int strWidth = GetDrawStringWidth(L"BLACK BOX", strLen);
	DrawString(Screen::CENTER_X - strWidth / 2, Screen::CENTER_Y - 100, L"BLACK BOX", GetColor(0, 0, 0));

	// 文字を小さくする
	SetFontSize(30);

	strLen = static_cast<int>(strlen("SPACE_KEY PUSH START"));
	strWidth = GetDrawStringWidth(L"SPACE_KEY PUSH START", strLen);
	DrawString(Screen::CENTER_X - strWidth / 2, Screen::CENTER_Y, L"SPACE_KEY PUSH START", GetColor(0, 0, 0));

	strLen = static_cast<int>(strlen("ESC_KEY PUSH END"));
	strWidth = GetDrawStringWidth(L"ESC_KEY PUSH END", strLen);
	DrawString(Screen::CENTER_X - strWidth / 2, Screen::CENTER_Y + 50, L"ESC_KEY PUSH END", GetColor(0, 0, 0));
}

// 終了処理
void TitleScene::Finalize()
{
	// 読み込んだ絵を解放する
	DeleteGraph(m_ghTileset);

	// 文字の大きさを元に戻す
	SetFontSize(10);
}