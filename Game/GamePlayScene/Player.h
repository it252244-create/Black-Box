#pragma once

#include "TileMap.h"
#include "Game/GameMath.h"
#include "Target.h"

// プレイヤークラス
class Player
{
	// 構造体
private:

	enum class Angle
	{
		DEFAULT_ANGLE,	// 正面向き（デフォルト）
		LEFT_ANGLE,		// 左向き
		RIGHT_ANGLE,	// 右向き
	};

	// メンバ定数---------------------------------------
private:

	// 移動速度
	static constexpr float SPEED = 2.0f;

	// サイズ
	static constexpr float SIZE = 20.0f;

	// 重力
	static constexpr float GRAVITY = 2.0f;

	// ジャンプ
	static constexpr float JUMP = 10.0f;

	// メンバ変数---------------------------------------
private:

	// タイル位置
	POINT m_position;

	// ピクセル座標位置
	Vector2D m_draw;

	// 速度
	Vector2D m_velocity;

	// ジャンプの初速度
	float m_jump;

	// プレイヤーの絵のグラフィックハンドル
	int m_ghPlayer;

	// 使用するプレイヤータイルのX座標（0：正面　１：左向き　２：右向き）
	int m_offsetX;

	// プレイヤーの状態
	bool m_isActive;

	// ジャンプ中かどうかの状態 （false：ジャンプしていない　true：ジャンプ中）
	bool m_isJump;

	//メンバ関数---------------------------------------
public:

	// コンストラクタ
	Player();

	// 初期化処理
	void Initialize();

	// 更新処理
	void Update(int keyCondition, TileMap* pTileMap, Target* pTarget);

	// 描画処理
	void Render();

	// 終了処理
	void Finalize();

	// 位置を設定する関数
	void SetPosition(POINT position);

	// 位置を取得する関数
	POINT GetPosition() const { return m_position; }

	// アクティブチェック関数
	bool IsActive() const { return m_isActive; }

	//// アクティブフラグ設定関数
	//inline void SetActive(bool flag) { m_isActive = flag; }

	void OnHit() { m_isActive = false; }

	// 境界ボックスを取得する関数
	RECT GetCollidingBox() const;

private:

	// プレイヤーの移動関数
	void Move(int keyCondition);

	// ブロックとプレイヤーの衝突判定関数
	void GroundOrBlockColliding(TileMap* pTileMap, Target* pTarget);
};