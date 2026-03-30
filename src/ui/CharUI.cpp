#include "../../include/CharUI.hpp"

const string CharUI::RESET = "\033[0m";
const string CharUI::BOLD = "\033[1m";
const string CharUI::RED = "\033[31m";
const string CharUI::GREEN = "\033[32m";
const string CharUI::YELLOW = "\033[33m";
const string CharUI::BLUE = "\033[34m";
const string CharUI::MAGENTA = "\033[35m";
const string CharUI::CYAN = "\033[36m";
const string CharUI::ITALIC = "\033[3m";

void CharUI::displayCharacterInfoMain(const Character& character){
    UIHelper::clear();
    displayCharacterInfo(character);
    cout << '|' << string(148, ' ') << '|' << endl;
    cout << '|' << UIHelper::centerString("Press ENTER to continue.", 148) << '|' << endl;
    cout << '|' << string(148, ' ') << '|' << endl;
    cout << '+' << string(148, '-') << '+' << endl;
    char ch;
    do {
        ch = UIHelper::getInput();
    } while (ch != '\n');
}
void CharUI::displayUnitInfo(const Unit& unit) {
    const int contentWidth = 148;
    const int barWidth = 50;

    cout << '+' << string(contentWidth, '=') << '+' << endl;
    cout << '|' << string(contentWidth, ' ') << '|' << endl;
    cout << '|' << ' ' << BOLD + CYAN << UIHelper::centerString("✦ UNIT INFORMATION ✦", contentWidth-2) << RESET << ' ' << '|' << endl;
    cout << '|' << string(contentWidth, ' ') << '|' << endl;
    cout << '+' << string(contentWidth, '=') << '+' << endl;

    cout << "| " << BOLD + YELLOW << "Name   : " << RESET << unit.getName() << string(contentWidth - 10 - UIHelper::visualLength(unit.getName()), ' ') << "|" << endl;
    
    cout << "| " << BOLD + YELLOW << "Status : " << RESET << unit.getStatus() << string(contentWidth - 10 - UIHelper::visualLength(unit.getStatus()), ' ') << "|" << endl;
    cout << '+' << string(contentWidth, '-') << '+' << endl;

    cout << "| " << BOLD + RED << "HP     : " << RESET << unit.getCurrentHealth() << "/" << unit.getMaxHealth()
         << string(contentWidth - 11 - UIHelper::visualLength(to_string(unit.getCurrentHealth()) + to_string(unit.getMaxHealth())), ' ') << "|" << endl;

    string hpBar = "[";
    int filledHP = (unit.getMaxHealth() > 0) ? (unit.getCurrentHealth() * 50 / unit.getMaxHealth()) : 0;
    
    for (int i = 0; i < 50; ++i) {
        hpBar += (i < filledHP ? GREEN + "█" + RESET : " ");
    }
    hpBar += "]";

    cout << "| " << hpBar << string(contentWidth - 1 - UIHelper::visualLength(hpBar), ' ') << "|" << endl;
    cout << "| " << ITALIC + RED << "(+" << RESET << unit.getHealthRegen() << ITALIC + RED << " / turn)" << RESET
        << string(contentWidth - 11 - UIHelper::visualLength(to_string(unit.getHealthRegen())), ' ') << "|" << endl;

    cout << "| " << BOLD + BLUE << "MP     : " << RESET << unit.getCurrentMana() << "/" << unit.getMaxMana()
         << string(contentWidth - 11 - UIHelper::visualLength(to_string(unit.getCurrentMana()) + to_string(unit.getMaxMana())), ' ') << "|" << endl;
    
    int filledMP = unit.getMaxMana() > 0 ? (unit.getCurrentMana() * barWidth / unit.getMaxMana()) : 0;

    string mpBar ="[";
    for (int i = 0; i < barWidth; ++i) {
        mpBar += (i < filledMP ? BLUE + "█" + RESET : " ");
    }
    mpBar+="]";

    cout << "| " << mpBar << string(contentWidth - 1 - UIHelper::visualLength(mpBar), ' ') << "|" << endl;
    cout << "| " << ITALIC + BLUE << "(+" << RESET << unit.getManaRegen() << ITALIC + BLUE << " / turn)" << RESET
         << string(contentWidth - 11 - UIHelper::visualLength(to_string(unit.getManaRegen())), ' ') << "|" << endl;

    cout << "| " << BOLD + YELLOW << "Attack : " << RESET << unit.getAttackDamage()
         << string(contentWidth - 10 - UIHelper::visualLength(to_string(unit.getAttackDamage())), ' ') << "|" << endl;
    cout << '+' << string(contentWidth, '-') << '+' << endl;

    cout << '|' << ' ' << BOLD + MAGENTA << UIHelper::centerString("[ STATS ]", contentWidth-2) << RESET << ' ' << "|" << endl;

    string statsLine = BOLD + RED + "STR:" + RESET + to_string(unit.getStrength()) + "  " + 
                       BOLD + MAGENTA + "INT:" + RESET + to_string(unit.getIntelligence()) + "  " +
                       BOLD + GREEN + "AGI:" + RESET + to_string(unit.getAgility()) + "  " + 
                       BOLD + BLUE + "DEF:" + RESET + to_string(unit.getDefense()) + "  " +
                       BOLD + YELLOW + "SPD:" + RESET + to_string(unit.getSpeed());

    cout << "| " << statsLine << string(contentWidth - 1 - UIHelper::visualLength(statsLine), ' ') << "|" << endl;
    cout << '+' << string(contentWidth, '-') << '+' << endl;

    cout << '|' << ' ' << BOLD + CYAN << UIHelper::centerString("[ SKILLS ]", contentWidth-2) << RESET << ' ' << "|" << endl;

    const auto& skills = unit.getSkills();
    if (skills.empty()) {
        string noSkill = ITALIC + "(Tidak ada skills)" + RESET;
        cout << "| " << noSkill << string(contentWidth - 1 - UIHelper::visualLength(noSkill), ' ') << "|" << endl;
    } else {
        for (size_t i = 0; i < skills.size(); ++i) {
            Skill* skill = skills[i];
            string skillLine = CYAN + "• [" + to_string(i + 1) + "]" + RESET + " " +
                               BOLD + skill->getSkillName() + RESET + " " + BLUE + "(Mana: " + RESET + to_string(skill->getManaCost()) + BLUE + ")" + RESET;
            cout << "| " << skillLine << string(contentWidth - 1 - UIHelper::visualLength(skillLine), ' ') << "|" << endl;
        }
    }
    cout << '+' << string(contentWidth, '-') << '+' << endl;

    cout << '|' << ' ' << BOLD + MAGENTA << UIHelper::centerString("[ ACTIVE EFFECTS ]", contentWidth-2) << RESET << ' ' << "|" << endl;
    const auto& effects = unit.getActiveEffects();
    if (effects.empty()) {
        string noEffect = ITALIC + "(Tidak ada active effects)" + RESET;
        cout << "| " << noEffect << string(contentWidth - 1 - UIHelper::visualLength(noEffect), ' ') << "|" << endl;
    } else {
        for (UnitEffect* effect : effects) {
            if (effect && effect->getEffect()) {
                string effectLine = MAGENTA + "• " + RESET + BOLD + effect->getEffect()->getName() + RESET +
                                     " " + MAGENTA + "(" + RESET + to_string(effect->getEffect()->getDuration()) + MAGENTA + " turns)" + RESET;
                cout << "| " << effectLine << string(contentWidth - 1 - UIHelper::visualLength(effectLine), ' ') << "|" << endl;
            }
        }
    }
    cout << '+' << string(contentWidth, '=') << '+' << endl;
}

