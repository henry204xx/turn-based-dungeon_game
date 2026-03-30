#include "../../../include/Character.hpp"

Berserker :: Berserker() :  Character(), rageMultiplier(0), initRM(0){}
Berserker :: Berserker(string name, int maxHP, int regenHP, int maxMP, int regenMP, int atk, Stats stats, double RM)
: Character(name, maxHP, regenHP, maxMP, regenMP, atk, stats), 
      rageMultiplier(RM), initRM(RM) {}
Berserker :: Berserker(string name, int maxHP, int regenHP, int maxMP, int regenMP, int atk, Stats stats, 
                    int level, int exp, int mastery, int gold, double RM)
    : Character(name, maxHP, regenHP, maxMP, regenMP, atk, stats, level, exp, mastery, gold), 
      rageMultiplier(RM), initRM(RM) {}

Berserker :: Berserker(const Berserker &other) 
    : Character(other), rageMultiplier(other.rageMultiplier), initRM(other.initRM){}

Berserker :: ~Berserker(){}

//getter setter
double Berserker :: getRageMultiplier() const{return rageMultiplier;}
void Berserker :: setRageMultiplier(double amount){rageMultiplier = amount;}

//override
int Berserker::attack(Unit& u) {
    int res = Character::attack(u) * (1 + rageMultiplier);
    rageMultiplier += 0.05;
    return res;
}

void Berserker::useSkill(int skillIndex, Unit& target) {
    if (skillIndex < 0 || skillIndex >= skills.size()) {
        throw out_of_range("Skill index tidak valid.");
    }

    Skill* skill = skills[skillIndex];
    if (!skill) {
        throw runtime_error("Skill tidak tersedia.");
    }

    int manaCost = skill->getManaCost();
    if (getCurrentMana() < manaCost) {
        throw runtime_error("Mana tidak mencukupi untuk menggunakan skill: " + skill->getSkillName());
    }

    skill->useSkill(this, &target);
    setCurrentMana(getCurrentMana() - manaCost);

    //Berserker menambah rage multiplier setiap kali menggunakan skill
    rageMultiplier = min(rageMultiplier + 0.1, 2.0);
}


void Berserker::reset() { //pastiin lagi ama base dan def pada spek
    Unit::reset();
    rageMultiplier = initRM; 
}


void Berserker::levelUp() {
    Character::levelUp();
    stats.setStrength(stats.getStrength() + 3);      
}
