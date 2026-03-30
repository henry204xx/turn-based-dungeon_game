#include "../../include/ConsumableItem.hpp"
#include "../../include/Character.hpp"

// ==================== ConsumableItem ====================

ConsumableItem::ConsumableItem() : itemID(""), itemName(""), rarity('C') {}

ConsumableItem::ConsumableItem(string id, string name, char rarity)
    : itemID(id), itemName(name), rarity(rarity) {}

// Getter
string ConsumableItem::getItemID() const {
    return itemID;
}

string ConsumableItem::getItemName() const {
    return itemName;
}

char ConsumableItem::getRarity() const {
    return rarity;
}

// Setter
void ConsumableItem::setItemID(const string& id) {
    itemID = id;
}

void ConsumableItem::setItemName(const string& name) {
    itemName = name;
}

void ConsumableItem::setRarity(char r) {
    rarity = r;
}

void ConsumableItem::displayInfo() const {
    cout << "-------------------------" << endl;
    cout << "Consumable Item: " << endl;
    cout << "   ID: " << itemID << endl;
    cout << "   Name: " << itemName << endl;
    cout << "   Rarity: " << rarity << endl;
    cout << "-------------------------" << endl;
}

// ==================== Potion ====================

Potion::Potion() : ConsumableItem(), baseMod() {
    effects.fill(nullptr);
}

Potion::Potion(string id, string name, char rarity, 
               map<string, double> baseMod, Effect* effect1, Effect* effect2, Effect* effect3)
    : ConsumableItem(id, name, rarity), baseMod(baseMod) 
{
    effects = { effect1, effect2, effect3 };
}

// Getter
map<string, double> Potion::getPotionBaseMods() const {
    return baseMod;
}

array<Effect*, 3> Potion::getPotionEffects() const {
    return effects;
}

Effect* Potion::getPotionEffectByIndex(int i) const {
    if (i >= 0 && i < 3) {
        return effects[i];
    }
    return nullptr;
}

// Setter
void Potion::setPotionBaseMods(map<string, double> newBaseMod) {
    baseMod = newBaseMod;
}

void Potion::setPotionEffects(Effect* effect1, Effect* effect2, Effect* effect3) {
    effects = { effect1, effect2, effect3 };
}

void Potion::use(Character& character) {
    for (const auto& mod : baseMod) {
        if (mod.first == "health") {
            int resultHealth = character.getCurrentHealth() + mod.second;
            if (resultHealth > character.getMaxHealth()){
                resultHealth = character.getMaxHealth();
            } 
            if (resultHealth < 0){
                resultHealth = 0;
            }
            character.setCurrentHealth(resultHealth); 
        } else if (mod.first == "mana") {
            int resultMana = character.getCurrentMana() + mod.second;
            if (resultMana > character.getMaxMana()){
                resultMana = character.getMaxMana();
            } 
            if (resultMana < 0){
                resultMana = 0;
            }
            character.setCurrentMana(resultMana); 
        } else if (mod.first == "health%") {
            int resultHealth = character.getCurrentHealth() * (1 + mod.second);
            if (resultHealth > character.getMaxHealth()){
                resultHealth = character.getMaxHealth();
            } 
            if (resultHealth < 0){
                resultHealth = 0;
            }
            character.setCurrentHealth(resultHealth); 
        } else if (mod.first =="mana%"){
            int resultMana = character.getCurrentMana() * (1 + mod.second);
            if (resultMana > character.getMaxMana()){
                resultMana = character.getMaxMana();
            } 
            if (resultMana < 0){
                resultMana = 0;
            }
            character.setCurrentMana(resultMana); 
        }
    }
    for (int i = 0; i < 3; ++i) {
        if (effects[i] != nullptr) {
            effects[i]->attach(character, character);
        }
    }
}

void Potion::displayInfo() const {
    displayInfo(); // Call the base class method
    cout << "   Type : Potion Item " << endl;
    cout << "   Base Modifiers:\n";
    for (const auto& mod : baseMod) {
        cout << "   - " << mod.first << ": " << mod.second << "\n";
    }
    cout << "   Effects:\n";
    for (int i = 0; i < 3; ++i) {
        if (effects[i] != nullptr) {
            cout << "       - Effect " << i  << " : " << effects[i]->getName() << "is active\n";
        }
    }
}

// ==================== EnhanceExp ====================

EnhanceExp::EnhanceExp() : ConsumableItem(), amount(0) {}

EnhanceExp::EnhanceExp(string id, string name, char rarity, int amount)
    : ConsumableItem(id, name, rarity), amount(amount) {}

int EnhanceExp::getAmount() {
    return amount;
}

void EnhanceExp::setAmount(int newAmount) {
    amount = newAmount;
}

// void EnhanceExp::use(Character& character) {
//     character.addExp(amount); // Add exp to the character 
//     cout << "Used " << itemName << " on " << character.getName() << ". Gained " << amount << " EXP!" << endl;
// }

void EnhanceExp::displayInfo() const {
    displayInfo(); // Call the base class method
    cout << "Type : EnhanceExp Item " << endl;
    cout << "Amount of Exp Given: " << amount << endl;
}