#include "pch.h"
#include "JumpEnemy.h"
#include "Game/Screen.h"

// コンストラクタ
JumpEnemy::JumpEnemy()
	: m_jump{ 0 }
	, m_offsetX{ static_cast<int>(Angle::LEFT) }
	, m_jumpDelta{ 0 }
	, m_isJump{ false }
{
}

// デストラクタ
JumpEnemy::~JumpEnemy()
{
}

// 初期化処理
void JumpEnemy::Initialize()
{
	// ジャンプエネミーの絵のタイルを読み込む
	m_ghEnemy = LoadGraph(L"Resources/Textures/JumpEnemyTile.png");
}

// 更新処理
void JumpEnemy::Update(TileMap* pTileMap, Target* pTarget)
{
	// ジャンプしていないならデルタタイムをカウントする
	if (!m_isJump) m_jumpDelta++;

	// デルタタイムが待機時間を超えたら
	if (m_jumpDelta > STAY_JUMP_TIME)
	{
		// デルタタイムのリセット
		m_jumpDelta = 0;
		
		// ジャンプさせる
		m_jump = JUMP;

		// ジャンプ中に状態を更新する
		m_isJump = true;
	}

	// ジャンプ
	m_velocity.y = -m_jump;
	m_jump *= 0.9f;

	// 重力を加える
	m_velocity.y += GRAVITY;

	// ピクセル座標の更新
	m_draw.y += m_velocity.y;

	// 地面かブロックとの衝突判定
	GroundOrBlockColliding(pTileMap, pTarget);

	// タイル座標上に来たらタイル位置を更新する
	if (static_cast<int>(m_draw.y) % Tile::TILE_SIZE == 0) m_position.y = m_draw.y / Tile::TILE_SIZE;

	// 画面上端から出ないようにする
	if (m_draw.y < Screen::TOP)
	{
		m_draw.y = 0.0f;
		m_position.y = 0;
	}
}

// 描画処理
void JumpEnemy::Render()
{
	DrawRectGraph(static_cast<int>(m_draw.x), static_cast<int>(m_draw.y)
		, m_offsetX * Tile::TILE_SIZE, 0
		, Tile::TILE_SIZE, Tile::TILE_SIZE
		, m_ghEnemy, FALSE);
}

// 終了処理
void JumpEnemy::Finalize()
{
	// 読み込んだ絵の解放
	DeleteGraph(m_ghEnemy);
}

// 位置を設定する
void JumpEnemy::SetPosition(POINT position)
{
	m_position = position;

	// 描画位置
	m_draw.x = static_cast<float>(m_position.x * Tile::TILE_SIZE);
	m_draw.y = static_cast<float>(m_position.y * Tile::TILE_SIZE);
}

// 境界ボックスを取得する関数
RECT JumpEnemy::GetCollidingBox() const
{
	RECT rect{};

	rect.left = static_cast<int>(m_draw.x);
	rect.right = static_cast<int>(m_draw.x + SIZE);
	rect.top = static_cast<int>(m_draw.y);
	rect.bottom = static_cast<int>(m_draw.y + SIZE);

	return rect;
}

// 障害物との衝突判定
void JumpEnemy::GroundOrBlockColliding(TileMap* pTileMap, Target* pTarget)
{
	// 上昇中
	if (m_velocity.y < 0)
	{
		// 当たり判定のあるブロックに衝突したなら
		if (pTileMap->IsColliding(GetCollidingBox())
			|| pTarget->IsColliding(GetCollidingBox()))
		{
			// 位置を調整する
			m_draw.y -= m_velocity.y;
			
			// ジャンプをやめさせる
			m_jump = 0;
			return;
		}
	}

	// 落下中
	if (m_velocity.y > 0)
	{
		// 当たり判定のあるブロックに衝突したなら
		if (pTileMap->IsColliding(GetCollidingBox())
			|| pTarget->IsColliding(GetCollidingBox()))
		{
			// 位置を調整する
			m_draw.y = floorf(m_draw.y / Tile::TILE_SIZE) * Tile::TILE_SIZE;
			
			// ジャンプ状態の更新
			m_isJump = false;
			return;
		}
	}
}
