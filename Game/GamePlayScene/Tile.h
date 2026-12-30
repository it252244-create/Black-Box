#pragma once

// タイルクラス
class Tile
{
// 列挙型の定義 -----------------------------------------------------
public:

	// タイルのタイプ
	enum class Type
	{
		None = -1,
		Empty,		// 0:空
		Ground,		// 1:地面
		Block,		// 2:ブロック
		Goal,		// 3:ゴール
	};

// クラス定数の宣言 -------------------------------------------------
public:

	// タイルのサイズ
	static constexpr int TILE_SIZE = 20;

};