void CharUI::displayCharacterInfo(const Character& character) {
    displayUnitInfo(character);
    const int contentWidth = 148;
    const int barWidth = 50;
    
    cout << '|' << ' ' << BOLD + YELLOW << UIHelper::centerString("[ CHARACTER ATTRIBUTES ]" , contentWidth-2) << RESET << ' ' << '|' << endl;
 
    string classAttr;
    string classType;
    
    if (const Fighter* f = dynamic_cast<const Fighter*>(&character)) {
        classType = BOLD + RED + "Class: " + RESET + "Fighter";
        classAttr = YELLOW + "Block Chance: " + RESET + to_string(f->getBlockChance() * 100) + "%";
    } 
    else if (const Mage* m = dynamic_cast<const Mage*>(&character)) {
        classType = BOLD + BLUE + "Class: " + RESET + "Mage";
        classAttr = BLUE + "Extra Mana: " + RESET + to_string(m->getExtraMana());
    } 
    else if (const Assassin* a = dynamic_cast<const Assassin*>(&character)) {
        classType = BOLD + GREEN + "Class: " + RESET + "Assassin";
        classAttr = GREEN + "Crit Chance: " + RESET + to_string(a->getCriticalChance() * 100) + "%" + "  " + 
                    GREEN + "Crit Multiplier: " + RESET + to_string(a->getCriticalMultiplier()) + "x";
    } 
    else if (const Berserker* b = dynamic_cast<const Berserker*>(&character)) {
        classType = BOLD + RED + "Class: " + RESET + "Berserker";
        classAttr = RED + "Rage Multiplier: " + RESET + to_string(b->getRageMultiplier()) + "x";
    } 
    else if (const Necromancer* n = dynamic_cast<const Necromancer*>(&character)) {
        classType = BOLD + MAGENTA + "Class: " + RESET + "Necromancer";
        classAttr = n->getSummon() ? 
            MAGENTA + "Summon: " + RESET + n->getSummon()->getName() + "  " + 
            MAGENTA + "Chance: " + RESET + to_string(n->getSummonChance() * 100) + "%" :
            MAGENTA + "Summon: " + RESET + ITALIC + "None" + RESET;
    } else {
        classType = BOLD + CYAN + "Class: " + RESET + "Character";
        classAttr = ITALIC + "No class-specific attributes." + RESET;
    }
 
    cout << "| " << classType << string(contentWidth - 1 - UIHelper::visualLength(classType), ' ') << "|" << endl;
    cout << "| " << classAttr << string(contentWidth - 1 - UIHelper::visualLength(classAttr), ' ') << "|" << endl;
 
    string lvl = BOLD + CYAN + "Level: " + RESET + to_string(character.getLevel());
    string mst = BOLD + MAGENTA + "Mastery: " + RESET + to_string(character.getMastery());
    string gld = BOLD + YELLOW + "Gold: " + RESET + to_string(character.getGold());
    
    string misc = lvl + "  " + mst + "  " + gld;
    cout << "| " << misc << string(contentWidth - 1 - UIHelper::visualLength(misc), ' ') << "|" << endl;
 
    cout << '+' << string(contentWidth, '-') << '+' << endl;
    cout << '|' << ' ' << BOLD + GREEN << UIHelper::centerString("[ EXPERIENCE ]", contentWidth-2) << RESET << ' ' << '|' << endl;
    
    int currentExp = character.getExp();
    int expNeeded = character.getLevel() * 100;
    int expProgress = min(currentExp, expNeeded);
    
    string expText = BOLD + YELLOW + "EXP: " + RESET + 
                    to_string(currentExp) + "/" + to_string(expNeeded) + 
                    " (" + to_string(expProgress * 100 / max(1, expNeeded)) + "%)";
    
    cout << "| " << expText << string(contentWidth - 1 - UIHelper::visualLength(expText), ' ') << "|" << endl;
    
    int filledBlocks = (barWidth * expProgress) / max(1, expNeeded);
    
    string expBar = "[";
    for (int i = 0; i < barWidth; i++) {
        if (i < filledBlocks) {
            expBar += YELLOW + "█" + RESET;
        } else {
            expBar += " ";
        }
    }
    expBar += "]";
    
    cout << "| " << expBar << string(contentWidth - 1 - UIHelper::visualLength(expBar), ' ') << "|" << endl;
    cout << '+' << string(contentWidth, '=') << '+' << endl;
 }

 void CharUI::displayAllyInfo(const Ally& ally) {
    displayUnitInfo(ally);
    const int contentWidth = 148;
    const int barWidth = 50;
    
    cout << '|' << ' ' << BOLD + YELLOW << UIHelper::centerString("[ ALLY ATTRIBUTES ]" , contentWidth-2) << RESET << ' ' << '|' << endl;
 
    string lvl = BOLD + CYAN + "Level: " + RESET + to_string(ally.getLevel());
    cout << "| " << lvl << string(contentWidth - 1 - UIHelper::visualLength(lvl), ' ') << "|" << endl;
 
    cout << '+' << string(contentWidth, '-') << '+' << endl;
 }

