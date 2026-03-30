#include "../../include/Effect.hpp"
#include "../../include/Unit.hpp"

#include <iostream>
#include <vector>
#include <cmath>
using namespace std;

Effect::Effect(){
    name = "Template";
    description = "Template";
    delay = 0;
    duration = 0;
}

Effect::Effect(
    string name, 
    string description, 
    int delay, 
    int duration, 
    map<string, double> effectorMod, 
    map<string, double> targetMod
)
{
    this->name = name;
    this->description = description;
    this->delay = delay;
    this->duration = duration;
    this->effectorMod = effectorMod;
    this->targetMod = targetMod;
};

Effect::Effect(const Effect& other){
    this->name = other.name;
    this->description = other.description;
    this->delay = other.delay;
    this->duration = other.duration;
    this->effectorMod = other.effectorMod;
    this->targetMod = other.targetMod;
}

Effect::~Effect(){}

// ================== GETTER ==================
string Effect::getName(){return this->name;}
string Effect::getDescription(){return this->description;}
int Effect::getDelay(){return this->delay;}
int Effect::getDuration(){return this->duration;}
map<string, double>& Effect::getEffectorMods(){return this->effectorMod;}
map<string, double>& Effect::getTargetMods(){return this->targetMod;}


// ================== SETTER ==================
void Effect::setName(string name){this->name = name;}
void Effect::setDescription(string description){this->name = name;}
void Effect::setDelay(int delay){this->delay = delay;}
void Effect::setDuration(int duration){this->duration = duration;}

void Effect::attach(Unit& user, Unit& target){
    UnitEffect* ue = new UnitEffect(this, &user, &target, delay, duration);
    target.addEffect(ue);
}

void Effect::apply(Unit& user, Unit& target){
    // from target attr
    if(targetMod.count("mana")!=0){target.setCurrentMana(target.getCurrentMana() + targetMod["mana"]);}
    if(targetMod.count("attack")!=0){target.setAttackDamage(target.getAttackDamage() + targetMod["attack"]);}
    if(targetMod.count("power")!=0){target.setStrength(target.getStrength() + targetMod["strength"]);}
    if(targetMod.count("intelligence")!=0){target.setIntelligence(target.getIntelligence() + targetMod["intelligence"]);}
    if(targetMod.count("agility")!=0){target.setAgility(target.getAgility() + targetMod["agility"]);}
    if(targetMod.count("armor")!=0){target.setDefense(target.getDefense() + targetMod["armor"]);}

    if(targetMod.count("mana%")!=0){target.setCurrentMana(target.getCurrentMana() * (1+targetMod["mana%"]));}
    if(targetMod.count("attack%")!=0){target.setAttackDamage(target.getAttackDamage() * (1+targetMod["attack%"]));}
    if(targetMod.count("power%")!=0){target.setStrength(target.getStrength() * (1+targetMod["strength%"]));}
    if(targetMod.count("intelligence%")!=0){target.setIntelligence(target.getIntelligence() * (1+targetMod["intelligence%"]));}
    if(targetMod.count("agility%")!=0){target.setAgility(target.getAgility() * (1+targetMod["agility%"]));}
    if(targetMod.count("armor%")!=0){target.setDefense(target.getDefense() * (1+targetMod["armor%"]));}

    if(targetMod.count("stun")!=0){target.setStatus("Stun");}
    if(targetMod.count("cure")!=0){target.setStatus("Normal");}

    // from user attr
    if(effectorMod.count("mana")!=0){target.setCurrentMana(user.getCurrentMana() + effectorMod["mana"]);}
    if(effectorMod.count("attack")!=0){target.setAttackDamage(user.getAttackDamage() + effectorMod["attack"]);}
    if(effectorMod.count("power")!=0){target.setStrength(user.getStrength() + effectorMod["strength"]);}
    if(effectorMod.count("intelligence")!=0){target.setIntelligence(user.getIntelligence() + effectorMod["intelligence"]);}
    if(effectorMod.count("agility")!=0){target.setAgility(user.getAgility() + effectorMod["agility"]);}
    if(effectorMod.count("armor")!=0){target.setDefense(user.getDefense() + effectorMod["armor"]);}

    if(effectorMod.count("mana%")!=0){target.setCurrentMana(user.getCurrentMana() * (1+effectorMod["mana%"]));}
    if(effectorMod.count("attack%")!=0){target.setAttackDamage(user.getAttackDamage() * (1+effectorMod["attack%"]));}
    if(effectorMod.count("power%")!=0){target.setStrength(user.getStrength() * (1+effectorMod["strength%"]));}
    if(effectorMod.count("intelligence%")!=0){target.setIntelligence(user.getIntelligence() * (1+effectorMod["intelligence%"]));}
    if(effectorMod.count("agility%")!=0){target.setAgility(user.getAgility() * (1+effectorMod["agility%"]));}
    if(effectorMod.count("armor%")!=0){target.setDefense(user.getDefense() * (1+effectorMod["armor%"]));}
}

