// // Main program
// #include "../include/GameState.hpp"
// #include "../include/Shop.hpp"
// #include "../include/SkillUI.hpp"
// #include "../include/IntroUI.hpp"
// #include "../include/MobUI.hpp"
// #include "../include/DungeonUI.hpp"
// #include "../include/CharUI.hpp"
// #include "../include/InventoryUI.hpp"
// #include "../include/BattleUI.hpp"
// #include "../include/Shop.hpp"
//  #include "../include/ShopUI.hpp"
//  #include "../include/GachaUI.hpp"
// #include <algorithm>
// using namespace std::filesystem;

// int main(){
//     int number;
//     cout << "Enter a number: ";
//     cin >> number;  

//     if (number == 1){  // LOAD CHARACTER
//         GameState::loadEffect("./data/save1/effect.txt");   // Wajib duluan, karena skill tergantung effect
//         GameState::loadSkill("./data/save1/skill.txt");     // Wajib sebelum character
//         GameState::loadCharacter("./data/save1/character.txt");
//         Character* character = GameState::getPlayer();
//         cout << endl;
//         CharUI :: displayCharacterInfo(*character);
//         // if (!character) {
//         //     cerr << "Failed to load character." << endl;
//         //     return 1;
//         // }
    
//         // // Print basic character info
//         // cout << "=== Character Information ===" << endl;
//         // cout << "Name: " << character->getName() << endl;
//         // cout << "Level: " << character->getLevel() << endl;
//         // cout << "EXP: " << character->getExp() << endl;
//         // cout << "Mastery: " << character->getMastery() << endl;
//         // cout << "Gold: " << character->getGold() << endl;
//         // cout << "Health: " << character->getCurrentHealth() << "/" << character->getMaxHealth() << endl;
//         // cout << "Mana: " << character->getCurrentMana() << "/" << character->getMaxMana() << endl;
//         // cout << "Attack Damage: " << character->getAttackDamage() << endl;
        
//         // cout << "\n=== Stats ===" << endl;
//         // cout << "Strength: " << character->getStrength() << endl;
//         // cout << "Intelligence: " << character->getIntelligence() << endl;
//         // cout << "Agility: " << character->getAgility() << endl;
//         // cout << "Defense: " << character->getDefense() << endl;
//         // cout << "Speed: " << character->getSpeed() << endl;
    
//         // // Print skills
//         // cout << "\n=== Skills ===" << endl;
//         // const auto& skills = character->getSkills();
//         // if (skills.empty()) {
//         //     cout << "No skills." << endl;
//         // } else {
//         //     for (const auto& skill : skills) {
//         //         if (skill) {
//         //             cout << "- " << skill->getSkillName() << " (Mana Cost: " << skill->getManaCost() << ")" << endl;
//         //         }
//         //     }
//         // }
    
//         // // Print active effects
//         // cout << "\n=== Active Effects ===" << endl;
//         // const auto& effects = character->getActiveEffects();
//         // if (effects.empty()) {
//         //     cout << "No active effects." << endl;
//         // } else {
//         //     for (const auto& effect : effects) {
//         //         if (effect) {
//         //             cout << "- " << effect->getEffect()->getName() << endl;
//         //         }
//         //     }
//         // }
//     } else if (number == 2){
//         GameState::loadEffect("./data/save1/effect.txt");
//         map<string, Effect*> eff = GameState::getEffects();

//         for (const auto& [key, effPtr] : eff) {
//             std::cout << "=== Effect Key: " << key << " ===\n";
    
//             if (!effPtr) {
//                 std::cout << "(null pointer)\n";
//                 continue;
//             }
    
//             // Check type
//             if (dynamic_cast<TurnBasedEffect*>(effPtr)) {
//                 std::cout << "Type: TurnBasedEffect\n";
//             } else {
//                 std::cout << "Type: Effect\n";
//             }
    
//             // Basic info
//             std::cout << "Name: " << effPtr->getName() << "\n";
//             std::cout << "Description: " << effPtr->getDescription() << "\n";
//             std::cout << "Delay: " << effPtr->getDelay() << "\n";
//             std::cout << "Duration: " << effPtr->getDuration() << "\n";
    
//             // Print effector mods
//             std::cout << "Effector Modifiers:\n";
//             for (const auto& [stat, mod] : effPtr->getEffectorMods()) {
//                 std::cout << "  " << stat << ": " << mod << "\n";
//             }
    
//             // Print target mods
//             std::cout << "Target Modifiers:\n";
//             for (const auto& [stat, mod] : effPtr->getTargetMods()) {
//                 std::cout << "  " << stat << ": " << mod << "\n";
//             }
    
//             std::cout << "=============================\n\n";
//         }
//     } else if (number == 3){ // LOAD SKILLS
//         GameState::loadEffect("./data/save1/effect.txt");
//         GameState::loadSkill("./data/save1/skill.txt");
//         map<int, Skill*> sk = GameState::getSkills();

//         for (const auto& [id, skill] : sk) {
//             if (!skill) {
//                 std::cout << "Skill ID: " << id << " is nullptr.\n";
//                 continue;
//             }
    
//             std::cout << "=== Skill ID: " << id << " ===\n";
    
//             // Identify type
//             if (dynamic_cast<DamageSkill*>(skill)) std::cout << "Type: DamageSkill\n";
//             else if (dynamic_cast<HealSkill*>(skill)) std::cout << "Type: HealSkill\n";
//             else if (dynamic_cast<TurnSkill*>(skill)) std::cout << "Type: TurnSkill\n";
//             else if (dynamic_cast<ModSkill*>(skill)) std::cout << "Type: ModSkill\n";
//             else std::cout << "Type: Skill (base class)\n";
    
//             // Basic info
//             std::cout << "Name: " << skill->getSkillName() << "\n";
//             std::cout << "Description: " << skill->getDescription() << "\n";
//             std::cout << "Mana Cost: " << skill->getManaCost() << "\n";
//             std::cout << "Mastery Cost: " << skill->getMasteryCost() << "\n";
//             std::cout << "Delay: " << skill->getDelay() << "\n";
//             std::cout << "Target Type: " << skill->getTargetType() << "\n";
    
//             // Print SkillAdv and Prereq
//             std::cout << "Skill Advancements: ";
//             for (int adv : skill->getSkillAdv()) std::cout << adv << " ";
//             std::cout << "\n";
    
//             std::cout << "Skill Prerequisites: ";
//             for (int pre : skill->getSkillPrereq()) std::cout << pre << " ";
//             std::cout << "\n";
    
//             // Modifiers
//             std::cout << "Caster Modifiers:\n";
//             for (const auto& [stat, mod] : skill->getCasterMods()) {
//                 std::cout << "  " << stat << ": " << mod << "\n";
//             }
    
