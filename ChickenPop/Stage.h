#pragma once
#include "pch.h"
#include "Scene.h"

class Obstacle;
struct StageData
{
    int id;

    Vec2 playerSpawnPos;
    Vec2 playerSize;

    Vec2 tileSize;
    Vec2 offset;

	StageMissionType missionType;
	int missionLimitCount;
};
class Ball;
class TileObject;
class UIFadeInOut;
class ClearPanelDrawer;

class Stage :
    public Scene, public std::enable_shared_from_this<Stage>//meomry leak
{
public:
    Stage();
    ~Stage();
#if _DEBUG
public:
    void Update() override;
#endif
public:
    void Init();
    void Release() override;
    void RegenStage();
    void SetTileJsonPath(const std::wstring& path) { tileJsonPath = path; }
public:
    void SetStage(StageData stage) { stageData = stage; }
    template<typename T, typename... Args>
    T* CreateGimmik(Args&&... args)
    {
        T* obj = Stage::Spawn<T>(Layer::ENEMY, std::forward<Args>(args)...);
        return obj;
    }
    bool GetLock() { return m_stageLocked; }
    void SetLock(bool value) { m_stageLocked = value; }
    void ClearStage();
protected:
    void LoadTileMap();
    Ball* const SpawnPlayer();
protected:
    std::wstring tileJsonPath;
    TileObject* tileMap;
    StageData stageData;

    int  m_currentBounceCount;
    bool m_stageLocked{ true };

	UIFadeInOut* m_fadeObject;
    ClearPanelDrawer* m_clearDrawer;
};

