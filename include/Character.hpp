#ifndef CHARACTER_HPP
#define CHARACTER_HPP

#include <string>
#include <cmath>
#include "Unit.hpp"
#include "Ally.hpp"
#include "ConsumableInventory.hpp"
#include "EquipmentInventory.hpp"
#include "Equipment.hpp"
#include "EquipmentItem.hpp"

using namespace std;

class Character : public Unit {
    protected:
        int level;
        int exp;
        int mastery;
        int gold;
        vector<Skill*> skills;
        ConsumableInventory* cInv;
        EquipmentInventory* qInv;
        Equipment gear;

    public:
        friend class ConsumableItem;

        Character();
        Character(string name, int maxHP, int regenHP, int maxMP, int regenMP, int atk, Stats stats);
        Character(string name, int maxHP, int regenHP, int maxMP, int regenMP, int atk, Stats stats, int level, int exp, int mastery, int gold);
        Character(const Character &other);
        ~Character();

        // Getter
        int getLevel() const;
        int getExp() const;
        int getMastery() const;
        int getGold() const;
        ConsumableInventory* getConsumableInventory();
        EquipmentInventory* getEquipmentInventory();
        Equipment& getEquipment();

        // Setter
        void addExp(int amount);
        void addMastery(int amount);
        void addGold(int amount);
        void spendGold(int amount);
        void setLevel(int l);
        void setExp(int e);
        void setMastery(int m);
        void setGold(int g);
        void setConsumableInventory(ConsumableInventory* ci);
        void setEquipmentInventory(EquipmentInventory* ei);
        void setEquipment(Equipment e);
        

        // Equip & effect
        void applyEquipmentEffects();
        void equipWeapon(EquipmentItem* w);
        void equipPendant(EquipmentItem* p);

        // Override
        virtual void useSkill(int skillIndex, Unit& target) override;
        int attack(Unit& u) override;
        
        virtual void levelUp();

        void unlockSkill(const Skill& skill, int masteryCost);
};

class Assassin : public Character {
    private: 
        double criticalChance;
        double criticalMultiplier;

    public:
        Assassin();    
        Assassin(string name, int maxHP, int regenHP, int maxMP, int regenMP, int atk, Stats stats, double CC, double CM);    
        Assassin(string name, int maxHP, int regenHP, int maxMP, int regenMP, int atk, Stats stats, 
                 int level, int exp, int mastery, int gold, double CC, double CM);    
        Assassin(const Assassin &other);
        ~Assassin();

        //getter setter
        double getCriticalChance() const;
        double getCriticalMultiplier() const;
        void setCriticalChance(double chance);
        void setCriticalMultiplier(double amount);

        //override
        int attack(Unit& u, bool crit);
        int takeDamage(int dmg) override;
        void levelUp() override;
};

class Berserker : public Character {
    private:
        double rageMultiplier;
        double initRM;
    
    public:
        Berserker();
        Berserker(string name, int maxHP, int regenHP, int maxMP, int regenMP, int atk, Stats stats, double RM);
        Berserker(string name, int maxHP, int regenHP, int maxMP, int regenMP, int atk, Stats stats, 
                int level, int exp, int mastery, int gold, double RM);
        Berserker(const Berserker &other);
        ~Berserker();

        //getter setter
        double getRageMultiplier() const;
        void setRageMultiplier(double amount);

        //override
        int attack(Unit& u) override;
        void useSkill(int skillIndex, Unit& target) override;
        void levelUp() override;
        void reset() override;
};

class Fighter : public Character {
    private:
        double blockChance;
    
    public:
        Fighter();
        Fighter(string name, int maxHP, int regenHP, int maxMP, int regenMP, int atk, Stats stats, double blockChance);
        Fighter(string name, int maxHP, int regenHP, int maxMP, int regenMP, int atk, Stats stats, 
                int level, int exp, int mastery, int gold, double blockChance);
        Fighter(const Fighter &other);
        ~Fighter();

        //getter setter
        double getBlockChance() const;
        void setBlockChance(double chance);

        //override
        int attack(Unit& u) override;
        int takeDamage(int dmg) override;
        void useSkill(int skillIndex, Unit& target) override;
        void levelUp() override;
};

class Mage : public Character {
    private:
        int extraMana;

    public:
        Mage();
        Mage(string name, int maxHP, int regenHP, int maxMP, int regenMP, int atk, Stats stats, int extraMP);
        Mage(string name, int maxHP, int regenHP, int maxMP, int regenMP, int atk, Stats stats, 
             int level, int exp, int mastery, int gold, int extraMP);
        Mage(const Mage& other);
        ~Mage();

        //getter setter
        int getExtraMana() const;
        void setExtraMana(int amount);

        //override
        int attack(Unit& u) override;
        void useSkill(int skillIndex, Unit& target) override;
        void levelUp() override;
};

class Necromancer : public Character {
    private:
        Ally* summon;
        double summonChance;
        int summonCount;

    public:
        Necromancer();
        Necromancer(string name, int maxHP, int regenHP, int maxMP, int regenMP, int atk, Stats stats, Ally* summon, double SC);
        Necromancer(string name, int maxHP, int regenHP, int maxMP, int regenMP, int atk, Stats stats, 
            int level, int exp, int mastery, int gold, Ally* summon, double SC);
        Necromancer(const Necromancer &other);
        ~Necromancer();

        //setter getter
        Ally* getSummon() const;
        double getSummonChance() const;
        void setSummon(Ally* other);
        void setSummonChance(double chance);
        //apakah berlaku setter getter yang melalui objek? 

        //override
        int attack(Unit& u) override;
        void useSkill(int skillIndex, Unit& target) override;
        void levelUp() override;
        void reset() override;
        //apakah bisa reset summon langsung, atau didefinisikan ulang atau ada cara tertentu?

};

#endif
