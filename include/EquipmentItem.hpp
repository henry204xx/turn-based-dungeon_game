
#ifndef EQUIPMENTITEM_HPP
#define EQUIPMENTITEM_HPP

#include <string>
#include <array>
#include "Stats.hpp"
#include "Effect.hpp"
#include "IItem.hpp"
// #include "Equipment.hpp"
using namespace std;

class Equipment; // Forward declaration

class EquipmentItem : public IItem {
    protected:
        string itemID;
        string itemName;
        char rarity;
        int level;
        int exp;
        Stats stats;
        array<Effect*, 3> effect;

    public:
        // Class methods
        EquipmentItem();
        EquipmentItem(string id, string name, char rarity, Stats stats, Effect* effect1 = nullptr, Effect* effect2 = nullptr, Effect* effect3 = nullptr);
        EquipmentItem(string id, string name, char rarity, int level, int exp, 
                      Stats stats, Effect* effect1 = nullptr, Effect* effect2 = nullptr, Effect* effect3 = nullptr);
        
        // Getter
        string getItemID() const;
        string getItemName() const;
        char getRarity() const;
        int getLevel() const;
        int getExp() const;
        Stats getStats() const;
        array<Effect*, 3> getEquipmentEffects() const;
        Effect* getEquipmentEffectsbyIndex(int index) const; // Get effect by index (0, 1, or 2)

        // Setter
        void setItemID(const string& id);
        void setItemName(const string& name);
        void setRarity(char r);
        void setItemLevel(int l);
        void setItemStats(Stats s);
        void setItemEffects(Effect* effect1, Effect* effect2 = nullptr, Effect* effect3 = nullptr);

        void addExp(int amount);

        // Destructor
        virtual ~EquipmentItem() = default; 

        // Virtual methods
        virtual void levelUp() = 0;
        virtual void displayInfo() const = 0; 
        virtual void equip(Equipment& equipment) const = 0;
};

class Armor : public EquipmentItem {
    private:
        string armorType;

    public:
        // Constructor
        Armor();
        Armor(string id, string name, char rarity, const string& armorType, Stats stats, Effect* effect1 = nullptr, Effect* effect2 = nullptr, Effect* effect3 = nullptr);
        Armor(string id, string name, char rarity, const string& armorType, int level, int exp, 
            Stats stats, Effect* effect1 = nullptr, Effect* effect2 = nullptr, Effect* effect3 = nullptr);

        // Getter methods
        string getArmorType() const;

        // Setter methods
        void setArmorType(string armoreType);

        // Abstract method implementation
        void levelUp() override;
        void displayInfo() const override;
        void equip(Equipment& equipment) const override;
};

class Weapon : public EquipmentItem {
    private:
        int attackPower;

    public:
        // Constructor
        Weapon();
        Weapon(string id, string name, int attack, char rarity, Stats stats, Effect* effect1 = nullptr, Effect* effect2 = nullptr, Effect* effect3 = nullptr);
        Weapon(string id, string name, int attack, char rarity, int level, int exp, 
               Stats stats, Effect* effect1 = nullptr, Effect* effect2 = nullptr, Effect* effect3 = nullptr);
        
        // Getter
        int getAttack();

        // Setter
        void setAttack(int att);

        // Abstract method implementation
        void levelUp() override;
        void displayInfo() const override; // Display weapon details
        void equip(Equipment& equipment) const override;
};

class Pendant : public EquipmentItem {
    private:
        int attackPower;
        int extraHealth;
        int extraMana;       

    public:
        // Constructor
        Pendant();
        Pendant(string id, string name, char rarity, int health, int mana, int attack, Stats stats, Effect* effect1 = nullptr, Effect* effect2 = nullptr, Effect* effect3 = nullptr);
        Pendant(string id, string name, char rarity, int health, int mana, int attack, int level, int exp, 
            Stats stats, Effect* effect1 = nullptr, Effect* effect2 = nullptr, Effect* effect3 = nullptr);
        
        // Getter
        int getAttack();
        int getExtraHealth();
        int getExtraMana();

        // Setter
        void setAttack(int att);
        void setExtraHealth(int eh);
        void setExtraMana(int em);

        // void use() const override;
        void levelUp() override;
        void displayInfo() const override; // Display pendant details
        void equip(Equipment& equipment) const override;
};


#endif
