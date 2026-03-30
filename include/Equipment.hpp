
#ifndef EQUIPMENT_HPP
#define EQUIPMENT_HPP

#include <string>
#include "EquipmentItem.hpp"
using namespace std;

class Character;

class Equipment {
    private:    
        // Equipped items
        EquipmentItem* equippedWeapon;
        EquipmentItem* equippedHeadArmor;
        EquipmentItem* equippedBodyArmor;
        EquipmentItem* equippedLegArmor;
        EquipmentItem* equippedPendant;
    
    public:
        // friend class
        // friend class EquipmentItem;

        // Constructor
        Equipment();
        
        // Getter
        EquipmentItem* getWeapon() const;
        EquipmentItem* getHeadArmor() const;
        EquipmentItem* getBodyArmor() const;
        EquipmentItem* getLegArmor() const;
        EquipmentItem* getPendant() const;

        // Setter
        void setWeapon(EquipmentItem* weapon);
        void setHeadArmor(EquipmentItem* headArmor);
        void setBodyArmor(EquipmentItem* bodyArmor);
        void setLegArmor(EquipmentItem* legArmor);
        void setPendant(EquipmentItem* pendant);

        // Methods
        void takeWeaponOff();
        void takeHeadArmorOff();
        void takeBodyArmorOff();
        void takeLegArmorOff();
        void takePendantOff();

        // UI methods
        void displayEquippedItems() const;
};


#endif
