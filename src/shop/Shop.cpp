#include "../../include/Shop.hpp"

Shop::Shop(){
    MAX_SHOP_ENTRY = 5;
}

Shop::Shop(const Shop& other){
    headShop = other.headShop;
    bodyShop = other.bodyShop;
    legShop = other.legShop;
    weaponShop = other.weaponShop;
    pendantShop = other.pendantShop;
    consumableShop = other.consumableShop;
}

Shop::~Shop(){}

void Shop::restock(vector<ShopItem> pool){
    headShop.clear();
    bodyShop.clear();
    legShop.clear();
    weaponShop.clear();
    pendantShop.clear();
    consumableShop.clear();

    restockCategorical(pool, "Head");
    restockCategorical(pool, "Body");
    restockCategorical(pool, "Leg");
    restockCategorical(pool, "Weapon");
    restockCategorical(pool, "Pendant");
    restockCategorical(pool, "Consumable");   
}


void Shop::buy(Character& character, string id, int amount){
    if(amount<=0) throw "Invalid input";
    bool found = false;
    
    // head
    for(int i=0;i<headShop.size() && !found;i++){
        if(headShop[i].getShopItem()->getItemID() == id){
            found = true;
            if(headShop[i].getShopItemStock() < amount) throw "Stok tidak cukup";
            if(amount * headShop[i].getShopItemPrice()  > character.getGold()) throw "Uang tidak cukup";
            EquipmentItem* item = dynamic_cast<EquipmentItem*>(headShop[i].getShopItem());
            
            if(character.getEquipmentInventory()==nullptr) cout << "CULPRIT" << endl;
            if(isEquipmentAmountExcessive(
                character.getEquipmentInventory()->getHeadArmorInventory(), 
                character.getEquipmentInventory()->getRowSize(), 
                character.getEquipmentInventory()->getColSize(), amount
            )) throw "Jumlah melebihi kapasitas inventory";
            
            
            for(int i=0;i<amount;i++){
                character.getEquipmentInventory()->addItem(item);
            }
            character.setGold(character.getGold() - headShop[i].getShopItemPrice()*amount);
            headShop[i].setShopItemStock(headShop[i].getShopItemStock() - amount);

            return;
        }
    }

    // Body
    for(int i=0;i<bodyShop.size() && !found;i++){
        if(bodyShop[i].getShopItem()->getItemID() == id){
            found = true;
            if(bodyShop[i].getShopItemStock() < amount) throw "Stok tidak cukup";
            if(amount * bodyShop[i].getShopItemPrice()  > character.getGold()) throw "Uang tidak cukup";
            
            EquipmentItem* item = dynamic_cast<EquipmentItem*>(bodyShop[i].getShopItem());
            if(isEquipmentAmountExcessive(
                character.getEquipmentInventory()->getBodyArmorInventory(), 
                character.getEquipmentInventory()->getRowSize(), 
                character.getEquipmentInventory()->getColSize(), amount
            )) throw "Jumlah melebihi kapasitas inventory";

            for(int i=0;i<amount;i++){
                character.getEquipmentInventory()->addItem(item);
            }
            character.setGold(character.getGold() - bodyShop[i].getShopItemPrice()*amount);
            bodyShop[i].setShopItemStock(bodyShop[i].getShopItemStock() - amount);
            return;
        }
    }

    // Leg
    for(int i=0;i<legShop.size() && !found;i++){
        if(legShop[i].getShopItem()->getItemID() == id){
            found = true;
            if(legShop[i].getShopItemStock() < amount) throw "Stok tidak cukup";
            if(amount * legShop[i].getShopItemPrice()  > character.getGold()) throw "Uang tidak cukup";
            
            EquipmentItem* item = dynamic_cast<EquipmentItem*>(legShop[i].getShopItem());
            if(isEquipmentAmountExcessive(
                character.getEquipmentInventory()->getLegArmorInventory(), 
                character.getEquipmentInventory()->getRowSize(), 
                character.getEquipmentInventory()->getColSize(), amount
            )) throw "Jumlah melebihi kapasitas inventory";

            for(int i=0;i<amount;i++){
                character.getEquipmentInventory()->addItem(item);
            }
            character.setGold(character.getGold() - legShop[i].getShopItemPrice()*amount);
            legShop[i].setShopItemStock(legShop[i].getShopItemStock() - amount);
            return;
        }
    }

    // Weapon
    for(int i=0;i<weaponShop.size() && !found;i++){
        if(weaponShop[i].getShopItem()->getItemID() == id){
            found = true;
            if(weaponShop[i].getShopItemStock() < amount) throw "Stok tidak cukup";
            if(amount * weaponShop[i].getShopItemPrice()  > character.getGold()) throw "Uang tidak cukup";
            
            EquipmentItem* item = dynamic_cast<EquipmentItem*>(weaponShop[i].getShopItem());
            if(isEquipmentAmountExcessive(
                character.getEquipmentInventory()->getWeaponInventory(), 
                character.getEquipmentInventory()->getRowSize(), 
                character.getEquipmentInventory()->getColSize(), amount
            )) throw "Jumlah melebihi kapasitas inventory";

            for(int i=0;i<amount;i++){
                character.getEquipmentInventory()->addItem(item);
            }
            character.setGold(character.getGold() - weaponShop[i].getShopItemPrice()*amount);
            weaponShop[i].setShopItemStock(weaponShop[i].getShopItemStock() - amount);
            return;
        }
    }

    // Pendant
    for(int i=0;i<pendantShop.size() && !found;i++){
        if(pendantShop[i].getShopItem()->getItemID() == id){
            found = true;
            if(pendantShop[i].getShopItemStock() < amount) throw "Stok tidak cukup";
            if(amount * pendantShop[i].getShopItemPrice()  > character.getGold()) throw "Uang tidak cukup";
            
            EquipmentItem* item = dynamic_cast<EquipmentItem*>(pendantShop[i].getShopItem());
            if(isEquipmentAmountExcessive(
                character.getEquipmentInventory()->getPendantInventory(), 
                character.getEquipmentInventory()->getRowSize(), 
                character.getEquipmentInventory()->getColSize(), amount
            )) throw "Jumlah melebihi kapasitas inventory";

            for(int i=0;i<amount;i++){
                character.getEquipmentInventory()->addItem(item);
            }
            character.setGold(character.getGold() - pendantShop[i].getShopItemPrice()*amount);
            pendantShop[i].setShopItemStock(pendantShop[i].getShopItemStock() - amount);
            return;
        }
    }

    // Consumable
    for(int i=0;i<consumableShop.size() && !found;i++){
        if(consumableShop[i].getShopItem()->getItemID() == id){
            found = true;
            if(consumableShop[i].getShopItemStock() < amount) throw "Stok tidak cukup";
            if(amount * consumableShop[i].getShopItemPrice()  > character.getGold()) throw "Uang tidak cukup";
            
            ConsumableItem* item = dynamic_cast<ConsumableItem*>(consumableShop[i].getShopItem());
            if(isConsumableAmountExcessive(
                character.getConsumableInventory()->getBackpack(), 
                character.getConsumableInventory()->getRowSize(), 
                character.getConsumableInventory()->getColSize(), 
                amount, item
            )) throw "Jumlah melebihi kapasitas inventory";
            
            bool isAdded = character.getConsumableInventory()->addItem(item, amount);
            character.setGold(character.getGold() - consumableShop[i].getShopItemPrice()*amount);
            consumableShop[i].setShopItemStock(consumableShop[i].getShopItemStock() - amount);
            return;
        }
    }

    if(!found) throw "Item tidak ditemukan";
}
        
