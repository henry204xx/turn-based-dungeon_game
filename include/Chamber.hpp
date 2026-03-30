#ifndef CHAMBER_HPP
#define CHAMBER_HPP

#include "Mob.hpp"
#include "GameState.hpp"
#include <queue>
#include <random>
using namespace std;

class Chamber {
private:
    bool lastChamber;
    bool doubleDungeon;
    double difficultyModifier;
    pair<int, int> mobLevelRange;
    vector<Mob*> mobs;

public:
    // Standard class methods
    Chamber();
    Chamber(bool lastChamber, bool doubleDungeon, double difficultyModifier, pair<int, int> mobLevelRange);
    ~Chamber();

    // Getters
    bool isLastChamber() const;
    bool isDoubleDungeon() const;
    double getDifficultyModifier() const;
    pair<int, int> getMobLevelRange() const;
    const vector<Mob*>& getMobs() const;

    // Setters
    void isLastChamber(bool last);
    void setDoubleDungeon(bool dd);
    void setDifficultyModifier(double difficultyModifier);
    void setMobLevelRange(pair<int, int> mobLevelRange);
    void setMobs(const vector<Mob*>& mobs);

    // Chamber operations
    void generateMobs(map<string, Mob*> mobPool);
};

#endif