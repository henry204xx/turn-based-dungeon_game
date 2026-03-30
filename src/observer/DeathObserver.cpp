#include "../../include/DeathObserver.hpp"

bool DeathObserver::checkDeath(vector<Unit*>& vu, Unit* u){
    if (u->getCurrentHealth() <= 0) {
        auto it = find(vu.begin(), vu.end(), u);
        if (it != vu.end()) {
            vu.erase(it);
        }
        return true;  
    }
    return false;  
}