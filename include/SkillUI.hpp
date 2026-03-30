#ifndef SKILL_UI_HPP
#define SKILL_UI_HPP

#include <cstdlib>
#include <map>
#include <string>
#include "Skill.hpp"
#include "Effect.hpp"

class SkillUI{
public:
    void main(Character* character);
    void displayLearntSkill(Character* character);
    void displaySkillTree();
    void displaySkillInfo(int id);
    
    void skillAdvancementsInfo(Character* character);
    void advanceSkill(Character* character, int id);


    void help();

    // Helper
    vector<Skill*> findBaseSkill();
    void visualizeSkillTree(Skill* skill, int arentID, string prefix, bool isLast);
    void printHeader();
    void deleteOutdatedPrereq(Character* character, Skill* skill);
};

#endif