#include "pch.h"
#include "GimmickProvider.h"
#include "Coin.h"
#include "Spike.h"
#include "Spring.h"
#include "GoalPoint.h"
#include "PowerUp.h"
#include "Teleport.h"

void GimmickProvider::ApplyGimmicks(int stageId, std::shared_ptr<Stage> stage)
{
    switch (stageId + 1)
    {
    case 1:
    {
        GoalPoint* goal = stage->CreateGimmik<GoalPoint>(Vec2(830, 630));
        goal->SetPos({ 830,630 });
        goal->SetActive(true);
    }
    break;
    case 2:
    {
        for (int i = 0; i < 6; ++i)
        {
            Spike* spike = stage->CreateGimmik<Spike>(SpikeRotationType::Up);
            spike->SetPos({ 400 + i * 32, 650 });
        }
        GoalPoint* goal = stage->CreateGimmik<GoalPoint>(Vec2(830, 430));
        goal->SetPos({ 830, 430 });
        goal->SetActive(true);
    }
    break;
    case 3:
    {
        for (int i = 0; i < 4; ++i)
        {
            Spike* spike = stage->CreateGimmik<Spike>(SpikeRotationType::Down);
            spike->SetPos({ 175 + i * 32, 380 });
        }

        GoalPoint* goal = stage->CreateGimmik<GoalPoint>(Vec2(830, 460));
        goal->SetPos({ 830, 460 });
        goal->SetActive(true);
    }
    break;
    case 4:
    {
        for (int i = 0; i < 5; ++i)
        {
            Spike* spike = stage->CreateGimmik<Spike>(SpikeRotationType::Up);
            spike->SetPos({ 370 + i * 32, 630 });
        }

        GoalPoint* goal = stage->CreateGimmik<GoalPoint>(Vec2(170, 620));
        goal->SetPos({ 170, 620 });
        goal->SetActive(true);
        goal->GetComponent<Animator>()->SetFlipX(-1);
    }
    break;
    case 5:
    {
        Spring* spring = stage->CreateGimmik<Spring>();
        spring->SetPos({ 305,623 });

        for (int i = 0; i < 4; ++i)
        {
            Spike* spike = stage->CreateGimmik<Spike>(SpikeRotationType::Right);
            spike->SetPos({ 555, 530 + i * 32 });
            Spike* spike2 = stage->CreateGimmik<Spike>(SpikeRotationType::Left);
            spike2->SetPos({ 885, 530 + i * 32 });
        }

        GoalPoint* goal = stage->CreateGimmik<GoalPoint>(Vec2(830, 400));
        goal->SetPos({ 830, 400 });
        goal->SetActive(true);
    }
    break;
    case 6:
    {
        Spring* spring = stage->CreateGimmik<Spring>();
        spring->SetPos({ 335,593 });
        Spring* spring2 = stage->CreateGimmik<Spring>();
        spring2->SetPos({ 495,593 });

        for (int i = 0; i < 6; ++i)
        {
            Spike* spike = stage->CreateGimmik<Spike>(SpikeRotationType::Down);
            spike->SetPos({ 210 + i * 32, 430 });
        }

        GoalPoint* goal = stage->CreateGimmik<GoalPoint>(Vec2(225, 323));
        goal->SetPos({ 225, 305 });
        goal->SetActive(true);
        goal->GetComponent<Animator>()->SetFlipX(-1);
    }
    break;
    case 7:
    {
        Coin* coin1 = stage->CreateGimmik<Coin>();
        coin1->SetPos(Vec2(260, 290));

        Coin* coin2 = stage->CreateGimmik<Coin>();
        coin2->SetPos(Vec2(475, 290));

        Coin* coin3 = stage->CreateGimmik<Coin>();
        coin3->SetPos(Vec2(735, 585));

        Coin* coin4 = stage->CreateGimmik<Coin>();
        coin4->SetPos(Vec2(425, 585));

        Coin* coin5 = stage->CreateGimmik<Coin>();
        coin5->SetPos(Vec2(125, 585));


    }
    break;
    case 8:
    {
        for (int i = 0; i < 16; ++i)
        {
            Spike* spike = stage->CreateGimmik<Spike>(SpikeRotationType::Up);
            spike->SetPos({ 400 + i * 32, 625 });
        }

        Teleport* tpA = stage->CreateGimmik<Teleport>(1, std::wstring(L"Water"));
        tpA->SetPos(Vec2(317, 412));

        Teleport* tpB = stage->CreateGimmik<Teleport>(1, std::wstring(L"Water"));
        tpB->SetPos(Vec2(654, 156));

        tpA->SetGate(tpB);
        tpB->SetGate(tpA);

        GoalPoint* goal = stage->CreateGimmik<GoalPoint>(Vec2(860, 150));
        goal->SetPos({ 860, 142 });
        goal->SetActive(true);
    }
    break;
    case 9:
    {
        Spring* spring = stage->CreateGimmik<Spring>();
        spring->SetPos({ 718,658 });

        for (int i = 0; i < 7; ++i)
        {
            Spike* spike = stage->CreateGimmik<Spike>(SpikeRotationType::Right);
            spike->SetPos({ 365, 463 + i * 32 });
        }

        Teleport* tpA = stage->CreateGimmik<Teleport>(1, std::wstring(L"Water"));
        tpA->SetPos(Vec2(190, 623));
        Teleport* tpB = stage->CreateGimmik<Teleport>(1, std::wstring(L"Water"));
        tpB->SetPos(Vec2(430, 640));

        tpA->SetGate(tpB);
        tpB->SetGate(tpA);

        GoalPoint* goal = stage->CreateGimmik<GoalPoint>(Vec2(840, 405));
        goal->SetPos({ 840, 400 });
        goal->SetActive(true);
    }
    break;
    case 10:
    {
        for (int i = 0; i < 10; ++i)
        {
            Spike* spike = stage->CreateGimmik<Spike>(SpikeRotationType::Up);
            spike->SetPos({ 336 + i * 32 , 426});
        }

        PowerUp* power = stage->CreateGimmik<PowerUp>();
        power->SetPos({ 250, 130 });

        Teleport* tpA = stage->CreateGimmik<Teleport>(1, std::wstring(L"Milk"));
        tpA->SetPos(Vec2(800, 623));

        Teleport* tpB = stage->CreateGimmik<Teleport>(1, std::wstring(L"Milk"));
        tpB->SetPos(Vec2(200, 317));

        tpA->SetGate(tpB);
        tpB->SetGate(tpA);

        GoalPoint* goal = stage->CreateGimmik<GoalPoint>(Vec2(100, 330));
        goal->SetPos({ 100, 333 });
        goal->SetActive(true);
        goal->GetComponent<Animator>()->SetFlipX(-1);
    }
    break;
    case 11:
    {
        PowerUp* power = stage->CreateGimmik<PowerUp>();
        power->SetPos({ 404, 635 });

        Teleport* tpA = stage->CreateGimmik<Teleport>(1, std::wstring(L"Water"));
        tpA->SetPos(Vec2(116, 280));
        Teleport* tpB = stage->CreateGimmik<Teleport>(1, std::wstring(L"Water"));
        tpB->SetPos(Vec2(460, 579));

        tpA->SetGate(tpB);
        tpB->SetGate(tpA);

        Coin* coin1 = stage->CreateGimmik<Coin>();
        coin1->SetPos(Vec2(840, 646));

        Coin* coin2 = stage->CreateGimmik<Coin>();
        coin2->SetPos(Vec2(394, 150));

        Coin* coin3 = stage->CreateGimmik<Coin>();
        coin3->SetPos(Vec2(400, 285));
    }
    break;
    case 12:
    {
        for (int i = 0; i < 3; ++i)
        {
            Spike* spike = stage->CreateGimmik<Spike>(SpikeRotationType::Down);
            spike->SetPos({ 591 + i * 32, 390 });
        }

        Spring* spring = stage->CreateGimmik<Spring>();
        spring->SetPos({ 592,626 });
        Spring* spring2 = stage->CreateGimmik<Spring>();
        spring2->SetPos({ 624,626 });
        Spring* spring3 = stage->CreateGimmik<Spring>();
        spring3->SetPos({ 750,626 });

        GoalPoint* goal = stage->CreateGimmik<GoalPoint>(Vec2(516, 280));
        goal->SetPos({ 516, 218 });
        goal->SetActive(true);
        goal->GetComponent<Animator>()->SetFlipX(-1);
    }
    break;
    case 13:
    {
        for (int i = 0; i < 4; ++i)
        {
            Spike* spike = stage->CreateGimmik<Spike>(SpikeRotationType::Right);
            spike->SetPos({ 77, 370 + i * 32 });
        }
        for (int i = 0; i < 10; ++i)
        {
            Spike* spike = stage->CreateGimmik<Spike>(SpikeRotationType::Left);
            spike->SetPos({ 910, 242 + i * 32 });
        }

        Teleport* tpA = stage->CreateGimmik<Teleport>(1, std::wstring(L"Milk"));
        tpA->SetPos(Vec2(660, 280));
        tpA->SetSize({ 50,50 });

        Teleport* tpB = stage->CreateGimmik<Teleport>(1, std::wstring(L"Milk"));
        tpB->SetPos(Vec2(828, 280));
        tpB->SetSize({ 50,50 });

        tpA->SetGate(tpB);
        tpB->SetGate(tpA);

        PowerUp* power = stage->CreateGimmik<PowerUp>();
        power->SetPos({ 465, 225 });

        GoalPoint* goal = stage->CreateGimmik<GoalPoint>(Vec2(845, 620));
        goal->SetPos({ 845, 620 });
        goal->SetActive(true);
    }
    break;
    case 14:
    {
        for (int i = 0; i < 4; ++i)
        {
            Spike* spike = stage->CreateGimmik<Spike>(SpikeRotationType::Up);
            spike->SetPos({ 785 + i * 32, 240 });
        }

        Spring* spring = stage->CreateGimmik<Spring>();
        spring->SetPos({ 207,652 });

        Teleport* tpA = stage->CreateGimmik<Teleport>(1, std::wstring(L"Water"));
        tpA->SetPos(Vec2(350, 641));

        Teleport* tpB = stage->CreateGimmik<Teleport>(1, std::wstring(L"Water"));
        tpB->SetPos(Vec2(240, 135));

        tpA->SetGate(tpB);
        tpB->SetGate(tpA);
        
        Coin* coin1 = stage->CreateGimmik<Coin>();
        coin1->SetPos(Vec2(583, 234));

        Coin* coin2 = stage->CreateGimmik<Coin>();
        coin2->SetPos(Vec2(445, 642));
    }
    break;
    case 15:
    {
        for (int i = 0; i < 2; ++i)
        {
            Spike* spike = stage->CreateGimmik<Spike>(SpikeRotationType::Up);
            spike->SetPos({ 752 + i * 32, 251 });
        }

        for (int i = 0; i < 2; ++i)
        {
            Spike* spike = stage->CreateGimmik<Spike>(SpikeRotationType::Up);
            spike->SetPos({ 815 + i * 32, 385 });
        }

        Teleport* tpA = stage->CreateGimmik<Teleport>(1, std::wstring(L"Water"));
        tpA->SetPos(Vec2(757, 174));

        Teleport* tpB = stage->CreateGimmik<Teleport>(1, std::wstring(L"Water"));
        tpB->SetPos(Vec2(464, 320));

        tpA->SetGate(tpB);
        tpB->SetGate(tpA);

        GoalPoint* goal = stage->CreateGimmik<GoalPoint>(Vec2(258, 555));
        goal->SetPos({ 258, 555 });
        goal->SetActive(true);
        goal->GetComponent<Animator>()->SetFlipX(-1);
    }
    break;
    case 16:
    {
        for (int i = 0; i < 2; ++i)
        {
            Spring* spring = stage->CreateGimmik<Spring>();
            spring->SetPos({ 783 + i * 32, 665 });
        }

        for (int i = 0; i < 8; ++i)
        {
            Spike* spike = stage->CreateGimmik<Spike>(SpikeRotationType::Left);
            spike->SetPos({ 892, 177 + i * 32 });
        }

        GoalPoint* goal = stage->CreateGimmik<GoalPoint>(Vec2(120, 622));
        goal->SetPos({ 120, 622 });
        goal->SetActive(true);
        goal->GetComponent<Animator>()->SetFlipX(-1);
    }
    break;
    case 17:
    {
        for (int i = 0; i < 4; ++i)
        {
            Spike* spike = stage->CreateGimmik<Spike>(SpikeRotationType::Up);
            spike->SetPos({ 430 + i * 32, 680 });
        }

        Spring* spring1 = stage->CreateGimmik<Spring>();
        spring1->SetPos({ 400, 655 });
        Spring* spring2 = stage->CreateGimmik<Spring>();
        spring2->SetPos({ 400 + (32 * 5), 655});

        PowerUp* power = stage->CreateGimmik<PowerUp>();
        power->SetPos({ 479, 325 });

        Teleport* tpA = stage->CreateGimmik<Teleport>(1, std::wstring(L"Water"));
        tpA->SetPos(Vec2(479, 225));

        Teleport* tpB = stage->CreateGimmik<Teleport>(1, std::wstring(L"Water"));
        tpB->SetPos(Vec2(479, 600));

        tpA->SetGate(tpB);
        tpB->SetGate(tpA);

        Coin* coin1 = stage->CreateGimmik<Coin>();
        coin1->SetPos(Vec2(113, 625));

        Coin* coin2 = stage->CreateGimmik<Coin>();
        coin2->SetPos(Vec2(850, 625));
    }
    break;
    case 18:
    {
        for (int i = 0; i < 5; ++i)
        {
            Spike* spike = stage->CreateGimmik<Spike>(SpikeRotationType::Up);
            spike->SetPos({ 625 + i * 32 , 388 });
        }

        for (int i = 0; i < 30; ++i)
        {
            Spike* spike = stage->CreateGimmik<Spike>(SpikeRotationType::Up);
            spike->SetPos({ 80 + i * 32 , 700 });
        }

        PowerUp* power = stage->CreateGimmik<PowerUp>();
        power->SetPos({ 485, 400 });

        Teleport* tpA = stage->CreateGimmik<Teleport>(1, std::wstring(L"Water"));
        tpA->SetPos(Vec2(577, 526));

        Teleport* tpB = stage->CreateGimmik<Teleport>(1, std::wstring(L"Water"));
        tpB->SetPos(Vec2(100, 188));

        tpA->SetGate(tpB);
        tpB->SetGate(tpA);

        Spring* spring1 = stage->CreateGimmik<Spring>();
        spring1->SetPos({ 783, 370 });

        Coin* coin1 = stage->CreateGimmik<Coin>();
        coin1->SetPos(Vec2(542, 367));

        Coin* coin2 = stage->CreateGimmik<Coin>();
        coin2->SetPos(Vec2(594, 197));
    }
    break;
    case 19:
    {
        Teleport* tpA = stage->CreateGimmik<Teleport>(1, std::wstring(L"Water"));
        tpA->SetPos(Vec2(429, 407));

        Teleport* tpB = stage->CreateGimmik<Teleport>(1, std::wstring(L"Water"));
        tpB->SetPos(Vec2(694, 633));

        tpA->SetGate(tpB);
        tpB->SetGate(tpA);

        Teleport* tpC = stage->CreateGimmik<Teleport>(2, std::wstring(L"Milk"));
        tpC->SetPos(Vec2(275, 155));

        Teleport* tpD = stage->CreateGimmik<Teleport>(2, std::wstring(L"Milk"));
        tpD->SetPos(Vec2(533, 331));

        tpC->SetGate(tpD);
        tpD->SetGate(tpC);

        Coin* coin1 = stage->CreateGimmik<Coin>();
        coin1->SetPos(Vec2(320, 113));

        Coin* coin2 = stage->CreateGimmik<Coin>();
        coin2->SetPos(Vec2(632, 648));
    }
    break;
    case 20:
    {
        for (int i = 0; i < 5; ++i)
        {
            Spike* spike = stage->CreateGimmik<Spike>(SpikeRotationType::Up);
            spike->SetPos({ 367 + i * 32, 645 });
        }

        Teleport* tpA = stage->CreateGimmik<Teleport>(1, std::wstring(L"Water"));
        tpA->SetPos(Vec2(209, 609));

        Teleport* tpB = stage->CreateGimmik<Teleport>(1, std::wstring(L"Water"));
        tpB->SetPos(Vec2(816, 113));

        tpA->SetGate(tpB);
        tpB->SetGate(tpA);

        Coin* coin1 = stage->CreateGimmik<Coin>();
        coin1->SetPos(Vec2(772, 113));

        Coin* coin2 = stage->CreateGimmik<Coin>();
        coin2->SetPos(Vec2(555, 388));

        Coin* coin3 = stage->CreateGimmik<Coin>();
        coin3->SetPos(Vec2(716, 388));

        Coin* coin4 = stage->CreateGimmik<Coin>();
        coin4->SetPos(Vec2(430, 525));
    }
    break;
    default:
        break;
    }
}
