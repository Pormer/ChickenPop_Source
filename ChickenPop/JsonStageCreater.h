#pragma once
#include "ResourceManager.h"
#include "SceneManager.h"
#include "Stage.h"
#include <filesystem>

class JsonStageCreater
{
public:
    std::shared_ptr<Stage> CreateStage(const std::wstring& name,const std::wstring& jsonPath,const StageData& data,bool locked);
};