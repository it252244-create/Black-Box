#pragma once
#include "Game/GamePlayScene/TileMap.h"

class Target
{
// 構造体
private:

	// 設置するブロックの構造体
	struct SetBlock
	{
		int x, y;
	};

	// ブロックの設置判断の構造体
	enum class Judge
	{
		OK, // 設置可能
		NG,	// 設置不可
	};

private:

	// キー入力の間隔
	static constexpr int KEY_SPAN = 5;

	// 最大設置可能ブロック数
	static constexpr int MAX_BLOCK_COUNT = 50;

// メンバ変数
private:

	// 設置するブロックの情報を格納する
	std::vector<SetBlock> m_block;

	// 位置
	POINT m_position;

	// ターゲットの絵のグラフィックハンドル
	int m_ghTarget;

	// ブロックのグラフィックハンドル
	int m_ghBlock;

	// 使用するターゲットタイルのX座標（0：設置可能、１：設置不可）
	int m_offsetX;

	// ブロックが設置できるかの状態（true：設置可能、false：設置不可）
	bool m_isSet;

	// キー長押しのカウンター
	int m_keyCnt;

	// 全てのキーの値を格納する
	char m_keyBuf[256];

public:

	// コンストラクタ
	Target();

	// デストラクタ
	~Target();

	// 初期化処理
	void Initialize();

	// 更新処理
	void Update(TileMap* pTileMap);

	// 描画処理
	void Render();

	// 終了処理
	void Finalize();

	// ブロックが設置できる状態かを取得する関数
	bool IsSet() const { return m_isSet; }

	// 矩形の衝突判定
	bool IsColliding(RECT character);

	// 設置したブロック数を取得する関数
	int GetBlockCount() const { return static_cast<int>(m_block.size()); }

	// 指定した位置にブロックがあるか調べる関数（true：ある、false：ない）
	bool IsBlock(int x, int y);

private:

	// 境界ボックスを取得する関数
	RECT GetCollidingBox(SetBlock block) const;

};