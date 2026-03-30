#include "../../../include/Character.hpp"

Character :: Character() : Unit(), level(1), exp(0), mastery(0), gold(0) {}
Character :: Character(string name, int maxHP, int regenHP, int maxMP, int regenMP, int atk, Stats stats)
    : Unit(name, maxHP, regenHP, maxMP, regenMP, atk, stats), level(1), exp(0), mastery(0), gold(0){}
Character :: Character(string name, int maxHP, int regenHP, int maxMP, int regenMP, int atk, Stats stats, 
                    int level, int exp, int mastery, int gold) 
    : Unit(name, maxHP, regenHP, maxMP, regenMP, atk, stats), level(level), exp(exp), mastery(mastery), gold(gold) {}
Character :: Character(const Character &other)
    : Unit(other.name, other.maxHealth, other.healthRegen, other.maxMana, other.manaRegen, other.attackDamage, other.stats), level(other.level), exp(other.exp), mastery(other.mastery), gold(other.gold),
      cInv(other.cInv), qInv(other.qInv), gear(other.gear){}
Character :: ~Character(){}

// Getter
int Character :: getLevel() const{return level;}
int Character :: getExp() const{return exp;}
int Character :: getMastery() const{return mastery;}
int Character :: getGold() const{return gold;}
ConsumableInventory* Character :: getConsumableInventory(){ return cInv; }
EquipmentInventory* Character :: getEquipmentInventory(){ return qInv; }
Equipment&  Character ::getEquipment(){ return gear; }

// Setter
void Character::addExp(int amount) {
    exp += amount;
}

// Setter
void Character :: addMastery(int amount){mastery += amount;}
void Character :: addGold(int amount){gold += amount;}

void Character :: spendGold(int amount){gold -= amount;}

void Character :: setConsumableInventory(ConsumableInventory* ci){cInv = ci;}
void Character :: setEquipmentInventory(EquipmentInventory* ei){qInv = ei;}
void Character :: setEquipment(Equipment e){gear = e;}
void Character :: setLevel(int l){level = l;}
void Character :: setExp(int e){exp = e;}
void Character :: setMastery(int m){mastery = m;}
void Character :: setGold(int g){gold = g;}

//equip and effect
//mempertimbangkan efek dari item dalam karakter
void Character::applyEquipmentEffects() {
    for (EquipmentItem* eq : {
        gear.getWeapon(),
        gear.getHeadArmor(),
        gear.getBodyArmor(),
        gear.getLegArmor(),
        gear.getPendant()
    }) {
        if (!eq) continue;
        for (int i = 0; i < 3; ++i) {
            Effect* e = eq->getEquipmentEffectsbyIndex(i);
            if (e) {
                UnitEffect* ue = new UnitEffect(e, this, this, e->getDelay(), e->getDuration());
                addEffect(ue);
            }
        }
    }
}

void Character::equipWeapon(EquipmentItem* w) {
    gear.setWeapon(w);
    for (int i = 0; i < 3; ++i) {
        Effect* e = w->getEquipmentEffectsbyIndex(i);
        if (e) {
            UnitEffect* ue = new UnitEffect(e, this, this, e->getDelay(), e->getDuration());
            addEffect(ue);
        }
    }
}

void Character::equipPendant(EquipmentItem* p) {
    gear.setPendant(p);
    for (int i = 0; i < 3; ++i) {
        Effect* e = p->getEquipmentEffectsbyIndex(i);
        if (e) {
            UnitEffect* ue = new UnitEffect(e, this, this, e->getDelay(), e->getDuration());
            addEffect(ue);
        }
    }
}

void Character::useSkill(int skillIndex, Unit& target) {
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

    // Eksekusi skill
    skill->useSkill(this, &target);

    // Kurangi mana
    setCurrentMana(getCurrentMana() - manaCost);
}

int Character::attack(Unit& u) {
    return attackDamage + stats.getStrength();
}

void Character::levelUp() {
    exp = exp % (level * 100); 
    level += 1;
    if (level % 5 == 0){
        mastery++;
    }
    
    // Base ditambah 2% ganti tambah 2.
    int prevAtt;
    if (level <= 2){
        prevAtt = getStrength();
    } else {
        prevAtt = static_cast<int>(std::round(stats.getStrength() + (level - 2) * 3.54));
    }
    int plusAtt = static_cast<int>(std::round(stats.getStrength() + (level - 1) * 3.54)) - prevAtt;
    if (plusAtt < 0){
        plusAtt = 3;
    }
    stats.setStrength(stats.getStrength() + plusAtt);   
    stats.setIntelligence(stats.getIntelligence() + 4);

    int prevAgi;
    if (level <= 2){
        prevAgi = stats.getAgility();
    } else {
        double rawAgility = 0.07007 * std::pow(level-1, 1.5) + 9.9299;
        prevAgi = static_cast<int>(std::round(rawAgility));
    }
    double newAgi = 0.07007 * std::pow(level, 1.5) + 9.9299;
    int newAgiInt = static_cast<int>(std::round(newAgi));
    int plusAgi = newAgiInt - prevAgi;
    if (plusAgi < 0){
        plusAgi = 1;
    }
    stats.setAgility(stats.getAgility() + plusAgi);
    stats.setDefense(stats.getDefense() + 1);
    stats.setSpeed(stats.getSpeed() + 1);

    // Health and Mana
    int prevHealth;
    if (level <= 2){
        prevHealth = getMaxHealth();
    } else {
        prevHealth = static_cast<int>(std::round(getMaxHealth() + (level - 2) * 9.09));
    }
    int plusHealth = static_cast<int>(std::round(getMaxHealth() + (level - 1) * 9.09)) - prevHealth; 
    if (plusHealth < 0){
        plusHealth = 9;
    }
    setMaxHealth(getMaxHealth() + plusHealth);   
    setMaxMana(getMaxMana() + 2);       
}


// Unlock skill
void Character::unlockSkill(const Skill& skill, int masteryCost) {
    if (getMastery() < masteryCost) {
        throw runtime_error("Mastery tidak mencukupi untuk membuka skill: " + skill.getSkillName());
    }

    addMastery(-masteryCost);

    Skill* newSkill = nullptr;

    if (const DamageSkill* s = dynamic_cast<const DamageSkill*>(&skill)) {
        newSkill = new DamageSkill(*s);
    } 
    else if (const HealSkill* s = dynamic_cast<const HealSkill*>(&skill)) {
        newSkill = new HealSkill(*s);
    } 
    else if (const ModSkill* s = dynamic_cast<const ModSkill*>(&skill)) {
        newSkill = new ModSkill(*s);
    } 
    else if (const TurnSkill* s = dynamic_cast<const TurnSkill*>(&skill)) {
        newSkill = new TurnSkill(*s);
    } 
    else {
        throw runtime_error("Tipe skill tidak diketahui.");
    }

    addSkill(newSkill);
}