void CharUI::displayMobInfo(Mob& mob) {
    const int contentWidth = 148;
    const int barWidth = 50;

    cout << '+' << string(contentWidth, '=') << '+' << endl;
    cout << '|' << string(contentWidth, ' ') << '|' << endl;
    string mobType = mob.isBossMob() ? "✦ BOSS MOB INFORMATION ✦" : "✦ MOB INFORMATION ✦";
    cout << '|' << ' ' << BOLD + RED << UIHelper::centerString(mobType, contentWidth-2) << RESET << ' ' << '|' << endl;
    cout << '|' << string(contentWidth, ' ') << '|' << endl;
    cout << '+' << string(contentWidth, '=') << '+' << endl;

    cout << "| " << BOLD + YELLOW << "Name   : " << RESET << mob.getName() << string(contentWidth - 10 - UIHelper::visualLength(mob.getName()), ' ') << "|" << endl;
    
    cout << "| " << BOLD + YELLOW << "Status : " << RESET << mob.getStatus() << string(contentWidth - 10 - UIHelper::visualLength(mob.getStatus()), ' ') << "|" << endl;
    cout << '+' << string(contentWidth, '-') << '+' << endl;

    cout << "| " << BOLD + RED << "HP     : " << RESET << mob.getCurrentHealth() << "/" << mob.getMaxHealth()
         << string(contentWidth - 11 - UIHelper::visualLength(to_string(mob.getCurrentHealth()) + to_string(mob.getMaxHealth())), ' ') << "|" << endl;

    string hpBar = "[";
    int filledHP = (mob.getMaxHealth() > 0) ? (mob.getCurrentHealth() * 50 / mob.getMaxHealth()) : 0;
    
    for (int i = 0; i < 50; ++i) {
        hpBar += (i < filledHP ? GREEN + "█" + RESET : " ");
    }
    hpBar += "]";

    cout << "| " << hpBar << string(contentWidth - 1 - UIHelper::visualLength(hpBar), ' ') << "|" << endl;
    cout << "| " << ITALIC + RED << "(+" << RESET << mob.getHealthRegen() << ITALIC + RED << " / turn)" << RESET
        << string(contentWidth - 11 - UIHelper::visualLength(to_string(mob.getHealthRegen())), ' ') << "|" << endl;

    cout << "| " << BOLD + BLUE << "MP     : " << RESET << mob.getCurrentMana() << "/" << mob.getMaxMana()
         << string(contentWidth - 11 - UIHelper::visualLength(to_string(mob.getCurrentMana()) + to_string(mob.getMaxMana())), ' ') << "|" << endl;
    
    int filledMP = mob.getMaxMana() > 0 ? (mob.getCurrentMana() * barWidth / mob.getMaxMana()) : 0;

    string mpBar ="[";
    for (int i = 0; i < barWidth; ++i) {
        mpBar += (i < filledMP ? BLUE + "█" + RESET : " ");
    }
    mpBar+="]";

    cout << "| " << mpBar << string(contentWidth - 1 - UIHelper::visualLength(mpBar), ' ') << "|" << endl;
    cout << "| " << ITALIC + BLUE << "(+" << RESET << mob.getManaRegen() << ITALIC + BLUE << " / turn)" << RESET
         << string(contentWidth - 11 - UIHelper::visualLength(to_string(mob.getManaRegen())), ' ') << "|" << endl;

    cout << "| " << BOLD + YELLOW << "Attack : " << RESET << mob.getAttackDamage()
         << string(contentWidth - 10 - UIHelper::visualLength(to_string(mob.getAttackDamage())), ' ') << "|" << endl;
    cout << '+' << string(contentWidth, '-') << '+' << endl;

    cout << '|' << ' ' << BOLD + MAGENTA << UIHelper::centerString("[ STATS ]", contentWidth-2) << RESET << ' ' << "|" << endl;

    string statsLine = BOLD + RED + "STR:" + RESET + to_string(mob.getStrength()) + "  " + 
                       BOLD + MAGENTA + "INT:" + RESET + to_string(mob.getIntelligence()) + "  " +
                       BOLD + GREEN + "AGI:" + RESET + to_string(mob.getAgility()) + "  " + 
                       BOLD + BLUE + "DEF:" + RESET + to_string(mob.getDefense()) + "  " +
                       BOLD + YELLOW + "SPD:" + RESET + to_string(mob.getSpeed());

    cout << "| " << statsLine << string(contentWidth - 1 - UIHelper::visualLength(statsLine), ' ') << "|" << endl;
    cout << '+' << string(contentWidth, '-') << '+' << endl;

    cout << '|' << ' ' << BOLD + CYAN << UIHelper::centerString("[ SKILLS ]", contentWidth-2) << RESET << ' ' << "|" << endl;

    const auto& skillProbs = mob.getSkills();
    if (skillProbs.empty()) {
        string noSkill = ITALIC + "(Tidak ada skills)" + RESET;
        cout << "| " << noSkill << string(contentWidth - 1 - UIHelper::visualLength(noSkill), ' ') << "|" << endl;
    } else {
        for (const auto& [skill, probability] : skillProbs) {
            if (skill) {
                string skillLine = CYAN + "• " + RESET + 
                                   BOLD + skill->getSkillName() + RESET + " " + 
                                   BLUE + "(Mana: " + RESET + to_string(skill->getManaCost()) + BLUE + ")" + RESET;
                cout << "| " << skillLine << string(contentWidth - 1 - UIHelper::visualLength(skillLine), ' ') << "|" << endl;
            }
        }
    }
    cout << '+' << string(contentWidth, '-') << '+' << endl;

    cout << '|' << ' ' << BOLD + MAGENTA << UIHelper::centerString("[ ACTIVE EFFECTS ]", contentWidth-2) << RESET << ' ' << "|" << endl;
    const auto& effects = mob.getActiveEffects();
    if (effects.empty()) {
        string noEffect = ITALIC + "(Tidak ada active effects)" + RESET;
        cout << "| " << noEffect << string(contentWidth - 1 - UIHelper::visualLength(noEffect), ' ') << "|" << endl;
    } else {
        for (UnitEffect* effect : effects) {
            if (effect && effect->getEffect()) {
                string effectLine = MAGENTA + "• " + RESET + BOLD + effect->getEffect()->getName() + RESET +
                                     " " + MAGENTA + "(" + RESET + to_string(effect->getEffect()->getDuration()) + MAGENTA + " turns)" + RESET;
                cout << "| " << effectLine << string(contentWidth - 1 - UIHelper::visualLength(effectLine), ' ') << "|" << endl;
            }
        }
    }
    
    cout << '+' << string(contentWidth, '=') << '+' << endl;
}