//             std::cout << "Target Modifiers:\n";
//             for (const auto& [stat, mod] : skill->getTargetMods()) {
//                 std::cout << "  " << stat << ": " << mod << "\n";
//             }
    
//             // Effects
//             std::cout << "Effects:\n";
//             for (const auto& [effect, multiplier] : skill->getSkillEffects()) {
//                 if (!effect) {
//                     std::cout << "  (null effect pointer)\n";
//                     continue;
//                 }
    
//                 std::cout << "  Effect Name: " << effect->getName() << " (x" << multiplier << ")\n";
//                 std::cout << "    Description: " << effect->getDescription() << "\n";
//                 std::cout << "    Delay: " << effect->getDelay() << ", Duration: " << effect->getDuration() << "\n";
//                 std::cout << "    Effector Mods:\n";
//                 for (const auto& [modKey, modValue] : effect->getEffectorMods())
//                     std::cout << "      " << modKey << ": " << modValue << "\n";
//                 std::cout << "    Target Mods:\n";
//                 for (const auto& [modKey, modValue] : effect->getTargetMods())
//                     std::cout << "      " << modKey << ": " << modValue << "\n";
//             }
    
//             std::cout << "=============================\n\n";
//         }
//     } else if (number == 4){ // LOAD CONSUMABLE ITEM
//         GameState::loadEffect("./data/save1/effect.txt");
//         GameState::loadConsumableItem("./data/save1/consumableitem.txt");
//         map<string, ConsumableItem*> ci = GameState::getConsumableItems();

//         for (const auto& [id, item] : ci) {
//             if (!item) {
//                 std::cout << "Item with ID '" << id << "' is nullptr.\n";
//                 continue;
//             }
    
//             std::cout << "=== Item ID: " << id << " ===\n";
//             std::cout << "Name: " << item->getItemName() << "\n";
//             std::cout << "Rarity: " << item->getRarity() << "\n";
    
//             // Identify derived type
//             if (auto potion = dynamic_cast<Potion*>(item)) {
//                 std::cout << "Type: Potion\n";
                
//                 // Base stat mods
//                 std::cout << "Base Modifiers:\n";
//                 for (const auto& [stat, value] : potion->getPotionBaseMods()) {
//                     std::cout << "  " << stat << ": " << value << "\n";
//                 }
    
//                 // Effects
//                 std::cout << "Effects:\n";
//                 auto effArr = potion->getPotionEffects();
//                 for (int i = 0; i < 3; ++i) {
//                     Effect* effect = effArr[i];
//                     if (!effect) {
//                         std::cout << "  Slot " << i << ": None\n";
//                         continue;
//                     }
    
//                     std::cout << "  Slot " << i << ": " << effect->getName() << "\n";
//                     std::cout << "    Description: " << effect->getDescription() << "\n";
//                     std::cout << "    Delay: " << effect->getDelay() << ", Duration: " << effect->getDuration() << "\n";
    
//                     std::cout << "    Effector Mods:\n";
//                     for (const auto& [modKey, modValue] : effect->getEffectorMods()) {
//                         std::cout << "      " << modKey << ": " << modValue << "\n";
//                     }
    
//                     std::cout << "    Target Mods:\n";
//                     for (const auto& [modKey, modValue] : effect->getTargetMods()) {
//                         std::cout << "      " << modKey << ": " << modValue << "\n";
//                     }
//                 }
    
//             } else if (auto enh = dynamic_cast<EnhanceExp*>(item)) {
//                 std::cout << "Type: EnhanceExp\n";
//                 std::cout << "Amount: " << enh->getAmount() << "\n";
//             } else {
//                 std::cout << "Type: Unknown ConsumableItem (base or incomplete derived class)\n";
//             }
    
//             std::cout << "=============================\n\n";
//         }
//     } else if (number == 5){ // LOAD EQUIPMENT ITEM
//         GameState::loadEffect("./data/save1/effect.txt");
//         GameState::loadEquipmentItem("./data/save1/equipmentitem.txt");
//         map<string, EquipmentItem*> ei = GameState::getEquipmentItems();

//         cout << ei.size() << endl;
//         for (const auto& [id, item] : ei) {
//             if (!item) {
//                 std::cout << "Item with ID '" << id << "' is nullptr.\n";
//                 continue;
//             }
    
//             std::cout << "=== Equipment ID: " << id << " ===\n";
//             std::cout << "Name: " << item->getItemName() << "\n";
//             std::cout << "Rarity: " << item->getRarity() << "\n";
//             std::cout << "Level: " << item->getLevel() << ", Exp: " << item->getExp() << "\n";
    
//             // Stats breakdown
//             Stats stats = item->getStats();
//             std::cout << "Stats:\n";
//             std::cout << "  STR: " << stats.getStrength() << "\n"; 
//             std::cout << "  INT: " << stats.getIntelligence() << "\n";
//             std::cout << "  AGI: " << stats.getAgility() << "\n";
//             std::cout << "  DEF: " << stats.getDefense() << "\n";
//             std::cout << "  SPD: " << stats.getSpeed() << "\n";
    
//             // Identify type
//             if (auto w = dynamic_cast<Weapon*>(item)) {
//                 std::cout << "Type: Weapon\n";
//                 std::cout << "Attack Power: " << w->getAttack() << "\n";
//             } else if (auto a = dynamic_cast<Armor*>(item)) {
//                 std::cout << "Type: Armor\n";
//                 std::cout << "Armor Type: " << a->getArmorType() << "\n";
//             } else if (auto p = dynamic_cast<Pendant*>(item)) {
//                 std::cout << "Type: Pendant\n";
//                 std::cout << "Extra HP: " << p->getExtraHealth()
//                           << ", Extra Mana: " << p->getExtraMana()
//                           << ", Attack Power: " << p->getAttack() << "\n";
//             } else {
//                 std::cout << "Type: Unknown (Base class or undefined subclass)\n";
//             }
    
//             // Effects
//             std::cout << "Effects:\n";
//             auto effArr = item->getEquipmentEffects();
//             for (int i = 0; i < 3; ++i) {
//                 Effect* eff = effArr[i];
//                 if (!eff) {
//                     std::cout << "  Slot " << i << ": None\n";
//                     continue;
//                 }
    
//                 std::cout << "  Slot " << i << ": " << eff->getName() << "\n";
//                 std::cout << "    Description: " << eff->getDescription() << "\n";
//                 std::cout << "    Delay: " << eff->getDelay() << ", Duration: " << eff->getDuration() << "\n";
    
//                 std::cout << "    Effector Mods:\n";
//                 for (const auto& [k, v] : eff->getEffectorMods()) {
//                     std::cout << "      " << k << ": " << v << "\n";
//                 }
    
