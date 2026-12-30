#include "ClearScene.h"
#include "Game/Game.h"
#include "Game/Screen.h"

// コンストラクタ
ClearScene::ClearScene(Game* pGame)
	: m_pGame{ pGame }
	, m_ghTileset{ -1 }
	, m_tileMap{}
{
}

// デストラクタ
ClearScene::~ClearScene()
{
}

// 初期化処理
void ClearScene::Initialize()
{
	// タイルセットの絵を読み込む
	m_ghTileset = LoadGraph(L"Resources/Textures/BlackBoxTile.png");

	// 背景マップの読み込み
	m_tileMap.LoadMapData(L"Resources/MapData/backGround.csv");

	// 文字サイズを設定する
	SetFontSize(30);
}

// 更新処理
void ClearScene::Update(int keyTrigger)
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
		// タイトルに移行
		m_pGame->RequestSceneChange(Game::SceneID::TITLE);
	}
}

// 描画処理
void ClearScene::Render()
{
	// タイルマップの描画
	m_tileMap.Render(m_ghTileset);

	// 文字を大きくする
	SetFontSize(50);

	int strLen = static_cast<int>(strlen("STAGE CLEAR!"));
	int strWidth = GetDrawStringWidth(L"STAGE CLEAR!", strLen);
	DrawString(Screen::CENTER_X - strWidth / 2, Screen::CENTER_Y - 100, L"STAGE CLEAR!", GetColor(255, 255, 0));

	// 文字の大きさを元に戻す
	SetFontSize(30);

	strLen = static_cast<int>(strlen("SPACE_KEY PUSH NEXT STAGE"));
	strWidth = GetDrawStringWidth(L"SPACE_KEY PUSH NEXT STAGE", strLen);
	DrawString(Screen::CENTER_X - strWidth / 2, Screen::CENTER_Y, L"SPACE_KEY PUSH NEXT STAGE", GetColor(0, 0, 0));

	strLen = static_cast<int>(strlen("ESC_KEY PUSH TITLE"));
	strWidth = GetDrawStringWidth(L"ESC_KEY PUSH TITLE", strLen);
	DrawString(Screen::CENTER_X - strWidth / 2, Screen::CENTER_Y + 50, L"ESC_KEY PUSH TITLE", GetColor(0, 0, 0));
}

// 終了処理
void ClearScene::Finalize()
{
	// 読み込んだ絵を解放する
	DeleteGraph(m_ghTileset);

	// 文字の大きさを元に戻す
	SetFontSize(10);
}