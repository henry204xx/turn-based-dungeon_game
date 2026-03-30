#include "../../include/Skill.hpp"
#include "../../include/Effect.hpp"
#include "../../include/Unit.hpp"

// ==================== Damage Skill Class ====================
DamageSkill::DamageSkill():Skill(){attack=0;}
DamageSkill::DamageSkill(int id, string name, int mana, int mastery, int delay, string target, string description, int attack): 
    Skill(id, name, mana, mastery, delay, target, description, {}, {}, {}, {}, {}), attack(attack) {}
DamageSkill::DamageSkill(int id, string name, int mana, int mastery, int delay, string target, string description, int attack,
    vector<int> sadv, vector<int> sprereq, map<string, double> cMods, map<string, double> tMods, map<Effect*, double> eff)
    : Skill(id, name, mana, mastery, delay, target, description, sadv, sprereq, cMods, tMods, {})
{
    this->attack = attack;
    for (auto& [effectPtr, prob] : eff) {
        if (effectPtr) {
            Effect* newEffect = new Effect(*effectPtr); 
            this->effects[newEffect] = prob;
        }
    }
}

DamageSkill::DamageSkill(const DamageSkill &other)
:Skill(other){this->attack = other.attack;}
DamageSkill::~DamageSkill(){}

int DamageSkill::getSkillAttack(){return this->attack;}
void DamageSkill::setSkillAttack(int attack){this->attack = attack;}

int DamageSkill::useSkill(Unit* user, Unit* target){
    int finalAttack = attack;
    // target modifier
    if(targetMods.count("currenthealth")!=0){finalAttack += target->getCurrentHealth()*targetMods["currenthealth"];}
    if(targetMods.count("maxhealth")!=0){finalAttack += target->getMaxHealth()*targetMods["maxhealth"];}
    if(targetMods.count("healthregen")!=0){finalAttack += target->getHealthRegen()*targetMods["healthregen"];}
    
    if(targetMods.count("currentmana")!=0){finalAttack += target->getCurrentMana()*targetMods["currentmana"];}
    if(targetMods.count("maxmana")!=0){finalAttack += target->getMaxMana()*targetMods["maxhealth"];}
    if(targetMods.count("manaregen")!=0){finalAttack += target->getManaRegen()*targetMods["manaregen"];}

    if(targetMods.count("attackdamage")!=0){finalAttack += target->getAttackDamage()*targetMods["attackdamage"];}
    if(targetMods.count("strength")!=0){finalAttack += target->getStrength()*targetMods["strength"];}
    if(targetMods.count("intelligence")!=0){finalAttack += target->getIntelligence()*targetMods["intelligence"];}
    if(targetMods.count("agility")!=0){finalAttack += target->getAgility()*targetMods["agility"];}
    if(targetMods.count("defense")!=0){finalAttack += target->getDefense()*targetMods["defense"];}
    if(targetMods.count("speed")!=0){finalAttack += target->getSpeed()*targetMods["speed"];}
    
    // user modifier
    if(casterMods.count("currenthealth")!=0){finalAttack += user->getCurrentHealth()*casterMods["currenthealth"];}
    if(casterMods.count("maxhealth")!=0){finalAttack += user->getMaxHealth()*casterMods["maxhealth"];}
    if(casterMods.count("healthregen")!=0){finalAttack += user->getHealthRegen()*casterMods["healthregen"];}
    
    if(casterMods.count("currentmana")!=0){finalAttack += user->getCurrentMana()*casterMods["currentmana"];}
    if(casterMods.count("maxmana")!=0){finalAttack += user->getMaxMana()*casterMods["maxhealth"];}
    if(casterMods.count("manaregen")!=0){finalAttack += user->getManaRegen()*casterMods["manaregen"];}

    if(casterMods.count("attackdamage")!=0){finalAttack += user->getAttackDamage()*casterMods["attackdamage"];}
    if(casterMods.count("strength")!=0){finalAttack += user->getStrength()*casterMods["strength"];}
    if(casterMods.count("intelligence")!=0){finalAttack += user->getIntelligence()*casterMods["intelligence"];}
    if(casterMods.count("agility")!=0){finalAttack += user->getAgility()*casterMods["agility"];}
    if(casterMods.count("defense")!=0){finalAttack += user->getDefense()*casterMods["defense"];}
    if(casterMods.count("speed")!=0){finalAttack += user->getSpeed()*casterMods["speed"];}

    target->setCurrentHealth(target->getCurrentHealth() - finalAttack);

    return finalAttack;
    // applying effects
    for(auto it=effects.begin(); it!=effects.end();it++){
        int randomNumber = rand() % 101; // 0-100, inklusif
        if(randomNumber <= (it->second)*100){
            UnitEffect* ue = new UnitEffect(it->first, user, target, (it->first)->getDelay(),(it->first)->getDuration());
            target->addEffect(ue); 
        }
    }
}