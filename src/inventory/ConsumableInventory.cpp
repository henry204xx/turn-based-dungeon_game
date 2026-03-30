#include "../../include/ConsumableInventory.hpp"
#include <iomanip> 

// ==================== ConsumableInventorySlot ====================

ConsumableInventorySlot::ConsumableInventorySlot() 
    : item(nullptr), amount(0) {}

ConsumableInventorySlot::ConsumableInventorySlot(ConsumableItem* item, int amount) 
    : item(item), amount(amount) {}

ConsumableItem* ConsumableInventorySlot::getConsumableItem() const {
    return item;
}

int ConsumableInventorySlot::getItemAmount() const {
    return amount;
}

void ConsumableInventorySlot::setConsumableItem(ConsumableItem* newItem) {
    item = newItem;
}

void ConsumableInventorySlot::setItemAmount(int newAmount) {
    amount = newAmount;
}

// ==================== ConsumableInventory ====================

ConsumableInventory::ConsumableInventory(int rows, int cols)
    : rows(rows), cols(cols), backpack(rows, vector<ConsumableInventorySlot>(cols)) {}

// Getters
int ConsumableInventory::getRowSize() const {
    return rows;
}

int ConsumableInventory::getColSize() const {
    return cols;
}

const vector<vector<ConsumableInventorySlot>>& ConsumableInventory::getBackpack() const {
    return backpack;
}

void ConsumableInventory::setBackpack(vector<vector<ConsumableInventorySlot>> bp){
    backpack = bp;
}

bool ConsumableInventory::addItem(ConsumableItem* item, int quantity) {
    // Stacking on existing items
    for (int r = 0; r < rows; ++r) {
        for (int c = 0; c < cols; ++c) {
            ConsumableInventorySlot& slot = backpack[r][c];
            if (slot.getConsumableItem() == item && slot.getItemAmount() < 64) {
                int space = 64 - slot.getItemAmount();
                int toAdd = std::min(space, quantity);
                slot.setItemAmount(slot.getItemAmount() + toAdd);
                quantity -= toAdd;
                if (quantity == 0) return true;
            }
        }
    }

    // Put in empty slots
    for (int r = 0; r < rows; ++r) {
        for (int c = 0; c < cols; ++c) {
            ConsumableInventorySlot& slot = backpack[r][c];
            if (slot.getConsumableItem() == nullptr) {
                while(quantity>0){
                    int toAdd = std::min(64, quantity);
                    if(c<cols-1){
                        backpack[r].push_back(ConsumableInventorySlot(item, toAdd));
                    } else{
                        vector<ConsumableInventorySlot> temp = {ConsumableInventorySlot(item, toAdd)};
                        backpack.push_back(temp);
                    }

                    slot.setConsumableItem(item);
                    slot.setItemAmount(toAdd);
                    quantity -= toAdd;
                    if (quantity == 0){
                        // for(int i=0;i<r;i++){
                        //     backpack[i].resize(cols);
                        // }
                        // backpack[r].resize(c);
                        return true;
                    } 
                }
            }
        }
    }

    return quantity == 0;
}

bool ConsumableInventory::removeItem(ConsumableItem* item, int quantity) {
    // Count total available first
    int total = 0;
    for (const auto& row : backpack) {
        for (const auto& slot : row) {
            if (slot.getConsumableItem() == item) {
                total += slot.getItemAmount();
            }
        }
    }

    if (total < quantity) return false; // not enough to remove

    // Remove from slots
    for (auto& row : backpack) {
        for (auto& slot : row) {
            if (slot.getConsumableItem() == item) {
                int amt = slot.getItemAmount();
                if (amt >= quantity) {
                    slot.setItemAmount(amt - quantity);
                    if (slot.getItemAmount() == 0)
                        slot.setConsumableItem(nullptr);
                    return true;
                } else {
                    slot.setItemAmount(0);
                    slot.setConsumableItem(nullptr);
                    quantity -= amt;
                }
            }
        }
    }

    return true;
}

int ConsumableInventory::countItemInInventory() const {
    int count = 0;
    for (int row = 0; row < backpack.size(); ++row) {
        for (int col = 0; col < cols; ++col) {
            if (backpack[row][col].getConsumableItem() != nullptr) {
                count++;
            }
        }
    }
    return count;
}

