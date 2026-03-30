#ifndef SKILL_HPP
#define SKILL_HPP

#include <string>
#include <map>
#include <vector>
using namespace std;

class Unit;
class Effect;

class Skill {
    protected:
        int skillID;
        string skillName;
        int manaCost;
        int masteryCost;
        int delay;
        string targetType; // S = self, A = ally, E = enemy, 0 = single, 1 = multi
        string description;

        vector<int> skillAdv;
        vector<int> skillPrereq;
        map<string, double> casterMods;
        map<string, double> targetMods;
        map<Effect*, double> effects;

    public:
        // Class methods
        Skill();
        Skill(int id, string name, int mana, int mastery, int delay, string target, string description);
        Skill(int id, string name, int mana, int mastery, int delay, string target, string description, // Make new effect objects
            vector<int> sadv, vector<int> sprereq, map<string, double> cMods, map<string, double> tMods, map<Effect*, double> eff);
        Skill(const Skill &other);
        virtual ~Skill();
        
        // Getter
        int getSkillID() const;
        string getSkillName() const;
        int getManaCost() const;
        int getMasteryCost() const;
        int getDelay() const;
        string getTargetType() const;
        string getDescription() const;
        vector<int>& getSkillAdv(); // also serves as setter
        vector<int>& getSkillPrereq(); // also serves as setter
        map<string, double>& getCasterMods(); // also serves as setter
        map<string, double>& getTargetMods(); // also serves as setter
        map<Effect*, double>& getSkillEffects();

        void displayInfo();

        // Setter
        void setSkillID(int id);
        void setSkillName(string name);
        void setManaCost(int mana);
        void setMasteryCost(int mastery);
        void setDelay(int del);
        void setTargetType(string type);
        void setDescription(string description);
        void setSkillAdv(const vector<int>& sadv);
        void setSkillPrereq(const vector<int>& sprereq);
        void setCasterMods(const map<string, double>& cMods);
        void setTargetMods(const map<string, double>& tMods);
        void setEffectsAssign(const map<Effect*, double>& eff); // Copy exact pointers
        void setEffectsCopy(const map<Effect*, double>& eff); // Make new effect objects
        
        vector<bool> applySkillEffect(Unit* user, Unit* target);

        // Abstract method
        virtual int useSkill(Unit* user, Unit* target) = 0;
};

class DamageSkill : public Skill {
    private:
        int attack;

    public:
        // Class methods
        DamageSkill();
        DamageSkill(int id, string name, int mana, int mastery, int delay, string target, string description, int attack);
        DamageSkill(int id, string name, int mana, int mastery, int delay, string target, string description, int attack, // Make new effect objects
            vector<int> sadv, vector<int> sprereq, map<string, double> cMods, map<string, double> tMods, map<Effect*, double> eff);
        DamageSkill(const DamageSkill &other);
        ~DamageSkill();

        // Getter
        int getSkillAttack();

        // Setter
        void setSkillAttack(int attack);

        // Abstract implementation
        int useSkill(Unit* user, Unit* target) override;
};

class HealSkill : public Skill {
    private:
        int heal;

    public:
        // Class methods
        HealSkill();
        HealSkill(int id, string name, int mana, int mastery, int delay, string target, string desc, int heal);
        HealSkill(int id, string name, int mana, int mastery, int delay, string target, string desc, int heal, // Make new effect objects
            vector<int> sadv, vector<int> sprereq, map<string, double> cMods, map<string, double> tMods, map<Effect*, double> eff);
        HealSkill(const HealSkill &other);
        ~HealSkill();

        // Getter
        int getSkillHeal();

        // Setter
        void setSkillHeal(int h);

        // Abstract implementation
        int useSkill(Unit* user, Unit* target) override;
};

class TurnSkill : public Skill {
    private:
        int amount; // amount of places to fast forward in battle queue

    public:
        // Class methods
        TurnSkill();
        TurnSkill(int id, string name, int mana, int mastery, int delay, string target, string desc, int amount);
        TurnSkill(int id, string name, int mana, int mastery, int delay, string target, string desc, int amount, // Make new effect objects
            vector<int> sadv, vector<int> sprereq, map<string, double> cMods, map<string, double> tMods, map<Effect*, double> eff);
        TurnSkill(const TurnSkill &other);
        ~TurnSkill();

        // Getter
        int getSkillAmount();

        // Setter
        void setSkillAmount(int am);

        // Abstract implementation
        int useSkill(Unit* user, Unit* target) override;
};

class ModSkill : public Skill {
    public:
        // Class methods
        ModSkill();
        ModSkill(int id, string name, int mana, int mastery, int delay, string target, string desc);
        ModSkill(int id, string name, int mana, int mastery, int delay, string target, string desc, // Make new effect objects
            vector<int> sadv, vector<int> sprereq, map<string, double> cMods, map<string, double> tMods, map<Effect*, double> eff);
        ModSkill(const ModSkill &other);
        ~ModSkill();

        // Abstract implementation
        int useSkill(Unit* user, Unit* target) override;
};

#endif