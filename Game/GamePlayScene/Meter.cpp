#include "pch.h"
#include "Meter.h"
#include "GamePlayScene.h"

// コンストラクタ
Meter::Meter()
	: m_blockCnt{ 0 }
	, m_ghMeter{ -1 }
{
}

// デストラクタ
Meter::~Meter()
{
}

// 初期化処理
void Meter::Initialize()
{
	m_ghMeter = LoadGraph(L"Resources/Textures/Meter.png");
}

// 更新処理
void Meter::Update(Target* pTarget)
{
	// 現在の設置したブロック数を取得する
	m_blockCnt = pTarget->GetBlockCount();
}

// 描画処理
void Meter::Render()
{
	DrawGraph(40, 40, m_ghMeter, FALSE);

	if (MAX_BLOCK_COUNT - m_blockCnt >= 10)
	{
		DrawFormatString(65, 65, GetColor(255, 255, 255), L"%d", MAX_BLOCK_COUNT - m_blockCnt);
	}
	else if (MAX_BLOCK_COUNT - m_blockCnt < 10)
	{
		DrawFormatString(70, 65, GetColor(255, 255, 255), L"%d", MAX_BLOCK_COUNT - m_blockCnt);
	}
}

// 終了処理
void Meter::Finalize()
{
	// 読み込んだ絵を解放する
	DeleteGraph(m_ghMeter);
}