// void CharUI::displayBattle(const Character& character, const vector<Mob*>& mobs) {
//     const int contentWidth = 148;
    
//     cout << '+' << string(contentWidth, '=') << '+' << endl;
//     cout << '|' << ' ' << BOLD + RED << UIHelper::centerString("✦ BATTLE INFORMATION ✦", contentWidth-2) << RESET << ' ' << '|' << endl;
//     cout << '+' << string(contentWidth, '=') << '+' << endl;
    
//     cout << '|' << ' ' << BOLD + CYAN << UIHelper::centerString("[ YOUR CHARACTER ]", contentWidth-2) << RESET << ' ' << '|' << endl;
    
//     string playerInfo = BOLD + YELLOW + character.getName() + RESET + 
//                        " (Lv. " + to_string(character.getLevel()) + ") - " + 
//                        BOLD + (character.getStatus() == "Normal" ? GREEN : RED) + 
//                        character.getStatus() + RESET;
//     cout << "| " << playerInfo << string(contentWidth - 1 - UIHelper::visualLength(playerInfo), ' ') << "|" << endl;
    
//     int playerHpPercent = character.getMaxHealth() > 0 ? 
//                          (character.getCurrentHealth() * 100 / character.getMaxHealth()) : 0;
//     string hpText = BOLD + RED + "HP: " + RESET + 
//                    to_string(character.getCurrentHealth()) + "/" + 
//                    to_string(character.getMaxHealth()) + 
//                    " (" + to_string(playerHpPercent) + "%)";
    