void Effect::applyHealth(Unit& user, Unit& target){
    if(targetMod.count("health")!=0){target.setCurrentHealth(target.getCurrentHealth() + targetMod["health"]);}
    if(targetMod.count("health%")!=0){target.setCurrentHealth(target.getCurrentHealth() * (1+targetMod["health%"]));}
    if(effectorMod.count("health")!=0){target.setCurrentHealth(user.getCurrentHealth() + effectorMod["health"]);}
    if(effectorMod.count("health%")!=0){target.setCurrentHealth(user.getCurrentHealth() * (1+effectorMod["health%"]));}
}

void Effect::remove(Unit& user, Unit& target){
    // from target attr
    if(targetMod.count("mana%")!=0){target.setCurrentMana(target.getCurrentMana() / (1+targetMod["mana%"]));}
    if(targetMod.count("attack%")!=0){target.setAttackDamage(target.getAttackDamage() / (1+targetMod["attack%"]));}
    if(targetMod.count("power%")!=0){target.setStrength(target.getStrength() / (1+targetMod["strength%"]));}
    if(targetMod.count("intelligence%")!=0){target.setIntelligence(target.getIntelligence() / (1+targetMod["intelligence%"]));}
    if(targetMod.count("agility%")!=0){target.setAgility(target.getAgility() / (1+targetMod["agility%"]));}
    if(targetMod.count("armor%")!=0){target.setDefense(target.getDefense() / (1+targetMod["armor%"]));}
    
    if(targetMod.count("mana")!=0){target.setCurrentMana(target.getCurrentMana() - targetMod["mana"]);}
    if(targetMod.count("attack")!=0){target.setAttackDamage(target.getAttackDamage() - targetMod["attack"]);}
    if(targetMod.count("power")!=0){target.setStrength(target.getStrength() - targetMod["strength"]);}
    if(targetMod.count("intelligence")!=0){target.setIntelligence(target.getIntelligence() - targetMod["intelligence"]);}
    if(targetMod.count("agility")!=0){target.setAgility(target.getAgility() - targetMod["agility"]);}
    if(targetMod.count("armor")!=0){target.setDefense(target.getDefense() - targetMod["armor"]);}

    if(targetMod.count("stun")!=0){
        if(target.getStatus() == "Stun") target.setStatus("Normal");
    }

    // from user attr
    // user
    if(effectorMod.count("mana%")!=0){target.setCurrentMana(user.getCurrentMana() / (1+effectorMod["mana%"]));}
    if(effectorMod.count("attack%")!=0){target.setAttackDamage(user.getAttackDamage() / (1+effectorMod["attack%"]));}
    if(effectorMod.count("power%")!=0){target.setStrength(user.getStrength() / (1+effectorMod["strength%"]));}
    if(effectorMod.count("intelligence%")!=0){target.setIntelligence(user.getIntelligence() / (1+effectorMod["intelligence%"]));}
    if(effectorMod.count("agility%")!=0){target.setAgility(user.getAgility() / (1+effectorMod["agility%"]));}
    if(effectorMod.count("armor%")!=0){target.setDefense(user.getDefense() / (1+effectorMod["armor%"]));}
    
    if(effectorMod.count("mana")!=0){target.setCurrentMana(user.getCurrentMana() - effectorMod["mana"]);}
    if(effectorMod.count("attack")!=0){target.setAttackDamage(user.getAttackDamage() - effectorMod["attack"]);}
    if(effectorMod.count("power")!=0){target.setStrength(user.getStrength() - effectorMod["strength"]);}
    if(effectorMod.count("intelligence")!=0){target.setIntelligence(user.getIntelligence() - effectorMod["intelligence"]);}
    if(effectorMod.count("agility")!=0){target.setAgility(user.getAgility() - effectorMod["agility"]);}
    if(effectorMod.count("armor")!=0){target.setDefense(user.getDefense() - effectorMod["armor"]);}
}

TurnBasedEffect::TurnBasedEffect():Effect(){}

TurnBasedEffect::TurnBasedEffect(
    string name, 
    string description, 
    int delay, 
    int duration, 
    map<string, double> effectorMod, 
    map<string, double> targetMod):
    Effect(name, 
        description, 
        delay, 
        duration, 
        effectorMod, 
        targetMod
    ){}

TurnBasedEffect::TurnBasedEffect(const TurnBasedEffect &other)
:Effect(other){}

TurnBasedEffect::~TurnBasedEffect(){}

