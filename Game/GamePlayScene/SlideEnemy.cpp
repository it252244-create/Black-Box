#include "pch.h"
#include "SlideEnemy.h"
#include "Game/Screen.h"

// コンストラクタ
SlideEnemy::SlideEnemy()
	: m_speed{ SPEED }
	, m_offsetX{ 0 }
{
}

// デストラクタ
SlideEnemy::~SlideEnemy()
{
}

// 初期化処理
void SlideEnemy::Initialize()
{
	// スライドエネミーの絵のタイルを読み込む
	m_ghEnemy = LoadGraph(L"Resources/Textures/SlideEnemyTile.png");
}

// 更新処理
void SlideEnemy::Update(TileMap* pTileMap, Target* pTarget)
{
	m_velocity.x = m_speed;
	m_draw.x += m_velocity.x;

	// 右に移動しているなら右を向く
	if (m_velocity.x < 0) m_offsetX = static_cast<int>(Angle::LEFT);
	// 左に移動しているなら左を向く
	else				  m_offsetX = static_cast<int>(Angle::RIGHT);

	// 地面かブロックとの衝突判定
	GroundOrBlockColliding(pTileMap, pTarget);

	// タイル座標上に来たらタイル位置を更新する
	if (static_cast<int>(m_draw.x) % Tile::TILE_SIZE == 0) m_position.x = m_draw.x / Tile::TILE_SIZE;

	// 画面左端から出ないようにする
	if (m_draw.x < Screen::LEFT)
	{
		m_draw.x = 0.0f;
		m_position.x = 0;
		m_speed = -m_speed;
	}
	// 画面右端から出ないようにする
	if (m_draw.x > Screen::RIGHT - SIZE)
	{
		m_draw.x = Screen::RIGHT - SIZE;
		m_position.x = TileMap::TILEMAP_WIDTH;
		m_speed = -m_speed;
	}
}

// 描画処理
void SlideEnemy::Render()
{
	DrawRectGraph(static_cast<int>(m_draw.x), static_cast<int>(m_draw.y)
		, m_offsetX * Tile::TILE_SIZE, 0
		, Tile::TILE_SIZE, Tile::TILE_SIZE
		, m_ghEnemy, FALSE);
}

// 終了処理
void SlideEnemy::Finalize()
{
	// 読み込んだ絵の解放
	DeleteGraph(m_ghEnemy);
}

// 位置を設定する
void SlideEnemy::SetPosition(POINT position)
{
	m_position = position;

	// 描画位置
	m_draw.x = static_cast<float>(m_position.x * Tile::TILE_SIZE);
	m_draw.y = static_cast<float>(m_position.y * Tile::TILE_SIZE);
}

// 境界ボックスを取得する関数
RECT SlideEnemy::GetCollidingBox() const
{
	RECT rect{};

	rect.left = static_cast<int>(m_draw.x);
	rect.right = static_cast<int>(m_draw.x + SIZE);
	rect.top = static_cast<int>(m_draw.y);
	rect.bottom = static_cast<int>(m_draw.y + SIZE);

	return rect;
}

// 障害物との衝突判定
void SlideEnemy::GroundOrBlockColliding(TileMap* pTileMap, Target* pTarget)
{
	// 当たり判定のあるブロックに衝突したなら
	if (pTileMap->IsColliding(GetCollidingBox()) 
	  || pTarget->IsColliding(GetCollidingBox()))
	{
		// 位置を修正する
		m_draw.x -= m_velocity.x;
		// 進行方向を逆にする
		m_speed = -m_speed;
		return;
	}

	// 右に移動中
	if (m_velocity.x > 0)
	{
		// 進む先に足場がないのなら
		if (pTarget->IsBlock(m_position.x + 1, m_position.y + 1) 
		 && pTileMap->GetTile(m_position.x + 1, m_position.y + 1) == Tile::Type::Empty)
		{
			// 位置を修正する
			m_draw.x -= m_velocity.x;
			// 進行方向を逆にする
			m_speed = -m_speed;
			return;
		}
	}

	// 左に移動中
	if (m_velocity.x < 0)
	{
		// 進む先に足場がないのなら
		if (pTarget->IsBlock(m_position.x - 1, m_position.y + 1)
		 && pTileMap->GetTile(m_position.x - 1, m_position.y + 1) == Tile::Type::Empty)
		{
			// 位置を修正する
			m_draw.x -= m_velocity.x;
			// 進行方向を逆にする
			m_speed = -m_speed;
			return;
		}
	}
}
