#ifndef GAMESTATE_HPP
#define GAMESTATE_HPP

#include <filesystem>
#include <iostream>
#include <fstream>
#include <sstream>
#include <array>
#include <set>
#include <vector>
#include <algorithm>
using namespace std;

#include "ShopItem.hpp"
#include "Shop.hpp"
#include "Character.hpp"
#include "Mob.hpp"
#include "Ally.hpp"
#include "Stats.hpp"
#include "UIHelper.hpp"
#include "GlobalCounter.hpp"

// #include "factory/EffectFactory.hpp"
// #include "factory/SkillFactory.hpp"

extern string dataPath;

class GameState{
    private:
        static Character* player;
        static Equipment equipment;
        static map<string, ConsumableItem*> consumableItem;
        static map<string, EquipmentItem*> equipmentItem;
        static pair<int, int> inventorySlot;
        static vector<ConsumableInventorySlot> consumableInventory;
        static vector<EquipmentItem*> equipmentInventory;
        static map<string, Mob*> mobs;
        static map<string, Ally*> allies;
        static vector<ShopItem> shopPool;
        static map<string, Effect*> effects;
        static map<int, Skill*> skills;
        static vector<string> errorBuffer;
        static GlobalCounter globalCounter;
        static Shop shop;
    public:
        // NEW GAME METHODS
        static void createNewGame(string name, string type, string path, string mode);
        static Character* readCharacterFile(string path);
        static void createNewCharacter(string name, string type, string path, Character* p);

        // SAVE METHODS
        static void saveGame(string path);
        static void saveCharacter(Character* car, string path);
        static void saveEquipment(Equipment eq, string path);
        static void saveConsumableInventory(vector<ConsumableInventorySlot> ci,string path);
        static void saveEquipmentInventory(vector<EquipmentItem*> ei, string path);

        // LOAD METHODS
        static void loadGame(string folderPath);
        static void loadCharacter(string path);
        
        static void loadEffect(string path);
        static void loadSkill(string path);
        static void loadConsumableItem(string path);
        static void loadEquipmentItem(string path);

        static void loadInventorySlot(string path);
        static void loadConsumableInventory(string path);
        static void loadEquipmentInventory(string path);
        static void loadEquipment(string path);
        static void loadGameStateInventoryToCharacter(Character* car);
        static void loadInventoryToCharacter(Character* car, EquipmentInventory* ei, ConsumableInventory* ci, Equipment equipment);

        static void loadMobs(string path);
        static void loadMobLoot(string path);
        static void loadAllies(string path);
        static void loadShop(string path);

        static bool loadCheck();

        // GETTER METHODS
        static Character* getPlayer();
        static Equipment& getEquipment();
        static map<string, ConsumableItem*>& getConsumableItems();
        static map<string, EquipmentItem*>& getEquipmentItems();
        static pair<int, int>& getInventorySlot();
        static vector<ConsumableInventorySlot>& getConsumableInventory();
        static vector<EquipmentItem*>& getEquipmentInventory();
        static map<string, Mob*>& getMobs();
        static map<string, Ally*>& getAllies();
        static vector<ShopItem>& getShopPool();
        static map<string, Effect*>& getEffects();
        static map<int, Skill*>& getSkills();
        static vector<string>& getErrorBuffer();
        static GlobalCounter& getGlobalCounter();
        static Shop& getShop();

        // SETTER METHODS
        static void setPlayer(Character* c);
        static void setEquipment(Equipment eq);
        static void setConsumableInventory(vector<ConsumableInventorySlot> cis);
        static void setEquipmentInventory(vector<EquipmentItem*> eis);

        // HELPER METHODS
        static void clearErrorBuffer();
        static void printErrorBuffer();
        static void copyFile(const string& sourcePath, const string& destPath);
        static string underScoreToSpace(string s);
        static bool parseBool(const string& str);
        template<typename T> static vector<T> flattenMatrix(const vector<vector<T>>& matrix);
        template<typename T> static vector<std::vector<T>> reshapeToMatrix(const vector<T>& flat, int maxRows, int maxCols);
};

#include "GameState.tpp"
#endif