//                 std::cout << "    Target Mods:\n";
                
//                 for (const auto& [k, v] : eff->getTargetMods()) {
//                     std::cout << "      " << k << ": " << v << "\n";
//                 }
//             }
    
//             std::cout << "=============================\n\n";
//         }
//     } else if (number == 6){ // LOAD CONSUMABLE INVENTORY
//         GameState::loadConsumableItem("./data/save1/consumableitem.txt");
//         GameState::loadConsumableInventory("./data/save1/consumableinventory.txt");
//         vector<ConsumableInventorySlot> cii = GameState::getConsumableInventory();
//         cout << cii.size() << endl;
//         for (const auto& slot : cii) {
//             ConsumableItem* item = slot.getConsumableItem();
//             int amount = slot.getItemAmount();
    
//             if (!item) {
//                 cout << "[Empty Slot]\n";
//                 continue;
//             }
    
//             cout << "Item ID: " << item->getItemID() << "\n";
//             cout << "Item Name: " << item->getItemName() << "\n";
//             cout << "Rarity: " << item->getRarity() << "\n";
//             cout << "Amount: " << amount << "\n";
    
//             // Try casting to Potion
//             if (auto* potion = dynamic_cast<Potion*>(item)) {
//                 cout << "Type: Potion\n";
//                 cout << "Base Mods:\n";
//                 for (const auto& [mod, val] : potion->getPotionBaseMods()) {
//                     cout << "  " << mod << ": " << val << "\n";
//                 }
    
//                 auto effects = potion->getPotionEffects();
//                 for (int i = 0; i < 3; ++i) {
//                     Effect* eff = effects[i];
//                     if (eff) {
//                         cout << "  Effect " << i + 1 << ": " << eff->getName() << "\n";
//                         cout << "    Description: " << eff->getDescription() << "\n";
//                         cout << "    Delay: " << eff->getDelay() << ", Duration: " << eff->getDuration() << "\n";
    
//                         auto type = dynamic_cast<TurnBasedEffect*>(eff) ? "TurnBasedEffect" : "Effect";
//                         cout << "    Type: " << type << "\n";
    
//                         cout << "    Effector Mods:\n";
//                         for (const auto& [key, value] : eff->getEffectorMods())
//                             cout << "      " << key << ": " << value << "\n";
    
//                         cout << "    Target Mods:\n";
//                         for (const auto& [key, value] : eff->getTargetMods())
//                             cout << "      " << key << ": " << value << "\n";
//                     }
//                 }
    
//             } else if (auto* exp = dynamic_cast<EnhanceExp*>(item)) {
//                 cout << "Type: EnhanceExp\n";
//                 cout << "EXP Boost Amount: " << exp->getAmount() << "\n";
//             } else {
//                 cout << "Type: Unknown ConsumableItem\n";
//             }
    
//             cout << "-----------------------------\n";
//         }
//     } else if (number == 7){ // LOAD EQUIPMENT INVENTORY
//         GameState::loadEffect("./data/save1/effect.txt");
//         GameState::loadEquipmentItem("./data/save1/equipmentitem.txt");
//         GameState::loadEquipmentInventory("./data/save1/equipmentinventory.txt");
//         vector<EquipmentItem*> eii = GameState::getEquipmentInventory();

//         for (EquipmentItem* item : eii) {
//             std::cout << "=== Equipment ID: " << item->getItemID() << " ===\n";
//             std::cout << "Name: " << item->getItemName() << "\n";
//             std::cout << "Rarity: " << item->getRarity() << "\n";
//             std::cout << "Level: " << item->getLevel() << ", Exp: " << item->getExp() << "\n";
    
//             // Stats breakdown
//             Stats stats = item->getStats();
//             std::cout << "Stats:\n";
//             std::cout << "  STR: " << stats.getStrength() << "\n"; 
//             std::cout << "  INT: " << stats.getIntelligence() << "\n";
//             std::cout << "  AGI: " << stats.getAgility() << "\n";
//             std::cout << "  DEF: " << stats.getDefense() << "\n";
//             std::cout << "  SPD: " << stats.getSpeed() << "\n";
    
//             // Identify type
//             if (auto w = dynamic_cast<Weapon*>(item)) {
//                 std::cout << "Type: Weapon\n";
//                 std::cout << "Attack Power: " << w->getAttack() << "\n";
//             } else if (auto a = dynamic_cast<Armor*>(item)) {
//                 std::cout << "Type: Armor\n";
//                 std::cout << "Armor Type: " << a->getArmorType() << "\n";
//             } else if (auto p = dynamic_cast<Pendant*>(item)) {
//                 std::cout << "Type: Pendant\n";
//                 std::cout << "Extra HP: " << p->getExtraHealth()
//                           << ", Extra Mana: " << p->getExtraMana()
//                           << ", Attack Power: " << p->getAttack() << "\n";
//             } else {
//                 std::cout << "Type: Unknown (Base class or undefined subclass)\n";
//             }
    
//             // Effects
//             std::cout << "Effects:\n";
//             auto effArr = item->getEquipmentEffects();
//             for (int i = 0; i < 3; ++i) {
//                 Effect* eff = effArr[i];
//                 if (!eff) {
//                     std::cout << "  Slot " << i << ": None\n";
//                     continue;
//                 }
    
//                 std::cout << "  Slot " << i << ": " << eff->getName() << "\n";
//                 std::cout << "    Description: " << eff->getDescription() << "\n";
//                 std::cout << "    Delay: " << eff->getDelay() << ", Duration: " << eff->getDuration() << "\n";
    
//                 std::cout << "    Effector Mods:\n";
//                 for (const auto& [k, v] : eff->getEffectorMods()) {
//                     std::cout << "      " << k << ": " << v << "\n";
//                 }
    
//                 std::cout << "    Target Mods:\n";
//                 for (const auto& [k, v] : eff->getTargetMods()) {
//                     std::cout << "      " << k << ": " << v << "\n";
//                 }
//             }
    
//             std::cout << "=============================\n\n";
//         }
//     } else if (number == 8){ // LOAD EQUIPMET
//         GameState::loadEffect("./data/save1/effect.txt");
//         GameState::loadEquipmentItem("./data/save1/equipmentitem.txt");
//         GameState::loadEquipment("./data/save1/equipment.txt");
//         Equipment e = GameState::getEquipment();

