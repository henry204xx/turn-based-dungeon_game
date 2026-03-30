#ifndef EFFECTOBSERVER_HPP
#define EFFECTOBSERVER_HPP

#include <vector>
#include "Unit.hpp"
#include "Mob.hpp"
#include "Character.hpp"
#include "Ally.hpp"
using namespace std;

class EffectObserver{
    public:
        static void applyEffectBeginningTurn(vector<Unit*>& curUnits);
        static void applyEffectAfterTurn(Unit* unit); 
};

#endif