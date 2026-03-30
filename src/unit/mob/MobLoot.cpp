#include "../../../include/Mob.hpp"

MobLoot::MobLoot() {
    item = nullptr;
    probability = 0.0f;
}

MobLoot::MobLoot(IItem* item, double prob) {
    this->item = item;
    this->probability = prob;
}

MobLoot::MobLoot(const MobLoot& other) {
    item = other.item;
    probability = other.probability;
}

// Getters
IItem* MobLoot::getItem() const {
    return item;
}

double MobLoot::getProbability() const {
    return probability;
}

// Setters
void MobLoot::setItem(IItem* i) {
    item = i;
}

void MobLoot::setProbability(double prob) {
    probability = prob;
}