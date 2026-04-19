#include "pch.h"
#include "TileObject.h"
#include "Collider.h"
#include "BoxCollider.h"
#include "tileson.hpp"
#include "SceneManager.h"
#include "TileColliderObject.h"
#include "Scene.h"

using tson::Tileson;

TileObject::TileObject(const std::wstring& jsonPath, int tileW, int tileH, Vec2 offset)
    : m_jsonPath(jsonPath),
    m_tileWidth(tileW),
    m_tileHeight(tileH),
    m_offset(offset),
    m_tilesetBmp(nullptr),
    m_tilesetDC(nullptr),
    m_mapWidth(32),
    m_mapHeight(32),
    m_transparentColor(255, 255, 255)
{
    std::wstring fullJsonPath = /*GetResPath() + */jsonPath;
    LoadFromJson(fullJsonPath);
}

TileObject::~TileObject()
{
    if (m_tilesetDC) DeleteDC(m_tilesetDC);
    if (m_tilesetBmp) DeleteObject(m_tilesetBmp);
}

void TileObject::LoadTileset(const std::string& imgPath)
{
    m_tilesetBmp = (HBITMAP)LoadImageA(
        nullptr,
        imgPath.c_str(),
        IMAGE_BITMAP,
        0, 0,
        LR_LOADFROMFILE
    );
    if (!m_tilesetBmp)
    {
        MessageBoxA(0, "타일셋 이미지 로드 실패", "TileObject", 0);
        return;
    }

    HDC screen = GetDC(nullptr);
    m_tilesetDC = CreateCompatibleDC(screen);
    ReleaseDC(nullptr, screen);

    SelectObject(m_tilesetDC, m_tilesetBmp);
}

void TileObject::LoadFromJson(const std::wstring& fullJsonPath)
{
    tson::Tileson parser;
    std::filesystem::path fsPath(fullJsonPath);
    auto map = parser.parse(fsPath);

    if (!map)//아니 왜 map은 있는데 이 안에있는 정보가 0이야;;
    {
        MessageBoxW(0, L"JSON 파일 로드 실패", fullJsonPath.c_str(), 0);
        return;
    }

    cout << "LoadJson" << endl;
    m_mapWidth = map->getSize().x;
    m_mapHeight = map->getSize().y;

    auto& layers = map->getLayers();
    if (layers.empty()) return; //여기가 이상함. layers 나 m_mapWidth가 비어있음a

    for (auto& layer : layers)
    {
        if (layer.getType() != tson::LayerType::TileLayer)
            continue;

        bool collidable = false;
        if (layer.getProp("Collidable"))
            collidable = layer.get<bool>("Collidable");

        auto data = layer.getData();

        if (m_tiles.empty())
            m_tiles = data;

        if (collidable)
        {
            std::shared_ptr<Scene> scene = GET_SINGLE(SceneManager)->GetCurScene();

            const int W = m_mapWidth;
            const int H = m_mapHeight;

            std::vector<bool> used(W * H, false);

            for (int y = 0; y < H; y++)
            {
                for (int x = 0; x < W; x++)
                {
                    int idx = y * W + x;

                    if (idx >= data.size()) continue;
                    if (data[idx] == 0) continue;
                    if (used[idx]) continue;

                    int maxW = 0;
                    while (x + maxW < W)
                    {
                        int i = y * W + (x + maxW);
                        if (i >= data.size()) break;
                        if (data[i] == 0 || used[i]) break;
                        maxW++;
                    }

                    int maxH = 1;
                    bool canExpand = true;

                    while (y + maxH < H && canExpand)
                    {
                        for (int dx = 0; dx < maxW; dx++)
                        {
                            int i = (y + maxH) * W + (x + dx);
                            if (i >= data.size() || data[i] == 0 || used[i])
                            {
                                canExpand = false;
                                break;
                            }
                        }
                        if (canExpand)
                            maxH++;
                    }

                    for (int dy = 0; dy < maxH; dy++)
                    {
                        for (int dx = 0; dx < maxW; dx++)
                        {
                            used[(y + dy) * W + (x + dx)] = true;
                        }
                    }

                    float sizeX = maxW * m_tileWidth;
                    float sizeY = maxH * m_tileHeight;

                    float worldX =
                        m_offset.x + x * m_tileWidth + sizeX * 0.5f;
                    float worldY =
                        m_offset.y + y * m_tileHeight + sizeY * 0.5f;

                    Object* tileObj = new TileColliderObject();
                    tileObj->SetPos({ worldX, worldY });
                    tileObj->SetSize({ sizeX, sizeY });

                    BoxCollider* col = tileObj->AddComponent<BoxCollider>();
                    col->SetSize({ sizeX, sizeY });
                    col->SetName(L"Floor");

                    scene->AddObject(tileObj, Layer::TILE);
                }
            }
        }


    }

    auto& tilesets = map->getTilesets();
    if (!tilesets.empty())
    {
        std::filesystem::path imgPath = tilesets[0].getImage();
        std::wstring fullImgPath = GetResPath() + L"Tile\\" + imgPath.filename().wstring();
        LoadTileset(std::string(fullImgPath.begin(), fullImgPath.end()));
    }
}

void TileObject::Render(HDC hdc)
{
    if (!m_tilesetBmp) return;

    BITMAP bmp;
    GetObject(m_tilesetBmp, sizeof(bmp), &bmp);
    int tilesetWidth = bmp.bmWidth;

    int columns = tilesetWidth / m_tileWidth;

    for (int y = 0; y < m_mapHeight; y++)
    {
        for (int x = 0; x < m_mapWidth; x++)
        {
            int idx = y * m_mapWidth + x;

            if (idx >= m_tiles.size())
                continue;

            int tileId = m_tiles[idx];
            if (tileId <= 0) continue;

            tileId -= 1;

            int srcX = (tileId % columns) * m_tileWidth;
            int srcY = (tileId / columns) * m_tileHeight;

            TransparentBlt(
                hdc,
                (int)m_offset.x + x * m_tileWidth,
                (int)m_offset.y + y * m_tileHeight,
                m_tileWidth,
                m_tileHeight,
                m_tilesetDC,
                srcX,
                srcY,
                m_tileWidth,
                m_tileHeight,
                m_transparentColor.GetColorRef()
            );
        }
    }

    ComponentRender(hdc);
}
