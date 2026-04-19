#pragma once
#include <memory>
#include <string>
#include <unordered_map>
#include "Stage.h"
#include "GimmickProvider.h"
#include "JsonStageCreater.h"
#include "StageDataProvider.h"
using std::shared_ptr;
class StageManager
{
    DECLARE_SINGLE(StageManager);

public:
    void Init(
        std::shared_ptr<JsonStageCreater> creater,
        std::shared_ptr<GimmickProvider> gimmickProvider);

    std::shared_ptr<Stage> GetStage(const std::wstring& name);
    void RegisterStages();
    int GetStageCount() const { return stageCache.size(); }
public:
    void ApplyGimmicks(int stageId, std::shared_ptr<Stage> stage);
public:
    void StageClear();
    void SetCurrentStage(shared_ptr<Stage> stage) { m_currentStage = stage; }
private:
    std::unordered_map<std::wstring, std::shared_ptr<Stage>> stageCache;
    shared_ptr<Stage> m_currentStage;
    shared_ptr<JsonStageCreater> m_stageCreater;
    shared_ptr<GimmickProvider> m_gimmickProvider;
};