int ConsumableInventory::countMaxItemsInOneRow() const {
    int maxCount = 0;
    for (int row = 0; row < backpack.size(); ++row) {
        int count = 0;
        for (int col = 0; col < cols; ++col) {
            if (backpack[row][col].getConsumableItem() != nullptr) {
                count++;
            }
        }
        if (count > maxCount) {
            maxCount = count;
        }
    }
    return maxCount;
}

bool ConsumableInventory::isItemInColumn(int col) const {
    for (int row = 0; row < backpack.size(); ++row) {
        if (backpack[row][col].getConsumableItem() != nullptr) return true;
    }
    return false;
}

bool ConsumableInventory::isItemInSlot(const int r, const int c) const {
    return backpack[r][c].getConsumableItem() != nullptr;
}

void ConsumableInventory::displayConsumableInventory() const {
    // 8*5 = ukuran kolom standar, 9 = separator, 5*count = padding untuk item
    int sizeOfColInAscii = 8 * 5 + 9 + 5 * countMaxItemsInOneRow();
    cout << "   " << string(((sizeOfColInAscii - 15) / 2), '=') << " [ Penyimpanan ] " << string((sizeOfColInAscii - ((sizeOfColInAscii - 15) / 2)), '=') << endl;
    cout << "   ";
    for (int col = 0; col < cols; ++col) {
        cout << (isItemInColumn(col) ? "     " : "   ");
        cout << static_cast<char>('A' + col);
        cout << (isItemInColumn(col) ? "     " : "  ");
    }
    cout << endl;
    cout << "   ";
    for (int col = 0; col < cols; ++col) {
        cout << (isItemInColumn(col) ? "+----------" : "+-----");
    }
    cout << "+" << endl;

    vector<bool> arrInformationOfExistItem(cols);
    for (int row = 0; row < backpack.size(); ++row) {
        cout << "0" << row + 1 << " ";
        for (int col = 0; col < backpack[row].size(); ++col) {
            if (backpack[row][col].getConsumableItem() != nullptr) {
                cout << "| " << backpack[row][col].getConsumableItem()->getItemID() << " (";
                if(backpack[row][col].getItemAmount() < 10) {
                    cout << "0";
                }
                cout << backpack[row][col].getItemAmount() << ") ";
                arrInformationOfExistItem[col] = true;
            } else {
                if(arrInformationOfExistItem[col] == true) {
                    cout << "|          ";
                } else {
                    cout << "|     ";
                }
            }
        }
        int residuCols = cols - backpack[row].size();
        if(residuCols > 0){
            for (int col = 0; col < residuCols; ++col) {
                if(arrInformationOfExistItem[col + backpack[row].size()] == true) {
                    cout << "|          ";
                } else {
                    cout << "|     ";
                }
            }
        }
        cout << "|";

        cout << endl;

        cout << "   ";
        for (int col = 0; col < cols; ++col) {
            cout << (isItemInColumn(col) ? "+----------" : "+-----");
        }
        cout << "+" << endl;
    }
    if(backpack.size() != rows){
        int residu = rows - backpack.size();
        for (int row = 0; row < residu; ++row) {
            cout << "0" << row + backpack.size() + 1 << " ";
            for (int col = 0; col < backpack[row].size(); ++col) {
                if(arrInformationOfExistItem[col] == true) {
                    cout << "|          ";
                } else {
                    cout << "|     ";
                }
            }
            int residuCols = cols - backpack[row].size();
            if(residuCols > 0){
                for (int col = 0; col < residuCols; ++col) {
                    if(arrInformationOfExistItem[col + backpack[row].size()] == true) {
                        cout << "|          ";
                    } else {
                        cout << "|     ";
                    }
                }
            }
            cout << "|";
    
            cout << endl;
    
            cout << "   ";
            for (int col = 0; col < cols; ++col) {
                cout << (isItemInColumn(col) ? "+----------" : "+-----");
            }
            cout << "+" << endl;
        }
    }

    cout << "Total slot kosong : " << (cols * rows - countItemInInventory()) << endl;
}

// void ConsumableInventory::displayConsumableInventory() const {
//     cout << "Consumable Inventory:\n";
//     for (int row = 0; row < MAX_ROW_SIZE; ++row) {
//         for (int col = 0; col < MAX_COL_SIZE; ++col) {
//             const ConsumableInventorySlot& slot = backpack[row][col];
//             if (slot.getConsumableItem() != nullptr) {
//                 cout << "[" << slot.getConsumableItem()->getItemName()
//                      << " x" << slot.getItemAmount() << "]";
//             } else {
//                 cout << "[Empty]";
//             }
//             cout << " ";
//         }
//         cout << endl;
//     }
// }