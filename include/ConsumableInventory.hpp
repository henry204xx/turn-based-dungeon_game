#ifndef CONSUMABLEINVENTORY_HPP
#define CONSUMABLEINVENTORY_HPP

#include <string>
#include <vector>
#include "ConsumableItem.hpp"
using namespace std;

class ConsumableInventorySlot{
    private:
        ConsumableItem* item;
        int amount; // max 64

    public:
        // Constructor
        ConsumableInventorySlot();
        ConsumableInventorySlot(ConsumableItem* item, int amount);

        // Getter
        ConsumableItem* getConsumableItem() const;
        int getItemAmount() const;

        // Setter
        void setConsumableItem(ConsumableItem* item);
        void setItemAmount(int newAmount);
};

class ConsumableInventory {
    private:
        vector<vector<ConsumableInventorySlot>> backpack;
        int rows, cols;
    
    public:
        // Constructor with dynamic size
        ConsumableInventory(int rows, int cols);

        // Getters
        int getRowSize() const;
        int getColSize() const;
        const vector<vector<ConsumableInventorySlot>>& getBackpack() const;

        // Setter
        void setBackpack(vector<vector<ConsumableInventorySlot>> bp);
    
        // Methods
        bool addItem(ConsumableItem* item, int quantity);        
        bool removeItem(ConsumableItem* item, int quantity);
        int countItemInInventory() const;
        int countMaxItemsInOneRow() const;
        bool isItemInColumn(int col) const;
        bool isItemInSlot(const int r, const int c) const;
        void displayConsumableInventory() const;      
};


#endif