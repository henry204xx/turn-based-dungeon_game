#ifndef DUNGEON_UI_HPP
#define DUNGEON_UI_HPP

#include <string>
#include "Dungeon.hpp"
#include "BattleUI.hpp"
#include "UIHelper.hpp"
#include "Character.hpp"
using namespace std;

class DungeonUI {
public:
    static void displayWelcomeMessage() ;
    static void displayDungeonOptions() ;
    static bool displayDungeonDetail(Character* c, Dungeon d, int choice);

    static void displaySDungeonHeader(Dungeon d);
    static void displayADungeonHeader(Dungeon d);
    static void displayBDungeonHeader(Dungeon d);
    static void displayCDungeonHeader(Dungeon d);
    static void displayDDungeonHeader(Dungeon d);
    static void displayEDungeonHeader(Dungeon d);
    static void displaySpecialDungeonHeader(Dungeon d);

    static int mainMenu();

    static void displaySuccess();
    static void displayFailure();
};


    
#endif 
