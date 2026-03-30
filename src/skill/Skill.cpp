#include <cstdlib>
#include <map>
#include <string>
#include "../../include/Skill.hpp"
#include "../../include/Effect.hpp"
// #include "../../include/GameState.hpp"
using namespace std;

// ==================== Base Skill Class ====================
Skill::Skill()
    : skillID(0), skillName(""), manaCost(0), masteryCost(0), delay(0), targetType(""), description("") {}

Skill::Skill(int id, string name, int mana, int mastery, int delay, string target, string description)
: skillID(id), skillName(name), manaCost(mana), masteryCost(mastery), delay(delay),
    targetType(target), description(description) {}

Skill::Skill(int id, string name, int mana, int mastery, int delay, string target, string description, 
        vector<int> sadv, vector<int> sprereq, map<string, double> cMods, map<string, double> tMods, map<Effect*, double> eff) :
    skillID(id), skillName(name), manaCost(mana), masteryCost(mastery), targetType(target), description(description)
{
    this->skillAdv = sadv;
    this->skillPrereq = sprereq;
    this->casterMods = cMods;
    this->targetMods = tMods;
    for (auto& [effectPtr, prob] : eff) {
        if (effectPtr) {
            Effect* newEffect = new Effect(*effectPtr); 
            this->effects[newEffect] = prob;
        }
    }
}

Skill::Skill(const Skill& other)
: skillID(other.skillID), skillName(other.skillName), manaCost(other.manaCost),
    masteryCost(other.masteryCost), delay(other.delay), targetType(other.targetType),
    description(other.description), skillAdv(other.skillAdv), skillPrereq(other.skillPrereq),
    casterMods(other.casterMods), targetMods(other.targetMods), effects(other.effects) {}

// Destructor
Skill::~Skill() {}

// Getter implementations
int Skill::getSkillID() const {
    return skillID;
}

string Skill::getSkillName() const {
    return skillName;
}

int Skill::getManaCost() const {
    return manaCost;
}

int Skill::getMasteryCost() const {
    return masteryCost;
}

int Skill::getDelay() const {
    return delay;
}

string Skill::getTargetType() const {
    return targetType;
}

string Skill::getDescription() const {
    return description;
}

vector<int>& Skill::getSkillAdv() {
    return skillAdv;
}

vector<int>& Skill::getSkillPrereq() {
    return skillPrereq;
}

map<string, double>& Skill::getCasterMods() {
    return casterMods;
}

map<string, double>& Skill::getTargetMods() {
    return targetMods;
}

map<Effect*, double>& Skill::getSkillEffects() {
    return effects;
}

void Skill::displayInfo(){
    cout << "ID      : " << getSkillID() << endl;
    cout << "Name    : " << getSkillName() << endl;
    cout << "Effects : ";
    
    map<Effect*, double>& effects = getSkillEffects();
    if(effects.size()==0){
        cout << "-" << endl;
    } else{
        cout << endl;
        int i = 1;
        for(auto it=effects.begin();it!=effects.end();it++){
            cout << "  " << i << ". " << it->first->getName() << " (" << it->second * 100 << "%)" << endl;
            cout << "  " << "   " << it->first->getDescription() << endl;
            i++;
        }
    }

    vector<int>& prereq = getSkillPrereq();
    cout << "Skill prerequisite : ";
    if(prereq.size()==0){
        cout << " - " << endl;
    } else{
        for(int i=0;i<prereq.size();i++){
            if(i>0) cout << ", ";
            cout << prereq[i];
        }
        cout << endl;
    }

    vector<int>& adv = getSkillAdv();
    cout << "Skill Advancements : ";
    if(adv.size()==0){
        cout << " - " << endl;
    } else{
        for(int i=0;i<adv.size();i++){
            if(i>0) cout << ", ";
            cout << adv[i];
        }
        cout << endl;
    }
}

// Setter implementations
void Skill::setSkillID(int id) {
    skillID = id;
}

void Skill::setSkillName(string name) {
    skillName = name;
}

void Skill::setManaCost(int mana) {
    manaCost = mana;
}

void Skill::setMasteryCost(int mastery) {
    masteryCost = mastery;
}

void Skill::setDelay(int del) {  
    delay = del;
}

void Skill::setTargetType(string type) {
    targetType = type;
}

void Skill::setDescription(string desc) {
    description = desc;
}

// STL attribute setters
void Skill::setSkillAdv(const vector<int>& sadv) {
    skillAdv = sadv;
}

void Skill::setSkillPrereq(const vector<int>& sprereq) {
    skillPrereq = sprereq;
}

void Skill::setCasterMods(const map<string, double>& cMods) {
    casterMods = cMods;
}

void Skill::setTargetMods(const map<string, double>& tMods) {
    targetMods = tMods;
}

void Skill::setEffectsAssign(const map<Effect*, double>& eff) {
    effects = eff; 
}

vector<bool> Skill::applySkillEffect(Unit* user, Unit* target){
    vector<bool> res;

    for (auto& pr : effects) {
        Effect* eff = pr.first;
        double prob = pr.second;           
        double  r = static_cast<double>(std::rand()) / RAND_MAX; 
        bool applied = (r < prob);
        res.push_back(applied);

        if (applied) {
            pr.first->attach(*user, *target);
        }
    }

    return res;
}

void Skill::setEffectsCopy(const map<Effect*, double>& eff) {
    for (auto& [effPtr, prob] : eff) {
        if (effPtr) {
            Effect* newEffect = new Effect(*effPtr); // deep copy each Effect
            effects[newEffect] = prob;
        }
    }
}