void Shop::sell(Character& character, string id, int amount){
    bool found = false;

    // head
    for(int i=0;i<headShop.size() && !found;i++){
        if(headShop[i].getShopItem()->getItemID() == id){
            found = true;
            int itemCount = countItemInEquipmentInventory(
                character.getEquipmentInventory()->getHeadArmorInventory(), 
                character.getEquipmentInventory()->getRowSize(),
                character.getEquipmentInventory()->getColSize(),
                id
            );

            if(itemCount < amount){
                throw "Item dalam inventory tidak cukup";
            } else{
                EquipmentItem* item = dynamic_cast<EquipmentItem*>(headShop[i].getShopItem());
                for(int i=0;i<amount;i++){
                    character.getEquipmentInventory()->removeItem(item);
                }
                character.setGold(character.getGold() + headShop[i].getShopItemPrice()*amount*0.7);
                headShop[i].setShopItemStock(headShop[i].getShopItemStock() + amount);
            }
            return;
        }
    }

    // body
    for(int i=0;i<bodyShop.size() && !found;i++){
        if(bodyShop[i].getShopItem()->getItemID() == id){
            found = true;
            int itemCount = countItemInEquipmentInventory(
                character.getEquipmentInventory()->getBodyArmorInventory(), 
                character.getEquipmentInventory()->getRowSize(),
                character.getEquipmentInventory()->getColSize(),
                id
            );

            if(itemCount < amount){
                throw "Item dalam inventory tidak cukup";
            } else{
                EquipmentItem* item = dynamic_cast<EquipmentItem*>(bodyShop[i].getShopItem());
                for(int i=0;i<amount;i++){
                    character.getEquipmentInventory()->removeItem(item);
                }
                character.setGold(character.getGold() + bodyShop[i].getShopItemPrice()*amount*0.7);
                bodyShop[i].setShopItemStock(bodyShop[i].getShopItemStock() + amount);
            }
            return;
        }
    }

    // leg
    for(int i=0;i<legShop.size() && !found;i++){
        if(legShop[i].getShopItem()->getItemID() == id){
            found = true;
            int itemCount = countItemInEquipmentInventory(
                character.getEquipmentInventory()->getLegArmorInventory(), 
                character.getEquipmentInventory()->getRowSize(),
                character.getEquipmentInventory()->getColSize(),
                id
            );

            if(itemCount < amount){
                throw "Item dalam inventory tidak cukup";
            } else{
                EquipmentItem* item = dynamic_cast<EquipmentItem*>(legShop[i].getShopItem());
                for(int i=0;i<amount;i++){
                    character.getEquipmentInventory()->removeItem(item);
                }
                character.setGold(character.getGold() + legShop[i].getShopItemPrice()*amount*0.7);
                legShop[i].setShopItemStock(legShop[i].getShopItemStock() + amount);
            }
            return;
        }
    }

    // weapon
    for(int i=0;i<weaponShop.size() && !found;i++){
        if(weaponShop[i].getShopItem()->getItemID() == id){
            found = true;
            int itemCount = countItemInEquipmentInventory(
                character.getEquipmentInventory()->getWeaponInventory(), 
                character.getEquipmentInventory()->getRowSize(),
                character.getEquipmentInventory()->getColSize(),
                id
            );

            if(itemCount < amount){
                throw "Item dalam inventory tidak cukup";
            } else{
                EquipmentItem* item = dynamic_cast<EquipmentItem*>(weaponShop[i].getShopItem());
                for(int i=0;i<amount;i++){
                    character.getEquipmentInventory()->removeItem(item);
                }
                character.setGold(character.getGold() + weaponShop[i].getShopItemPrice()*amount*0.7);
                weaponShop[i].setShopItemStock(weaponShop[i].getShopItemStock() + amount);
            }
            return;
        }
    }

    // pendant
    for(int i=0;i<pendantShop.size() && !found;i++){
        if(pendantShop[i].getShopItem()->getItemID() == id){
            found = true;
            int itemCount = countItemInEquipmentInventory(
                character.getEquipmentInventory()->getPendantInventory(), 
                character.getEquipmentInventory()->getRowSize(),
                character.getEquipmentInventory()->getColSize(),
                id
            );

            if(itemCount < amount){
                throw "Item dalam inventory tidak cukup";
            } else{
                EquipmentItem* item = dynamic_cast<EquipmentItem*>(pendantShop[i].getShopItem());
                for(int i=0;i<amount;i++){
                    character.getEquipmentInventory()->removeItem(item);
                }
                character.setGold(character.getGold() + pendantShop[i].getShopItemPrice()*amount*0.7);
                pendantShop[i].setShopItemStock(pendantShop[i].getShopItemStock() + amount);
            }
            return;
        }
    }

    // consumable
    for(int i=0;i<consumableShop.size() && !found;i++){
        if(consumableShop[i].getShopItem() == nullptr) continue;

        if(consumableShop[i].getShopItem()->getItemID() == id){
            found = true;
            int itemCount = countItemInConsumableInventory(
                character.getConsumableInventory()->getBackpack(), 
                character.getEquipmentInventory()->getRowSize(),
                character.getEquipmentInventory()->getColSize(),
                id
            );
            if(itemCount < amount){
                throw "Item dalam inventory tidak cukup";
            } else{
                ConsumableItem* item = dynamic_cast<ConsumableItem*>(consumableShop[i].getShopItem());
                character.getConsumableInventory()->removeItem(item, amount);
                character.setGold(character.getGold() + consumableShop[i].getShopItemPrice()*amount*0.7);
                consumableShop[i].setShopItemStock(consumableShop[i].getShopItemStock() + amount);
            }
            return;
        }
    }

    if(!found) throw "Item tidak dapat dijual";
}