//         EquipmentItem* arr[5] = {e.getHeadArmor(), e.getBodyArmor(), e.getLegArmor(), e.getWeapon(), e.getPendant()};
//         for (int i = 0; i < 5; i++){
//             if (arr[i] == nullptr){
//                 continue;
//             }
//             EquipmentItem* item = arr[i];
//             std::cout << "=== Equipment ID: " << item->getItemID() << " ===\n";
//             std::cout << "Name: " << item->getItemName() << "\n";
//             std::cout << "Rarity: " << item->getRarity() << "\n";
//             std::cout << "Level: " << item->getLevel() << ", Exp: " << item->getExp() << "\n";
    
//             // Stats breakdown
//             Stats stats = item->getStats();
//             std::cout << "Stats:\n";
//             std::cout << "  STR: " << stats.getStrength() << "\n"; 
//             std::cout << "  INT: " << stats.getIntelligence() << "\n";
//             std::cout << "  AGI: " << stats.getAgility() << "\n";
//             std::cout << "  DEF: " << stats.getDefense() << "\n";
//             std::cout << "  SPD: " << stats.getSpeed() << "\n";
    
//             // Identify type
//             if (auto w = dynamic_cast<Weapon*>(item)) {
//                 std::cout << "Type: Weapon\n";
//                 std::cout << "Attack Power: " << w->getAttack() << "\n";
//             } else if (auto a = dynamic_cast<Armor*>(item)) {
//                 std::cout << "Type: Armor\n";
//                 std::cout << "Armor Type: " << a->getArmorType() << "\n";
//             } else if (auto p = dynamic_cast<Pendant*>(item)) {
//                 std::cout << "Type: Pendant\n";
//                 std::cout << "Extra HP: " << p->getExtraHealth()
//                           << ", Extra Mana: " << p->getExtraMana()
//                           << ", Attack Power: " << p->getAttack() << "\n";
//             } else {
//                 std::cout << "Type: Unknown (Base class or undefined subclass)\n";
//             }
    
//             // Effects
//             std::cout << "Effects:\n";
//             auto effArr = item->getEquipmentEffects();
//             for (int i = 0; i < 3; ++i) {
//                 Effect* eff = effArr[i];
//                 if (!eff) {
//                     std::cout << "  Slot " << i << ": None\n";
//                     continue;
//                 }
    
//                 std::cout << "  Slot " << i << ": " << eff->getName() << "\n";
//                 std::cout << "    Description: " << eff->getDescription() << "\n";
//                 std::cout << "    Delay: " << eff->getDelay() << ", Duration: " << eff->getDuration() << "\n";
    
//                 std::cout << "    Effector Mods:\n";
//                 for (const auto& [k, v] : eff->getEffectorMods()) {
//                     std::cout << "      " << k << ": " << v << "\n";
//                 }
    
//                 std::cout << "    Target Mods:\n";
//                 for (const auto& [k, v] : eff->getTargetMods()) {
//                     std::cout << "      " << k << ": " << v << "\n";
//                 }
//             }
    
//             std::cout << "=============================\n\n";
//         }
//     } else if (number == 9){ // LOAD MOBS
//         GameState::loadEffect("./data/save1/effect.txt");
//         GameState::loadConsumableItem("./data/save1/consumableitem.txt");
//         GameState::loadEquipmentItem("./data/save1/equipmentitem.txt");
//         GameState::loadSkill("./data/save1/skill.txt");
//         GameState::loadMobs("./data/save1/mob.txt");
//         GameState::loadMobLoot("./data/save1/mobloot.txt");
//         map<string, Mob*> m = GameState::getMobs();

//         for (const auto& [id, mobPtr] : m) {
//             if (!mobPtr) {
//                 std::cout << "Mob with ID '" << id << "' is nullptr.\n";
//                 continue;
//             }
        
//             std::cout << "=== Mob ID: " << id << " ===\n";
//             std::cout << "Name: " << mobPtr->getName() << "\n";
//             std::cout << "Level: " << mobPtr->getLevel() << "\n";
//             std::cout << "Base EXP: " << mobPtr->getBaseExperience() << "\n";
//             std::cout << "Is Boss: " << (mobPtr->isBossMob() ? "Yes" : "No") << "\n";
        
//             // Stats
//             std::cout << "Stats:\n";
//             std::cout << "  STR: " << mobPtr->getStrength() << "\n";
//             std::cout << "  INT: " << mobPtr->getIntelligence() << "\n";
//             std::cout << "  AGI: " << mobPtr->getAgility() << "\n";
//             std::cout << "  DEF: " << mobPtr->getDefense() << "\n";
//             std::cout << "  SPD: " << mobPtr->getSpeed() << "\n";
        
//             // Skills
//             auto& skills = mobPtr->getSkills();
//             std::cout << "Skills:\n";
//             if (skills.empty()) {
//                 std::cout << "  None\n";
//             } else {
//                 for (const auto& [skill, prob] : skills) {
//                     if (skill) {
//                         std::cout << "  - " << skill->getSkillName() << " (Probability: " << prob << ")\n";
//                     } else {
//                         std::cout << "  - (null skill pointer)\n";
//                     }
//                 }
//             }
        
//             // Loot Table
//             auto& loot = mobPtr->getLootTable();
//             std::cout << "Loot Table:\n";
//             if (loot.empty()) {
//                 std::cout << "  None\n";
//             } else {
//                 for (const auto& drop : loot) {
//                     IItem* item = drop.getItem();
//                     if (item) {
//                         std::cout << "  - " << item->getItemName() << " (Drop chance: " << drop.getProbability() << ")\n";
//                     } else {
//                         std::cout << "  - (null item pointer)\n";
//                     }
//                 }
//             }
        
//             std::cout << "=============================\n\n";
//         }
//     } else if (number == 10){ // LOAD ALLIES
//         GameState::loadSkill("./data/save1/skill.txt");
//         GameState::loadAllies("./data/save1/ally.txt");
//         map<string, Ally*> a = GameState::getAllies();

//         for (const auto& [key, ally] : a) {
//             if (!ally) continue;
//             cout << "Key: " << key << "\n";
//             cout << "  Name: " << ally->getName() << "\n";
//             cout << "  Status: " << ally->getStatus() << "\n";
//             cout << "  Health: " << ally->getCurrentHealth() << " / " << ally->getMaxHealth()
//                  << " (Regen: " << ally->getHealthRegen() << ")\n";
//             cout << "  Mana:   " << ally->getCurrentMana() << " / " << ally->getMaxMana()
//                  << " (Regen: " << ally->getManaRegen() << ")\n";
//             cout << "  Attack Damage: " << ally->getAttackDamage() << "\n";
//             cout << "  -- Stats --\n";
//             cout << "    Strength: " << ally->getStrength() << "\n";
//             cout << "    Intelligence: " << ally->getIntelligence() << "\n";
//             cout << "    Agility: " << ally->getAgility() << "\n";
//             cout << "    Defense: " << ally->getDefense() << "\n";
//             cout << "    Speed: " << ally->getSpeed() << "\n";
//             cout << "  -- Skills --\n";
//             for (const Skill* skill : ally->getSkills()) {
//                 if (skill) cout << "    " << skill->getSkillName() << "\n";
//                 else cout << "    (null skill)\n";
//             }
//             cout << "----------------------------------------\n";
//         }
//     } else if (number == 11){ // LOAD SHOP
//         GameState::loadEffect("./data/save1/effect.txt");
//         GameState::loadEquipmentItem("./data/save1/equipmentitem.txt");
//         GameState::loadConsumableItem("./data/save1/consumableitem.txt");
//         GameState::loadShop("./data/save1/shopitem.txt");
//         vector<ShopItem> si = GameState::getShopPool();

