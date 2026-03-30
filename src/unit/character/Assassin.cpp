#include "../../../include/Character.hpp"

Assassin :: Assassin() : Character(), criticalChance(0), criticalMultiplier(0){}
Assassin::Assassin(string name, int maxHP, int regenHP, int maxMP, int regenMP, int atk, Stats stats, double CC, double CM)
    : Character(name, maxHP, regenHP, maxMP, regenMP, atk, stats), 
      criticalChance(CC), criticalMultiplier(CM) {}
Assassin::Assassin(string name, int maxHP, int regenHP, int maxMP, int regenMP, int atk, Stats stats, 
                   int level, int exp, int mastery, int gold, double CC, double CM)
    : Character(name, maxHP, regenHP, maxMP, regenMP, atk, stats, level, exp, mastery, gold), 
      criticalChance(CC), criticalMultiplier(CM) {}

Assassin::Assassin(const Assassin& other)
    : Character(other), 
      criticalChance(other.criticalChance), 
      criticalMultiplier(other.criticalMultiplier) {}

Assassin ::~Assassin(){}

//getter setter
double Assassin :: getCriticalChance() const {return criticalChance;}
double Assassin :: getCriticalMultiplier() const {return criticalMultiplier;}
void Assassin :: setCriticalChance(double chance){criticalChance = chance;}
void Assassin :: setCriticalMultiplier(double amount){criticalMultiplier = amount;}

//override
int Assassin::attack(Unit& u, bool crit) {
    int res = Character::attack(u);
    if (crit){
        res *= (1 + criticalMultiplier);
    } 
    return res;
}

int Assassin::takeDamage(int dmg) {
    double missChance = 1 - std::exp(-0.0034655 * stats.getAgility());

    double random = static_cast<double>(rand()) / RAND_MAX;

    if (random < missChance) {
        return 0;
    }

    int result = Unit::takeDamage(dmg);
    if (currentHealth < 0) {
        currentHealth = 0;
    }
    return result;
}

void Assassin::levelUp() {
    Character::levelUp();
    stats.setAgility(stats.getAgility() + 10);      
}

/*
1. assassin berserker dengan gacha
2. harus ada kalkulasi universal, yang jumlahin semua kemungkinan
3. pertimbangkan stats dalam -> ada banyak kasus
activaEffect[a, b(item), c(efekmultiplier), d]
*/