//     cout << "| " << hpText;
    
//     int barWidth = 40;
//     int filledBlocks = (barWidth * playerHpPercent) / 100;
//     cout << " [";
//     for (int i = 0; i < barWidth; i++) {
//         if (i < filledBlocks) {
//             cout << GREEN + "█" + RESET;
//         } else {
//             cout << " ";
//         }
//     }
//     cout << "]" << string(contentWidth - hpText.length() - barWidth - 4, ' ') << "|" << endl;
    
//     int playerMpPercent = character.getMaxMana() > 0 ? 
//                          (character.getCurrentMana() * 100 / character.getMaxMana()) : 0;
//     string mpText = BOLD + BLUE + "MP: " + RESET + 
//                    to_string(character.getCurrentMana()) + "/" + 
//                    to_string(character.getMaxMana()) + 
//                    " (" + to_string(playerMpPercent) + "%)";
    
//     cout << "| " << mpText;
    
//     filledBlocks = (barWidth * playerMpPercent) / 100;
//     cout << " [";
//     for (int i = 0; i < barWidth; i++) {
//         if (i < filledBlocks) {
//             cout << BLUE + "█" + RESET;
//         } else {
//             cout << " ";
//         }
//     }
//     cout << "]" << string(contentWidth - mpText.length() - barWidth - 4, ' ') << "|" << endl;
    