//         cout << "=== Shop Pool ===\n";
//         for (const auto& item : si) {
//             cout << "Item: ";
//             cout << item.getShopItem()->getItemName();
//             cout << "\n  Price: " << item.getShopItemPrice()
//                 << "\n  Stock: " << item.getShopItemStock()
//                 << "\n---------------------------\n";
//         }
//     } else if (number == 12){ // INVENTORY SLOT
//         GameState::loadInventorySlot("./data/save1/inventoryslot.txt");
//         pair<int, int> e = GameState::getInventorySlot();
//         cout << e.first << endl;
//         cout << e.second << endl;
//     }else if (number == 13){ // INVENTORY
//         GameState::loadEffect("./data/save1/effect.txt");
//         GameState::loadInventorySlot("./data/save1/inventoryslot.txt");
//         GameState::loadEquipmentItem("./data/save1/equipmentitem.txt");
//         GameState::loadEquipmentInventory("./data/save1/equipmentinventory.txt");
//         GameState::loadCharacter("./data/save1/character.txt");
//         Character* play = GameState::getPlayer();
//         GameState::loadGameStateInventoryToCharacter(play);
//         vector<EquipmentItem*> eii = GameState::getEquipmentInventory();

//         for (EquipmentItem* item : eii) {
//             std::cout << "=== Equipment ID: " << item->getItemID() << " ===\n";
//             std::cout << "Name: " << item->getItemName() << "\n";
//             std::cout << "Rarity: " << item->getRarity() << "\n";
//             std::cout << "Level: " << item->getLevel() << ", Exp: " << item->getExp() << "\n";
    
//             // Stats breakdown
//             Stats stats = item->getStats();
//             std::cout << "Stats:\n";
//             std::cout << "  STR: " << stats.getStrength() << "\n"; 
//             std::cout << "  INT: " << stats.getIntelligence() << "\n";
//             std::cout << "  AGI: " << stats.getAgility() << "\n";
//             std::cout << "  DEF: " << stats.getDefense() << "\n";
//             std::cout << "  SPD: " << stats.getSpeed() << "\n";
    
//             // Identify type
//             if (auto w = dynamic_cast<Weapon*>(item)) {
//                 std::cout << "Type: Weapon\n";
//                 std::cout << "Attack Power: " << w->getAttack() << "\n";
//             } else if (auto a = dynamic_cast<Armor*>(item)) {
//                 std::cout << "Type: Armor\n";
//                 std::cout << "Armor Type: " << a->getArmorType() << "\n";
//             } else if (auto p = dynamic_cast<Pendant*>(item)) {
//                 std::cout << "Type: Pendant\n";
//                 std::cout << "Extra HP: " << p->getExtraHealth()
//                           << ", Extra Mana: " << p->getExtraMana()
//                           << ", Attack Power: " << p->getAttack() << "\n";
//             } else {
//                 std::cout << "Type: Unknown (Base class or undefined subclass)\n";
//             }
    
//             // Effects
//             std::cout << "Effects:\n";
//             auto effArr = item->getEquipmentEffects();
//             for (int i = 0; i < 3; ++i) {
//                 Effect* eff = effArr[i];
//                 if (!eff) {
//                     std::cout << "  Slot " << i << ": None\n";
//                     continue;
//                 }
    
//                 std::cout << "  Slot " << i << ": " << eff->getName() << "\n";
//                 std::cout << "    Description: " << eff->getDescription() << "\n";
//                 std::cout << "    Delay: " << eff->getDelay() << ", Duration: " << eff->getDuration() << "\n";
    
//                 std::cout << "    Effector Mods:\n";
//                 for (const auto& [k, v] : eff->getEffectorMods()) {
//                     std::cout << "      " << k << ": " << v << "\n";
//                 }
    
//                 std::cout << "    Target Mods:\n";
//                 for (const auto& [k, v] : eff->getTargetMods()) {
//                     std::cout << "      " << k << ": " << v << "\n";
//                 }
//             }
    
//             std::cout << "=============================\n\n";
//         }

//         play->getEquipmentInventory()->displayHeadArmorInventory();
//         play->getEquipmentInventory()->displayBodyArmorInventory();
//         play->getEquipmentInventory()->displayLegArmorInventory();
//         play->getEquipmentInventory()->displayPendantInventory();
//         play->getEquipmentInventory()->displayWeaponInventory();
//     } else if (number == 14){ // MAIN
//         bool exit = false;
//         bool loadValid = true;
//         bool firstInput = true;

//         while (!exit){
//             string startOption = IntroUI::startGame(loadValid, firstInput);
//             firstInput = false;
//             GameState::clearErrorBuffer();
//             if (startOption == "start"){ // START NEW GAME
//                 // CHOOSE SAVE DIRECTORY
//                 bool validDir = true;
//                 string path;
//                 while (true){
//                     path = IntroUI::newGameDirectory(validDir);
//                     if (path == "return") {
//                         validDir = false;
//                         loadValid = false;
//                         break;
//                     } else {
//                         string fullPath = dataPath + path;
//                         if (exists(fullPath) && is_directory(fullPath)){
//                             validDir = true;
//                             break;
//                         } else {
//                             validDir = false;
//                         }
//                     }
//                 }
                
//                 // CONTINUE LOADING GAME
//                 if (validDir){
//                     string name = IntroUI::enterCharacterName();
//                     string type = IntroUI::chooseCharacterType();
//                     bool validType = false;
//                     if (type == "Fighter"){
//                         validType = true;
//                         GameState::createNewGame(name, type, path, "fighter");
//                     } else if (type == "Mage"){
//                         validType = true;
//                         GameState::createNewGame(name, type, path, "mage");
//                     } else if (type == "Assassin"){
//                         validType = true;
//                         GameState::createNewGame(name, type, path, "assassin");
//                     } else if (type == "Necromancer"){
//                         validType = true;
//                         GameState::createNewGame(name, type, path, "necromancer");
//                     } else if (type == "Berserker"){
//                         validType = true;
//                         GameState::createNewGame(name, type, path, "berserker");
//                     } else {
//                         cout << "Unrecognized type of character" << endl;
//                     }
                    
