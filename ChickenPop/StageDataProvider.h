#pragma once
#include <vector>
#include <string>
#include "Stage.h"

class StageDataProvider
{
public:
    std::vector<std::pair<std::wstring, StageData>> LoadStageData()
    {
        return {
            {L"Stage1",  StageData{0, {100,630},{50,50},{32,32},{0,0}, StageMissionType::BounceCount,5}},
            {L"Stage2",  StageData{1, {170,440},{50,50},{32,32},{0,0}, StageMissionType::BounceCount,5}},
            {L"Stage3",  StageData{2, {180,450},{50,50},{32,32},{0,0}, StageMissionType::BounceCount,5}},
            {L"Stage4",  StageData{3, {200,200},{50,50},{32,32},{0,0}, StageMissionType::BounceCount,10}},
            {L"Stage5",  StageData{4, {130,550},{50,50},{32,32},{0,0}, StageMissionType::BounceCount,7}},
            {L"Stage6",  StageData{5, {225,580},{50,50},{32,32},{0,0}, StageMissionType::BounceCount,10}},
            {L"Stage7",  StageData{6, {100,270},{50,50},{32,32},{0,0}, StageMissionType::CoinCollect,5}},
            {L"Stage8",  StageData{7, {100,420},{50,50},{32,32},{0,0}, StageMissionType::BounceCount,3}},
            {L"Stage9",  StageData{8, {100,230},{50,50},{32,32},{0,0}, StageMissionType::BounceCount,13}},
            {L"Stage10", StageData{9, {100,150},{50,50},{32,32},{0,0}, StageMissionType::BounceCount,8}},
            {L"Stage11", StageData{10, {110,630},{50,50},{32,32},{0,0}, StageMissionType::CoinCollect,3}},
            {L"Stage12", StageData{11, {100,250},{50,50},{32,32},{0,0}, StageMissionType::BounceCount,12}},
            {L"Stage13", StageData{12, {100,200},{50,50},{32,32},{0,0}, StageMissionType::BounceCount,15}},
            {L"Stage14", StageData{13, {100,650},{50,50},{32,32},{0,0}, StageMissionType::CoinCollect,2}},
            {L"Stage15", StageData{14, {165,185},{50,50},{32,32},{0,0}, StageMissionType::BounceCount,7}},
            {L"Stage16", StageData{15, {400,640},{50,50},{32,32},{0,0}, StageMissionType::BounceCount,12}},
            {L"Stage17", StageData{16, {485,135},{50,50},{32,32},{0,0}, StageMissionType::CoinCollect,2}},
            {L"Stage18", StageData{17, {355,550},{50,50},{32,32},{0,0}, StageMissionType::CoinCollect,2}},
            {L"Stage19", StageData{18, {480,370},{50,50},{32,32},{0,0}, StageMissionType::CoinCollect,2}},
            {L"Stage20", StageData{19, {187,203},{50,50},{32,32},{0,0}, StageMissionType::CoinCollect,4}},
        };
    }
};
