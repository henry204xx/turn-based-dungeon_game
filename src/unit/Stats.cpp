#include "../../include/Stats.hpp"

Stats::Stats() : strength(0), intelligence(0), agility(0), defense(0), speed(0) {}

Stats::Stats(int str, int intl, int agi, int def, int spd)
    : strength(str), intelligence(intl), agility(agi), defense(def), speed(spd) {}

Stats :: Stats(const Stats& other)
    : strength(other.strength), intelligence(other.intelligence), agility(other.agility), defense(other.defense), speed(other.speed) {}

Stats::~Stats() {}

bool Stats::operator==(Stats const& o) const {
    return
        strength     == o.strength
     && intelligence == o.intelligence
     && agility      == o.agility
     && defense      == o.defense
     && speed        == o.speed;
}

Stats Stats::operator+(Stats const& o) const {
    return Stats{
        strength   + o.strength,
        intelligence + o.intelligence,
        agility     + o.agility,
        defense     + o.defense,
        speed       + o.speed
    };
}

//Getter
int Stats :: getStrength() const {return strength;}
int Stats :: getIntelligence() const {return intelligence;}
int Stats :: getAgility() const {return agility;}
int Stats :: getDefense() const {return defense;}
int Stats :: getSpeed() const {return speed;}

//Setter
void Stats :: setStrength(int str) {strength = str;}
void Stats :: setIntelligence(int intl) {intelligence = intl;}
void Stats :: setAgility(int agi) {agility = agi;}
void Stats :: setDefense(int def) {defense = def;}
void Stats :: setSpeed(int spd) {speed = spd;}