//                     loadValid = GameState::loadCheck();
//                 }
//             } else if (startOption == "continue") { // LOAD NEW SAVE
//                 // CHOOSE SAVE DIRECTORY
//                 bool validDir = true;
//                 string path;
//                 while (true){
//                     path = IntroUI::continueGame(validDir);
//                     if (path == "return") {
//                         validDir = false;
//                         loadValid = false;
//                         break;
//                     } else {
//                         string fullPath = dataPath + path;
//                         if (exists(fullPath) && is_directory(fullPath)){
//                             validDir = true;
//                             break;
//                         } else {
//                             validDir = false;
//                         }
//                     }
//                 }

//                 if (validDir){
//                     GameState::loadGame(path);
//                 }

//                 loadValid = GameState::loadCheck();
//             } else {
//                 exit = true;
//             }

//             if (!exit && loadValid){
//                 Character* mainCharacter = new Character(*GameState::getPlayer());
//                 GameState::loadGameStateInventoryToCharacter(mainCharacter);
//                 bool ret = false;
//                 while (!ret){
//                     string main = IntroUI::gameMainPage();
//                     map<int, string> intToCommand = {
//                         {1, "battle"},
//                         {2, "character information"},
//                         {3, "skills"},
//                         {4, "equipment"},
//                         {5, "equipment inventory"},
//                         {6, "consumable inventory"},
//                         {7, "save"},
//                         {8, "shop"},
//                         {9, "gacha"},
//                         {10, "mob information"},
//                         {11, "cheats"}
//                     };
                    
//                     // Normalize input
//                     if (all_of(main.begin(), main.end(), ::isdigit)) {
//                         try {
//                             int choice = stoi(main);
//                             if (intToCommand.count(choice)) {
//                                 main = intToCommand[choice]; 
//                             }
//                         } catch (...) {
//                             // Do nothing
//                         }
//                     }
                    
                    // if (main == "battle") {
                    //     int dungeonChoice = DungeonUI::mainMenu();
                    //     if (dungeonChoice == 8){ // exit
                    //         continue;
                    //     } else {
                    //         Dungeon d = Dungeon::createDungeonFromChoice(dungeonChoice);
                    //         bool enter = DungeonUI::displayDungeonDetail(mainCharacter, d, dungeonChoice);
                    //         // CREATE BATTLE CHARACTER
                    //         Character* battleCharacter = new Character(*mainCharacter);
                    //         if (enter){
                    //             d.generateChambers(GameState::getMobs());\
                    //             bool res = d.startDungeon(battleCharacter);
                    //             if (res){
                    //                 DungeonUI::displaySuccess();
                    //                 mainCharacter = battleCharacter;
                    //             } else {
                    //                 DungeonUI::displayFailure();
                    //             }
                    //         }
                    //     }
                    // } else if (main == "character information") {
                    //     CharUI::displayCharacterInfoMain(*mainCharacter);
                    // } else if (main == "skills") {
                    //     cout << "Bing skilling" << endl;
                    // } else if (main == "equipment") {
                    //     cout << "Equpmenting" << endl;
                    // } else if (main == "equipment inventory") {
                    //     cout << "Equipting inventory" << endl;
                    // } else if (main == "consumable inventory") {
                    //     cout << "Consuming inventory" << endl;
                    // } else if (main == "save") {
                    //     bool vd = true;
                    //     string path;
                    //     while (true){
                    //         path = IntroUI::saveGameDirectory(vd);
                    //         if (path == "return") {
                    //             vd = false;
                    //             loadValid = false;
                    //             break;
                    //         } else {
                    //             string fullPath = dataPath + path;
                    //             if (exists(fullPath) && is_directory(fullPath)){
                    //                 GameState::setPlayer(mainCharacter);
                    //                 GameState::setEquipment(mainCharacter->getEquipment());
                    //                 GameState::setEquipmentInventory(mainCharacter->getEquipmentInventory()->flattenEquipmentInventory());
                    //                 GameState::setConsumableInventory(GameState::flattenMatrix(mainCharacter->getConsumableInventory()->getBackpack()));
                    //                 GameState::saveGame(path);
                    //                 IntroUI::saveGameSuccessful();
                    //                 break;
                    //             } else {
                    //                 vd = false;
                    //             }
                    //         }
                    //     }

//                     } else if (main == "shop") {
//                         cout << "Shopping" << endl;
//                     } else if (main == "gacha") {
//                         cout << "Inochi wo kakeru" << endl;
//                     } else if (main == "mob information" || main == "cheats") {
//                         cout << "Cheating" << endl;
//                     } else {
//                         cout << "Exiting" << endl;
//                         ret = true;
//                     }
//                 }
//             }
//         }
//     } else if (number == 15){ // SKILLS
//         GameState::loadEffect("./data/save1/effect.txt");
//         GameState::loadSkill("./data/save1/skill.txt");
//         GameState::loadCharacter("./data/save1/character.txt");
        
//         Character* character = GameState::getPlayer();
        
//         SkillUI skillUI;
//         // skillUI.displaySkillTree();
//         skillUI.displayLearntSkill(character);
//         skillUI.skillAdvancementsInfo(character);
//         // skillUI.main(character);
//     } else if (number == 16){ // MOBS
//         GameState::loadEffect("./data/save1/effect.txt");
//         GameState::loadConsumableItem("./data/save1/consumableitem.txt");
//         GameState::loadEquipmentItem("./data/save1/equipmentitem.txt");
//         GameState::loadSkill("./data/save1/skill.txt");
//         GameState::loadMobs("./data/save1/mob.txt");
//         GameState::loadMobLoot("./data/save1/mobloot.txt");
//         MobUI mobUI;
//         mobUI.main();

//     } else if (number == 17){ // ISOLATION
//         Character* character = GameState::readCharacterFile("./data/config/assassin/character.txt");
//         if (character == nullptr){
//             cout << "The unit is null" << endl;
//             return 0;
//         }
//         cout << "=== Character Information ===" << endl;
//         cout << "Name: " << character->getName() << endl;
//         cout << "Level: " << character->getLevel() << endl;
//         cout << "EXP: " << character->getExp() << endl;
//         cout << "Mastery: " << character->getMastery() << endl;
//         cout << "Gold: " << character->getGold() << endl;
//         cout << "Health: " << character->getCurrentHealth() << "/" << character->getMaxHealth() << endl;
//         cout << "Mana: " << character->getCurrentMana() << "/" << character->getMaxMana() << endl;
//         cout << "Attack Damage: " << character->getAttackDamage() << endl;
        
