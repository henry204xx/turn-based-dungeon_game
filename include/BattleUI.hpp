#ifndef BATTLEUI_HPP
#define BATTLEUI_HPP

#include <string>
#include <sstream>  
#include <iomanip>  
#include <vector>
#include <algorithm>
#include <cstdlib>
using namespace std;

#include "Dungeon.hpp"
#include "Chamber.hpp"
#include "UIHelper.hpp"
#include "EffectObserver.hpp"
#include "DeathObserver.hpp"
#include "CharUI.hpp"
#include "Battle.hpp"

class BattleUI {
    public:
        // Static attributes
        static vector<Unit*> activeAlly;
        static vector<Unit*> activeEnemies;
        static queue<Unit*> que;
        static int chamberNo;
        static double chamberMultiplier;
        static bool isDoubleDungeon;

        static void alliesTurn(Character* c, Unit* u);
        static int playerTurn(Character* c);
        static bool companionTurn(Character* c,  Ally* a);
        static bool mobTurn(Character* c, Mob* m);

        static void displayUnits();
        static void displayUnitsSelectEnemy(int selectedIndex, bool selectingEnemy = true);
        static void displayUnitsSelectAlly(int selectedIndex, bool selectingAlly = true);
        static void displayUnitInfomation(Unit* u);
        static Potion* displayPotions(Character* c);
        static int displaySkills(Unit* u);
        static void processLevelUp(Character* c, Mob* m);

        static int allyOptions();
        static int characterOptions();
        static bool exitConfirmation();
        static bool selectSideTarget();
        static int selectEnemyTarget();
        static int selectAllyTarget();
        static bool potionConfirmation(string potionName);

        // Standard prints
        static void header(int i);
        static void showSlowMessageBox(const vector<string>& messages);
};

#endif