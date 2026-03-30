#include "../../include/Dungeon.hpp"

// Basic class methods
Dungeon::Dungeon():requiredLevel(0), entryCost(0), numberOfChambers(1), difficultyScaling(1), mobLevelRange({0,10}){}

Dungeon::Dungeon(int requiredLevel, int entryCost, int numberOfChambers, bool doubleDungeon,
    double difficultyScaling, pair<int, int> mobLevelRange)
    :requiredLevel(requiredLevel), entryCost(entryCost), numberOfChambers(numberOfChambers), doubleDungeon(doubleDungeon), difficultyScaling(difficultyScaling), mobLevelRange(mobLevelRange){}

Dungeon::~Dungeon(){}

// Getters
int Dungeon::getRequiredLevel() const {
    return requiredLevel;
}

int Dungeon::getEntryCost() const {
    return entryCost;
}

int Dungeon::getNumberOfChambers() const {
    return numberOfChambers;
}

bool Dungeon::isDoubleDungeon() const {
    return doubleDungeon;
}

double Dungeon::getDifficultyScaling() const {
    return difficultyScaling;
}

pair<int, int> Dungeon::getMobLevelRange() const {
    return mobLevelRange;
}

const queue<Chamber*>& Dungeon::getChambers() const {
    return chambers;
}

// Setters
void Dungeon::setRequiredLevel(int level) {
    requiredLevel = level;
}

void Dungeon::setEntryCost(int cost) {
    entryCost = cost;
}

void Dungeon::setNumberOfChambers(int count) {
    numberOfChambers = count;
}

void Dungeon::setDoubleDungeon(bool dd){
    doubleDungeon = dd;
}

void Dungeon::setDifficultyScaling(double scaling) {
    difficultyScaling = scaling;
}

void Dungeon::setMobLevelRange(pair<int, int> range) {
    mobLevelRange = range;
}

void Dungeon::setChambers(const queue<Chamber*>& newChambers) {
    // Clean up existing chambers
    while (!chambers.empty()) {
        delete chambers.front();
        chambers.pop();
    }
    chambers = newChambers; // shallow copy — be careful
}

// Dungeon operations
void Dungeon::generateChambers(map<string, Mob*> mobPool) {   
    for (int i = 0; i < numberOfChambers; i++){
        if (i == numberOfChambers-1){
            Chamber* entry = new Chamber(true, doubleDungeon, difficultyScaling + 0.02 * i, mobLevelRange);
            entry->generateMobs(mobPool);
            chambers.push(entry);
        } else {
            Chamber* entry = new Chamber(false, doubleDungeon, difficultyScaling + 0.02 * i, mobLevelRange);
            entry->generateMobs(mobPool);
            chambers.push(entry);
        }
    }
}

bool Dungeon::startDungeon(Character* c) {
    if (!c) return false;

    int chamberNo = 1;

    // 1) Iterate through each Chamber
    while (!chambers.empty()) {
        Chamber* ch = chambers.front();
        chambers.pop();

        vector<Unit*> allies;
        allies.push_back(static_cast<Unit*>(c));

        vector<Unit*> enemies;
        for (Mob* m : ch->getMobs()) {
            enemies.push_back(static_cast<Unit*>(m));
        }

        Battle battle(allies, enemies);
        int result = battle.battleStart(c, doubleDungeon, ch->getDifficultyModifier(), chamberNo);

        // 3) result == 0 means “victory, keep going”
        //    result == 1 (or any non-zero) means “failed, stop dungeon”
        if (result != 0) {
            return false;
        }

        ++chamberNo;
    }
    
    bool ddRes = true;
    if (! doubleDungeon) {
        double r = static_cast<double>(std::rand()) / RAND_MAX;
        if (r < 0.05) {
            Dungeon d(*this);

            d.setDoubleDungeon(true);
            d.setDifficultyScaling(this->difficultyScaling * 2.0);

            auto [minLv, maxLv] = this->mobLevelRange;
            int newMin = static_cast<int>(std::round(minLv * 1.5));
            d.setMobLevelRange({ newMin, newMin + 10 });


            BattleUI::showSlowMessageBox({
                "The dungeon exit starts to glow red and while dissipating.",
                "Slowly the dungeon exit disappeared and your surrounding changed",
                "Your entered a double dungeon",
                "You feel the overwhelming strength of the monsters in this dungeon is unlike the ones in the dungeon before",
                "Press ENTER to continue"
            });
            ddRes = d.startDungeon(c);
        }
    }

    return ddRes;
}

Dungeon Dungeon::createDungeonFromChoice(int choice){
    Dungeon d;
    if (choice == 1){ // S DUNGEON
        d = Dungeon(85, 1000, 6, false, 0.5, {90, 100});
    } else if (choice == 2){ // A DUNGEON
        d = Dungeon(65, 500, 5, false, 0.4, {70, 90});
    } else if (choice == 3){ // B DUNGEON
        d = Dungeon(45, 300, 4, false, 0.3, {50, 70});
    } else if (choice == 4){ // C DUNGEON
        d = Dungeon(20, 150, 3, false, 0.2, {25, 50});
    } else if (choice == 5){ // D DUNGEON
        d = Dungeon(10, 0, 2, false, 0.1, {10, 25});
    } else if (choice == 6){ // E DUNGEON
        d = Dungeon(0, 0, 1, false, 0, {0, 10});
    } else if (choice == 7){ // Special DUNGEON
        d = Dungeon(0, 0, 6, false, -0.5, {0, 100});
    } else { // default
        d = Dungeon(0, 0, 1, false, 0, {0, 10});
    }
    return d;
}
