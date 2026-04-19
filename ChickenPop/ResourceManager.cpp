#include "pch.h"
#include "ResourceManager.h"
#include "Texture.h"
bool ResourceManager::Init()
{
	wchar_t buf[MAX_PATH] = {};
	::GetModuleFileNameW(nullptr, buf, MAX_PATH);
	fs::path exeDir = fs::path(buf).parent_path();            
	fs::path resourceDir = exeDir.parent_path() / L"build" / L"Resource\\";
	m_resourcePath = resourceDir.native();

	if (!(RegisterFontFile(L"Font\\나눔손글씨 암스테르담.ttf")
		&& RegisterFontFile(L"Font\\DNFBitBitv2.ttf")))
		return false;

	RegisterTexture();
	RegisterGDI();

	FMOD::System_Create(&m_pSoundSystem); 
	if (m_pSoundSystem != nullptr)
		m_pSoundSystem->init(64, FMOD_INIT_NORMAL, nullptr);

	RegisterSound();
	

	return true;
}

void ResourceManager::Release()
{
	// texture delete
	std::unordered_map<wstring, Texture*>::iterator iter;
	for (iter = m_mapTexture.begin(); iter != m_mapTexture.end(); ++iter)
		SAFE_DELETE(iter->second);
	m_mapTexture.clear();

	ReleaseGDI();
	ReleaseFonts();
	std::unordered_map<wstring, SoundInfo*>::iterator iterSound;
	for (iterSound = m_mapSounds.begin(); iterSound != m_mapSounds.end(); ++iterSound)
		SAFE_DELETE(iterSound->second);
	m_mapSounds.clear();

	m_pSoundSystem->close();
	m_pSoundSystem->release();
}

void ResourceManager::RegisterSound()
{
	LoadSound(L"BGM", L"Sound\\ChickenRun_BGM.mp3", true);

	LoadSound(L"ChickenDeath", L"Sound\\ChickenDeath.wav", false);
	LoadSound(L"Bounce", L"Sound\\Bounce.wav", false);
	LoadSound(L"ChickenSpawn", L"Sound\\ChickenSpawn.wav", false);
	
	LoadSound(L"BucketTeleport", L"Sound\\BucketTeleport.wav", false);
	LoadSound(L"PowerUp", L"Sound\\PowerUp.wav", false);
	LoadSound(L"SpringBounce", L"Sound\\SpringBounce.wav", false);
	LoadSound(L"Coin", L"Sound\\GettingCoin.mp3", false);
	
	LoadSound(L"Clear", L"Sound\\yepii.wav", false);
	LoadSound(L"Transition", L"Sound\\Transition.wav", false);

	LoadSound(L"TitleButton", L"Sound\\TitleButton.wav", false);
	LoadSound(L"StageButtonPress", L"Sound\\StageButtonPress.wav", false);
	LoadSound(L"DefaultButton", L"Sound\\DefaultButton.mp3", false);


}

void ResourceManager::FmodUpdate()
{
	if (m_pSoundSystem)
		m_pSoundSystem->update();
}
void ResourceManager::LoadSound(const wstring& _key, const wstring& _path, bool _isLoop)
{
	if (FindSound(_key) || !m_pSoundSystem)
		return;
	wstring strFilePath = m_resourcePath;
	strFilePath += _path;

	// wstring to string
	std::string str;
	str.assign(strFilePath.begin(), strFilePath.end());

	FMOD_MODE eMode = FMOD_LOOP_NORMAL;
	if (!_isLoop)
		eMode = FMOD_DEFAULT;
	FMOD::Sound* p = nullptr;

	FMOD_RESULT r = _isLoop
		? m_pSoundSystem->createStream(str.c_str(), eMode, nullptr, &p)
		: m_pSoundSystem->createSound(str.c_str(), eMode, nullptr, &p);

	if (r != FMOD_OK || !p)
		return;

	SoundInfo* pSound = new SoundInfo;
	pSound->IsLoop = _isLoop;
	pSound->pSound = p;
	m_mapSounds.insert({ _key, pSound });

}

void ResourceManager::Play(const wstring& _key, float _vol)
{
	SoundInfo* pSound = FindSound(_key);
	if (!pSound)
		return;
	SOUND_CHANNEL eChannel = SOUND_CHANNEL::BGM;
	if (!pSound->IsLoop)
		eChannel = SOUND_CHANNEL::EFFECT;

	FMOD_RESULT r = m_pSoundSystem->playSound(pSound->pSound, nullptr, true, &m_pChannel[(UINT)eChannel]);
	
	if(r != FMOD_OK)
	{
		cout << "Sound Play Failed: " << (UINT)eChannel << endl;
		return;
	}

	m_pChannel[(UINT)eChannel]->setVolume(_vol);
	m_pChannel[(UINT)eChannel]->setPaused(false);
}

void ResourceManager::Stop(SOUND_CHANNEL _channel)
{
	m_pChannel[(UINT)_channel]->stop();

}

void ResourceManager::Volume(SOUND_CHANNEL _channel, float _vol)
{
	m_pChannel[(UINT)_channel]->setVolume(_vol);

}

void ResourceManager::Pause(SOUND_CHANNEL _channel, bool _ispause)
{
	m_pChannel[(UINT)_channel]->setPaused(_ispause);
}
SoundInfo* ResourceManager::FindSound(const wstring& _key)
{
	std::unordered_map<wstring, SoundInfo*>::iterator iter = m_mapSounds.find(_key);

	if (iter == m_mapSounds.end())
		return nullptr;
	return iter->second;
}


