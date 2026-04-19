#include "pch.h"
#include "Core.h"
#include "TimeManager.h"
#include "InputManager.h"
#include "SceneManager.h"
#include "ResourceManager.h"
#include "StageSaveManager.h"
#include "CollisionManager.h"
#include "MissionManager.h"
bool Core::Init(HWND _hWnd)
{
    m_hWnd = _hWnd;
    m_hDC = ::GetDC(m_hWnd);
    //m_obj.SetPos({WINDOW_WIDTH / 2, WINDOW_HEIGHT / 2});
    //m_obj.SetSize({ 100,100 });
    m_hBackBit = 0;
    m_hBackDC = 0;

    // 더블버퍼링
    // 1. 생성
    m_hBackBit = ::CreateCompatibleBitmap(m_hDC, WINDOW_WIDTH, WINDOW_HEIGHT);
    m_hBackDC = ::CreateCompatibleDC(m_hDC);

    // 2. 연결
    ::SelectObject(m_hBackDC, m_hBackBit);

    // 1
    GET_SINGLE(TimeManager)->Init();
    // 2
    GET_SINGLE(InputManager)->Init();
    // 3
 
    if (!GET_SINGLE(ResourceManager)->Init())
        return false;

    GET_SINGLE(SceneManager)->Init();
    GET_SINGLE(StageSaveManager)->Init();

    return true;
}

void Core::MainUpdate()
{
    GET_SINGLE(TimeManager)->Update();
    {
        static float accmulator = 0.f;
        const float fixedDT = 1.f / 60.f;
        accmulator += fDT;
        while (accmulator >= fixedDT)
        {
            GET_SINGLE(SceneManager)->FixedUpdate(fixedDT);
            GET_SINGLE(CollisionManager)->Update();
            accmulator -= fixedDT;
        }
    }
    GET_SINGLE(InputManager)->Update();
    GET_SINGLE(ResourceManager)->FmodUpdate();
    GET_SINGLE(SceneManager)->Update();
}


void Core::MainRender()
{
    // 1. clear
    ::PatBlt(m_hBackDC, 0,0, WINDOW_WIDTH,WINDOW_HEIGHT, WHITENESS);
    
    // 2. draw
    GET_SINGLE(SceneManager)->Render(m_hBackDC);

    // 3. display
    ::BitBlt(m_hDC, 0, 0, WINDOW_WIDTH, WINDOW_HEIGHT, m_hBackDC, 0,0,SRCCOPY);
}


void Core::GameLoop()
{
    INT A = 0;

    MainUpdate();
    MainRender();
    GET_SINGLE(SceneManager)->GetCurScene()->FlushEvent();
 }

void Core::CleanUp()
{
    ::DeleteObject(m_hBackBit);
    ::DeleteDC(m_hBackDC);
    ::ReleaseDC(m_hWnd, m_hDC);
    GET_SINGLE(ResourceManager)->Release();
}


