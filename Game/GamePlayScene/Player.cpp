#include "Player.h"
#include "Game/Screen.h"
#include <cmath>

Player::Player()
	: m_position{ 0,0 }
	, m_draw{ 0.0f,0.0f }
	, m_velocity{ 0.0f,0.0f }
	, m_jump{ 0.0f }
	, m_ghPlayer{ -1 }
	, m_offsetX{ 0 }
	, m_isActive{ false }
	, m_isJump{ false }
{
}

// 初期化処理
void Player::Initialize()
{
	// プレイヤーの絵のタイルを読み込む
	m_ghPlayer = LoadGraph(L"Resources/Textures/PlayerTile.png");

	// アクティブにする
	m_isActive = true;
}

// 更新処理
void Player::Update(int keyCondition, TileMap* pTileMap, Target* pTarget)
{
	// プレイヤーがアクティブか
	if (!IsActive()) return;

	// 向きを正面にする
	m_offsetX = static_cast<int>(Angle::DEFAULT_ANGLE);

	// プレイヤーの移動
	Move(keyCondition);
	// 地面かブロックとの衝突判定
	GroundOrBlockColliding(pTileMap, pTarget);
	
	// 画面左端から出ないようにする
	if (m_draw.x < Screen::LEFT)
	{
		m_draw.x = 0.0f;
		m_position.x = 0;
	}
	// 画面右端から出ないようにする
	if (m_draw.x > Screen::RIGHT - SIZE)
	{
		m_draw.x = Screen::RIGHT - SIZE;
		m_position.x = TileMap::TILEMAP_WIDTH;
	}
	// 画面上端から出ないようにする
	if (m_draw.y < Screen::TOP)
	{
		m_draw.y = 0.0f;
		m_position.y = 0;
	}
	// 画面外に落下してしまったら
	if (m_draw.y > Screen::BOTTOM)
	{
		// 死亡
		m_isActive = false;
	}

}

// 描画処理
void Player::Render()
{
	// プレイヤーがアクティブか
	if (!IsActive()) return;

	// プレイヤーの描画
	DrawRectGraph(static_cast<int>(m_draw.x), static_cast<int>(m_draw.y)
		, m_offsetX * Tile::TILE_SIZE, 0
		, Tile::TILE_SIZE, Tile::TILE_SIZE
		, m_ghPlayer, FALSE);
}

// 終了処理
void Player::Finalize()
{
	// 読み込んだ絵の解放
	DeleteGraph(m_ghPlayer);
}

// 位置を設定する関数
void Player::SetPosition(POINT position)
{
	m_position = position;

	// 描画位置
	m_draw.x = static_cast<float>(m_position.x * Tile::TILE_SIZE);
	m_draw.y = static_cast<float>(m_position.y * Tile::TILE_SIZE);
}

// 境界ボックスを取得する関数
RECT Player::GetCollidingBox() const
{
	RECT rect{};

	rect.left = static_cast<int>(m_draw.x);
	rect.right = static_cast<int>(m_draw.x + SIZE);
	rect.top = static_cast<int>(m_draw.y);
	rect.bottom = static_cast<int>(m_draw.y + SIZE);

	return rect;
}

// プレイヤーの移動をする関数
void Player::Move(int keyCondition)
{
	m_velocity = { 0,0 };

	// 左キーを押したら
	if (keyCondition & PAD_INPUT_LEFT)
	{
		// 左を向く
		m_offsetX = static_cast<int>(Angle::LEFT_ANGLE);
		// 左に移動
		m_velocity.x = -SPEED;
	}
	// 右キーを押したら
	if (keyCondition & PAD_INPUT_RIGHT)
	{
		// 右を向く
		m_offsetX = static_cast<int>(Angle::RIGHT_ANGLE);
		// 右に移動
		m_velocity.x = SPEED;
	}
	// 上キーを押したら & 地面に立っている
	if (keyCondition & PAD_INPUT_UP && !m_isJump)
	{
		m_jump = JUMP;
		m_isJump = true;
	}
	// ジャンプする
	m_velocity.y = -m_jump;
	m_jump *= 0.9f;

	// 重力を加える
	m_velocity.y += GRAVITY;

	// タイル座標の更新
	m_position.x = static_cast<int>(m_draw.x) / Tile::TILE_SIZE;
	m_position.y = static_cast<int>(m_draw.y) / Tile::TILE_SIZE;

	// ピクセル座標の更新
	m_draw.x += m_velocity.x;
	m_draw.y += m_velocity.y;
}

// 地面かブロックとプレイヤーの衝突判定関数
void Player::GroundOrBlockColliding(TileMap* pTileMap, Target* pTarget)
{
	// 落下中
	if (m_velocity.y > 0)
	{
		// ブロックに衝突
		if (pTileMap->IsColliding(GetCollidingBox()) || pTarget->IsColliding(GetCollidingBox()))
		{
			m_draw.y = floorf(m_draw.y / Tile::TILE_SIZE) * Tile::TILE_SIZE;
			m_jump = 0;
			m_isJump = false;
		}
		else
		{
			m_isJump = true;
		}
	}
	// 上昇中
	if (m_velocity.y < 0)
	{
		// ブロックに衝突
		if (pTileMap->IsColliding(GetCollidingBox()) || pTarget->IsColliding(GetCollidingBox()))
		{
			m_draw.y -= m_velocity.y;
			m_jump = 0;
		}
	}
	// 右に移動中
	if (m_velocity.x > 0)
	{
		// ブロックに衝突
		if (pTileMap->IsColliding(GetCollidingBox()) || pTarget->IsColliding(GetCollidingBox()))
		{
			m_draw.x -= m_velocity.x;
		}
	}
	//左に移動中
	if (m_velocity.x < 0)
	{
		// ブロックに衝突
		if (pTileMap->IsColliding(GetCollidingBox()) || pTarget->IsColliding(GetCollidingBox()))
		{
			m_draw.x -= m_velocity.x;
		}
	}
}