//     cout << '+' << string(contentWidth, '-') << '+' << endl;
    
//     cout << '|' << ' ' << BOLD + RED << UIHelper::centerString("[ ENEMIES ]", contentWidth-2) << RESET << ' ' << '|' << endl;
    
//     if (mobs.empty()) {
//         string noMobs = ITALIC + "(No enemies present)" + RESET;
//         cout << "| " << noMobs << string(contentWidth - 1 - UIHelper::visualLength(noMobs), ' ') << "|" << endl;
//     } else {
//         int mobCount = min(5, static_cast<int>(mobs.size()));
        
//         for (int i = 0; i < mobCount; i++) {
//             Mob* mob = mobs[i];
//             if (!mob) continue;
            
//             string mobPrefix = "[" + to_string(i + 1) + "] ";
//             string mobInfo = BOLD + (mob->isBossMob() ? RED : YELLOW) + mobPrefix + mob->getName() + RESET + 
//                            " (Lv. " + to_string(mob->getLevel()) + ")" + 
//                            (mob->isBossMob() ? BOLD + RED + " [BOSS]" + RESET : "") + 
//                            " - " + BOLD + (mob->getStatus() == "Normal" ? GREEN : RED) + 
//                            mob->getStatus() + RESET;
                           
//             cout << "| " << mobInfo << string(contentWidth - 1 - UIHelper::visualLength(mobInfo), ' ') << "|" << endl;
            
//             int mobHpPercent = mob->getMaxHealth() > 0 ? 
//                               (mob->getCurrentHealth() * 100 / mob->getMaxHealth()) : 0;
            
//             string hpMobText = RED + "HP: " + RESET + 
//                               to_string(mob->getCurrentHealth()) + "/" + 
//                               to_string(mob->getMaxHealth()) + 
//                               " (" + to_string(mobHpPercent) + "%)";
            
//             cout << "|   " << hpMobText;
            
//             filledBlocks = (barWidth * mobHpPercent) / 100;
//             cout << " [";
//             for (int j = 0; j < barWidth; j++) {
//                 if (j < filledBlocks) {
//                     if (mob->isBossMob()) {
//                         cout << RED + "█" + RESET;
//                     } else {
//                         cout << YELLOW + "█" + RESET;
//                     }
//                 } else {
//                     cout << " ";
//                 }
//             }
//             cout << "]" << string(contentWidth - hpMobText.length() - barWidth - 6, ' ') << "|" << endl;
            
