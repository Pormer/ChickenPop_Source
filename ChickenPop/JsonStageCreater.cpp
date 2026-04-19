#include "pch.h"
#include "JsonStageCreater.h"

std::shared_ptr<Stage> JsonStageCreater::CreateStage(
    const std::wstring& name,
    const std::wstring& jsonPath,
    const StageData& data,
    bool locked)
{
    std::filesystem::path fullPath = GET_SINGLE(ResourceManager)->GetResPath();
    fullPath /= jsonPath;

    auto stage = std::make_shared<Stage>();
    stage->SetTileJsonPath(fullPath.wstring());
    stage->SetStage(data);
    stage->SetLock(locked);

    GET_SINGLE(SceneManager)->RegisterScene(name, stage);

    return stage;
}