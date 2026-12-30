#pragma once

#include <vector>
#include "Game/GamePlayScene/Tile.h"

// タイルマップクラス
class TileMap
{
private:

	// 当たり判定用のブロック座標の構造体
	struct CollitionBlock
	{
		int x, y;
	};

	// クラス定数の宣言 -------------------------------------------------
public:

	// タイルマップの幅
	static constexpr int TILEMAP_WIDTH = 64;

	// タイルマップの高さ
	static constexpr int TILEMAP_HEIGHT = 36;

	// メンバ変数の宣言 -------------------------------------------------
private:
	
	// マップデータ
	Tile::Type m_tileMap[TILEMAP_HEIGHT][TILEMAP_WIDTH];

	// プレイヤーの位置
	POINT m_playerPosition;

	// スライドエネミーの敵の位置
	POINT m_slideEnemyPosition;

	// ジャンプエネミーの敵の位置
	POINT m_jumpEnemyPosition;

	// 当たり判定用のマップデータ
	std::vector<CollitionBlock> m_collitionTile;

	// メンバ関数の宣言 -------------------------------------------------
public:

	// コンストラクタ
	TileMap();

	// 描画処理
	void Render(int ghTileset);

	// マップデータを読み込む関数
	bool LoadMapData(const wchar_t* filename);

	// プレイヤーの位置を取得する関数
	POINT GetPlayerPosition() const { return m_playerPosition; }

	// スライドエネミーの位置を取得する関数
	POINT GetSlideEnemyPosition() const { return m_slideEnemyPosition; }

	// ジャンプエネミーの位置を取得する関数
	POINT GetJumpEnemyPosition() const { return m_jumpEnemyPosition; }

	// 指定した位置のタイルを取得する関数
	Tile::Type GetTile(int x, int y) const { return m_tileMap[y][x]; }

	// 指定した位置のタイルを取得する関数 <--- オーバーロード
	Tile::Type GetTile(POINT position) const { return m_tileMap[position.y][position.x]; }

	// 矩形の衝突判定
	bool IsColliding(RECT character);

	// 保存した地面のデータを消す関数
	void Reset() { m_collitionTile.clear(); }

private:

	// 境界ボックスを取得する関数
	RECT GetCollidingBox(CollitionBlock block) const;
};