void ResourceManager::RegisterGDI()
{
	// BRUSH
	m_Brushs[(UINT)BrushType::HOLLOW] = (HBRUSH)::GetStockObject(HOLLOW_BRUSH);
	m_Brushs[(UINT)BrushType::RED] = (HBRUSH)::CreateSolidBrush(RGB(255, 167, 167));
	m_Brushs[(UINT)BrushType::GREEN] = (HBRUSH)::CreateSolidBrush(RGB(134, 229, 134));

	// PEN 
	m_Pens[(UINT)PenType::RED] = ::CreatePen(PS_SOLID, 1, RGB(255, 0, 0));
	m_Pens[(UINT)PenType::GREEN] = ::CreatePen(PS_SOLID, 1, RGB(0, 255, 0));

	RegisterFont(FontType::TITLE, L"던파 비트비트체 v2", 20);
	RegisterFont(FontType::UI_LARGE, L"던파 비트비트체 v2", 50);
	RegisterFont(FontType::UI_MIDDLE, L"던파 비트비트체 v2", 40);
	RegisterFont(FontType::UI_SMALL, L"던파 비트비트체 v2", 20);
}

void ResourceManager::ReleaseGDI()
{
	for (int i = 0; i < (UINT)PenType::END; ++i)
		::DeleteObject(m_Pens[i]);
	for (int i = 1; i < (UINT)BrushType::END; ++i)
		// Hollow �����ϰ�
		::DeleteObject(m_Brushs[i]);
	for (int i = 0; i < (UINT)FontType::END; ++i)
		::DeleteObject(m_Fonts[i]);
}

bool ResourceManager::RegisterFontFile(const wstring& _path)
{
	wstring fontPath = m_resourcePath;
	fontPath += _path;
	if (!(AddFontResourceExW(fontPath.c_str(), FR_PRIVATE, 0) > 0))
	{
		return false;
	}

	m_vecFontFiles.push_back(fontPath);
	return true;
}

void ResourceManager::ReleaseFonts()
{
	for (const auto& path : m_vecFontFiles)
		::RemoveFontResourceExW(path.c_str(), FR_PRIVATE, 0);
	m_vecFontFiles.clear();
}

void ResourceManager::RegisterFont(FontType _type, const wstring& _name, int _height, int _weight, bool _italic, int _quality)
{
	HFONT h = ::CreateFont(_height, 0, 0, 0, _weight, _italic, false, false, HANGEUL_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, _quality, DEFAULT_PITCH || FF_DONTCARE, _name.c_str());
	m_Fonts[(UINT)_type] = h;
}


void ResourceManager::RegisterTexture()
{
	// texture load
	LoadTexture(L"StageIconUnlock", L"Texture\\StageIconUnlock.bmp");
	LoadTexture(L"StageIconLock", L"Texture\\StageIconLock.bmp");
	LoadTexture(L"Chicken", L"Texture\\chicken1.bmp");
	LoadTexture(L"FadeInOut", L"Texture\\fade.bmp");
	LoadTexture(L"uiPanel", L"Texture\\textPanel.bmp");
	LoadTexture(L"RestartBtn", L"Texture\\restartButton.bmp");
	LoadTexture(L"Egg", L"Texture\\egg.bmp");
	LoadTexture(L"BackBtn", L"Texture\\backButton.bmp");
	LoadTexture(L"HitParticle", L"Texture\\hitParticle.bmp");
	LoadTexture(L"CoinParticle", L"Texture\\coinParticle.bmp");

	LoadTexture(L"Sky1", L"Texture\\sky1.bmp");
	LoadTexture(L"Sky2", L"Texture\\sky2.bmp");
	LoadTexture(L"Sky3", L"Texture\\sky3.bmp");
	LoadTexture(L"Sky4", L"Texture\\sky4.bmp");
	LoadTexture(L"ForestBackground", L"Texture\\forest.bmp");
	LoadTexture(L"NightBackground", L"Texture\\NightBackground.bmp");
	LoadTexture(L"YellowBlueSky", L"Texture\\YellowBlueSky.bmp");

	LoadTexture(L"Spring", L"Texture\\spring.bmp");
	LoadTexture(L"Milk", L"Texture\\milk.bmp");
	LoadTexture(L"Water", L"Texture\\water.bmp");
	LoadTexture(L"SpikeUp", L"Texture\\spikeUp.bmp");
	LoadTexture(L"SpikeRight", L"Texture\\SpikR.bmp");
	LoadTexture(L"SpikeLeft", L"Texture\\SpikL.bmp");
	LoadTexture(L"SpikeDown", L"Texture\\SpikeDown.bmp");
	LoadTexture(L"GoalPoint", L"Texture\\goalPoint.bmp");
	LoadTexture(L"PowerUp", L"Texture\\powerUp.bmp");
	LoadTexture(L"Coin", L"Texture\\coin.bmp");

	LoadTexture(L"Title", L"Texture\\TITLE.bmp");
	LoadTexture(L"Clear", L"Texture\\clear.bmp");
}

void ResourceManager::LoadTexture(const wstring& _key, const wstring& _path)
{
	Texture* pTex = GetTexture(_key);
	if (nullptr != pTex)
		return;
	wstring texPath = m_resourcePath;
	texPath += _path;

	pTex = new Texture;
	pTex->Load(texPath);
	pTex->SetKey(_key);
	pTex->SetRelativePath(texPath);
	m_mapTexture.insert({ _key,pTex });
}
Texture* ResourceManager::GetTexture(const wstring& _key)
{
	auto iter = m_mapTexture.find(_key);
	if (iter != m_mapTexture.end())
		return iter->second;
	return nullptr;
}