void Shop::restockCategorical(vector<ShopItem>& pool, string cat){
    vector<ShopItem> temp = getShopItem(pool, cat);
    map<char, int> rarity = getRarityList(temp);
    map<char, int> percentage = updatePercentage(rarity);
    if(temp.size()<=MAX_SHOP_ENTRY){
        if(cat=="Head"){headShop = temp;}
        else if(cat=="Body"){bodyShop = temp;}
        else if(cat=="Leg"){legShop = temp;}
        else if(cat=="Weapon"){weaponShop = temp;}
        else if(cat=="Pendant"){pendantShop = temp;}
        else if(cat=="Consumable"){consumableShop = temp;}
        return;
    }
    
    int count = 0;
    while(count<MAX_SHOP_ENTRY){
        try{
            double cap = 100;
            int randomNumber = rand() % 101 + 1; // [1, 100]
            cap -= percentage['S'];
            if(randomNumber >= cap && rarity['S']>0){
                addItemToShop(temp, rarity, 'S', cat); count++;
                rarity['S']--;
                continue;
            }
            cap -= percentage['A'];
            if(randomNumber >= cap && rarity['A']>0){
                addItemToShop(temp, rarity, 'A', cat); count++;
                rarity['A']--;
                continue;
            }
            cap -= percentage['B'];
            if(randomNumber >= cap && rarity['B']>0){
                addItemToShop(temp, rarity, 'B', cat); count++;
                rarity['B']--;
                continue;
            }
            cap -= percentage['C'];
            if(randomNumber >= cap && rarity['C']>0){
                addItemToShop(temp, rarity, 'C', cat); count++;
                rarity['C']--;
                continue;
            }
            cap -= percentage['D'];
            if(randomNumber >= cap && rarity['D']>0){
                addItemToShop(temp, rarity, 'D', cat); count++;
                rarity['D']--;
                continue;
            }
            if(rarity['E']>0){
                addItemToShop(temp, rarity, 'E', cat); count++;
                rarity['E']--;
                continue;
            }
        } catch(...){
            continue;
        }
    }

}

