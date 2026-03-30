#include "../include/GameState.hpp"
#include "../include/Shop.hpp"
#include "../include/SkillUI.hpp"
#include "../include/IntroUI.hpp"
#include "../include/MobUI.hpp"
#include "../include/DungeonUI.hpp"
#include "../include/CharUI.hpp"
#include "../include/InventoryUI.hpp"
#include "../include/BattleUI.hpp"
#include "../include/Shop.hpp"
 #include "../include/ShopUI.hpp"
 #include "../include/GachaUI.hpp"
#include <algorithm>
using namespace std::filesystem;

int main(){
    bool exit = false;
    bool loadValid = true;
    bool firstInput = true;

    while (!exit){
        string startOption = IntroUI::startGame(loadValid, firstInput);
        firstInput = false;
        GameState::clearErrorBuffer();
        if (startOption == "start"){ // START NEW GAME
            // CHOOSE SAVE DIRECTORY
            bool validDir = true;
            string path;
            while (true){
                path = IntroUI::newGameDirectory(validDir);
                if (path == "return") {
                    validDir = false;
                    loadValid = false;
                    break;
                } else {
                    string fullPath = dataPath + path;
                    if (exists(fullPath) && is_directory(fullPath)){
                        validDir = true;
                        break;
                    } else {
                        validDir = false;
                    }
                }
            }
            
            // CONTINUE LOADING GAME
            if (validDir){
                string name = IntroUI::enterCharacterName();
                string type = IntroUI::chooseCharacterType();
                bool validType = false;
                if (type == "Fighter"){
                    validType = true;
                    GameState::createNewGame(name, type, path, "fighter");
                } else if (type == "Mage"){
                    validType = true;
                    GameState::createNewGame(name, type, path, "mage");
                } else if (type == "Assassin"){
                    validType = true;
                    GameState::createNewGame(name, type, path, "assassin");
                } else if (type == "Necromancer"){
                    validType = true;
                    GameState::createNewGame(name, type, path, "necromancer");
                } else if (type == "Berserker"){
                    validType = true;
                    GameState::createNewGame(name, type, path, "berserker");
                } else {
                    cout << "Unrecognized type of character" << endl;
                }
                
                loadValid = GameState::loadCheck();
            }
        } else if (startOption == "continue") { // LOAD NEW SAVE
            // CHOOSE SAVE DIRECTORY
            bool validDir = true;
            string path;
            while (true){
                path = IntroUI::continueGame(validDir);
                if (path == "return") {
                    validDir = false;
                    loadValid = false;
                    break;
                } else {
                    string fullPath = dataPath + path;
                    if (exists(fullPath) && is_directory(fullPath)){
                        validDir = true;
                        break;
                    } else {
                        validDir = false;
                    }
                }
            }

            if (validDir){
                GameState::loadGame(path);
            }

            loadValid = GameState::loadCheck();
        } else {
            exit = true;
        }

        if (!exit && loadValid){
            // Character* mainCharacter = new Character(*GameState::getPlayer());

            Character* mainCharacter = nullptr;
            Character* originalCharacter = GameState::getPlayer();
            if (Assassin* original = dynamic_cast<Assassin*>(originalCharacter)) {
                mainCharacter = new Assassin(*original);
            } 
            else if (Berserker* original = dynamic_cast<Berserker*>(originalCharacter)) {
                mainCharacter = new Berserker(*original);
            } 
            else if (Mage* original = dynamic_cast<Mage*>(originalCharacter)) {
                mainCharacter = new Mage(*original);
            } 
            else if (Necromancer* original = dynamic_cast<Necromancer*>(originalCharacter)) {
                mainCharacter = new Necromancer(*original);
            } 
            else if (Fighter* original = dynamic_cast<Fighter*>(originalCharacter)) {
                mainCharacter = new Fighter(*original);
            } 
            else {
                cerr << "Unknown character type!" << endl;
                return 0;
            }
            
            if (mainCharacter != nullptr) {
                const auto& originalSkills = originalCharacter->getSkills();
                
                mainCharacter->setSkill(originalSkills);
            }

            GameState::loadGameStateInventoryToCharacter(mainCharacter);
            bool ret = false;
            while (!ret){
                string main = IntroUI::gameMainPage();
                map<int, string> intToCommand = {
                    {1, "battle"},
                    {2, "character information"},
                    {3, "skills"},
                    {4, "equipment"},
                    {5, "inventory"},
                    {6, "inventory"},
                    {7, "save"},
                    {8, "shop"},
                    {9, "gacha"},
                    {10, "mobs"},
                    {11, "cheats"}
                };
                
                // Normalize input
                if (all_of(main.begin(), main.end(), ::isdigit)) {
                    try {
                        int choice = stoi(main);
                        if (intToCommand.count(choice)) {
                            main = intToCommand[choice]; 
                        }
                    } catch (...) {
                        // Do nothing
                    }
                }
                
                // Now handle string command (no duplication)
                if (main == "battle") {
                    int dungeonChoice = DungeonUI::mainMenu();
                    if (dungeonChoice == 8){ // exit
                        continue;
                    } else {
                        Dungeon d = Dungeon::createDungeonFromChoice(dungeonChoice);
                        bool enter = DungeonUI::displayDungeonDetail(mainCharacter, d, dungeonChoice);
                        // CREATE BATTLE CHARACTER
                        Character* battleCharacter = nullptr;
                        if (Assassin* original = dynamic_cast<Assassin*>(mainCharacter)) {
                            battleCharacter = new Assassin(*original);
                        } 
                        else if (Berserker* original = dynamic_cast<Berserker*>(mainCharacter)) {
                            battleCharacter = new Berserker(*original);
                        } 
                        else if (Mage* original = dynamic_cast<Mage*>(mainCharacter)) {
                            battleCharacter = new Mage(*original);
                        } 
                        else if (Necromancer* original = dynamic_cast<Necromancer*>(mainCharacter)) {
                            battleCharacter = new Necromancer(*original);
                        } 
                        else if (Fighter* original = dynamic_cast<Fighter*>(mainCharacter)) {
                            battleCharacter = new Fighter(*original);
                        } 
                        else {
                            cerr << "Unknown character type!" << endl;
                            return 0;
                        }

                        if (battleCharacter != nullptr) {
                            const auto& originalSkills = mainCharacter->getSkills();
                            
                            battleCharacter->setSkill(originalSkills);
                        }

                        if (enter){
                            d.generateChambers(GameState::getMobs());\
                            bool res = d.startDungeon(battleCharacter);
                            if (res){
                                DungeonUI::displaySuccess();
                                mainCharacter = battleCharacter;
                                mainCharacter->setCurrentHealth(mainCharacter->getMaxHealth());
                                mainCharacter->setCurrentMana(mainCharacter->getMaxMana());
                                GameState::getShop().restock(GameState::getShopPool());
                            } else {
                                DungeonUI::displayFailure();
                            }
                        }
                    }
                } else if (main == "character information") {
                    CharUI::displayCharacterInfoMain(*mainCharacter);
                } else if (main == "skills") {
                    SkillUI skillUI;
                    skillUI.main(mainCharacter);
                } else if (main == "equipment") {
                    InventoryUI invUI;
                    invUI.mainMenu(mainCharacter);
                } else if (main == "inventory") {
                    InventoryUI invUI;
                    invUI.mainMenu(mainCharacter);
                } else if (main == "save") {
                    bool vd = true;
                    string path;
                    while (true){
                        path = IntroUI::saveGameDirectory(vd);
                        if (path == "return") {
                            vd = false;
                            loadValid = false;
                            break;
                        } else {
                            string fullPath = dataPath + path;
                            if (exists(fullPath) && is_directory(fullPath)){
                                GameState::setPlayer(mainCharacter);
                                GameState::setEquipment(mainCharacter->getEquipment());
                                GameState::setEquipmentInventory(mainCharacter->getEquipmentInventory()->flattenEquipmentInventory());
                                GameState::setConsumableInventory(GameState::flattenMatrix(mainCharacter->getConsumableInventory()->getBackpack()));
                                GameState::saveGame(path);
                                IntroUI::saveGameSuccessful();
                                break;
                            } else {
                                vd = false;
                            }
                        }
                    }
                } else if (main == "shop") {
                    ShopUI shopUI;
                    shopUI.main(mainCharacter);
                } else if (main == "gacha") {
                    GachaUI gachaUI;
                    gachaUI.main(mainCharacter);
                } else if (main == "mobs") {
                    MobUI mobUI;
                    mobUI.main();
                } else {
                    cout << "Exiting" << endl;
                    ret = true;
                }
            }
        }
    }
}