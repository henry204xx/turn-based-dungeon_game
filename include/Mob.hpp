#ifndef MOB_HPP
#define MOB_HPP

#include "Unit.hpp"
#include "Stats.hpp"
#include "Skill.hpp"
#include "IItem.hpp"
#include <numeric>
#include <vector>

class MobLoot{
    private:
        IItem* item;
        double probability;

    public:
        // Class methods
        MobLoot();
        MobLoot(IItem* item, double prob);
        MobLoot(const MobLoot& other);

        // Getter
        IItem* getItem() const;
        double getProbability() const;

        // Setter
        void setItem(IItem* item);
        void setProbability(double prob);
};

class Mob : public Unit {

    private:
        void print_health_bar(int current, int max, int width);
    protected:
        string mobID;
        int level;
        int baseExperience;
        bool isBoss;
        map<Skill*, double> skillProbability;
        vector<MobLoot> lootTable;

    public:
        Mob();
        Mob(string mobID, string mobName, int maxHP, int regenHP, int maxMP, int regenMP, int atk,
            Stats stats, int experienceReward, bool isBoss);
        Mob(string mobID, string mobName, int maxHP, int regenHP, int maxMP, int regenMP, int atk,
            Stats stats, int level, int experienceReward, bool isBoss);
        Mob(const Mob &other);
        
        // Getters
        string getMobID() const;
        bool isBossMob() const;
        int getBaseExperience() const;
        int getLevel() const;
        map<Skill*, double>& getSkills(); // also serves as a setter
        vector<MobLoot>& getLootTable();  // also serves as a setter

        // Setters
        void setMobID(string id);
        void setLevel(int level);
        void setBaseExperience(int expReward);
        void setBoss(bool boss);
        void setSkills(const map<Skill*, double>& sk);
        void setLootTablecons(const vector<MobLoot>& lt);

        void print_mob_info(const Mob& m);
        
        int calculateExpDrop();
        int calculateGoldDrop();
        vector<IItem*> calculateItemDrops();

        void levelTo(int targetLevel);
        void multiplyMobStats(double multMod);
};

#endif