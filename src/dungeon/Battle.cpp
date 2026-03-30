#include "../../include/Battle.hpp"

Battle::Battle() = default;

// Parameterized constructor
Battle::Battle(std::vector<Unit*> all, std::vector<Unit*> mob)
    : begAllies(all), begEnemies(mob), curAllies(all), curEnemies(mob) {
}

// Destructor
Battle::~Battle() {}

// Getters
vector<Unit*> Battle::getBeginningAllies(){
    return begAllies;
}

vector<Unit*> Battle::getBeginningEnemies(){
    return begEnemies;
}

vector<Unit*> Battle::getCurrentAllies(){
    return curAllies;
}

vector<Unit*> Battle::getCurrentEnemies(){
    return curEnemies;
}

queue<Unit*> Battle::getTurnQueue(){
    return turnQueue;
}

// Setters
void Battle::setBeginningAllies(vector<Unit*> all){
    begAllies = all;
}

void Battle::setBeginningEnemies(vector<Unit*> m){
    begEnemies = m;
}

void Battle::setCurrentAllies(vector<Unit*> all){
    curAllies = all;
}

void Battle::setCurrentEnemies(vector<Unit*> m){
    begEnemies = m;
}

void Battle::setTurnQueue(queue<Unit*> q){
    turnQueue = q;
}

// Turn queue
void Battle::addUnitBasedOnSpeed(queue<Unit*>& q, Unit* unit) {
    std::vector<Unit*> temp;

    // Transfer queue to vector
    while (!q.empty()) {
        temp.push_back(q.front());
        q.pop();
    }

    // Insert unit based on speed (descending order)
    auto it = std::find_if(temp.begin(), temp.end(), [unit](Unit* other) {
        return unit->getSpeed() > other->getSpeed(); // insert before slower units
    });

    temp.insert(it, unit);

    // Rebuild queue
    for (Unit* u : temp) {
        q.push(u);
    }
}

void Battle::addUnitToPosition(queue<Unit*>& q, Unit* unit, int pos) {
    std::vector<Unit*> temp;

    // Transfer queue to vector
    while (!q.empty()) {
        temp.push_back(q.front());
        q.pop();
    }

    // Clamp position to valid range
    if (pos < 0) pos = 0;
    if (pos > static_cast<int>(temp.size())) pos = temp.size();

    temp.insert(temp.begin() + pos, unit);

    // Rebuild queue
    for (Unit* u : temp) {
        q.push(u);
    }
}

void Battle::fastForwardUnit(queue<Unit*>& q, Unit* unit, int amount) {
    if (amount <= 0) return;

    vector<Unit*> temp;
    int index = -1;

    // Transfer queue to vector and locate unit
    while (!q.empty()) {
        Unit* current = q.front();
        q.pop();
        temp.push_back(current);

        if (current == unit && index == -1) {
            index = static_cast<int>(temp.size()) - 1;
        }
    }

    if (index == -1) return; // Not found

    // Special case: if it's already at the front, clone to second position
    if (index == 0 || index == 1) {
        temp.insert(temp.begin() + (index + 1), unit);
    } else {
        int newPos = std::max(0, index - amount);
        temp.erase(temp.begin() + index);
        temp.insert(temp.begin() + newPos, unit);
    }

    // Rebuild queue
    for (Unit* u : temp) {
        q.push(u);
    }
}

// Other helpers
bool Battle::unitInAllies(vector<Unit*> vu, Unit* u) {
    for (Unit* ally : vu) {
        if (ally == u) {
            return true;
        }
    }
    return false;
}

bool Battle::unitInEnemies(vector<Unit*> vu, Unit* u) {
    for (Unit* enemy : vu) {
        if (enemy == u) {
            return true;
        }
    }
    return false;
}

// Battle operations
int Battle::battleStart(Character* car, bool isDoubleDungeon, double multiplier, int chamberNo){
    initializeBattleQueue();
    BattleUI::activeAlly = curAllies;
    BattleUI::activeEnemies = curEnemies;
    BattleUI::chamberMultiplier = multiplier;
    BattleUI::chamberNo =  chamberNo;
    BattleUI::isDoubleDungeon = isDoubleDungeon;
    BattleUI::que = turnQueue;

    while (!BattleUI::activeAlly.empty() && !BattleUI::activeEnemies.empty() && unitInAllies(BattleUI::activeAlly, car)){
        Unit* currentUnit = BattleUI::que.front();
        if (unitInAllies(BattleUI::activeAlly, currentUnit)){
            if (Character* c = dynamic_cast<Character*>(currentUnit)){
                int res = BattleUI::playerTurn(c);
                if (res == 1){
                    return 1;
                }
            }
            if (Ally* a = dynamic_cast<Ally*>(currentUnit)){
                bool res = BattleUI::companionTurn(car, a);
                if (res){
                    return 1;
                }
            }
        } else if (unitInEnemies(BattleUI::activeEnemies, currentUnit)){
            Mob* m = dynamic_cast<Mob*>(currentUnit);
            bool res = BattleUI::mobTurn(car, m);
            if (res){
                return 1;
            }
        } else {
            cout << "Error: unit not in enemies nor in allies" << endl;
            return 1;
        }
        BattleUI::que.pop();

        // remove dead units from queue
        int n = BattleUI::que.size();
        for (int i = 0; i < n; ++i) {
            Unit* u = BattleUI::que.front();
            BattleUI::que.pop();
            if (unitInAllies(BattleUI::activeAlly, u) || unitInEnemies(BattleUI::activeEnemies, u)) {
                BattleUI::que.push(u);
            }
        }

        // add alive unit back to queue
        if (unitInAllies(BattleUI::activeAlly, currentUnit) || unitInEnemies(BattleUI::activeEnemies, currentUnit)) {
            BattleUI::que.push(currentUnit);
        }
    }

    if (BattleUI::activeAlly.empty()){
        // player loses
        return 1;
    } else if (BattleUI::activeEnemies.empty()){
        // player wins
        return 0;
    } else {
        // error 
        return 1;
    }
}

void Battle::initializeBattleQueue(){
    vector<Unit*> s = begAllies;
    s.insert(s.end(), begEnemies.begin(), begEnemies.end()); 

    std::sort(s.begin(), s.end(), [](Unit* a, Unit* b) {
        return a->getSpeed() > b->getSpeed();
    });

    while (!s.empty()) {
        turnQueue.push(s.back());
        s.pop_back();
    }
}