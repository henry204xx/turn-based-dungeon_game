#include "../../include/Chamber.hpp"
#include <cstdlib>  
#include <utility>  
#include <vector>
#include <queue>

using namespace std;

// Default constructor
Chamber::Chamber()
    : lastChamber(false), difficultyModifier(1.0), mobLevelRange({1, 1}) {}

// Parameterized constructor
Chamber::Chamber(bool lastChamber, bool doubleDungeon, double difficultyModifier, pair<int, int> mobLevelRange)
    : lastChamber(lastChamber), doubleDungeon(doubleDungeon),
      difficultyModifier(difficultyModifier),
      mobLevelRange(mobLevelRange) {
    // Optionally generate mobs here if logic is known
}

// Destructor
Chamber::~Chamber() {
    for (Mob* mob : mobs) {
        delete mob;
    }
}

// Getters
bool Chamber::isLastChamber() const {
    return lastChamber;
}

bool Chamber::isDoubleDungeon() const {
    return doubleDungeon;
}

double Chamber::getDifficultyModifier() const {
    return difficultyModifier;
}

pair<int, int> Chamber::getMobLevelRange() const {
    return mobLevelRange;
}

const vector<Mob*>& Chamber::getMobs() const {
    return mobs;
}

// Setters
void Chamber::isLastChamber(bool last) {
    lastChamber = last;
}

void Chamber::setDoubleDungeon(bool dd) {
    doubleDungeon = dd;
}

void Chamber::setDifficultyModifier(double modifier) {
    difficultyModifier = modifier;
}

void Chamber::setMobLevelRange(pair<int, int> range) {
    mobLevelRange = range;
}

void Chamber::setMobs(const vector<Mob*>& newMobs) {
    mobs = newMobs;
}

// Chamber operations
void Chamber::generateMobs(map<string, Mob*> mobPool){
    int r = rand() % 5 + 1;

    vector<Mob*> bossPool;
    vector<Mob*> normalPool;

    // Separate the boss and normal mobs
    for (const auto& entry : mobPool) {
        if (entry.second->isBossMob())
            bossPool.push_back(entry.second);
        else
            normalPool.push_back(entry.second);
    }

    if (isLastChamber()) {
        // Guaranteed boss
        if (!bossPool.empty()) {
            int index = rand() % bossPool.size();
            
            Mob* entry = new Mob(*bossPool[index]);
            entry->multiplyMobStats(difficultyModifier);
            int target = mobLevelRange.first + (rand() % (mobLevelRange.second - mobLevelRange.first + 1));
            entry->levelTo(target);

            mobs.push_back(entry);
        }

        // Add r-1 more mobs (10% chance of boss)
        for (int i = 1; i < r; ++i) {
            bool addBoss = (rand() % 100) < 10; // 10% chance boss
            if (addBoss && !bossPool.empty()) {
                int index = rand() % bossPool.size();

                Mob* entry = new Mob(*bossPool[index]);
                entry->multiplyMobStats(difficultyModifier);
                int target = mobLevelRange.first + (rand() % (mobLevelRange.second - mobLevelRange.first + 1));
                entry->levelTo(target);

                mobs.push_back(entry);
            } else if (!normalPool.empty()) {
                int index = rand() % normalPool.size();
                
                Mob* entry = new Mob(*normalPool[index]);
                entry->multiplyMobStats(difficultyModifier);
                int target = mobLevelRange.first + (rand() % (mobLevelRange.second - mobLevelRange.first + 1));
                entry->levelTo(target);

                mobs.push_back(entry);
            }
        }
    } else {
        // No guaranteed boss
        for (int i = 0; i < r; ++i) {
            bool addBoss = (rand() % 100) < 10; // 10% chance boss
            if (addBoss && !bossPool.empty()) {
                int index = rand() % bossPool.size();
                
                Mob* entry = new Mob(*bossPool[index]);
                entry->multiplyMobStats(difficultyModifier);
                int target = mobLevelRange.first + (rand() % (mobLevelRange.second - mobLevelRange.first + 1));
                entry->levelTo(target);

                mobs.push_back(entry);
            } else if (!normalPool.empty()) {
                int index = rand() % normalPool.size();
                
                Mob* entry = new Mob(*normalPool[index]);
                entry->multiplyMobStats(difficultyModifier);
                int target = mobLevelRange.first + (rand() % (mobLevelRange.second - mobLevelRange.first + 1));
                entry->levelTo(target);

                mobs.push_back(entry);
            }
        }
    }
}
