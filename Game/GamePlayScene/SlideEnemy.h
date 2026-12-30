#pragma once

#include "Game/GamePlayScene/Enemy.h"
#include "Game/GamePlayScene/TileMap.h"
#include "Game/GamePlayScene/Target.h"

// スライドエネミークラス
class SlideEnemy : public Enemy
{
private:

	// 移動速度
	static constexpr float SPEED = 2.0f;

private:
	
	// 速度
	float m_speed;

	// 使用する敵タイルのX座標（0：正面　１：左向き　２：右向き）
	int m_offsetX;

public:

	// コンストラクタ
	SlideEnemy();

	// デストラクタ
	~SlideEnemy();

	// 初期化処理
	void Initialize() override;

	// 更新処理
	void Update(TileMap* pTileMap, Target* pTarget) override;

	// 描画処理
	void Render() override;

	// 終了処理
	void Finalize() override;

	// 位置を設定する
	void SetPosition(POINT position) override;

	// 境界ボックスを取得する関数
	RECT GetCollidingBox() const;

private:

	// 障害物との衝突判定
	void GroundOrBlockColliding(TileMap* pTileMap, Target* pTarget);
};

