#ifndef EFFECTFACTORY_HPP
#define EFFECTFACTORY_HPP

#include "../Effect.hpp"

class EffectFactory {
    public:
        static Effect* createEffect(const string& type, const string& name, const string& desc,
                                    int delay, int duration,
                                    map<string, double> effectorMod,
                                    map<string, double> targetMod) {
            if (type == "Single") {
                return new Effect(name, desc, delay, duration, effectorMod, targetMod);
            } else {
                return new TurnBasedEffect(name, desc, delay, duration, effectorMod, targetMod);
            }
        }
};

#endif