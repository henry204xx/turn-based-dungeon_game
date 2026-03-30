#include "../../include/EffectObserver.hpp"

void EffectObserver::applyEffectBeginningTurn(vector<Unit*>& curUnits){
    for (auto unit : curUnits){
        for (auto value : unit->getActiveEffects()){
            value->beforeTurnApply();
        }
    }
}

void EffectObserver::applyEffectAfterTurn(Unit* unit){
    auto& effects = unit->getActiveEffects();
    for (auto value : unit->getActiveEffects()){
        value->afterTurnApply();
    }
    
    for (size_t i = effects.size(); i-- > 0; ) {
        UnitEffect* value = effects[i];

        if (auto* tb = dynamic_cast<TurnBasedEffect*>( value->getEffect() )) {
            tb->remove(
                *value->getUser(),
                *value->getTarget(),
                value->getRemainingDuration()
            );
        }
        else {
            value->getEffect()->remove(
                *value->getUser(),
                *value->getTarget()
            );
        }
    }
}