#include "../../../include/Character.hpp"
        
Necromancer :: Necromancer() : Character(), summon(nullptr), summonChance(0), summonCount(0){} //default ke null        
Necromancer::Necromancer(string name, int maxHP, int regenHP, int maxMP, int regenMP, int atk, Stats stats, Ally* summon, double summonChance)
    : Character(name, maxHP, regenHP, maxMP, regenMP, atk, stats), summon(summon), summonChance(summonChance), summonCount(0) {}
Necromancer :: Necromancer(string name, int maxHP, int regenHP, int maxMP, int regenMP, int atk, Stats stats, 
                         int level, int exp, int mastery, int gold, Ally* summon, double summonChance)
    : Character(name, maxHP, regenHP, maxMP, regenMP, atk, stats, level, exp, mastery, gold), summon(summon), summonChance(summonChance), summonCount(0) {}

Necromancer::Necromancer(const Necromancer& other)
    : Character(other), summon(other.summon), summonChance(other.summonChance), summonCount(0) {}

Necromancer :: ~Necromancer(){}

//setter getter        
//apakah berlaku setter getter yang melalui objek? 

Ally* Necromancer :: getSummon() const {return summon;}
double Necromancer :: getSummonChance() const {return summonChance;}
void Necromancer ::  setSummon(Ally* other){summon = other;}
void Necromancer :: setSummonChance(double chance){summonChance = chance;}

//override
        
int Necromancer::attack(Unit& u) {
    return Character::attack(u);
}


void Necromancer::useSkill(int skillIndex, Unit& target) {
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

    //Necromancer mencuri HP musuh sebesar 25% dari intelligence-nya
    int lifesteal = static_cast<int>(getIntelligence() * 0.25);
    target.takeDamage(lifesteal); //ini gak OP kan?
    heal(lifesteal);
}

void Necromancer::reset() { //apakah bisa reset summon langsung, atau didefinisikan ulang atau ada cara tertentu?
    Unit::reset();
    summonCount = 0;
} 

void Necromancer::levelUp() {
    Character::levelUp();
    stats.setIntelligence(stats.getIntelligence() + 4);      
}

/*
TODO
0. perhatiin scalling lagi, rumus.
1. Catatan, summon bisa lebih dari 1 maksimal 4
2. Ally ada berbagai macam, level ally = level karakter. stats, kurang mirip stats majikan (scaling)
3. tiap necromancer att ada kemungkinan manggil
4. buat atribut summon active.  
*/