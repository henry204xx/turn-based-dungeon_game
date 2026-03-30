#include "../../include/InventoryUI.hpp"
#include "../../include/UIHelper.hpp"
#include "../../include/GameState.hpp"
#include "../../include/EquipmentInventory.hpp"
#include "../../include/ConsumableInventory.hpp"
#include "../../include/EquipmentItem.hpp"
#include "../../include/Equipment.hpp"
#include "../../include/Character.hpp"
#include <string>
#include <algorithm>
#include <cstdlib>
#include <iostream>
using namespace std;

void InventoryUI::displayWelcomingHeader(){
    cout << "+" << string(148, '-') << "+" << endl;
    string s1 = UIHelper::centerString("██ ███    ██ ██    ██ ███████ ███    ██ ████████  ██████  ██████  ██    ██", 148);
    string s2 = UIHelper::centerString("██ ████   ██ ██    ██ ██      ████   ██    ██    ██    ██ ██   ██  ██  ██ ", 148);
    string s3 = UIHelper::centerString("██ ██ ██  ██ ██    ██ █████   ██ ██  ██    ██    ██    ██ ██████    ████  ", 148);
    string s4 = UIHelper::centerString("██ ██  ██ ██  ██  ██  ██      ██  ██ ██    ██    ██    ██ ██   ██    ██   ", 148);
    string s5 = UIHelper::centerString("██ ██   ████   ████   ███████ ██   ████    ██     ██████  ██   ██    ██   ", 148);
    string s6 = UIHelper::centerString("Welcome to Inventory Page. Type HELP for to get list of commands", 148);
    cout << '|' << s1 << '|' << endl;
    cout << '|' << s2 << '|' << endl;
    cout << '|' << s3 << '|' << endl;
    cout << '|' << s4 << '|' << endl;
    cout << '|' << s5 << '|' << endl;
    cout << "|" << string(148, ' ') << "|" << endl;
    cout << '|' << s6 << '|' << endl;
    cout << "+" << string(148, '-') << "+" << endl;
}

void InventoryUI::help(){
    cout << "| [LIST OF COMMANDS]" << string(129, ' ') << '|' << endl;
    cout << "| all eq inv - display all equipment inventory" << string(103, ' ') << '|' << endl;
    cout << "| weapon inv - display weapon inventory" << string(110, ' ') << '|' << endl;
    cout << "| head armor inv - display armor inventory" << string(109, ' ') << '|'<< endl;
    cout << "| body armor inv - display body armor inventory" << string(102, ' ') << '|' << endl;
    cout << "| leg armor inv - display leg armor inventory" << string(104, ' ') << '|' << endl;
    cout << "| pendant inv - display pendant inventory" << string(108, ' ') << '|' << endl;
    cout << "| consumable inv - display consumable item" << string(107, ' ') << '|' << endl;
    cout << "| info <itemID> - display item info" << string(114, ' ') << '|' << endl;
    cout << "| equip <itemtype> <itemID> - equip item" << string(109, ' ') << '|' << endl;
    cout << "| unequip <itemType> - unequip item" << string(114, ' ') << '|' << endl;
    cout << "| equipped item - display equipped item" << string(110, ' ') << '|' << endl;
    cout << "| help - display this help menu" << string(118, ' ') << '|' << endl;
    cout << "| exit - exit inventory page" << string(121, ' ') << '|' << endl;
}

void InventoryUI::displayItemInfo(const string& itemID){
    // bool found = false;
    EquipmentItem* inventoryItem = GameState::getEquipmentItems()[itemID];
    ConsumableItem* consumableItem = GameState::getConsumableItems()[itemID];
    if(inventoryItem != nullptr){
        cout << "| ";
        inventoryItem->displayInfo();
        cout << "+" << string(148, '-') << "+" << endl;
    }
    else if(consumableItem != nullptr){
        cout << "| ";
        consumableItem->displayInfo();
        cout << "+" << string(148, '-') << "+" << endl;
    }
    else{
        cout << "| Item with ID " << itemID << " not found." << string(100, ' ') << '|' << endl;
    }
}

