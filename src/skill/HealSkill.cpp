#include "../../include/Skill.hpp"
#include "../../include/Effect.hpp"
#include "../../include/Unit.hpp"

// ==================== Heal Skill Class ====================
HealSkill::HealSkill():Skill(){heal=0;}
HealSkill::HealSkill(int id, string name, int mana, int mastery, int delay, string target, string description, int heal): 
    Skill(id, name, mana, mastery, delay, target, description, {}, {}, {}, {}, {}), heal(heal){}
HealSkill::HealSkill(int id, string name, int mana, int mastery, int delay, string target, string description, int heal,
    vector<int> sadv, vector<int> sprereq, map<string, double> cMods, map<string, double> tMods, map<Effect*, double> eff)
    : Skill(id, name, mana, mastery, delay, target, description, sadv, sprereq, cMods, tMods, {}) // base Skill init first
{
    this->heal = heal;
    for (auto& [effectPtr, prob] : eff) {
        if (effectPtr) {
            Effect* newEffect = new Effect(*effectPtr);
            this->effects[newEffect] = prob;
        }
    }
}

HealSkill::HealSkill(const HealSkill &other)
:Skill(other){this->heal = other.heal;}
HealSkill::~HealSkill(){}

int HealSkill::getSkillHeal(){return this->heal;}
void HealSkill::setSkillHeal(int heal){this->heal = heal;}

int HealSkill::useSkill(Unit* user, Unit* target){
    int finalHeal = heal;
    // target modifier
    if(targetMods.count("currenthealth")!=0){finalHeal += target->getCurrentHealth()*targetMods["currenthealth"];}
    if(targetMods.count("maxhealth")!=0){finalHeal += target->getMaxHealth()*targetMods["maxhealth"];}
    if(targetMods.count("healthregen")!=0){finalHeal += target->getHealthRegen()*targetMods["healthregen"];}
    
    if(targetMods.count("currentmana")!=0){finalHeal += target->getCurrentMana()*targetMods["currentmana"];}
    if(targetMods.count("maxmana")!=0){finalHeal += target->getMaxMana()*targetMods["maxhealth"];}
    if(targetMods.count("manaregen")!=0){finalHeal += target->getManaRegen()*targetMods["manaregen"];}

    if(targetMods.count("attackdamage")!=0){finalHeal += target->getAttackDamage()*targetMods["attackdamage"];}
    if(targetMods.count("strength")!=0){finalHeal += target->getStrength()*targetMods["strength"];}
    if(targetMods.count("intelligence")!=0){finalHeal += target->getIntelligence()*targetMods["intelligence"];}
    if(targetMods.count("agility")!=0){finalHeal += target->getAgility()*targetMods["agility"];}
    if(targetMods.count("defense")!=0){finalHeal += target->getDefense()*targetMods["defense"];}
    if(targetMods.count("speed")!=0){finalHeal += target->getSpeed()*targetMods["speed"];}
    
    // user modifier
    if(casterMods.count("currenthealth")!=0){finalHeal += user->getCurrentHealth()*casterMods["currenthealth"];}
    if(casterMods.count("maxhealth")!=0){finalHeal += user->getMaxHealth()*casterMods["maxhealth"];}
    if(casterMods.count("healthregen")!=0){finalHeal += user->getHealthRegen()*casterMods["healthregen"];}
    
    if(casterMods.count("currentmana")!=0){finalHeal += user->getCurrentMana()*casterMods["currentmana"];}
    if(casterMods.count("maxmana")!=0){finalHeal += user->getMaxMana()*casterMods["maxhealth"];}
    if(casterMods.count("manaregen")!=0){finalHeal += user->getManaRegen()*casterMods["manaregen"];}

    if(casterMods.count("attackdamage")!=0){finalHeal += user->getAttackDamage()*casterMods["attackdamage"];}
    if(casterMods.count("strength")!=0){finalHeal += user->getStrength()*casterMods["strength"];}
    if(casterMods.count("intelligence")!=0){finalHeal += user->getIntelligence()*casterMods["intelligence"];}
    if(casterMods.count("agility")!=0){finalHeal += user->getAgility()*casterMods["agility"];}
    if(casterMods.count("defense")!=0){finalHeal += user->getDefense()*casterMods["defense"];}
    if(casterMods.count("speed")!=0){finalHeal += user->getSpeed()*casterMods["speed"];}

    target->setCurrentHealth(target->getCurrentHealth() + finalHeal);

    // applying effects
    for(auto it=effects.begin(); it!=effects.end();it++){
        int randomNumber = rand() % 101; // 0-100, inklusif
        if(randomNumber <= (it->second)*100){
            UnitEffect* ue = new UnitEffect(it->first, user, target, (it->first)->getDelay(), (it->first)->getDuration());
            target->addEffect(ue); 
        }
    }
}