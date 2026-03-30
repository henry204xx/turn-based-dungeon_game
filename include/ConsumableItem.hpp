
#ifndef CONSUMABLEITEM_HPP
#define CONSUMABLEITEM_HPP

#include <string>
#include <array>
#include <map>
#include "Effect.hpp"
#include "Stats.hpp"
#include "IItem.hpp"
using namespace std;

class Character;

class ConsumableItem : public IItem {
    protected:
        string itemID;
        string itemName;
        char rarity;

    public:
        // Class methods
        ConsumableItem();
        ConsumableItem(string id, string name, char rarity);
        virtual ~ConsumableItem() = default; 

        // Getter
        string getItemID() const;
        string getItemName() const;
        char getRarity() const;

        // Setter
        void setItemID(const string& id);
        void setItemName(const string& name);
        void setRarity(char r);

        // Virtual function
        virtual void displayInfo() const;
};

class Potion : public ConsumableItem {
    private:
        map<string, double> baseMod; // increase/decrease health and mana by certain amount or percentage
        array<Effect*, 3> effects; // buffs/debuff to stats with turn limits

    public:
        // Constructor
        Potion();
        Potion(string id, string name, char rarity, 
                map<string, double> baseMod, Effect* effect1 = nullptr, Effect* effect2 = nullptr, Effect* effect3 = nullptr);

        // Getter methods
        map<string, double> getPotionBaseMods() const;
        array<Effect*, 3> getPotionEffects() const;
        Effect* getPotionEffectByIndex(int i) const; // get effect by index 0, 1, 2

        // Setter methods
        void setPotionBaseMods(map<string, double>);
        void setPotionEffects(Effect* effect1, Effect* effect2 = nullptr, Effect* effect3 = nullptr);

        // use method
        void use(Character& character); // use item on character

        // Abstract method implementation
        void displayInfo() const override;
};

class EnhanceExp : public ConsumableItem { // for items
    private:
        int amount;
    
    public:
        // Constructor
        EnhanceExp();
        EnhanceExp(string id, string name, char rarity, int amount);

        // Getter methods
        int getAmount();

        // Setter methods
        void setAmount(int newAmount);

        // use method
        // void use(Character& character); // use item on character

        // Abstract method implementation
        void displayInfo() const override;
};

#endif
