
#ifndef SHOP_HPP
#define SHOP_HPP

#include <string>
#include <vector>
using namespace std;

#include "ShopItem.hpp"
#include "EquipmentItem.hpp"
#include "ConsumableItem.hpp"
#include "Character.hpp"

// #define MAX_SHOP_ENTRY 10

class Shop{
    private:
        int MAX_SHOP_ENTRY;
        vector<ShopItem> headShop;
        vector<ShopItem> bodyShop;
        vector<ShopItem> legShop;
        vector<ShopItem> weaponShop;
        vector<ShopItem> pendantShop;
        vector<ShopItem> consumableShop;
    public:
        // Class methods
        Shop();
        Shop(const Shop& other);
        ~Shop();

        void restock(vector<ShopItem> pool);
        void buy(Character& character, string id, int amount);
        void sell(Character& character, string id, int amount);
        void restockCategorical(vector<ShopItem>& pool, string cat);
        void gacha(map<string, ConsumableItem*>& consumablePool, map<string, EquipmentItem*>& equipmentPool, Character& character);

        // helper
        map<char, int> getRarityList(vector<ShopItem>& pool);
        vector<ShopItem> getShopItem(vector<ShopItem>& pool, string cat);
        map<char, int> updatePercentage(map<char, int> rarity);
        void addItemToShop(vector<ShopItem> temp, map<char, int> rarity, char rarityCode, string cat);
        bool isEquipmentAmountExcessive(vector<vector<EquipmentItem*>> inventory, int row, int col, int amount);
        bool isConsumableAmountExcessive(vector<vector<ConsumableInventorySlot>> inventory, int row, int col, int amount, ConsumableItem* item);
        
        int countItemInEquipmentInventory(vector<vector<EquipmentItem*>> inventory, int row, int col, string id);
        int countItemInConsumableInventory(vector<vector<ConsumableInventorySlot>> inventory, int row, int col, string id);
        bool isItemInShop(ShopItem s, string cat);

        ConsumableItem* getRandomConsumable(map<string, ConsumableItem*>& consumablePool, char rarity);
        EquipmentItem* getRandomEquipment(map<string, EquipmentItem*>& equipmentPool, char rarity);
        bool tryAddGachaItem(map<string, ConsumableItem*>& consumablePool, map<string, EquipmentItem*>& equipmentPool, Character& character, char rarity, int randomNumber);

        // getter
        vector<ShopItem> getHeadShop();
        vector<ShopItem> getBodyShop();
        vector<ShopItem> getLegShop();
        vector<ShopItem> getWeaponShop();
        vector<ShopItem> getPendantShop();
        vector<ShopItem> getConsumableShop();
};

#endif