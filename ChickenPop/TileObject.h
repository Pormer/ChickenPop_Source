#pragma once
#include "Object.h"
#include <string>
#include <vector>
#include <windows.h>
#include "tileson.hpp"

class TileObject : public Object
{
public:
    TileObject(const std::wstring& jsonPath, int tileW, int tileH, Vec2 offset);
    virtual ~TileObject();

private:
    void LoadFromJson(const std::wstring& fullJsonPath);
    void LoadTileset(const std::string& imgPath);
    static std::wstring GetResPath()
    {
        wchar_t buf[MAX_PATH] = {};
        ::GetModuleFileNameW(nullptr, buf, MAX_PATH);
        fs::path exeDir = fs::path(buf).parent_path();

        // Output/build/Resource/
        fs::path resourceDir = exeDir.parent_path() / L"build" / L"Resource";
        return resourceDir.native() + L"\\";
    }
public:
    virtual void Update() override {};
    virtual void Render(HDC hdc) override;
private:
    std::wstring m_jsonPath;  
    int m_tileWidth;          
    int m_tileHeight;         
    Vec2 m_offset;             

    HBITMAP m_tilesetBmp;
    HDC     m_tilesetDC;

    Color m_transparentColor;
    int m_mapWidth;           
    int m_mapHeight;           
    vector<uint32_t> m_tiles;
};