void TurnBasedEffect::apply(Unit& user, Unit& target, int remainingDuration){
    for (int i = 0; i < (duration-remainingDuration+1); i++){
        Effect::apply(user, target);
    }
}

void TurnBasedEffect::remove(Unit& user, Unit& target, int remainingDuration){
    for (int i = 0; i < (duration-remainingDuration+1); i++){
        Effect::remove(user, target);
    }
}

void TurnBasedEffect::attach(Unit& user, Unit& target){
    Effect::attach(user, target);
}

UnitEffect::UnitEffect(Effect* e, Unit* u, Unit* t, int remainingDelay, int remainingDuration)
:effect(e), user(u), target(t), remainingDelay(remainingDelay), remainingDuration(remainingDuration){};

void UnitEffect::beforeTurnApply(){
    if (TurnBasedEffect* tb = dynamic_cast<TurnBasedEffect*>(effect)){
        tb->apply(*user, *target, remainingDuration);
    } else {
        effect->apply(*user, *target);
    }
}

void UnitEffect::afterTurnApply(){
    // bedain effect sama turn-based effect
    if (remainingDelay <= 0){
        if (TurnBasedEffect* tb = dynamic_cast<TurnBasedEffect*>(effect)){
            effect->applyHealth(*user, *target);
        } else {
            if (user == target){
                if (remainingDuration > effect->getDuration()){
                    effect->applyHealth(*user, *target);
                }
            } else {
                if (remainingDuration == effect->getDuration()){
                    effect->applyHealth(*user, *target);
                }
            }
        }
    }

    remainingDuration--;
    if(remainingDuration == 0){
        effect->remove(*user, *target);
    }

    if (remainingDelay > 0){
        remainingDelay--;
    }
}

Effect* UnitEffect::getEffect() const {
    return effect;
}

Unit* UnitEffect::getUser() const {
    return user;
}

Unit* UnitEffect::getTarget() const {
    return target;
}

int UnitEffect::getRemainingDelay() const {
    return remainingDelay;
}

int UnitEffect::getRemainingDuration() const {
    return remainingDuration;
}

// Setters
void UnitEffect::setEffect(Effect* eff) {
    effect = eff;
}

void UnitEffect::setUser(Unit* u) {
    user = u;
}

void UnitEffect::setTarget(Unit* t) {
    target = t;
}

void UnitEffect::setRemainingDelay(int rd) {
    remainingDelay = rd;
}

void UnitEffect::setRemainingDuration(int rd) {
    remainingDuration = rd;
}


// ================== HARDCODED EFFECT ==================

Cleanse::Cleanse():Effect(){
    name = "Cleanse";
    description = "Remove all active effects on a unit";
}

void Cleanse::apply(Unit& user, Unit& target){
    //dynamic cast
    vector<UnitEffect*> effects = target.getActiveEffects();
    for(int i=0;i<effects.size();i++){
        target.removeEffect(effects[i]->getEffect()->getName());
    }
}

Disable::Disable(int duration):Effect(){
    name = "Disable";
    description = "Disable a unit's skills";
    this->duration = duration;
}

void Disable::apply(Unit& user, Unit& target){
    skills = target.getSkills();
    for(int i=0;i<skills.size();i++){
        target.removeSkill(skills[i]->getSkillName());
    }
}

void Disable::remove(Unit& user, Unit& target){
    for(int i=0;i<skills.size();i++){
        target.addSkill(skills[i]);
    }
}

SoulSiphonLifeSteal::SoulSiphonLifeSteal(int damage):Effect(){
    name = "Soul Siphon's Life Steal";
    description = "Healing the user's HP for 30% of Soul Siphon's damage";
    duration = 1;
    this->damage = damage;
}

void SoulSiphonLifeSteal::apply(Unit& user, Unit& target){
    user.setCurrentHealth(user.getCurrentHealth() + 0.3 * damage);
}

Rage::Rage():Effect(){
    name = "Rage";
    description = "Increasing every stats to be 1.5x it's original value";
    duration = -999;
}

void Rage::apply(Unit& user, Unit& target){
    user.setCurrentHealth(user.getCurrentHealth()*1.5);
    user.setMaxHealth(user.getMaxHealth()*1.5);
    user.setHealthRegen(user.getHealthRegen()*1.5);
    user.setCurrentMana(user.getCurrentMana()*1.5);
    user.setMaxMana(user.getMaxMana()*1.5);
    user.setManaRegen(user.getManaRegen()*1.5);
    user.setAttackDamage(user.getAttackDamage()*1.5);
    user.setStrength(user.getStrength()*1.5);
    user.setIntelligence(user.getIntelligence()*1.5);
    user.setAgility(user.getAgility()*1.5);
    user.setDefense(user.getDefense()*1.5);
    user.setSpeed(user.getSpeed()*1.5);
}