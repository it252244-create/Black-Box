#include "TileMap.h"
#include <fstream>
#include <sstream>
#include <string>

// コンストラクタ
TileMap::TileMap()
    : m_tileMap{}
    , m_playerPosition{ 0,0 }
    , m_slideEnemyPosition{ 0,0 }
    , m_jumpEnemyPosition{ 0,0 }
{
}

// 描画処理
void TileMap::Render(int ghTileset)
{
    for (int i = 0; i < TILEMAP_HEIGHT; i++)
    {
        for (int j = 0; j < TILEMAP_WIDTH; j++)
        {
            int m_offsetX = 0;
            switch (m_tileMap[i][j])
            {
            case Tile::Type::Empty:	    // 空
                m_offsetX = 0;
                break;

            case Tile::Type::Ground:	// 地面
                m_offsetX = 1;
                break;

            case Tile::Type::Goal:	    // ゴール
                m_offsetX = 2;
                break;

            default:
                break;
            }
            DrawRectGraph(j * Tile::TILE_SIZE, i * Tile::TILE_SIZE
                , m_offsetX * Tile::TILE_SIZE, 0
                , Tile::TILE_SIZE, Tile::TILE_SIZE
                , ghTileset, FALSE);
        }
    }
}

// マップデータを読み込む関数
bool TileMap::LoadMapData(const wchar_t* filename)
{
    // ファイルをオープン
    std::ifstream ifs(filename);

    // オープン成功？
    if (!ifs.is_open())
    {
        // 失敗
        OutputDebugString(L"File Open Error! : %s", filename);

        return false;
    }

    for (int i = 0; i < TILEMAP_HEIGHT; i++)
    {
        // １行読み込む
        std::string line;
        getline(ifs, line);
        std::istringstream iss(line);

        for (int j = 0; j < TILEMAP_WIDTH; j++)
        {
            // カンマ区切りで分割する
            std::string item;
            getline(iss, item, ',');
            // マップデータの数字をタイルのタイプに置き換える
            switch (std::stoi(item))
            {
            case 0:     // 空
                m_tileMap[i][j] = Tile::Type::Empty;
                break;

            case 1:     // 地面
                m_tileMap[i][j] = Tile::Type::Ground;
                m_collitionTile.push_back({ j, i });
                break;

            case 2:     // ゴール
                m_tileMap[i][j] = Tile::Type::Goal;
                break;

            case 3:     // プレイヤー
                // プレイヤーの位置を記録する
                m_playerPosition = POINT{ j, i };
                // 空で登録する
                m_tileMap[i][j] = Tile::Type::Empty;
                break;

            case 4:     // スライドエネミー
                // 位置を記録する
                m_slideEnemyPosition = POINT{ j, i };
                // 空で登録する
                m_tileMap[i][j] = Tile::Type::Empty;
                break;

            case 5:     // ジャンプエネミー
                // 位置を記録する
                m_jumpEnemyPosition = POINT{ j, i };
                // 空で登録する
                m_tileMap[i][j] = Tile::Type::Empty;
                break;

            default:
                break;
            }
        }
    }

    // ファイルをクローズ
    ifs.close();

    return true;

}

// 矩形の衝突判定
bool TileMap::IsColliding(RECT character)
{
    for (CollitionBlock block : m_collitionTile)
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

// 境界ボックスを取得する関数
RECT TileMap::GetCollidingBox(CollitionBlock block) const
{
    RECT rect{};

    rect.left = block.x * Tile::TILE_SIZE;
    rect.right = (block.x + 1) * Tile::TILE_SIZE;
    rect.top = block.y * Tile::TILE_SIZE;
    rect.bottom = (block.y + 1) * Tile::TILE_SIZE;

    return rect;
}