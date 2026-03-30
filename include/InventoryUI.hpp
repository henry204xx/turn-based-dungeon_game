#ifndef INVENTORYUI_HPP
#define INVENTORYUI_HPP

#include <string>
#include <cstdlib>
#include <iostream>
#include <limits>
using namespace std;

class Character;

class InventoryUI{
    public:
        void displayWelcomingHeader();
        void help();
        void displayItemInfo(const string& itemID);
        void mainMenu(Character* character);
};

#endif