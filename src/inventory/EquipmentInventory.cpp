#include "../../include/EquipmentInventory.hpp"
#include <array>

EquipmentInventory::EquipmentInventory(int rows, int cols)
    : rows(rows), cols(cols),
      weaponInventory(rows, vector<EquipmentItem*>(cols, nullptr)),
      headArmorInventory(rows, vector<EquipmentItem*>(cols, nullptr)),
      bodyArmorInventory(rows, vector<EquipmentItem*>(cols, nullptr)),
      legArmorInventory(rows, vector<EquipmentItem*>(cols, nullptr)),
      pendantInventory(rows, vector<EquipmentItem*>(cols, nullptr)) {}

bool EquipmentInventory::addItem(EquipmentItem* item) {
    if (item == nullptr) return false;

    auto tryAdd = [&](vector<vector<EquipmentItem*>>& inventory) {
        for (int i = 0; i < rows; ++i) {
            for (int j = 0; j < cols; ++j) {
                if (inventory[i][j] == nullptr) {
                    inventory[i][j] = item;
                    return true;
                }
            }
        }
        return false;
    };

    if (dynamic_cast<Weapon*>(item)) {
        return tryAdd(weaponInventory);
    }
    else if (Armor* armor = dynamic_cast<Armor*>(item)) {
        string type = armor->getArmorType();
        if (type == "Head") return tryAdd(headArmorInventory);
        if (type == "Body") return tryAdd(bodyArmorInventory);
        if (type == "Leg") return tryAdd(legArmorInventory);
    }
    else if (dynamic_cast<Pendant*>(item)) {
        return tryAdd(pendantInventory);
    }

    return false; // Unknown type or full
}

bool EquipmentInventory::removeItem(EquipmentItem* item) {
    if (item == nullptr) return false;

    auto tryRemove = [&](vector<vector<EquipmentItem*>>& inventory) {
        for (int i = 0; i < rows; ++i) {
            for (int j = 0; j < cols; ++j) {
                if (inventory[i][j] == item) {
                    inventory[i][j] = nullptr;
                    return true;
                }
            }
        }
        return false;
    };

    if (dynamic_cast<Weapon*>(item)) {
        return tryRemove(weaponInventory);
    }
    else if (Armor* armor = dynamic_cast<Armor*>(item)) {
        string type = armor->getArmorType();
        if (type == "Head") return tryRemove(headArmorInventory);
        if (type == "Body") return tryRemove(bodyArmorInventory);
        if (type == "Leg") return tryRemove(legArmorInventory);
    }
    else if (dynamic_cast<Pendant*>(item)) {
        return tryRemove(pendantInventory);
    }

    return false; // Not found
}

int EquipmentInventory::countItemInInventory(const vector<vector<EquipmentItem*>>& itemType) const {
    int count = 0;
    for (const auto& row : itemType) {
        for (const auto& item : row) {
            if (item != nullptr) {
                ++count;
            }
        }
    }
    return count;
}

int EquipmentInventory::countMaxItemsInOneRow(const vector<vector<EquipmentItem*>>& itemType) const {
    int maxCount = 0;
    for (const auto& row : itemType) {
        int rowCount = 0;
        for (const auto& item : row) {
            if (item != nullptr) {
                ++rowCount;
            }
        }
        if (rowCount > maxCount) {
            maxCount = rowCount;
        }
    }
    return maxCount;
}

bool EquipmentInventory::isItemInColumn(const vector<vector<EquipmentItem*>>& itemType, int col) const {
    if (col < 0 || col >= cols) return false;

    for (const auto& row : itemType) {
        if (row[col] != nullptr) {
            return true;
        }
    }
    return false;
}

bool EquipmentInventory::isItemInSlot(const vector<vector<EquipmentItem*>>& itemType, int r, int c) const {
    if (r < 0 || r >= rows || c < 0 || c >= cols) return false;
    return itemType[r][c] != nullptr;
}


vector<EquipmentItem*> EquipmentInventory::flattenEquipmentInventory() const {
    vector<EquipmentItem*> out;

    for (auto row : weaponInventory){
        for (auto value : row){
            out.push_back(value);
        }
    }


    for (auto row : bodyArmorInventory){
        for (auto value : row){
            out.push_back(value);
        }
    }

    for (auto row : headArmorInventory){
        for (auto value : row){
            out.push_back(value);
        }
    }

    for (auto row : legArmorInventory){
        for (auto value : row){
            out.push_back(value);
        }
    }

    for (auto row : pendantInventory){
        for (auto value : row){
            out.push_back(value);
        }
    }

    return out;
}

