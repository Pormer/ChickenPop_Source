#pragma once
#include "Stage.h";

class GimmickProvider
{
public:
    void ApplyGimmicks(int stageId, std::shared_ptr<Stage> stage);
};

