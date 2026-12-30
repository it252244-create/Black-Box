#pragma once
#include "Game/GameMath.h"
#include "Game/GamePlayScene/TileMap.h"
#include "Game/GamePlayScene/Target.h"

// エネミークラス
class Enemy
{
protected:

	// 向き
	enum class Angle
	{
		LEFT,	// 左
		RIGHT	// 右
	};

protected:

	// 大きさ
	static constexpr float SIZE = 20.0f;

protected:

	// タイル位置
	POINT m_position;

	// ピクセル位置
	Vector2D m_draw;

	// 速度
	Vector2D m_velocity;

	// 敵の絵のグラフィックハンドル
	int m_ghEnemy;

public:

	// コンストラクタ
	Enemy();
	// デストラクタ
	virtual ~Enemy() = default;
	// 初期化処理
	virtual void Initialize() = 0;
	// 更新処理
	virtual void Update(TileMap* pTileMap, Target* pTarget) = 0;
	// 描画処理
	virtual void Render() = 0;
	// 終了処理
	virtual void Finalize() = 0;
	// 位置を設定する
	virtual void SetPosition(POINT position) = 0;
};