void InventoryUI::mainMenu(Character* character){
    string input; 
    string arg;
    // Character* character = GameState::getPlayer();

    EquipmentInventory* equipmentInventory = character->getEquipmentInventory();
    ConsumableInventory* consumableInventory = character->getConsumableInventory();

    Equipment& gear = character->getEquipment();

    while(true){
        try{   
            UIHelper::clear();         
            displayWelcomingHeader();
            cout << "| > " << string(145, ' ') << '|' << endl;
            cout << '+' << string(148, '-') << '+' << endl;
            cout << "\033[2A" << "\033[4C";
            getline(cin, input);
            // input = UIHelper::toLowerCase(input);

            if(input == "all eq inv"){
                UIHelper::clear();         
                displayWelcomingHeader();
                cout << "| WEAPON";
                equipmentInventory->displayWeaponInventory();
                cout << "| HEAD ARMOR";
                equipmentInventory->displayHeadArmorInventory();
                cout << "| BODY ARMOR";
                equipmentInventory->displayBodyArmorInventory();
                cout << "| LEG ARMOR";
                equipmentInventory->displayLegArmorInventory();
                cout << "| PENDANT";
                equipmentInventory->displayPendantInventory();
                cout << '+' << string(148, '-') << '+' << endl;
                cout << '|' << string(148, ' ') << '|' << endl;
                cout << '|' << UIHelper::centerString("Press ENTER to continue.", 148) << '|' << endl;
                cout << '|' << string(148, ' ') << '|' << endl;
                cout << '+' << string(148, '-') << '+' << endl;
                char ch;
                do {
                    ch = UIHelper::getInput();
                } while (ch != '\n');
            }
            else if(input == "weapon inv"){
                UIHelper::clear();         
                displayWelcomingHeader();
                equipmentInventory->displayWeaponInventory();
                cout << '+' << string(148, '-') << '+' << endl;
                cout << '|' << string(148, ' ') << '|' << endl;
                cout << '|' << UIHelper::centerString("Press ENTER to continue.", 148) << '|' << endl;
                cout << '|' << string(148, ' ') << '|' << endl;
                cout << '+' << string(148, '-') << '+' << endl;
                char ch;
                do {
                    ch = UIHelper::getInput();
                } while (ch != '\n');
            }
            else if(input == "head armor inv"){
                UIHelper::clear();         
                displayWelcomingHeader();
                equipmentInventory->displayHeadArmorInventory();
                cout << '+' << string(148, '-') << '+' << endl;
                cout << '|' << string(148, ' ') << '|' << endl;
                cout << '|' << UIHelper::centerString("Press ENTER to continue.", 148) << '|' << endl;
                cout << '|' << string(148, ' ') << '|' << endl;
                cout << '+' << string(148, '-') << '+' << endl;
                char ch;
                do {
                    ch = UIHelper::getInput();
                } while (ch != '\n');
            }
            else if(input == "body armor inv"){
                UIHelper::clear();         
                displayWelcomingHeader();
                equipmentInventory->displayBodyArmorInventory();
                cout << '+' << string(148, '-') << '+' << endl;
                cout << '|' << string(148, ' ') << '|' << endl;
                cout << '|' << UIHelper::centerString("Press ENTER to continue.", 148) << '|' << endl;
                cout << '|' << string(148, ' ') << '|' << endl;
                cout << '+' << string(148, '-') << '+' << endl;
                char ch;
                do {
                    ch = UIHelper::getInput();
                } while (ch != '\n');
            }
            else if(input == "leg armor inv"){
                UIHelper::clear();         
                displayWelcomingHeader();
                equipmentInventory->displayLegArmorInventory();
                cout << '+' << string(148, '-') << '+' << endl;
                cout << '|' << string(148, ' ') << '|' << endl;
                cout << '|' << UIHelper::centerString("Press ENTER to continue.", 148) << '|' << endl;
                cout << '|' << string(148, ' ') << '|' << endl;
                cout << '+' << string(148, '-') << '+' << endl;
                char ch;
                do {
                    ch = UIHelper::getInput();
                } while (ch != '\n');
            }
            else if(input == "pendant inv"){
                UIHelper::clear();         
                displayWelcomingHeader();
                equipmentInventory->displayPendantInventory();
                cout << '+' << string(148, '-') << '+' << endl;
                cout << '|' << string(148, ' ') << '|' << endl;
                cout << '|' << UIHelper::centerString("Press ENTER to continue.", 148) << '|' << endl;
                cout << '|' << string(148, ' ') << '|' << endl;
                cout << '+' << string(148, '-') << '+' << endl;
                char ch;
                do {
                    ch = UIHelper::getInput();
                } while (ch != '\n');
            }
            else if(input == "consumable inv"){
                UIHelper::clear();         
                displayWelcomingHeader();
                consumableInventory->displayConsumableInventory();
                cout << '+' << string(148, '-') << '+' << endl;
                cout << '|' << string(148, ' ') << '|' << endl;
                cout << '|' << UIHelper::centerString("Press ENTER to continue.", 148) << '|' << endl;
                cout << '|' << string(148, ' ') << '|' << endl;
                cout << '+' << string(148, '-') << '+' << endl;
                char ch;
                do {
                    ch = UIHelper::getInput();
                } while (ch != '\n');
            }
            else if(input.substr(0, 5) == "info "){
                UIHelper::clear();         
                displayWelcomingHeader();
                string itemID = input.substr(5);
                displayItemInfo(itemID);
                cout << '+' << string(148, '-') << '+' << endl;
                cout << '|' << string(148, ' ') << '|' << endl;
                cout << '|' << UIHelper::centerString("Press ENTER to continue.", 148) << '|' << endl;
                cout << '|' << string(148, ' ') << '|' << endl;
                cout << '+' << string(148, '-') << '+' << endl;
                char ch;
                do {
                    ch = UIHelper::getInput();
                } while (ch != '\n');
            }
            else if(input.substr(0, 6) == "equip "){
                UIHelper::clear();         
                displayWelcomingHeader();
                istringstream iss(input.substr(6));
                string itemType, itemID;
                iss >> itemType >> itemID;
                if(itemType == "Weapon"){
                    gear.setWeapon(equipmentInventory->getWeapon(itemID));
                    cout << "Weapon equipped: " << itemID << endl;
                }
                else if(itemType == "Head"){ // Head
                    gear.setHeadArmor(equipmentInventory->getHeadArmor(itemID));
                    cout << "Head armor equipped: " << itemID << endl;
                }
                else if(itemType == "Armor"){ // Body
                    gear.setBodyArmor(equipmentInventory->getBodyArmor(itemID));
                    cout << "Body armor equipped: " << itemID << endl;
                }
                else if(itemType == "Leg"){ // Leg
                    gear.setLegArmor(equipmentInventory->getLegArmor(itemID));
                    cout << "Leg armor equipped: " << itemID << endl;
                }
                else if(itemType == "Pendant"){
                    gear.setPendant(equipmentInventory->getPendant(itemID));
                    cout << "Pendant equipped: " << itemID << endl;
                }
                else{
                    throw "Invalid";
                }
                cout << '+' << string(148, '-') << '+' << endl;
                cout << '|' << string(148, ' ') << '|' << endl;
                cout << '|' << UIHelper::centerString("Press ENTER to continue.", 148) << '|' << endl;
                cout << '|' << string(148, ' ') << '|' << endl;
                cout << '+' << string(148, '-') << '+' << endl;
                char ch;
                do {
                    ch = UIHelper::getInput();
                } while (ch != '\n');
            }
            else if(input.substr(0, 8) == "unequip "){
                UIHelper::clear();         
                displayWelcomingHeader();
                string itemID = input.substr(8);
                if(itemID == "weapon"){
                    character->getEquipment().takeWeaponOff();
                }
                else if(itemID == "head armor"){
                    character->getEquipment().takeHeadArmorOff();
                }
                else if(itemID == "body armor"){
                    character->getEquipment().takeBodyArmorOff();
                }
                else if(itemID == "leg armor"){
                    character->getEquipment().takeLegArmorOff();
                }
                else if(itemID == "pendant"){
                    character->getEquipment().takePendantOff();
                }
                else{
                    throw "Invalid";
                }
                cout << '+' << string(148, '-') << '+' << endl;
                cout << '|' << string(148, ' ') << '|' << endl;
                cout << '|' << UIHelper::centerString("Press ENTER to continue.", 148) << '|' << endl;
                cout << '|' << string(148, ' ') << '|' << endl;
                cout << '+' << string(148, '-') << '+' << endl;
                char ch;
                do {
                    ch = UIHelper::getInput();
                } while (ch != '\n');
            }
            else if(input == "equipped item"){
                UIHelper::clear();         
                displayWelcomingHeader();
                character->getEquipment().displayEquippedItems();
                cout << '+' << string(148, '-') << '+' << endl;
                cout << '|' << string(148, ' ') << '|' << endl;
                cout << '|' << UIHelper::centerString("Press ENTER to continue.", 148) << '|' << endl;
                cout << '|' << string(148, ' ') << '|' << endl;
                cout << '+' << string(148, '-') << '+' << endl;
                char ch;
                do {
                    ch = UIHelper::getInput();
                } while (ch != '\n');
            }
            else if(input == "help"){
                UIHelper::clear();         
                displayWelcomingHeader();
                help();
                cout << '+' << string(148, '-') << '+' << endl;
                cout << '|' << string(148, ' ') << '|' << endl;
                cout << '|' << UIHelper::centerString("Press ENTER to continue.", 148) << '|' << endl;
                cout << '|' << string(148, ' ') << '|' << endl;
                cout << '+' << string(148, '-') << '+' << endl;
                char ch;
                do {
                    ch = UIHelper::getInput();
                } while (ch != '\n');
            }
            else if(input == "exit"){
                break;
            }
            else{
                throw "Invalid";
            }
            cout << "+" << string(148, '-') << "+" << endl;
        } catch(...){
            cout << "| Invalid input. Type HELP for to get list of commands." << endl;
            cout << "+" << string(148, '-') << "+" << endl;
            continue;
        }
    }
}