//         cout << "\n=== Stats ===" << endl;
//         cout << "Strength: " << character->getStrength() << endl;
//         cout << "Intelligence: " << character->getIntelligence() << endl;
//         cout << "Agility: " << character->getAgility() << endl;
//         cout << "Defense: " << character->getDefense() << endl;
//         cout << "Speed: " << character->getSpeed() << endl;

//         if (Mage* m = dynamic_cast<Mage*>(character)) {
//             cout << "Extra mana: " << m->getExtraMana() << endl;
//         } else if (Berserker* b = dynamic_cast<Berserker*>(character)) {
//             cout << "Rage multiplier: " << b->getRageMultiplier() << endl;
//         } else if (Necromancer* n = dynamic_cast<Necromancer*>(character)) {
//             cout << "Summon chance: " << n->getSummonChance() << endl;
//         } else if (Assassin* a = dynamic_cast<Assassin*>(character)) {
//             cout << "Crit chance: " << a->getCriticalChance() << ", Crit mult: " << a->getCriticalMultiplier() << endl;
//         } else if (Fighter* f = dynamic_cast<Fighter*>(character)) {
//             cout << "Block chance: " << f->getBlockChance() << endl;
//         }

//     } else if (number == 18){ // DUNGEON
//         // DungeonUI dungeonUI;
//         // Stats stats;
//         // Character character("Player", 1, 100, 50, 10, 1, stats, 100, 5, 1, 1000);
//         // dungeonUI.main(character);
        
//         // DungeonUI dungeonUI2;
//         // dungeonUI2.main(character);
//         // string type = dungeonUI.mainMenu();
//         // Dungeon *dungeon = dungeonUI.createDungeon(type);
//         // Character character;
//         // dungeon->initializeChambers();

//         // if (auto dd = dynamic_cast<DoubleDungeon*>(dungeon)) {
//         //     cout << "Double Dungeon Created!" << endl;
//         // } else {
//         //     cout << "Single Dungeon Created!" << endl;
//         // }

//         // dungeonUI.displayChamberInfo(*dungeon);
//         // dungeon->advanceToNextChamber();
//         // cout << "=== After advancing to the next chamber ===" << endl;
        
//         // dungeonUI.displayChamberInfo(*dungeon);
//         // dd->enterSecondDungeon(character);
//         // Dungeon* hiddenDungeon = dd->getHiddenDungeon();
//         // hiddenDungeon->advanceToNextChamber();
//         // dungeonUI.displayChamberInfo(*hiddenDungeon);

//     } else if (number == 19){ // BATTLE
//         // int chamNum;
//         // cout << "Enter a number: ";
//         // cin >> chamNum;  

//         // SET UNITS
//         vector<Unit*> ally;
//         vector<Unit*> enemy;
//         queue<Unit*> q;
//         Stats s(10, 10, 10, 10, 10);
//         Assassin* player = new Assassin("Jake", 300, 2, 50, 5, 50, s, 0.9, 0.3);
//         Ally* a1 = new Ally("Nelson", 70, 3, 100, 90, 20, s);
//         Mob* m1 = new Mob("ORC", "Orc 1", 300, 10, 10, 10, 60, s, 400, true);
//         Mob* m2 = new Mob("ORC", "Orc 2", 300, 10, 10, 10, 60, s, 400, true);
//         Mob* m3 = new Mob("ORC", "Orc 3", 300, 10, 10, 10, 60, s, 400, true);
//         ally.push_back(player);
//         ally.push_back(a1);
//         enemy.push_back(m1);
//         enemy.push_back(m2);
//         enemy.push_back(m3);
//         q.push(player);
//         q.push(m2);
//         q.push(m1);
//         q.push(a1);
//         q.push(m3);

//         // SET SKILLS
//         DamageSkill* s1 = new DamageSkill(1, "Fireball", 100, 1, 0, "E0", "Y'know a fireball", 300);
//         DamageSkill* s2 = new DamageSkill(1, "Baseball", 20, 1, 0, "E0", "Y'know a fireball", 300);
//         DamageSkill* s3 = new DamageSkill(1, "Slimeball", 10, 1, 0, "E0", "Y'know a fireball", 300);
//         HealSkill* s4 = new HealSkill(1, "Broball", 60, 1, 0, "E0", "Y'know a fireball", 200);
//         HealSkill* s5 = new HealSkill(1, "Deezballz", 70, 1, 0, "E0", "Y'know a fireball", 300);
//         HealSkill* s6 = new HealSkill(1, "Healball", 10, 1, 0, "E0", "Y'know a fireball", 300);
//         vector<Skill*> skills;
//         skills.push_back(s1);
//         skills.push_back(s2);
//         skills.push_back(s3);
//         skills.push_back(s4);
//         skills.push_back(s5);
//         skills.push_back(s6);
//         player->setSkill(skills);

//         // SET ITEMS
//         map<string, double> effMod = {{"health", 10}};
//         map<string, double> tarMod = {{"attack", 20}};
//         Effect* nine = new Effect("Internal", "Something about internalizing or something like that", 0, 3, effMod, tarMod);
//         map<string, double> modsNegHealth = {{"health", -200}, {"health%", -0.5}};
//         map<string, double> modsPosHealth = {{"health", 200}, {"health%", 0.5}};
//         map<string, double> modsNegMana = {{"mana", -30}, {"mana%", -0.4}};
//         map<string, double> modsPosMana = {{"mana", 30}, {"mana%", 0.4}};
//         Potion* ci1 = new Potion("STR", "String", 'S', modsNegHealth, nine);
//         Potion* ci2 = new Potion("BRO", "Bruh", 'S', modsPosHealth);
//         Potion* ci3 = new Potion("CAT", "Neko nyan nyan", 'S', modsNegMana, nine);
//         Potion* ci4 = new Potion("DOG", "Inu wan wan", 'S', modsPosMana);

//         Weapon* w1 = new Weapon("GST", "Golden Staff", 100, 'C',s);
//         Armor* ar1 = new Armor("DGH", "Dragon Helmet", 'A', "Head",s);
//         Armor* ar2 = new Armor("DGC", "Dragon Chestplate", 'S', "Body",s);
//         Armor* ar3 = new Armor("DGL", "Dragon Leg", 'B', "Leg",s);
//         Pendant* p1 = new Pendant("KLP", "Dragon Leg", 'B', 20, 10, 30,s);

//         vector<EquipmentItem*> h = {w1, ar1, ar2, ar3, p1};
//         EquipmentInventory* ei = new EquipmentInventory(4, 8);
//         ei->addItem(w1);
//         ei->addItem(ar1); 
//         ei->addItem(ar2); 
//         ei->addItem(ar3); 
//         ei->addItem(p1); 
//         player->setEquipmentInventory(ei);