void Shop::addItemToShop(vector<ShopItem> temp, map<char, int> rarity, char rarityCode, string cat){
    int count = rarity[rarityCode];
    int randomNumber = rand() % count + 1; // [1,count]
    
    int foundCount = 0;
    for(int i=0;i<temp.size();i++){
        char c;
        ConsumableItem* item = dynamic_cast<ConsumableItem*>(temp[i].getShopItem());
        if(!item){
            EquipmentItem* item2 = dynamic_cast<EquipmentItem*>(temp[i].getShopItem());
            c = item2->getRarity();
        } else{
            c = item->getRarity();
        }
        if(c==rarityCode){
            foundCount++;
            if(foundCount==randomNumber){
                if(cat=="Head" && !isItemInShop(temp[i], cat)){headShop.push_back(temp[i]);}
                else if(cat=="Body" && !isItemInShop(temp[i], cat)){bodyShop.push_back(temp[i]);}
                else if(cat=="Leg" && !isItemInShop(temp[i], cat)){legShop.push_back(temp[i]);}
                else if(cat=="Weapon" && !isItemInShop(temp[i], cat)){weaponShop.push_back(temp[i]);}
                else if(cat=="Pendant" && !isItemInShop(temp[i], cat)){pendantShop.push_back(temp[i]);}
                else if(cat=="Consumable" && !isItemInShop(temp[i], cat)){consumableShop.push_back(temp[i]);}
                else{throw "Item not added";}
                return;
            }
        }
    }

    
}

