#include "Target.h"
#include "Game/Screen.h"

// コンストラクタ
Target::Target()
	: m_position{ 0, 0 }
	, m_ghTarget{ -1 }
	, m_ghBlock{ -1 }
	, m_offsetX{ 0 }
	, m_isSet{ false }
	, m_keyCnt{ 0 }
	, m_keyBuf{}
{
}

// デストラクタ
Target::~Target()
{
}

// 初期化処理
void Target::Initialize()
{
	// 設置したブロックを全て削除する
	m_block.clear();

	// ターゲットカーソルの位置を設定する
	m_position = { Screen::CENTER_X / Tile::TILE_SIZE, Screen::CENTER_Y / Tile::TILE_SIZE };

	// ターゲットカーソルの絵のタイルを読み込む
	m_ghTarget = LoadGraph(L"Resources/textures/BlockTargetTile.png");

	// 設置するブロックの絵を読み込む
	m_ghBlock = LoadGraph(L"Resources/textures/Block.png");
}

// 更新処理
void Target::Update(TileMap* pTileMap)
{
	// 設置許可の状態に初期化する
	m_offsetX = static_cast<int>(Judge::OK);

	for (SetBlock i : m_block)
	{
		// ターゲットカーソルの位置に設置済みのブロックがあったら
		if ((m_position.x == i.x && m_position.y == i.y))
		{
			// 設置不可
			m_offsetX = static_cast<int>(Judge::NG);
			break;
		}
	}

	// ブロックが設置可能なら
	if (m_offsetX == static_cast<int>(Judge::OK))
	{
		// ターゲットカーソルの位置が地面またはゴールだったら
		if (pTileMap->GetTile(m_position) == Tile::Type::Ground
		|| (pTileMap->GetTile(m_position.x, m_position.y) == Tile::Type::Goal))
		{
			// 設置不可
			m_offsetX = static_cast<int>(Judge::NG);
		}
	}

	// ブロック数が上限に達していたら
	if (m_block.size() == MAX_BLOCK_COUNT)
	{
		// 設置不可
		m_offsetX = static_cast<int>(Judge::NG);
	}
	
	// 全てのキーの状態を取得する
	GetHitKeyStateAll(m_keyBuf);
	
	// W、A、S、D、Eキーのどれか押されているなら
	if (m_keyBuf[KEY_INPUT_W] == 1
	 || m_keyBuf[KEY_INPUT_S] == 1
	 || m_keyBuf[KEY_INPUT_A] == 1
	 || m_keyBuf[KEY_INPUT_D] == 1
	 || m_keyBuf[KEY_INPUT_E] == 1)
	{
		// Wキーが押されているなら
		if (m_keyBuf[KEY_INPUT_W] == 1)
		{
			m_keyCnt++;

			if (m_keyCnt > KEY_SPAN)
			{
				m_keyCnt = 0;
				m_position.y--;
			}
		}
		// Sキーが押されているなら
		if (m_keyBuf[KEY_INPUT_S] == 1)
		{
			m_keyCnt++;

			if (m_keyCnt > KEY_SPAN)
			{
				m_keyCnt = 0;
				m_position.y++;
			}
		}
		// Aキーが押されているなら
		if (m_keyBuf[KEY_INPUT_A] == 1)
		{
			m_keyCnt++;

			if (m_keyCnt > KEY_SPAN)
			{
				m_keyCnt = 0;
				m_position.x--;
			}
		}
		// Dキーが押されているなら
		if (m_keyBuf[KEY_INPUT_D] == 1)
		{
			m_keyCnt++;

			if (m_keyCnt > KEY_SPAN)
			{
				m_keyCnt = 0;
				m_position.x++;
			}
		}
		// Eキーが押されているなら
		if (m_keyBuf[KEY_INPUT_E] == 1)
		{
			// 設置可能なら
			if (m_offsetX == static_cast<int>(Judge::OK))
			{
				// 新たに置くブロックの座標を登録する
				m_block.push_back({ m_position.x, m_position.y });
			}
		}

		// 画面外に出ないようにする
		if (m_position.x < Screen::LEFT) m_position.x++;
		if (m_position.x > Screen::RIGHT / Tile::TILE_SIZE - 1) m_position.x--;
		if (m_position.y < Screen::TOP) m_position.y++;
		if (m_position.y > Screen::BOTTOM / Tile::TILE_SIZE - 1) m_position.y--;
	}
	else
	{
		// 
		m_keyCnt = 0;
	}
}

// 描画処理
void Target::Render()
{
	// 登録されている全てのブロックを描画する
	for (SetBlock i : m_block)
	{
		DrawGraph(i.x * Tile::TILE_SIZE, i.y * Tile::TILE_SIZE, m_ghBlock, TRUE);
	}

	// ターゲットカーソルの描画
	DrawRectGraph(m_position.x * Tile::TILE_SIZE, m_position.y * Tile::TILE_SIZE
				, m_offsetX * Tile::TILE_SIZE, 0
				, Tile::TILE_SIZE, Tile::TILE_SIZE
				, m_ghTarget, TRUE);
}

// 終了処理
void Target::Finalize()
{
	// 読み込んだ絵を解放する
	DeleteGraph(m_ghTarget);
	DeleteGraph(m_ghBlock);
}

// 矩形の衝突判定
bool Target::IsColliding(RECT character)
{
	for (SetBlock block : m_block)
	{
		RECT rect = GetCollidingBox(block);

		if ((character.right > rect.left)
			&& (character.left < rect.right)
			&& (character.bottom > rect.top)
			&& (character.top < rect.bottom))
		{
			return true;
		}
	}
	return false;
}

// 指定した位置にブロックがあるか調べる関数
bool Target::IsBlock(int x, int y)
{
	for (SetBlock block : m_block)
	{
		if (x == block.x && y == block.y)
		{
			return false;
		}
	}

	return true;
}

// 境界ボックスを取得する関数
RECT Target::GetCollidingBox(SetBlock block) const
{
	RECT rect{};

	rect.left = block.x * Tile::TILE_SIZE;
	rect.right = (block.x + 1) * Tile::TILE_SIZE;
	rect.top = block.y * Tile::TILE_SIZE;
	rect.bottom = (block.y + 1) * Tile::TILE_SIZE;

	return rect;
}