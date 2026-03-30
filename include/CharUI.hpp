#ifndef CHARUI_HPP
#define CHARUI_HPP

#include <string>
#include <iostream>
#include <iomanip>
#include "Unit.hpp"
#include "Character.hpp"
#include "UIHelper.hpp"
#include "Mob.hpp"
#include "Ally.hpp"

using namespace std;


class CharUI {
private:
    // ANSI color codes
    static const std::string RESET;
    static const std::string BOLD;
    static const std::string RED;
    static const std::string GREEN;
    static const std::string YELLOW;
    static const std::string BLUE;
    static const std::string MAGENTA;
    static const std::string CYAN;
    static const std::string ITALIC;
    
    static const int WIDTH = 150;
    static const int INNER = WIDTH - 4;
    static const int BAR_WIDTH = 80;
    

public:
    // Display methods
    static void displayCharacterInfoMain(const Character& character);
    static void displayUnitInfo(const Unit& unit);
    static void displayCharacterInfo(const Character& character);
    static void displayAllyInfo(const Ally& ally);
    static void displayMobInfo(Mob& mob);
    static void displayBattle(const Character& character, const vector<Mob*>& mobs);
};

#endif