//             if (i < mobCount - 1) {
//                 cout << "|" << string(contentWidth, '-') << "|" << endl;
//             }
//         }
        
//         if (mobs.size() > 5) {
//             string moreEnemies = ITALIC + "(+" + to_string(mobs.size() - 5) + " more enemies)" + RESET;
//             cout << "| " << moreEnemies << string(contentWidth - 1 - UIHelper::visualLength(moreEnemies), ' ') << "|" << endl;
//         }
//     }
    
//     cout << '+' << string(contentWidth, '=') << '+' << endl;
    
//     cout << '|' << ' ' << BOLD + MAGENTA << UIHelper::centerString("[ ACTIVE EFFECTS & SKILLS ]", contentWidth-2) << RESET << ' ' << '|' << endl;
    
//     string effectHeader = BOLD + CYAN + "Your Effects: " + RESET;
//     cout << "| " << effectHeader;
    
//     const auto& effects = character.getActiveEffects();
//     if (effects.empty()) {
//         cout << ITALIC + "(None)" + RESET;
//     } else {
//         string effectsList = "";
//         int count = 0;
        
//         for (UnitEffect* effect : effects) {
//             if (effect && effect->getEffect()) {
//                 if (count > 0) effectsList += ", ";
//                 effectsList += effect->getEffect()->getName() + 
//                               " (" + to_string(effect->getEffect()->getDuration()) + "t)";
//                 count++;
                
//                 if (UIHelper::visualLength(effectsList) > 80 && count < effects.size()) {
//                     effectsList += ", +" + to_string(effects.size() - count) + " more";
//                     break;
//                 }
//             }
//         }
//         cout << effectsList;
//     }
//     cout << string(contentWidth - 1 - UIHelper::visualLength(effectHeader) - UIHelper::visualLength(effects.empty() ? ITALIC + "(None)" + RESET : ""), ' ') << "|" << endl;
    
//     cout << "| " << BOLD + YELLOW + "Available Skills: " + RESET;
    
//     const auto& skills = character.getSkills();
//     if (skills.empty()) {
//         cout << ITALIC + "(None)" + RESET;
//     } else {
//         string skillsList = "";
        
//         for (size_t i = 0; i < skills.size(); ++i) {
//             Skill* skill = skills[i];
//             if (skill) {
//                 if (i > 0) skillsList += ", ";
                
//                 bool canUse = character.getCurrentMana() >= skill->getManaCost();
//                 skillsList += (canUse ? GREEN : RED) + 
//                              "[" + to_string(i + 1) + "] " + 
//                              skill->getSkillName() + " (" + 
//                              to_string(skill->getManaCost()) + " MP)" + RESET;
                
//                 if (UIHelper::visualLength(skillsList) > 80 && i < skills.size() - 1) {
//                     skillsList += ", ...";
//                     break;
//                 }
//             }
//         }
//         cout << skillsList;
//     }
    
//     cout << string(contentWidth - 1 - UIHelper::visualLength(BOLD + YELLOW + "Available Skills: " + RESET) - UIHelper::visualLength(skills.empty() ? ITALIC + "(None)" + RESET : ""), ' ') << "|" << endl;
    
//     cout << '+' << string(contentWidth, '=') << '+' << endl;
    
//     cout << '|' << ' ' << BOLD + GREEN << UIHelper::centerString("[ BATTLE COMMANDS ]", contentWidth-2) << RESET << ' ' << '|' << endl;
    
//     string commands = BOLD + YELLOW + "[A]" + RESET + "ttack  " + 
//                      BOLD + BLUE + "[S]" + RESET + "kill  " + 
//                      BOLD + GREEN + "[I]" + RESET + "tem  " + 
//                      BOLD + RED + "[F]" + RESET + "lee";
    
//     cout << "| " << UIHelper::centerString(commands, contentWidth-2) << " |" << endl;
//     cout << '+' << string(contentWidth, '=') << '+' << endl;
// }