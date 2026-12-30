#include "Game.h"
#include "Game/Screen.h"

// コンストラクタ
Game::Game()
	: m_key{ 0 }
	, m_oldKey{ 0 }
	, m_ghScreen{ -1 }
	, m_stage{ 0 }
	, m_currentSceneID{ SceneID::NONE }
	, m_requestedSceneID{ SceneID::NONE }
	, m_titleScene{ this }
	, m_gamePlayScene{ this }
	, m_clearScene{ this }
	, m_gameOverScene{ this }
{
	// 乱数の初期値を設定
	SRand(static_cast<int>(time(nullptr)));
}

//デストラクタ
Game::~Game()
{

}

// 初期化処理
void Game::Initialize()
{
	// ゲームの初期化

	// スタートシーンの設定
	SetStartScene(SceneID::TITLE);
}

// 更新処理
void Game::Update(float elapsedTime)
{
	// キー入力の取得
	m_oldKey = m_key;
	m_key    = GetJoypadInputState(DX_INPUT_KEY_PAD1);


	// ゲームの更新
	
	// シーンの変更要求があったら
	if (m_requestedSceneID != SceneID::NONE)
	{
		//	シーンを切り替える
		ChangeScene();
	}

	// 現在のシーンを更新
	UpdateCurrentScene(m_key, ~m_oldKey & m_key);
}

// 描画処理
void Game::Render()
{
	// ゲームの描画

	// 作成した画像を描画対象にする
	SetDrawScreen(m_ghScreen);

	// クリア色を設定
	SetBackgroundColor(0, 0, 0);

	// 描画対象をクリア
	ClearDrawScreen();

	// ----- 描画（始まり）----- //

	// 現在のシーンを描画
	RenderCurrentScene();

	// ----- 描画（終わり） ----- //

	// 描画対象を裏画面にする
	SetDrawScreen(DX_SCREEN_BACK);

	// 描画対象画像を描画する
	int width = static_cast<int>(Screen::WIDTH);
	int height = static_cast<int>(Screen::HEIGHT);
	int x = Screen::WIDTH / 2 - width / 2;
	int y = Screen::HEIGHT / 2 - height / 2;
	DrawExtendGraph(x, y, x + width, y + height, m_ghScreen, FALSE);

}

// 終了処理
void Game::Finalize()
{
	// ゲームの終了処理
	FinalizeCurrentScene();
}

// シーン変更の要求
void Game::RequestSceneChange(SceneID nextSceneID)
{
	m_requestedSceneID = nextSceneID;
}

void Game::NextStage()
{
	m_stage++;
}

// 開始シーンの設定
void Game::SetStartScene(SceneID startSceneID)
{
	m_currentSceneID = startSceneID;
	InitializeCurrentScene();
}

// シーンの変更
void Game::ChangeScene()
{
	// 現在のシーンを終了させる
	FinalizeCurrentScene();
	// シーンIDの変更
	m_currentSceneID = m_requestedSceneID;
	// 新しいシーンを初期化する
	InitializeCurrentScene();
	// シーンの変更が終わったので変更要求をリセット
	m_requestedSceneID = SceneID::NONE;
}

// 現在のシーンの初期化処理
void Game::InitializeCurrentScene()
{
	switch (m_currentSceneID)
	{
	case SceneID::TITLE:		// タイトル
		m_titleScene.Initialize();
		break;

	case SceneID::GAMEPLAY:		// ゲームプレイ
		m_gamePlayScene.Initialize(m_stage);
		break;

	case SceneID::CLEAR:		// クリア
		m_clearScene.Initialize();
		break;

	case SceneID::GAMEOVER:		// ゲームオーバー
		m_gameOverScene.Initialize();
		break;

	default:
		break;
	}
}

// 現在のシーンの更新処理
void Game::UpdateCurrentScene(int keyCondition, int keyTrigger)
{
	switch (m_currentSceneID)
	{
	case SceneID::TITLE:		// タイトル
		m_titleScene.Update(keyCondition, keyTrigger);
		break;

	case SceneID::GAMEPLAY:		// ゲームプレイ
		m_gamePlayScene.Update(keyCondition, keyTrigger);
		break;

	case SceneID::CLEAR:		// クリア
		m_clearScene.Update(keyTrigger);
		break;

	case SceneID::GAMEOVER:		// ゲームオーバー
		m_gameOverScene.Update(keyTrigger);
		break;

	default:
		break;
	}
}

// 現在のシーンの描画処理
void Game::RenderCurrentScene()
{
	switch (m_currentSceneID)
	{
	case SceneID::TITLE:		// タイトル
		m_titleScene.Render();
		break;

	case SceneID::GAMEPLAY:		// ゲームプレイ
		m_gamePlayScene.Render();
		break;

	case SceneID::CLEAR:		// クリア
		m_clearScene.Render();
		break;

	case SceneID::GAMEOVER:		// ゲームオーバー
		m_gameOverScene.Render();
		break;

	default:
		break;
	}

}

// 現在のシーンの終了処理
void Game::FinalizeCurrentScene()
{
	switch (m_currentSceneID)
	{
	case SceneID::TITLE:		// タイトル
		m_titleScene.Finalize();
		break;

	case SceneID::GAMEPLAY:		// ゲームプレイ
		m_gamePlayScene.Finalize();
		break;

	case SceneID::CLEAR:		// クリア
		m_clearScene.Finalize();
		break;

	case SceneID::GAMEOVER:		// ゲームオーバー
		m_gameOverScene.Finalize();
		break;

	default:
		break;
	}
}