bool Shop::isItemInShop(ShopItem s, string cat){
    if(cat=="Head"){
        for(int i=0;i<headShop.size();i++){
            if(headShop[i].getShopItem()->getItemID() == s.getShopItem()->getItemID()) return true;
        }
    } else if(cat=="Body"){
        for(int i=0;i<bodyShop.size();i++){
            if(bodyShop[i].getShopItem()->getItemID() == s.getShopItem()->getItemID()) return true;
        }
    } else if(cat=="Leg"){
        for(int i=0;i<legShop.size();i++){
            if(legShop[i].getShopItem()->getItemID() == s.getShopItem()->getItemID()) return true;
        }
    } else if(cat=="Weapon"){
        for(int i=0;i<weaponShop.size();i++){
            if(weaponShop[i].getShopItem()->getItemID() == s.getShopItem()->getItemID()) return true;
        }
    } else if(cat=="Pendant"){
        for(int i=0;i<pendantShop.size();i++){
            if(pendantShop[i].getShopItem()->getItemID() == s.getShopItem()->getItemID()) return true;
        }
    } else if(cat=="Consumable"){
        for(int i=0;i<consumableShop.size();i++){
            if(consumableShop[i].getShopItem()->getItemID() == s.getShopItem()->getItemID()) return true;
        }
    }

    return false;
}

int Shop::countItemInEquipmentInventory(vector<vector<EquipmentItem*>> inventory, int rows, int cols, string id){
    int count = 0;
    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < cols; ++j) {
            if (inventory[i][j] != nullptr) {
                if(inventory[i][j]->getItemID() == id){
                    count++;
                }
            }
        }
    }
    return count;
}

int Shop::countItemInConsumableInventory(vector<vector<ConsumableInventorySlot>> inventory, int rows, int cols, string id){
    for (int r = 0; r < rows; ++r) {
        for (int c = 0; c < cols; ++c) {
            ConsumableInventorySlot& slot = inventory[r][c];
            if (slot.getConsumableItem()->getItemID() == id) {
                return slot.getItemAmount();
            }
        }
    }

    return 0;
}

bool Shop::isEquipmentAmountExcessive(vector<vector<EquipmentItem*>> inventory, int rows, int cols, int amount){
    int count = 0;
    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < cols; ++j) {
            // cout << i << " - " << j << " - " << inventory.size() << " - " << inventory[i].size() << " - " << endl;
            if(i==inventory.size() && i < rows -1){
                return false;
            } else{
                if(j==inventory[i].size() && j < cols -1){
                    return false;
                }
            }
            if (inventory[i][j] != nullptr) {
                count++;
                if(rows*cols - count < amount){
                    return true;
                }
            } else{
                if(rows*cols - count < amount){
                    return true;
                }
                return false;
            }
        }
    }
    return true;
}

bool Shop::isConsumableAmountExcessive(vector<vector<ConsumableInventorySlot>> inventory, int rows, int cols, int amount, ConsumableItem* item){
    for (int r = 0; r < rows; ++r) {
        for (int c = 0; c < cols; ++c) {
            // cout << r << " - " << c << " - " << inventory.size() << " - " << inventory[r].size() << " - " << endl;
            if(r==inventory.size() && r < rows -1){
                return false;
            } else{
                if(c==inventory[r].size() && c < cols -1){
                    return false;
                }
            }

            ConsumableInventorySlot& slot = inventory[r][c];
            if (slot.getConsumableItem()->getItemID() == item->getItemID() && slot.getItemAmount() < 64) {
                int space = 64 - slot.getItemAmount();

                if(space<amount){
                    return true;
                } else{
                    return false;
                }
            }
        }
    }

    return true;
}