void EquipmentInventory::displayInventory(const vector<vector<EquipmentItem*>>& itemType) const {
    int sizeOfColInAscii = 8 * 5 + 9 + 5 * countMaxItemsInOneRow(itemType);
    cout << "   " << string(((sizeOfColInAscii - 15) / 2), '=') << " [ Penyimpanan ] " << string((sizeOfColInAscii - ((sizeOfColInAscii - 15) / 2)), '=') << endl;
    cout << "   ";
    for (int col = 0; col < cols; ++col) {
        cout << (isItemInColumn(itemType, col) ? "     " : "   ");
        cout << static_cast<char>('A' + col);
        cout << (isItemInColumn(itemType, col) ? "     " : "  ");
    }
    cout << endl;
    cout << "   ";
    for (int col = 0; col < cols; ++col) {
        cout << (isItemInColumn(itemType, col) ? "+----------" : "+-----");
    }
    cout << "+" << endl;

    vector<bool> arrInformationOfExistItem(cols);
    for (int row = 0; row < rows; ++row) {
        cout << "0" << row + 1 << " ";
        for (int col = 0; col < cols; ++col) {
            if (itemType[row][col] != nullptr) {
                cout << "| " << itemType[row][col]->getItemID() << " (01) ";
                arrInformationOfExistItem[col] = true;
            } else {
                if(arrInformationOfExistItem[col] == true) {
                    cout << "|          ";
                } else {
                    cout << "|     ";
                }
            }
        }
        cout << "|" << endl;

        cout << endl;

        cout << "   ";
        for (int col = 0; col < cols; ++col) {
            cout << (isItemInColumn(itemType, col) ? "+----------" : "+-----");
        }
        cout << "+" << endl;
    }

    int totalSlots = rows * cols;
    int filledSlots = countItemInInventory(itemType);
    cout << "Total slot kosong : " << (totalSlots - filledSlots) << endl;
}



void EquipmentInventory::displayWeaponInventory() const {
    displayInventory(weaponInventory);
}

void EquipmentInventory::displayHeadArmorInventory() const {
    displayInventory(headArmorInventory);
}

void EquipmentInventory::displayBodyArmorInventory() const{
    displayInventory(bodyArmorInventory);
}
void EquipmentInventory::displayLegArmorInventory() const{
    displayInventory(legArmorInventory);
}
void EquipmentInventory::displayPendantInventory() const{
    displayInventory(pendantInventory);
}

// Getters
int EquipmentInventory::getRowSize() const { return rows; }
int EquipmentInventory::getColSize() const { return cols; }

EquipmentItem* EquipmentInventory::getWeapon(string itemID) const {
    for (const auto& row : weaponInventory) {
        for (const auto& item : row) {
            if (item && item->getItemID() == itemID) {
                return item;
            }
        }
    }
    return nullptr;
}

EquipmentItem* EquipmentInventory::getHeadArmor(string itemID) const {
    for (const auto& row : headArmorInventory) {
        for (const auto& item : row) {
            if (item && item->getItemID() == itemID) {
                return item;
            }
        }
    }
    return nullptr;
}

EquipmentItem* EquipmentInventory::getBodyArmor(string itemID) const {
    for (const auto& row : bodyArmorInventory) {
        for (const auto& item : row) {
            if (item && item->getItemID() == itemID) {
                return item;
            }
        }
    }
    return nullptr;
}

EquipmentItem* EquipmentInventory::getLegArmor(string itemID) const {
    for (const auto& row : legArmorInventory) {
        for (const auto& item : row) {
            if (item && item->getItemID() == itemID) {
                return item;
            }
        }
    }
    return nullptr;
}

EquipmentItem* EquipmentInventory::getPendant(string itemID) const {
    for (const auto& row : pendantInventory) {
        for (const auto& item : row) {
            if (item && item->getItemID() == itemID) {
                return item;
            }
        }
    }
    return nullptr;
}

vector<vector<EquipmentItem*>>& EquipmentInventory::getWeaponInventory() {
    return weaponInventory;
}
const vector<vector<EquipmentItem*>>& EquipmentInventory::getWeaponInventory() const {
    return weaponInventory;
}

// Head armor slots
vector<vector<EquipmentItem*>>& EquipmentInventory::getHeadArmorInventory() {
    return headArmorInventory;
}
const vector<vector<EquipmentItem*>>& EquipmentInventory::getHeadArmorInventory() const {
    return headArmorInventory;
}

// Body armor slots
vector<vector<EquipmentItem*>>& EquipmentInventory::getBodyArmorInventory() {
    return bodyArmorInventory;
}
const vector<vector<EquipmentItem*>>& EquipmentInventory::getBodyArmorInventory() const {
    return bodyArmorInventory;
}

// Leg armor slots
vector<vector<EquipmentItem*>>& EquipmentInventory::getLegArmorInventory() {
    return legArmorInventory;
}
const vector<vector<EquipmentItem*>>& EquipmentInventory::getLegArmorInventory() const {
    return legArmorInventory;
}

// Pendant slots
vector<vector<EquipmentItem*>>& EquipmentInventory::getPendantInventory() {
    return pendantInventory;
}
const vector<vector<EquipmentItem*>>& EquipmentInventory::getPendantInventory() const {
    return pendantInventory;
}