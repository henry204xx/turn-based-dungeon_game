#include "EquipmentItem.hpp"
#include "Equipment.hpp"
// ----------- EquipmentItem Base Class -----------

EquipmentItem::EquipmentItem()
    : itemID(""), itemName(""), rarity('E'), level(1), exp(0), stats()
{
    effect.fill(nullptr);
}

EquipmentItem::EquipmentItem(string id, string name, char rarity, Stats stats, Effect* effect1, Effect* effect2, Effect* effect3)
    : itemID(id), itemName(name), rarity(rarity), level(1), exp(0), stats(stats)
{
    effect = { effect1, effect2, effect3 };
}

EquipmentItem::EquipmentItem(string id, string name, char rarity, int level, int exp, Stats stats, Effect* effect1, Effect* effect2, Effect* effect3)
    : itemID(id), itemName(name), rarity(rarity), level(level), exp(exp), stats(stats)
{
    effect = { effect1, effect2, effect3 };
}

void EquipmentItem::addExp(int amount){
    exp += amount;
}

// Getters
string EquipmentItem::getItemID() const { return itemID; }
string EquipmentItem::getItemName() const { return itemName; }
char EquipmentItem::getRarity() const { return rarity; }
int EquipmentItem::getLevel() const { return level; }
int EquipmentItem::getExp() const { return exp; }
Stats EquipmentItem::getStats() const { return stats; }
array<Effect*, 3> EquipmentItem::getEquipmentEffects() const { return effect; }

Effect* EquipmentItem::getEquipmentEffectsbyIndex(int index) const {
    if (index >= 0 && index < 3) {
        return effect[index];
    }
    return nullptr;
}

// Setters
void EquipmentItem::setItemID(const string& id) { itemID = id; }
void EquipmentItem::setItemName(const string& name) { itemName = name; }
void EquipmentItem::setRarity(char r) { rarity = r; }
void EquipmentItem::setItemLevel(int l) { level = l; }
void EquipmentItem::setItemStats(Stats s) { stats = s; }
void EquipmentItem::setItemEffects(Effect* effect1, Effect* effect2, Effect* effect3) {
    effect = { effect1, effect2, effect3 };
}

// Note: displayInfo() and equip() are pure virtual (implemented by derived classes)


// ----------- Armor Class -----------

Armor::Armor()
    : EquipmentItem(), armorType("Head")
{}

Armor::Armor(string id, string name, char rarity, const string& armorType, Stats stats, Effect* effect1, Effect* effect2, Effect* effect3)
    : EquipmentItem(id, name, rarity, stats, effect1, effect2, effect3), armorType(armorType)
{}

Armor::Armor(string id, string name, char rarity, const string& armorType, int level, int exp, Stats stats, Effect* effect1, Effect* effect2, Effect* effect3)
    : EquipmentItem(id, name, rarity, level, exp, stats, effect1, effect2, effect3), armorType(armorType)
{}

// Getter
string Armor::getArmorType() const { return armorType; }

// Setter 
void Armor::setArmorType(string armorType) { this->armorType = armorType; }

// Overrides
void Armor::levelUp(){
    exp = exp % level * 100;
    level += 1;
    Stats s(0, 0, 0, 1, 0);
    stats = stats + s;
}

void Armor::displayInfo() const {
    cout << "Armor: " << itemName << " | Type: " << armorType << " | Rarity: " << rarity << " | Level: " << level << endl;
}

void Armor::equip(Equipment& equipment) const {
    switch(armorType[0]) {
        case 'H':
        equipment.setHeadArmor(const_cast<Armor*>(this));
        break;
        case 'B':
        equipment.setBodyArmor(const_cast<Armor*>(this));
        break;
        case 'L':
        equipment.setLegArmor(const_cast<Armor*>(this));
        break;
        default:
        cout << "Invalid armor type!" << endl;
        // must throw exception
    }
    cout << "Equip armor " << itemName << "on the " << armorType << "!" << endl;

}


// ----------- Weapon Class -----------

Weapon::Weapon()
    : EquipmentItem(), attackPower(0) 
{}

Weapon::Weapon(string id, string name, int attack, char rarity, Stats stats, Effect* effect1, Effect* effect2, Effect* effect3)
    : EquipmentItem(id, name, rarity, stats, effect1, effect2, effect3), attackPower(attack)
{}

Weapon::Weapon(string id, string name, int attack, char rarity, int level, int exp, Stats stats, Effect* effect1, Effect* effect2, Effect* effect3)
    : EquipmentItem(id, name, rarity, level, exp, stats, effect1, effect2, effect3), attackPower(attack)
{}

// Getter
int Weapon::getAttack(){ return attackPower; }

// Setter
void Weapon::setAttack(int att){ attackPower = att; }

void Weapon::levelUp(){
    exp = exp % level * 100;
    level += 1;
    Stats s(1, 2, 0, 0, 0);
    attackPower += 2;
    stats = stats + s;
}

// Overrides
void Weapon::displayInfo() const {
    cout << "Weapon: " << itemName << " | Attack Power: " << attackPower << " | Rarity: " << rarity << " | Level: " << level << endl;
}

void Weapon::equip(Equipment& equipment) const {
    equipment.setWeapon(const_cast<Weapon*>(this));
    cout << "Equipped weapon: " << itemName << "!" << endl;
}


// ----------- Pendant Class -----------

Pendant::Pendant()
    : EquipmentItem(), extraHealth(0), extraMana(0), attackPower(0)
{}

Pendant::Pendant(string id, string name, char rarity, int health, int mana, int attack, Stats stats, Effect* effect1, Effect* effect2, Effect* effect3)
    : EquipmentItem(id, name, rarity, stats, effect1, effect2, effect3),
      extraHealth(health), extraMana(mana), attackPower(attack)
{}

Pendant::Pendant(string id, string name, char rarity, int health, int mana, int attack, int level, int exp, Stats stats, Effect* effect1, Effect* effect2, Effect* effect3)
    : EquipmentItem(id, name, rarity, level, exp, stats, effect1, effect2, effect3),
      extraHealth(health), extraMana(mana), attackPower(attack)
{}

// Getter
int Pendant::getAttack(){ return attackPower; }
int Pendant::getExtraHealth(){ return extraHealth; }
int Pendant::getExtraMana(){ return extraMana; }

// Setter
void Pendant::setAttack(int att){ attackPower = att; }
void Pendant::setExtraHealth(int eh){ extraHealth = eh; }
void Pendant::setExtraMana(int em){ extraMana = em; }

// Overrides
void Pendant::levelUp(){
    exp = exp % level * 100;
    level += 1;
    attackPower += 1;
    extraHealth += 10;
    extraMana += 3;
}

void Pendant::displayInfo() const {
    cout << "Pendant: " << itemName
         << " | +HP: " << extraHealth
         << " | +Mana: " << extraMana
         << " | +Attack: " << attackPower
         << " | Rarity: " << rarity
         << " | Level: " << level << endl;
}

void Pendant::equip(Equipment& equipment) const {
    equipment.setPendant(const_cast<Pendant*>(this));
    cout << "Equipped pendant: " << itemName << "!" << endl;
}