map<char, int> Shop::updatePercentage(map<char, int> rarity){
    map<char, int> percentage = {
        {'S', 2}, {'A', 8}, {'B', 15},
        {'C', 20}, {'D', 25}, {'E', 30}
    };

    if(rarity.find('S') == rarity.end()){
        percentage['E'] += percentage['S'];
        percentage['S'] = 0;
    }
    if(rarity.find('A') == rarity.end()){
        percentage['E'] += percentage['A'];
        percentage['A'] = 0;
    }
    if(rarity.find('B') == rarity.end()){
        percentage['E'] += percentage['B'];
        percentage['B'] = 0;
    }
    if(rarity.find('C') == rarity.end()){
        percentage['E'] += percentage['C'];
        percentage['C'] = 0;
    }
    if(rarity.find('D') == rarity.end()){
        percentage['E'] += percentage['D'];
        percentage['D'] = 0;
    }
    return percentage;
}

vector<ShopItem> Shop::getShopItem(vector<ShopItem>& pool, string cat){
    vector<ShopItem> res;
    for(int i=0;i<pool.size();i++){
        if(cat=="Consumable"){
            ConsumableItem* item = dynamic_cast<ConsumableItem*>(pool[i].getShopItem());
            if(item) res.push_back(pool[i]);
        } else if(cat=="Weapon"){
            Weapon* item = dynamic_cast<Weapon*>(pool[i].getShopItem());
            if(item) res.push_back(pool[i]);
        } else if(cat=="Head" ||  cat=="Body" || cat=="Leg"){
            Armor* item = dynamic_cast<Armor*>(pool[i].getShopItem());
            if(item){
                if(item->getArmorType() == cat){
                    res.push_back(pool[i]);
                }
            }
        } else if(cat=="Pendant"){
            Pendant* item = dynamic_cast<Pendant*>(pool[i].getShopItem());
            if(item) res.push_back(pool[i]);
        }
    }
    return res;
}

map<char, int> Shop::getRarityList(vector<ShopItem>& pool){
    map<char, int> rarityList;
    
    for(int i=0;i<pool.size();i++){
        char c;
        ConsumableItem* item = dynamic_cast<ConsumableItem*>(pool[i].getShopItem());
        if(!item){
            EquipmentItem* item2 = dynamic_cast<EquipmentItem*>(pool[i].getShopItem());
            c = item2->getRarity();
            rarityList[c]++;
        } else{
            c = item->getRarity();
            rarityList[c]++;
        }
    }
    return rarityList;
}

void Shop::gacha(map<string, ConsumableItem*>& consumablePool, map<string, EquipmentItem*>& equipmentPool, Character& character){
    /* S -> 1%  A -> 7%  B -> 15%
       C -> 20% D -> 25% E -> 32% */
    map<char, int> percentage = {
        {'S', 1}, {'A', 7}, {'B', 15},
        {'C', 20}, {'D', 25}, {'E', 32}
    };

    int cat = rand() % 2;
    
    double cap = 100;
    int randomNumber = rand() % 101 + 1; // [1, 100]
    cap -= percentage['S'];
    if(randomNumber >= cap){
        bool result = tryAddGachaItem(consumablePool, equipmentPool, character, 'S', cat);
        if(result) return;        
    }
    cap -= percentage['A'];
    if(randomNumber >= cap){
        bool result = tryAddGachaItem(consumablePool, equipmentPool, character, 'A', cat);
        if(result) return;
    }
    cap -= percentage['B'];
    if(randomNumber >= cap){
        bool result = tryAddGachaItem(consumablePool, equipmentPool, character, 'B', cat);
        if(result) return;
    }
    cap -= percentage['C'];
    if(randomNumber >= cap){
        bool result = tryAddGachaItem(consumablePool, equipmentPool, character, 'C', cat);
        if(result) return;
    }
    cap -= percentage['D'];
    if(randomNumber >= cap){
        bool result = tryAddGachaItem(consumablePool, equipmentPool, character, 'D', cat);
        if(result) return;
    }
    bool result = tryAddGachaItem(consumablePool, equipmentPool, character, 'E', cat);
}

