#include "Equipment.hpp"

Equipment::Equipment() 
    : equippedWeapon(nullptr), equippedHeadArmor(nullptr),
      equippedBodyArmor(nullptr), equippedLegArmor(nullptr),
      equippedPendant(nullptr) 
{}

// Getter methods
EquipmentItem* Equipment::getWeapon() const {
    return equippedWeapon;
}

EquipmentItem* Equipment::getHeadArmor() const {
    return equippedHeadArmor;
}

EquipmentItem* Equipment::getBodyArmor() const {
    return equippedBodyArmor;
}

EquipmentItem* Equipment::getLegArmor() const {
    return equippedLegArmor;
}

EquipmentItem* Equipment::getPendant() const {
    return equippedPendant;
}

// Setter methods
void Equipment::setWeapon(EquipmentItem* weapon) {
    equippedWeapon = weapon;
}

void Equipment::setHeadArmor(EquipmentItem* headArmor) {
    equippedHeadArmor = headArmor;
}

void Equipment::setBodyArmor(EquipmentItem* bodyArmor) {
    equippedBodyArmor = bodyArmor;
}

void Equipment::setLegArmor(EquipmentItem* legArmor) {
    equippedLegArmor = legArmor;
}

void Equipment::setPendant(EquipmentItem* pendant) {
    equippedPendant = pendant;
}

// Take off methods
void Equipment::takeWeaponOff() {
    equippedWeapon = nullptr;
}

void Equipment::takeHeadArmorOff() {
    equippedHeadArmor = nullptr;
}

void Equipment::takeBodyArmorOff() {
    equippedBodyArmor = nullptr;
}

void Equipment::takeLegArmorOff() {
    equippedLegArmor = nullptr;
}

void Equipment::takePendantOff() {
    equippedPendant = nullptr;
}

void Equipment::displayEquippedItems() const {
    cout << "====================[ Equipped Item ]====================" << endl;
    cout << "Weapon         : " << (equippedWeapon ? equippedWeapon->getItemName() : "None") << endl;
    cout << "Armor (Kepala) : " << (equippedHeadArmor ? equippedHeadArmor->getItemName() : "None") << endl;
    cout << "Armor (Badan)  : " << (equippedBodyArmor ? equippedBodyArmor->getItemName() : "None") << endl;
    cout << "Armor (Kaki)   : " << (equippedLegArmor ? equippedLegArmor->getItemName() : "None") << endl;
    cout << "Pendant        : " << (equippedPendant ? equippedPendant->getItemName() : "None") << endl;
}