#include "pch.h"
#include "StageManager.h"
#include "StageDataProvider.h"
#include "StageSaveManager.h"

void StageManager::Init(
    shared_ptr<JsonStageCreater> factory,
    shared_ptr<GimmickProvider> gimmickProvider)
{
    this->m_stageCreater = factory;
    this->m_gimmickProvider = gimmickProvider;
}

shared_ptr<Stage> StageManager::GetStage(const std::wstring& name)
{
    auto iter = stageCache.find(name);
    return (iter != stageCache.end()) ? iter->second : nullptr;
}

void StageManager::StageClear()
{
    if (m_currentStage)
        m_currentStage->ClearStage();
}

void StageManager::RegisterStages()
{
    StageDataProvider provider;
    auto stageList = provider.LoadStageData();

    int unlocked = GET_SINGLE(StageSaveManager)->GetStageData();

    int index = 0;
    for (auto& [name, data] : stageList)
    {
        bool locked = index > unlocked;

        auto stage = m_stageCreater->CreateStage(
            name,
            L"Tile\\" + name + L".json",
            data,
            locked
        );

        stageCache[name] = stage;

        ++index;
    }
}

void StageManager::ApplyGimmicks(int stageId, shared_ptr<Stage> stage)
{
    m_gimmickProvider->ApplyGimmicks(stageId, stage);
}
