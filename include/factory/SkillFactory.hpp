#ifndef SKILLFACTORY_HPP
#define SKILLFACTORY_HPP

#include "../Skill.hpp"

class SkillFactory {
    public:
        static Skill* createSkill(
            const string& type,
            int id,
            const string& name,
            int manaCost,
            int masteryCost,
            int delay,
            const string& targetType,
            const string& description,
            int typeModifier,
            const vector<int>& skillAdv,
            const vector<int>& skillPrereq,
            const map<string, double>& casterMod,
            const map<string, double>& targetMod,
            const map<Effect*, double>& eff
        ) {
            Skill* entry = nullptr;
    
            if (type == "Damage") {
                entry = new DamageSkill(id, name, manaCost, masteryCost, delay, targetType, description, typeModifier);
            } else if (type == "Heal") {
                entry = new HealSkill(id, name, manaCost, masteryCost, delay, targetType, description, typeModifier);
            } else if (type == "Turn") {
                entry = new TurnSkill(id, name, manaCost, masteryCost, delay, targetType, description, typeModifier);
            } else { // Default to ModSkill
                entry = new ModSkill(id, name, manaCost, masteryCost, delay, targetType, description);
            }
    
            if (entry) {
                entry->setSkillAdv(skillAdv);
                entry->setSkillPrereq(skillPrereq);
                entry->setCasterMods(casterMod);
                entry->setTargetMods(targetMod);
                entry->setEffectsAssign(eff);
            }
    
            return entry;
        }
    };
#endif