    #include "../../../include/Character.hpp"

Fighter :: Fighter() : Character(), blockChance(0){}
Fighter::Fighter(string name, int maxHP, int regenHP, int maxMP, int regenMP, int atk, Stats stats, double blockChance)
    : Character(name, maxHP, regenHP, maxMP, regenMP, atk, stats), blockChance(blockChance) {}
Fighter::Fighter(string name, int maxHP, int regenHP, int maxMP, int regenMP, int atk, Stats stats, 
                 int level, int exp, int mastery, int gold, double blockChance)
    : Character(name, maxHP, regenHP, maxMP, regenMP, atk, stats, level, exp, mastery, gold), blockChance(blockChance) {}

Fighter::Fighter(const Fighter &other)
    : Character(other), blockChance(other.blockChance) {}

Fighter::~Fighter(){}

//getter setter
double Fighter :: getBlockChance() const{return blockChance;}
void Fighter :: setBlockChance(double chance){blockChance = chance;}

//override
int Fighter :: attack(Unit& u){
    return Character::attack(u);
}

int Fighter :: takeDamage(int dmg){
    //kemungkinannya 0 atau 100, pertimbangkan untuk partial block.
    double chance = static_cast<double>(rand()) / RAND_MAX; 

    if (getBlockChance() < chance) {
        return 0;
    }

    int result = Character::takeDamage(dmg);
    currentHealth -= result;
    if (currentHealth < 0) currentHealth = 0;
    return result;
}

void Fighter::useSkill(int skillIndex, Unit& target) {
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

    //Fighter menambah HP sejumlah strength saat skill digunakan
    heal(getStrength());
}

void Fighter::levelUp() {
    Character::levelUp();
    stats.setStrength(stats.getStrength() + 3);      
}