//         ConsumableInventory* ci = new ConsumableInventory(4, 8);
//         ci->addItem(ci1, 10);
//         ci->addItem(ci2, 20);
//         ci->addItem(ci3, 47);
//         ci->addItem(ci4, 32);
//         player->setConsumableInventory(ci);

//         // BattleUI::displayUnits(ally, enemy, q);
//         BattleUI::activeAlly = ally;
//         BattleUI::activeEnemies = enemy;
//         BattleUI::que = q;
//         BattleUI::chamberNo = 100;
//         BattleUI::playerTurn(player);
//         // BattleUI::selectEnemyTarget(ally, enemy, q, 100);
//         // BattleUI::selectAllyTarget(ally, enemy, q, 100);
//         // BattleUI::displaySkills(ally, enemy, q, 100, player);
//         // Character* cPlayer = player;
//         // CharUI::displayCharacterInfo(*cPlayer);
//         std::cout << "\033[0m"; 
//         std::cout.flush();
//     } else if (number == 20) { // INVENTORY DISPLAY
//         InventoryUI inv = InventoryUI();
//         Stats s(10, 10, 10, 10, 10);
//         Assassin* player = new Assassin("Jake", 300, 2, 50, 5, 50, s, 0.9, 0.3);

//         ConsumableItem* ci1 = new ConsumableItem("STR", "String", 'S');
//         ConsumableItem* ci2 = new ConsumableItem("BRO", "Bruh", 'S');
//         ConsumableItem* ci3 = new ConsumableItem("CAT", "Neko nyan nyan", 'S');

//         Weapon* w1 = new Weapon("GST", "Golden Staff", 100, 'C',s);
//         Armor* a1 = new Armor("DGH", "Dragon Helmet", 'A', "Head",s);
//         Armor* a2 = new Armor("DGC", "Dragon Chestplate", 'S', "Body",s);
//         Armor* a3 = new Armor("DGL", "Dragon Leg", 'B', "Leg",s);
//         Pendant* p1 = new Pendant("KLP", "Dragon Leg", 'B', 20, 10, 30,s);

//         vector<EquipmentItem*> h = {w1, a1, a2, a3, p1};
//         EquipmentInventory* ei = new EquipmentInventory(4, 8);
//         ei->addItem(w1);
//         ei->addItem(a1); 
//         ei->addItem(a2); 
//         ei->addItem(a3); 
//         ei->addItem(p1); 
//         player->setEquipmentInventory(ei);

//         ConsumableInventory* ci = new ConsumableInventory(4, 8);
//         ci->addItem(ci1, 10);
//         ci->addItem(ci2, 5000);
//         ci->addItem(ci3, 47);
//         player->setConsumableInventory(ci);

//         // for (auto row : player->getConsumableInventory()->getBackpack()){
//         //     for (auto slot : row){
//         //         ConsumableItem* item = slot.getConsumableItem();
//         //         if (!item) 
//         //             continue;               
//         //         cout
//         //             << item->getItemName()
//         //             << " "
//         //             << slot.getItemAmount()
//         //             << "\n";
//         //         }
//         // }
        
//         inv.mainMenu(player);
//     } else if(number == 21){
//         GameState::loadEffect("./data/save1/effect.txt");
//         GameState::loadEquipmentItem("./data/save1/equipmentitem.txt");
//         GameState::loadConsumableItem("./data/save1/consumableitem.txt");
//         GameState::loadShop("./data/save1/shopitem.txt");
//         GameState::loadInventorySlot("./data/save1/inventoryslot.txt");
//         GameState::loadEquipmentInventory("./data/save1/equipmentinventory.txt");
//         GameState::loadConsumableInventory("./data/save1/consumableinventory.txt");
//         GameState::loadCharacter("./data/save1/character.txt");
//         Character* play = GameState::getPlayer();
//         GameState::loadGameStateInventoryToCharacter(play);

//         // for(auto value: GameState::getEquipmentItems()){
//         //     cout << value.first << endl;
//         // }
        
//         int x;
//         // while(true){
//         //     Shop a;
//         //     a.restock(GameState::getShopPool());
//         //     vector<ShopItem> currentCat = a.getHeadShop();
//         //     for(int i=0;i<currentCat.size();i++){
//         //         currentCat[i].display();
//         //     }
//         //     cin >> x;
//         // }
//         Character* character = GameState::getPlayer();
        
//         ShopUI shopUI;
//         // skillUI.displaySkillTree();
//         // skillUI.displayLearntSkill(character);
//         // skillUI.skillAdvancementsInfo();
//         InventoryUI invUI;
//         invUI.mainMenu(character);
//         shopUI.main(character);
//         invUI.mainMenu(character);
        
//         character->getEquipmentInventory()->displayHeadArmorInventory();
//         cout << endl;
//         character->getConsumableInventory()->displayConsumableInventory();
//     } else if(number==22){ // GACHA
//         GameState::loadEffect("./data/save1/effect.txt");
//         for(auto value: GameState::getErrorBuffer()){
//             cout << value << endl;
//         }
//         GameState::loadEquipmentItem("./data/save1/equipmentitem.txt");
//         GameState::loadConsumableItem("./data/save1/consumableitem.txt");
//         GameState::loadShop("./data/save1/shopitem.txt");
//         GameState::loadInventorySlot("./data/save1/inventoryslot.txt");
//         GameState::loadEquipmentInventory("./data/save1/equipmentinventory.txt");
//         GameState::loadConsumableInventory("./data/save1/consumableinventory.txt");
//         GameState::loadCharacter("./data/save1/character.txt");
//         Character* play = GameState::getPlayer();
//         GameState::loadGameStateInventoryToCharacter(play);

//         // for(auto value: GameState::getEquipmentItems()){
//         //     cout << value.first << endl;
//         // }
        
//         int x;
//         // while(true){
//         //     Shop a;
//         //     a.restock(GameState::getShopPool());
//         //     vector<ShopItem> currentCat = a.getHeadShop();
//         //     for(int i=0;i<currentCat.size();i++){
//         //         currentCat[i].display();
//         //     }
//         //     cin >> x;
//         // }
//         Character* character = GameState::getPlayer();
        
//         GachaUI gachaUI;
//         // skillUI.displaySkillTree();
//         // skillUI.displayLearntSkill(character);
//         // skillUI.skillAdvancementsInfo();
//         gachaUI.main(character);
//         character->getEquipmentInventory()->displayWeaponInventory();
//         cout << endl;
//         // character->getConsumableInventory()->displayConsumableInventory(); // segfault???
//     }

//     return 0;
// }