#ifndef UNIT_HPP
#define UNIT_HPP

#include <string>
#include <vector>
#include <math.h>
#include "Stats.hpp"
#include "Skill.hpp"
#include "Effect.hpp"

using namespace std;

class Unit {
    protected:
        string name;
        string status; // Normal, Stun, WaitingSkill, WaitingEffect

        int currentHealth;
        int maxHealth;
        int healthRegen;

        int currentMana;
        int maxMana;
        int manaRegen;

        int attackDamage;

        Stats stats;
        vector<Skill*> skills;
        vector<UnitEffect*> activeEffects; //nyimpen map

    public:
        // Default class methods
        Unit();
        Unit(string name, int maxHP, int regenHP, int maxMP, int regenMP, int atk, Stats stats); //status langsung default ke normal, karena baru init
        Unit(const Unit& other);
        virtual ~Unit();

        bool operator==(Unit const& o) const;
        
        // Getter
        string getName() const;
        string getStatus() const;
        int getCurrentHealth() const;
        int getMaxHealth() const;
        int getHealthRegen() const;
        int getCurrentMana() const;
        int getMaxMana() const;
        int getManaRegen() const;
        int getAttackDamage() const;

        int getStrength() const;
        int getIntelligence() const;
        int getAgility() const;
        int getDefense() const;
        int getSpeed() const;

        const vector<UnitEffect*>& getActiveEffects() const;
        const vector<Skill*>& getSkills() const;

        // Setter
        void setStatus(string stat);
        void setCurrentHealth(int hp);
        void setCurrentMana(int mp);
        void setAttackDamage(int atk);
        void setMaxMana(int mp);
        void setMaxHealth(int hp);
        void setHealthRegen(int hr);
        void setManaRegen(int mr);

        void setStrength(int str);
        void setIntelligence(int intl);
        void setAgility(int agi);
        void setDefense(int def);
        void setSpeed(int spd);

        void setSkill(vector<Skill*> skill);

        // Battle
        virtual int attack(Unit& target);
        virtual int takeDamage(int dmg);
        void heal(int amount);
        void restoreMana(int amount);
        virtual void useSkill(int skillIndex, Unit& target);

        // Skill
        void addSkill(Skill* skill);
        void removeSkill(const string& skillName);

        // Effect
        void addEffect(UnitEffect* effect);
        void removeEffect(const string& effectName);

        // Reset state
        virtual void reset();
};

#endif