ConsumableItem* Shop::getRandomConsumable(map<string, ConsumableItem*>& consumablePool, char rarity){
    int randomNumber = rand() % 101 + 1;

    int foundCount = 0;
    while(foundCount<randomNumber){
        bool found = false;
        for (auto it = consumablePool.begin(); it != consumablePool.end(); it++) {
            string key = it->first;
            ConsumableItem* value = it->second;
            
            if(value->getRarity() ==  rarity){
                found = true;
                foundCount++;
                if(foundCount==randomNumber){
                    return value;
                }
            }
        }
        if(!found){
            return nullptr;
        }
    }
}

EquipmentItem* Shop::getRandomEquipment(map<string, EquipmentItem*>& equipmentPool, char rarity){
    int randomNumber = rand() % 101 + 1;

    int foundCount = 0;
    while(foundCount<randomNumber){
        bool found = false;
        for (auto it = equipmentPool.begin(); it != equipmentPool.end(); it++) {
            string key = it->first;
            EquipmentItem* value = it->second;
            
            if(value->getRarity() ==  rarity){
                found = true;
                foundCount++;
                if(foundCount==randomNumber){
                    return value;
                }
            }
        }
        if(!found){
            return nullptr;
        }
    }
}

bool Shop::tryAddGachaItem(map<string, ConsumableItem*>& consumablePool, map<string, EquipmentItem*>& equipmentPool, Character& character, char rarity, int randomNumber){
    if(randomNumber==0){
        ConsumableItem* item = getRandomConsumable(consumablePool, rarity);
        if(item!=nullptr){
            if(!isConsumableAmountExcessive(
                character.getConsumableInventory()->getBackpack(), 
                character.getConsumableInventory()->getRowSize(), 
                character.getConsumableInventory()->getColSize(), 
                1, item
            )){
                bool result = character.getConsumableInventory()->addItem(item, 1);
                if(result){
                    cout << "Congratulations, you got [" << item->getItemID() << "] "<< item->getItemName() << "! (Rarity: " << item->getRarity() << ")" << endl;
                } else{
                    cout << "Tidak dapat mengambil [" << item->getItemID() << "] "<< item->getItemName() << "! (Rarity: " << item->getRarity() << ")" << endl;
                }
            } else{
                throw "Tidak ada slot untuk " + item->getItemName() + ". Gold akan dikembalikan.";
            }
        }
    } else{
        EquipmentItem* item = getRandomEquipment(equipmentPool, rarity);
        if(item!=nullptr){
            if(!isEquipmentAmountExcessive(
                character.getEquipmentInventory()->getHeadArmorInventory(), 
                character.getEquipmentInventory()->getRowSize(), 
                character.getEquipmentInventory()->getColSize(), 
                1
            )){
                bool result = character.getEquipmentInventory()->addItem(item);
                if(result){
                    cout << "Congratulations, you got [" << item->getItemID() << "] "<< item->getItemName() << "! (Rarity: " << item->getRarity() << ")" << endl;
                } else{
                    cout << "Tidak dapat mengambil [" << item->getItemID() << "] "<< item->getItemName() << "! (Rarity: " << item->getRarity() << ")" << endl;
                }
            } else{
                throw "Tidak ada slot untuk " + item->getItemName() + ". Gold akan dikembalikan.";
            }
        }
    }
    return true;
}

// getter
vector<ShopItem> Shop::getHeadShop(){return headShop;}
vector<ShopItem> Shop::getBodyShop(){return bodyShop;}
vector<ShopItem> Shop::getLegShop(){return legShop;}
vector<ShopItem> Shop::getWeaponShop(){return weaponShop;}
vector<ShopItem> Shop::getPendantShop(){return pendantShop;}
vector<ShopItem> Shop::getConsumableShop(){return consumableShop;}