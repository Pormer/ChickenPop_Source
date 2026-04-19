#include "pch.h"
#include "StageSaveManager.h"
#include "ResourceManager.h"
#include <filesystem>

void StageSaveManager::Init()
{
    m_dataPath = GET_SINGLE(ResourceManager)->GetResPath();
    m_dataPath /= L"Data/Stage";

    std::filesystem::create_directories(m_dataPath);//폴더 create하는거

    m_dataPath /= L"CHICKEN_POP_DATA.chicken";
}

void StageSaveManager::SaveStageData(int value)
{
    int data = (value + 30) * (value * 2) + 12;

    data += 1234567;

    FILE* fp = nullptr;

    if (_wfopen_s(&fp, m_dataPath.c_str(), L"wb") != 0 || fp == nullptr)
        return;

    cout << data << "-저장한:" << value << endl;

    fwrite(&data, sizeof(int), 1, fp);
    fclose(fp);
}

void StageSaveManager::ResetData()
{
    SaveStageData(0);
}

int StageSaveManager::GetStageData()
{
    FILE* fp = nullptr;

    if (_wfopen_s(&fp, m_dataPath.c_str(), L"rb") != 0 || fp == nullptr)
    {
        SaveStageData(0); 
        return 0;        
    }

    int value = 0;
    fread(&value, sizeof(int), 1, fp);
    fclose(fp);
    cout << value;
    value -= 1234567;
    value = (-60 + std::sqrt(3600 - 8 * (12 - value))) / 4;;
    cout << "저장된:" << value << endl;
    return value;
}
