#ifndef EQUIPMENTINVENTORY_HPP
#define EQUIPMENTINVENTORY_HPP

#include <string>
#include <array>
#include "EquipmentItem.hpp"
using namespace std;

#define sizeOfAsciiDisplayForEachItem 8


class EquipmentInventory {
    private:
        vector<vector<EquipmentItem*>> weaponInventory;
        vector<vector<EquipmentItem*>> headArmorInventory;
        vector<vector<EquipmentItem*>> bodyArmorInventory;
        vector<vector<EquipmentItem*>> legArmorInventory;
        vector<vector<EquipmentItem*>> pendantInventory;
    
        int rows;
        int cols;
    
    public:
        EquipmentInventory(int rows = 4, int cols = 8);

        // Methods
        bool addItem(EquipmentItem* item);
        bool removeItem(EquipmentItem* item);
        
        int countItemInInventory(const vector<vector<EquipmentItem*>>& itemType) const;
        int countMaxItemsInOneRow(const vector<vector<EquipmentItem*>>& itemType) const;
        bool isItemInColumn(const vector<vector<EquipmentItem*>>& itemType, int col) const;
        bool isItemInSlot(const vector<vector<EquipmentItem*>>& itemType, int r, int c) const;
    
        void displayInventory(const vector<vector<EquipmentItem*>>& itemType) const;
        void displayWeaponInventory() const;
        void displayHeadArmorInventory() const;
        void displayBodyArmorInventory() const;
        void displayLegArmorInventory() const;
        void displayPendantInventory() const;

        vector<EquipmentItem*> flattenEquipmentInventory() const;

        // Getters
        int getRowSize() const;
        int getColSize() const;

        EquipmentItem* getWeapon(string itemID) const;
        EquipmentItem* getHeadArmor(string itemID) const;
        EquipmentItem* getBodyArmor(string itemID) const;
        EquipmentItem* getLegArmor(string itemID) const;
        EquipmentItem* getPendant(string itemID) const;
         // Weapon slots
        vector<vector<EquipmentItem*>>& getWeaponInventory();
        const vector<vector<EquipmentItem*>>& getWeaponInventory() const;

        // Head‐armor slots
        vector<vector<EquipmentItem*>>& getHeadArmorInventory();
        const vector<vector<EquipmentItem*>>& getHeadArmorInventory() const;

        // Body‐armor slots
        vector<vector<EquipmentItem*>>& getBodyArmorInventory();
        const vector<vector<EquipmentItem*>>& getBodyArmorInventory() const;

        // Leg‐armor slots
        vector<vector<EquipmentItem*>>& getLegArmorInventory();
        const vector<vector<EquipmentItem*>>& getLegArmorInventory() const;

        // Pendant slots
        vector<vector<EquipmentItem*>>& getPendantInventory();
        const vector<vector<EquipmentItem*>>& getPendantInventory() const;
    };


#endif