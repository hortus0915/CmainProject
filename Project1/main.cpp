#include <iostream>
#include <sstream>
#include <string>

using namespace std;

enum GameState
{
    INIT, //HP/MP선택
    INGAME, // 초기화 이후 기본
    HEALING, // 회복
    UPGRADE, // 강화
    ATTACK, // 공격
    SKILL, //필살기
    QUICK, //나가기
};


//[0]HP [1]MP [2]ATK [3]DEF
static int characterStats[4] = {0, 0, 10, 10};
static int potion[2] = {0,};
static int userSelect = 0;
static GameState gameState = INIT;
static bool isGameing = true;

void clearConsole()
{
    system("cls");
}

void InitGame()
{
    string stats;

    while (true)
    {
        cout << "HP 와 MP 를 입력해 주세요 : ";
        getline(cin, stats);
        istringstream iss(stats);

        iss >> characterStats[0] >> characterStats[1];

        if (characterStats[0] > 50 || characterStats[1] > 50) break;

        cout << "HP/MP 가 50을 넘어야 합니다." << '\n';
    }

    cout << "공격력과 방어력을 입력해 주세요 :";
    getline(cin, stats);
    istringstream iss(stats);

    iss >> characterStats[2] >> characterStats[3];
    potion[0] = 5;
    potion[1] = 5;
    cout << "* 포션이 지급되었습니다. (HP, MP 각 5개)" << '\n';
}

void SelcetState()
{
    switch (userSelect)
    {
    case 0:
        gameState = INIT;
        break;
    case 1:
    case 2:
        gameState = HEALING;
        break;
    case 3:
    case 4:
        gameState = UPGRADE;
        break;
    case 5:
        gameState = ATTACK;
        break;
    case 6:
        gameState = SKILL;
        break;
    case 7:
        gameState = QUICK;
        break;
    default:
        break;
    }
}

void PrintCurrnetStats()
{
    cout << "현재 HP : " << characterStats[0] << " || 현재 MP : " << characterStats[1] << '\n';
    cout << "HP 포션 남은 갯수 : " << potion[0] << " || MP 포션 남은 갯수 : " << potion[1] << '\n';
}

void HealingSystem(int checkValue)
{
    int statsIndex = checkValue - 1;
    if (potion[statsIndex] == 0)
    {
        cout << "* " << (statsIndex == 0 ? "HP 포션" : "MP 포션") << " 이 부족합니다." << '\n';
    }
    else
    {
        cout << "* " << (statsIndex == 0 ? "HP" : "MP") << "가 20 회복되었습니다. 포션이 한개 차감됩니다." << '\n';
        characterStats[statsIndex] += 20;
        --potion[statsIndex];
    }
    gameState = INGAME;
}

void UpgradeStat()
{
    int checkValue = userSelect - 3;
    cout << "* " << (checkValue == 0 ? "HP" : "MP") << "가 2배로 증가 되었습니다" << '\n';

    characterStats[checkValue] *= 2;

    gameState = INGAME;
}

void AttackSystem()
{
    if (characterStats[1] < 50)
    {
        cout << "스킬 사용이 불가합니다" << '\n';
    }
    else
    {
        cout << "* 스킬을 사용하여 MP 가 50 소모되었습니다." << '\n';
        characterStats[1] -= 50;
    }

    gameState = INGAME;
}

void SkillSystem()
{
    if (characterStats[1] * 0.5 < 10)
    {
        cout << "필살기 사용이 불가합니다. 최소 MP 10," << '\n';
    }
    else
    {
        cout << "* 필살기을 사용하여 MP 가 50% 소모되었습니다." << '\n';
        characterStats[1] *= 0.5;
    }

    gameState = INGAME;
}


void InGameStage()
{
    cout << "==============================" << '\n';
    cout << "<스탯 관리 시스템>" << '\n';
    PrintCurrnetStats();
    cout << "1. HP 회복" << '\n';
    cout << "2. MP 회복" << '\n';
    cout << "3. HP 강화" << '\n';
    cout << "4. MP 강화" << '\n';
    cout << "5. 공격 스킬 사용" << '\n';
    cout << "6. 필살기 사용" << '\n';
    cout << "7. 나가기\n" << '\n';
    cout << "번호를 선택해 주세요. : ";

    cin >> userSelect;
    SelcetState();
    clearConsole();
}


int main(int argc, char* argv[])
{
    while (isGameing)
    {
        switch (gameState)
        {
        case INIT:
            InitGame();
            gameState = INGAME;
            break;
        case INGAME:
            InGameStage();
            break;
        case HEALING:
            HealingSystem(userSelect);
            break;
        case UPGRADE:
            UpgradeStat();
            break;
        case ATTACK:
            AttackSystem();
            break;
        case SKILL:
            SkillSystem();
            break;
        case QUICK:
            cout << "게임을 종료합니다." << '\n';
            isGameing = false;
            break;
        default:
            break;
        }
    }
}
