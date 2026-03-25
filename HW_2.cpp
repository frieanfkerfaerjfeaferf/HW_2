// HW_2.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

#include <iostream>
#include <string>
#include <vector>

using namespace std;

// [전방 선언] Player 클래스에서 Monster를 참조하기 위해 미리 알림
class Monster;

// =====================================================
// 1. Player (부모 추상 클래스)
// =====================================================
class Player {
public:
    Player(string nickname) : nickname(nickname), level(1), HP(100), MP(50), power(10), defence(5) {}

    // 가상 소멸자: 자식 객체 삭제 시 메모리 누수 방지
    virtual ~Player() {
        cout << ">> [System] Player object destroyed." << endl;
    }

    // 순수 가상 함수: 자식 클래스에서 반드시 구현해야 함 (다형성)
    virtual void attack() = 0;
    virtual void attack(Monster* monster) = 0;

    // 공통 기능: 상태 출력
    void printPlayerStatus() {
        cout << "\n------------------------------------" << endl;
        cout << "* Current Status" << endl;
        cout << "Nickname : " << nickname << endl;
        cout << "Job      : " << job_name << endl;
        cout << "Level    : " << level << endl;
        cout << "HP/MP    : " << HP << " / " << MP << endl;
        cout << "ATK/DEF  : " << power << " / " << defence << endl;
        cout << "------------------------------------" << endl;
    }

    // Getter & Setter
    int getHP() { return HP; }
    void setHP(int hp) { HP = (hp < 0) ? 0 : hp; }
    int getPower() { return power; }
    int getDefence() { return defence; }
    string getNickname() { return nickname; }

protected:
    string job_name;
    string nickname;
    int level;
    int HP, MP, power, defence;
};

// =====================================================
// 2. Monster 클래스 (도전 기능)
// =====================================================
class Monster {
public:
    Monster(string name) : name(name), HP(50), power(25), defence(8) {
        cout << ">> A wild [" << name << "] appeared!" << endl;
    }

    void attack(Player* player) {
        int damage = power - player->getDefence();
        if (damage <= 0) damage = 1;

        player->setHP(player->getHP() - damage);
        cout << "* [" << name << "] attacks " << player->getNickname() << " for " << damage << " damage!" << endl;

        if (player->getHP() > 0)
            cout << ">> " << player->getNickname() << "'s remaining HP: " << player->getHP() << endl;
        else
            cout << ">> " << player->getNickname() << " has fainted..." << endl;
    }

    int getHP() { return HP; }
    void setHP(int hp) { HP = (hp < 0) ? 0 : hp; }
    int getDefence() { return defence; }
    string getName() { return name; }

protected:
    string name;
    int HP, power, defence;
};

// =====================================================
// 3. 자식 직업 클래스들 (Warrior, Magician, Thief, Archer)
// =====================================================

// [Warrior - 전사]
class Warrior : public Player {
public:
    Warrior(string nickname) : Player(nickname) {
        job_name = "Warrior";
        HP = 150; power = 20; defence = 15;
        cout << ">> Class changed to [Warrior]!" << endl;
    }
    void attack() override { cout << "* Swings a massive Greatsword!" << endl; }
    void attack(Monster* monster) override {
        int dmg = power - monster->getDefence();
        if (dmg <= 0) dmg = 1;
        monster->setHP(monster->getHP() - dmg);
        cout << "* Warrior attacks [" << monster->getName() << "] for " << dmg << " damage!" << endl;
    }
};

// [Magician - 마법사]
class Magician : public Player {
public:
    Magician(string nickname) : Player(nickname) {
        job_name = "Magician";
        HP = 80; MP = 150; power = 25; defence = 5;
        cout << ">> Class changed to [Magician]!" << endl;
    }
    void attack() override { cout << "* Casts a powerful Fireball!" << endl; }
    void attack(Monster* monster) override {
        int dmg = power - monster->getDefence();
        if (dmg <= 0) dmg = 1;
        monster->setHP(monster->getHP() - dmg);
        cout << "* Magician blasts [" << monster->getName() << "] for " << dmg << " damage!" << endl;
    }
};

// [Thief - 도적]
class Thief : public Player {
public:
    Thief(string nickname) : Player(nickname) {
        job_name = "Thief";
        HP = 100; power = 15; defence = 8;
        cout << ">> Class changed to [Thief]!" << endl;
    }
    void attack() override { cout << "* Stabs quickly with Daggers!" << endl; }
    void attack(Monster* monster) override {
        int dmg = (power - monster->getDefence()) / 2; // 도적은 약하게 여러번
        if (dmg <= 0) dmg = 1;
        for (int i = 0; i < 3; i++) {
            monster->setHP(monster->getHP() - dmg);
            cout << "* Quick strike! [" << monster->getName() << "] took " << dmg << " damage!" << endl;
        }
    }
};

// [Archer - 궁수]
class Archer : public Player {
public:
    Archer(string nickname) : Player(nickname) {
        job_name = "Archer";
        HP = 110; power = 18; defence = 10;
        cout << ">> Class changed to [Archer]!" << endl;
    }
    void attack() override { cout << "* Fires a piercing Arrow!" << endl; }
    void attack(Monster* monster) override {
        int dmg = power - monster->getDefence();
        if (dmg <= 0) dmg = 1;
        monster->setHP(monster->getHP() - dmg);
        cout << "* Archer's arrow hit [" << monster->getName() << "] for " << dmg << " damage!" << endl;
    }
};

// =====================================================
// 4. 메인 로직
// =====================================================
int main() {
    string nickname;
    int choice;
    Player* player = nullptr;

    cout << "* Enter your nickname: ";
    cin >> nickname;

    cout << "\n--- Job Change System ---" << endl;
    cout << "1. Warrior  2. Magician  3. Thief  4. Archer" << endl;
    cout << "Select your job: ";
    cin >> choice;

    // 다형성을 이용한 객체 생성 (Upcasting)
    switch (choice) {
    case 1: player = new Warrior(nickname); break;
    case 2: player = new Magician(nickname); break;
    case 3: player = new Thief(nickname); break;
    case 4: player = new Archer(nickname); break;
    default:
        cout << "Invalid choice. Exiting..." << endl;
        return 0;
    }

    // 기본 공격 테스트 (다형성)
    player->attack();
    player->printPlayerStatus();

    // 전투 시뮬레이션 (도전 과제)
    cout << "\n[ Battle Start! ]" << endl;
    Monster* slime = new Monster("Green Slime");

    // 1턴 교전
    player->attack(slime);
    if (slime->getHP() > 0) {
        cout << ">> " << slime->getName() << " remaining HP: " << slime->getHP() << endl;
        slime->attack(player);
    }
    else {
        cout << ">> " << slime->getName() << " is defeated! Victory!" << endl;
    }

    // 메모리 해제 (중요!)
    delete player;
    delete slime;

    return 0;
}

// Run program: Ctrl + F5 or Debug > Start Without Debugging menu
// Debug program: F5 or Debug > Start Debugging menu

// Tips for Getting Started: 
//   1. Use the Solution Explorer window to add/manage files
//   2. Use the Team Explorer window to connect to source control
//   3. Use the Output window to see build output and other messages
//   4. Use the Error List window to view errors
//   5. Go to Project > Add New Item to create new code files, or Project > Add Existing Item to add existing code files to the project
//   6. In the future, to open this project again, go to File > Open > Project and select the .sln file
