#ifndef DUNGEON_HPP
#define DUNGEON_HPP

#include "Chamber.hpp"
#include "Character.hpp"
#include "Battle.hpp"
#include <utility>
#include <queue>
#include <exception>
using namespace std;

class Dungeon {
private:
    int requiredLevel;
    int entryCost;
    int numberOfChambers;
    bool doubleDungeon;
    double difficultyScaling;
    pair<int, int> mobLevelRange;
    queue<Chamber*> chambers;

public:
    Dungeon();
    Dungeon(int requiredLevel, int entryCost, int numberOfChambers, bool doubleDungeon,
        double difficultyScaling, pair<int, int> mobLevelRange);
    ~Dungeon();

    // Getters
    int getRequiredLevel() const;
    int getEntryCost() const;
    int getNumberOfChambers() const;
    bool isDoubleDungeon() const;
    double getDifficultyScaling() const;
    pair<int, int> getMobLevelRange() const;
    const queue<Chamber*>& getChambers() const;

    // Setters
    void setRequiredLevel(int level);
    void setEntryCost(int cost);
    void setNumberOfChambers(int chambers);
    void setDoubleDungeon(bool dd);
    void setDifficultyScaling(double scaling);
    void setMobLevelRange(pair<int, int> range);
    void setChambers(const queue<Chamber*>& newChambers);

    // Dungeon operations
    void generateChambers(map<string, Mob*> mobPool);
    bool startDungeon(Character* c);

    static Dungeon createDungeonFromChoice(int choice);
};

#endif