#ifndef BATTLE_HPP
#define BATTLE_HPP

#include <vector>
#include <queue>
#include <algorithm>

#include "Unit.hpp"
#include "Mob.hpp"
#include "Character.hpp"
#include "BattleUI.hpp"

using namespace std;

class Battle {
    private:
        vector<Unit*> begAllies; // includes character
        vector<Unit*> begEnemies;
        vector<Unit*> curAllies;
        vector<Unit*> curEnemies;
        queue<Unit*> turnQueue;

    public:
        // Classic class methods
        Battle();
        Battle(vector<Unit*> all, vector<Unit*> enem);
        ~Battle();

        // Getter
        vector<Unit*> getBeginningAllies();
        vector<Unit*> getBeginningEnemies();
        vector<Unit*> getCurrentAllies();
        vector<Unit*> getCurrentEnemies();
        queue<Unit*> getTurnQueue();

        // Setter
        void setBeginningAllies(vector<Unit*> all);
        void setBeginningEnemies(vector<Unit*> m);
        void setCurrentAllies(vector<Unit*> all);
        void setCurrentEnemies(vector<Unit*> m);
        void setTurnQueue(queue<Unit*> q);

        // Turnqueue
        static void addUnitBasedOnSpeed(queue<Unit*>& q, Unit* unit);
        static void addUnitToPosition(queue<Unit*>& q, Unit* unit, int pos);
        static void fastForwardUnit(queue<Unit*>& q, Unit* unit, int amount);

        // Additional helpers
        bool unitInAllies(vector<Unit*> vu, Unit* u);
        bool unitInEnemies(vector<Unit*> vu, Unit* u);

        // Battle Behaviors
        int battleStart(Character* car, bool isDoubleDungeon, double multiplier, int chamberNo);
        void initializeBattleQueue();
};

#endif