#include "../../include/Skill.hpp"
#include "../../include/Effect.hpp"
#include "../../include/Unit.hpp"

// ==================== Turn Skill Class ====================

TurnSkill::TurnSkill():Skill(){amount=0;}
TurnSkill::TurnSkill(int id, string name, int mana, int mastery, int delay, string target, string description, int amount): 
    Skill(id, name, mana, mastery, delay, target, description, {}, {}, {}, {}, {}), amount(amount){}
TurnSkill::TurnSkill(int id, string name, int mana, int mastery, int delay, string target, string description, int amount,
    vector<int> sadv, vector<int> sprereq, map<string, double> cMods, map<string, double> tMods, map<Effect*, double> eff)
    : Skill(id, name, mana, mastery, delay, target, description, sadv, sprereq, cMods, tMods, {}) // base Skill init first
{
    this->amount = amount;
    for (auto& [effectPtr, prob] : eff) {
        if (effectPtr) {
            Effect* newEffect = new Effect(*effectPtr);
            this->effects[newEffect] = prob;
        }
    }
}
TurnSkill::TurnSkill(const TurnSkill &other) 
    : Skill(other) // call Skill copy constructor
{
    this->amount = other.amount;
    for (auto& [effectPtr, prob] : other.effects) {
        if (effectPtr) {
            Effect* newEffect = new Effect(*effectPtr);
            this->effects[newEffect] = prob;
        }
    }
}
TurnSkill::~TurnSkill(){}
int TurnSkill::getSkillAmount(){return amount;}
void TurnSkill::setSkillAmount(int am){amount = am;}
int TurnSkill::useSkill(Unit* user, Unit* target){
    /**
     * @todo TODO BANG GHIFARY
     */
    cout << user->getName() << endl;
}