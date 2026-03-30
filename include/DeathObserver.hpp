#ifndef DEATHOBSERVER_HPP
#define DEATHOBSERVER_HPP

#include <vector>
#include <algorithm>
#include "Unit.hpp"
#include "Mob.hpp"
#include "Character.hpp"
#include "Ally.hpp"
using namespace std;

class DeathObserver{
    public:
        static bool checkDeath(vector<Unit*>& vu, Unit* u);
};

#endif