#include "../../../include/Character.hpp"
      
Mage :: Mage() : Character(), extraMana(0) {} 
Mage::Mage(string name, int maxHP, int regenHP, int maxMP, int regenMP, int atk, Stats stats, int extraMana)
    : Character(name, maxHP, regenHP, maxMP, regenMP, atk, stats), extraMana(extraMana) {}
Mage :: Mage(string name, int maxHP, int regenHP, int maxMP, int regenMP, int atk, Stats stats, 
           int level, int exp, int mastery, int gold, int extraMana)
    : Character(name, maxHP, regenHP, maxMP, regenMP, atk, stats, level, exp, mastery, gold), extraMana(extraMana) {}

Mage::Mage(const Mage& other)
    : Character(other), extraMana(other.extraMana) {}

Mage :: ~Mage(){}

//getter setter
int Mage :: getExtraMana() const {return extraMana;}
void Mage :: setExtraMana(int amount){extraMana = amount;}

//override
int Mage::attack(Unit& u) {
    if (currentMana + extraMana > maxMana){
        currentMana = maxMana;
    } else {
        currentMana += extraMana;
    }
    return Character::attack(u);
}

void Mage::useSkill(int skillIndex, Unit& target) {
    if (skillIndex < 0 || skillIndex >= skills.size()) {
        throw out_of_range("Skill index tidak valid.");
    }

    Skill* skill = skills[skillIndex];
    if (!skill) {
        throw runtime_error("Skill tidak tersedia.");
    }

    // Mage dapat pengurangan biaya mana sebesar 20%
    int manaCost = static_cast<int>(skill->getManaCost() * 0.8);
    if (getCurrentMana() < manaCost) {
        throw runtime_error("Mana tidak mencukupi setelah diskon untuk menggunakan skill: " + skill->getSkillName());
    }

    skill->useSkill(this, &target);
    setCurrentMana(getCurrentMana() - manaCost);

    //Mage memberikan bonus damage tambahan berdasarkan INT
    int bonus = static_cast<int>(getIntelligence() * 0.2);
    target.takeDamage(bonus);
}

void Mage::levelUp() {
    Character::levelUp();
    stats.setIntelligence(stats.getIntelligence() + 4);      
}