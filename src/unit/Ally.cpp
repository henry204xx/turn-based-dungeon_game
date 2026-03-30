#include "../../include/Ally.hpp"

Ally::Ally():Unit("", 0, 0, 0, 0, 0, {}), level(1){
    Stats s(0, 0, 0, 0, 0);
    stats = s;
}
Ally::Ally(string allyName, int maxHP, int regenHP, int maxMP, int regenMP, int atk, Stats stats)
    :Unit(allyName, maxHP, regenHP, maxMP, regenMP, atk, stats), level(1){}
Ally::Ally(string allyName, int maxHP, int regenHP, int maxMP, int regenMP, int atk, int level, Stats stats)
    :Unit(allyName, maxHP, regenHP, maxMP, regenMP, atk, stats), level(level){}
Ally::Ally(const Ally &other)
:Unit(other.name, other.maxHealth, other.healthRegen, other.maxMana, other.manaRegen, other.attackDamage, other.stats), level(other.level){}

// Getter
int Ally::getLevel() const { return level; }

// Setter
void Ally::setLevel(int l){ 
    level = l; 
    for (int i = 0; i < level-1; i++){
        maxHealth += 20;
        currentHealth += 20;
        maxMana += 2;
        currentMana += 2;
        manaRegen += 1;
        healthRegen += 1;
        attackDamage += 4;
        Stats s (1,1,1,1,1);
        stats = stats + s;
    }
}

