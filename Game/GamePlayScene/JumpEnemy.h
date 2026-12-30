#pragma once
#include "Enemy.h"

// ジャンプエネミークラス
class JumpEnemy : public Enemy
{
private:

	// 重力
	static constexpr float GRAVITY = 2.0f;

	// ジャンプ
	static constexpr float JUMP = 10.0f;

	// ジャンプ待機時間
	static constexpr int STAY_JUMP_TIME = 20;

private:

	// ジャンプの初速度
	float m_jump;

	// 使用する敵タイルのX座標（0：正面　１：左向き　２：右向き）
	int m_offsetX;

	// ジャンプするまでのデルタタイム
	int m_jumpDelta;

	// ジャンプ中かどうかの状態 （false：ジャンプしていない　true：ジャンプ中）
	bool m_isJump;

public:

	// コンストラクタ
	JumpEnemy();

	// デストラクタ
	~JumpEnemy();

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

