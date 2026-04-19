#pragma once
using std::filesystem::path;

class StageSaveManager
{
	DECLARE_SINGLE(StageSaveManager);
public:
	void Init();
public:
	void SaveStageData(int value);
	void ResetData();
	int GetStageData();
private:
	path m_dataPath;
};

