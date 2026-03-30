#include "../../include/Skill.hpp"
#include "../../include/Effect.hpp"
#include "../../include/Unit.hpp"

// ==================== Mod Skill Class ====================
ModSkill::ModSkill():Skill(){}
ModSkill::ModSkill(int id, string name, int mana, int mastery, int delay, string target, string description): 
    Skill(id, name, mana, mastery, delay, target, description, {}, {}, {}, {}, {}){}
ModSkill::ModSkill(int id, string name, int mana, int mastery, int delay, string target, string description,
    vector<int> sadv, vector<int> sprereq, map<string, double> cMods, map<string, double> tMods, map<Effect*, double> eff)
    : Skill(id, name, mana, mastery, delay, target, description, sadv, sprereq, cMods, tMods, {}) // base Skill init first
{
    for (auto& [effectPtr, prob] : eff) {
        if (effectPtr) {
            Effect* newEffect = new Effect(*effectPtr);
            this->effects[newEffect] = prob;
        }
    }
}

ModSkill::ModSkill(const ModSkill &other)
:Skill(other){}
ModSkill::~ModSkill(){}

int ModSkill::useSkill(Unit* user, Unit* target){
    // applying effects
    for(auto it=effects.begin(); it!=effects.end();it++){
        int randomNumber = rand() % 101; // 0-100, inklusif
        if(randomNumber <= (it->second)*100){
            UnitEffect* ue = new UnitEffect(it->first, user, target, (it->first)->getDelay(),(it->first)->getDuration());
            target->addEffect(ue); 
        }
    }
}