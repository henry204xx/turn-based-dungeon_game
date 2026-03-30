#include "../../include/GameState.hpp"
using namespace std::filesystem;

Character* GameState::player;
Equipment GameState::equipment;
map<string, ConsumableItem*> GameState::consumableItem;
map<string, EquipmentItem*> GameState::equipmentItem;
pair<int, int> GameState::inventorySlot;
vector<ConsumableInventorySlot> GameState::consumableInventory;
vector<EquipmentItem*> GameState::equipmentInventory;
map<string, Mob*> GameState::mobs;
map<string, Ally*> GameState::allies;
vector<ShopItem> GameState::shopPool;
map<string, Effect*> GameState::effects;
map<int, Skill*> GameState::skills;
vector<string> GameState::errorBuffer;
GlobalCounter GameState::globalCounter;
Shop GameState::shop;

string dataPath = "./data";

// ----------- NEW GAME METHODS -----------
void GameState::createNewGame(string name, string type, string path, string mode){
    string fullPath = dataPath + path;

    // Check if folder exists
    if (exists(fullPath) && is_directory(fullPath)) {
        // 1. Effect
        string loadoutEffectPath = dataPath + "/config/" + mode + "/effect.txt";
        string effectDest = fullPath + "/effect.txt";
        copyFile(loadoutEffectPath, effectDest);
        loadEffect(effectDest);

        // 2. Skill
        string loadoutSkillPath = dataPath + "/config/" + mode + "/skill.txt";
        string skillDest = fullPath + "/skill.txt";
        copyFile(loadoutSkillPath, skillDest);
        loadSkill(skillDest);

        // 3. General ConsumableItem
        string loadoutConsumableItemPath = dataPath + "/config/" + mode + "/consumableitem.txt";
        string consumableItemDest = fullPath + "/consumableitem.txt";
        copyFile(loadoutConsumableItemPath, consumableItemDest);
        loadConsumableItem(consumableItemDest);

        // 4. General EquipmentItem
        string loadoutEquipmentItemPath = dataPath + "/config/" + mode + "/equipmentitem.txt";
        string equipmentItemDest = fullPath + "/equipmentitem.txt";
        copyFile(loadoutEquipmentItemPath, equipmentItemDest);
        loadEquipmentItem(loadoutEquipmentItemPath);

        // 5. Owned ConsumableInventory
        string loadoutConsumableInventoryPath = dataPath + "/config/" + mode + "/consumableinventory.txt";
        string consumableInventoryDest = fullPath + "/consumableinventory.txt";
        if (exists(loadoutConsumableInventoryPath)) {
            copyFile(loadoutConsumableInventoryPath, consumableInventoryDest);
        } else {
            ofstream(consumableInventoryDest); // Create empty
        }
        loadConsumableInventory(consumableInventoryDest);

        // 6. Owned EquipmentInventory
        string loadoutEquipmentInventoryPath = dataPath + "/config/" + mode + "/equipmentinventory.txt";
        string equipmentInventoryDest = fullPath + "/equipmentinventory.txt";
        if (exists(loadoutEquipmentInventoryPath)) {
            copyFile(loadoutEquipmentInventoryPath, equipmentInventoryDest);
        } else {
            ofstream(equipmentInventoryDest); // Create empty
        }
        loadEquipmentInventory(equipmentInventoryDest);

        // 7. Equipped EquipmentItem
        string loadoutEquipmentPath = dataPath + "/config/" + mode + "/equipment.txt";
        string equipmentDest = fullPath + "/equipment.txt";
        if (exists(loadoutEquipmentPath)) {
            copyFile(loadoutEquipmentPath, equipmentDest);
        } else {
            ofstream equipmentFile(equipmentDest); // TO DO CREATE EMPTY EQUIPMENT DESTINATION
            equipmentFile << "WEAPON - - 0 0" << endl;
            equipmentFile << "HEAD - - 0 0" << endl;
            equipmentFile << "BODY - - 0 0" << endl;
            equipmentFile << "LEG - - 0 0" << endl;
            equipmentFile << "PENDANT - - 0 0" << endl;
        }
        loadEquipment(loadoutEquipmentPath);

        // 8. Ally
        string loadoutAllyPath = dataPath + "/config/" + mode + "/ally.txt";
        string allyLootDest = fullPath + "/ally.txt";
        copyFile(loadoutAllyPath, allyLootDest);
        loadAllies(loadoutAllyPath);

        // 9. Character
        string loadoutCharacterPath = dataPath + "/config/" + mode + "/character.txt";
        string characterDest = fullPath + "/character.txt";
        Character* p = readCharacterFile(loadoutCharacterPath);
        createNewCharacter(name, type, characterDest, p);
        loadCharacter(characterDest);

        // 10. Mob
        string loadoutMobPath = dataPath + "/config/" + mode + "/mob.txt";
        string mobDest = fullPath + "/mob.txt";
        copyFile(loadoutMobPath, mobDest);
        loadMobs(loadoutMobPath);

        // 11. MobLoot
        string loadoutMobLootPath = dataPath + "/config/" + mode + "/mobloot.txt";
        string mobLootDest = fullPath + "/mobloot.txt";
        copyFile(loadoutMobLootPath, mobLootDest);
        loadMobLoot(loadoutMobLootPath);

        // 12. Shop
        string loadoutShopPath = dataPath + "/config/" + mode + "/shopitem.txt";
        string shopDest = fullPath + "/shopitem.txt";
        copyFile(loadoutShopPath, shopDest);
        loadShop(loadoutShopPath);


        // 13. Inventory slot
        string loadoutInventorySlotPath = dataPath + "/config/" + mode + "/inventoryslot.txt";
        string inventorySlotDest = fullPath + "/inventoryslot.txt";
        copyFile(loadoutInventorySlotPath, inventorySlotDest);
        loadInventorySlot(loadoutInventorySlotPath);

        // n. GlobalCount

        // Quest
        // string loadoutQuest = dataPath + "config/" + mode + "/quest.txt";
        // string questFileDest = fullPath + "/quest.txt";
        // copyFile(loadoutQuest, questFileDest);
        // loadSkills(loadoutQuest);

        // Mob kill
        // string loadoutMobKill = dataPath + "config/" + mode + "/mobkill.txt";
        // string mobKillFileDest = fullPath + "/mobkill.txt";
        // copyFile(loadoutMobKill, mobKillFileDest);
        // loadMobKills(loadoutMobKill);
        
        // Dungeon count
        // string loadoutQuestCount = dataPath + "config/" + mode + "/dungeoncount.txt";
        // string questCountFileDest = fullPath + "/dungeoncount.txt";
        // copyFile(loadoutQuestCount, questCountFileDest);
        // loadDungeonCount(loadoutQuestCount);

        // Item count
        // string loadoutItemCount = dataPath + "config/" + mode + "/itemcount.txt";
        // string itemCountFileDest = fullPath + "/itemcount.txt";
        // copyFile(loadoutItemCount, itemCountFileDest);
        // loadItemCount(loadoutItemCount);
    } else {
        string message = fullPath + " does not exist!";
        GameState::errorBuffer.push_back(message);
        // cerr << message << endl;
    }   
}

void GameState::createNewCharacter(string name, string type, string path, Character* p){  
    // Create file
    ofstream outFile(path); 
    if (!outFile) {
        string message = "Failed to create character file at: " + path;
        GameState::errorBuffer.push_back(message);
        // cerr << message << endl;
        return;
    }

    if (p == nullptr){
        string message = "Failed load character from config";
        GameState::errorBuffer.push_back(message);
        // cerr << message << endl;
    }

    // Type
    outFile << type << endl;  

    // Name
    outFile << name << endl;

    // Health, HealthRegen, Mana, ManaRegen, AttackDamage
    outFile << p->getMaxHealth() << endl;
    outFile << p->getHealthRegen() << endl;
    outFile << p->getMaxMana() << endl;
    outFile << p->getManaRegen() << endl;
    outFile << p->getAttackDamage() << endl;

    // Stats 
    outFile << p->getStrength() << " " << p->getIntelligence() << " " << p->getAgility() << " " << p->getDefense() << " " << p->getSpeed() << endl;

    // Level, Exp, Mastery, Gold
    outFile << p->getLevel() << endl;
    outFile << p->getExp() << endl;
    outFile << p->getMastery() << endl;
    outFile << p->getGold() << endl;

    // Specific path attributes
    if (Mage* m = dynamic_cast<Mage*>(p)) {
        outFile << m->getExtraMana() << endl; 
    } else if (Berserker* b = dynamic_cast<Berserker*>(p)) {
        outFile << b->getRageMultiplier() << endl;
    } else if (Necromancer* n = dynamic_cast<Necromancer*>(p)) {
        outFile << n->getSummon()->getName() << " " << n->getSummonChance() << endl;
    } else if (Assassin* a = dynamic_cast<Assassin*>(p)) {
        outFile << a->getCriticalChance() << " " << a->getCriticalMultiplier() << endl;
    } else if (Fighter* f = dynamic_cast<Fighter*>(p)) {
        outFile << f->getBlockChance() << endl;
    }

    // Skills
    const auto& skills = p->getSkills();
    if (skills.empty()){
        outFile << 0;
    } else {
        for (size_t i = 0; i < skills.size(); ++i) {
            outFile << skills[i]->getSkillID();
            if (i != skills.size() - 1) {
                outFile << ";";
            }
        }
    } 

    outFile.close();
}

Character* GameState::readCharacterFile(string path) {
    if (!exists(path)) {
        string message = "File not found: " + path;
        GameState::errorBuffer.push_back(message);
        // cerr << message << endl;
        return nullptr;
    }

    ifstream file(path);
    string line;
    int lineNumber = 0;

    auto nextLine = [&](string& out) -> bool {
        if (getline(file, out)) {
            ++lineNumber;
            return true;
        } else {
            string message = "[character.txt: line " + to_string(lineNumber + 1) + "] Unexpected end of file.";
            GameState::errorBuffer.push_back(message);
            // cerr << message << endl;
            return false;
        }
    };

    string type;
    if (!nextLine(type)) return nullptr;

    string name;
    if (!nextLine(name)) return nullptr;

    int health, healthRegen, mana, manaRegen, attackDamage;
    try {
        if (!nextLine(line)) return nullptr; health = stoi(line);
        if (!nextLine(line)) return nullptr; healthRegen = stoi(line);
        if (!nextLine(line)) return nullptr; mana = stoi(line);
        if (!nextLine(line)) return nullptr; manaRegen = stoi(line);
        if (!nextLine(line)) return nullptr; attackDamage = stoi(line);
    } catch (...) {
        string message = "[character.txt: line " + to_string(lineNumber) + "] Failed to parse base stats";
        GameState::errorBuffer.push_back(message);
        // cerr << message << endl;
        return nullptr;
    }

    if (!nextLine(line)) return nullptr;
    istringstream issStats(line);
    int str, intel, agi, arm, spd;
    if (!(issStats >> str >> intel >> agi >> arm >> spd)) {
        string message = "[character.txt: line " + to_string(lineNumber) + "] Failed to parse stat line";
        GameState::errorBuffer.push_back(message);
        // cerr << message << endl;
        return nullptr;
    }
    Stats s(str, intel, agi, arm, spd);

    int level, exp, mastery, gold;
    try {
        if (!nextLine(line)) return nullptr; level = stoi(line);
        if (!nextLine(line)) return nullptr; exp = stoi(line);
        if (!nextLine(line)) return nullptr; mastery = stoi(line);
        if (!nextLine(line)) return nullptr; gold = stoi(line);
    } catch (...) {
        string message = "[character.txt: line " + to_string(lineNumber) + "] Failed to parse level/exp/mastery/gold";
        GameState::errorBuffer.push_back(message);
        // cerr << message << endl;
        return nullptr;
    }

    Character* p = nullptr;
    try {
        if (type == "Assassin") {
            if (!nextLine(line)) return nullptr;
            istringstream iss(line);
            double criChan, criMul;
            if (!(iss >> criChan >> criMul)) throw std::runtime_error("Invalid Assassin attributes");
            p = new Assassin(name, health, healthRegen, mana, manaRegen, attackDamage, s, criChan, criMul);

        } else if (type == "Berserker") {
            if (!nextLine(line)) return nullptr;
            double rageMul = stod(line);
            p = new Berserker(name, health, healthRegen, mana, manaRegen, attackDamage, s, rageMul);

        } else if (type == "Mage") {
            if (!nextLine(line)) return nullptr;
            int extraMana = stoi(line);
            p = new Mage(name, health, healthRegen, mana, manaRegen, attackDamage, s, extraMana);

        } else if (type == "Necromancer") {
            if (!nextLine(line)) return nullptr;
            istringstream iss(line);
            string summonName;
            double summonChance;
            if (!(iss >> summonName >> summonChance)) throw std::runtime_error("Invalid Necromancer attributes");

            auto summonIt = allies.find(summonName);
            if (summonIt == allies.end()) {
                string message = "[character.txt: line " + to_string(lineNumber) + "] Summon name cannot be found: " + summonName;
                // cerr << message << endl;
                GameState::errorBuffer.push_back(message);
                return nullptr;
            }
            p = new Necromancer(name, health, healthRegen, mana, manaRegen, attackDamage, s, summonIt->second, summonChance);

        } else if (type == "Fighter") {
            if (!nextLine(line)) return nullptr;
            double blockChance = stod(line);
            p = new Fighter(name, health, healthRegen, mana, manaRegen, attackDamage, s, blockChance);
        }
    } catch (const std::exception& e) {
        string message = "[character.txt: line " + to_string(lineNumber) + "] Error parsing specific attributes for type " + type + ": " + e.what();
        GameState::errorBuffer.push_back(message);
        // cerr << message << endl;
        return nullptr;
    }

    vector<Skill*> charSkill;
    if (!nextLine(line)) return nullptr;
    try {
        int val = stoi(line);   
        if (val != 0) {
            stringstream skillStream(line);
            string skillEntry;
            while (getline(skillStream, skillEntry, ';')) {
                try {
                    int skillID = stoi(skillEntry);
                    auto skillIt = skills.find(skillID);
                    if (skillIt != skills.end()) {
                        charSkill.push_back(skillIt->second);
                    } else {
                        string message = "[character.txt: line " + to_string(lineNumber) + "] Skill with ID " + to_string(skillID) + " not found.";
                        GameState::errorBuffer.push_back(message);
                        // cerr << message << endl;
                    }
                } catch (...) {
                    string message = "[character.txt: line " + to_string(lineNumber) + "] Failed to parse skill ID: " + skillEntry;
                    GameState::errorBuffer.push_back(message);
                    // cerr << message << endl;
                }
            }
        }
    } catch (...) {
        string message = "[character.txt: line " + to_string(lineNumber) + "] Failed to parse skill list";
        GameState::errorBuffer.push_back(message);
        // cerr << message << endl;
        return nullptr;
    }

    if (p != nullptr) {
        p->setLevel(level);
        p->setExp(exp);
        p->setMastery(mastery);
        p->setGold(gold);
        p->setSkill(charSkill);
        return p;
    } else {
        string message = "[character.txt: line " + to_string(lineNumber) + "] Failed to read character from: " + path;
        GameState::errorBuffer.push_back(message);
        // cerr << message << endl;
        return nullptr;
    }
}

// ----------- GETTER METHODS -----------
Character* GameState::getPlayer() {
    return player;
}

Equipment& GameState::getEquipment() {
    return equipment;
}

map<string, ConsumableItem*>& GameState::getConsumableItems() {
    return consumableItem;
}

map<string, EquipmentItem*>& GameState::getEquipmentItems() {
    return equipmentItem;
}

pair<int, int>& GameState::getInventorySlot(){
    return inventorySlot;
}

vector<ConsumableInventorySlot>& GameState::getConsumableInventory() {
    return consumableInventory;
}

vector<EquipmentItem*>& GameState::getEquipmentInventory() {
    return equipmentInventory;
}

map<string, Mob*>& GameState::getMobs() {
    return mobs;
}

map<string, Ally*>& GameState::getAllies() {
    return allies;
}

vector<ShopItem>& GameState::getShopPool() {
    return shopPool;
}

map<string, Effect*>& GameState::getEffects() {
    return effects;
}

map<int, Skill*>& GameState::getSkills() {
    return skills;
}

vector<string>& GameState::getErrorBuffer(){
    return errorBuffer;
}

GlobalCounter& GameState::getGlobalCounter() {
    return globalCounter;
}

Shop& GameState::getShop(){
    return shop;
}

// ----------- SETTER METHODS -----------

void GameState::setPlayer(Character* c){
    player = c;
}

void GameState::setEquipment(Equipment eq){
    equipment = eq;
}

void GameState::setConsumableInventory(vector<ConsumableInventorySlot> cis){
    consumableInventory = cis;
}

void GameState::setEquipmentInventory(vector<EquipmentItem*> eis){
    equipmentInventory = eis;
}

// ----------- HELPER METHODS -----------
void GameState::copyFile(const string& sourcePath, const string& destPath) {
    ifstream sourceFile(sourcePath, ios::in);
    ofstream destFile(destPath, ios::out);
    
    if (!sourceFile.is_open()) {
        string message = "[FILE] Error: Failed to open source file: " + sourcePath;
        GameState::errorBuffer.push_back(message);
        // cerr << message << endl;
        return;
    }
    if (!destFile.is_open()) {
        string message = "[FILE] Error: Failed to open destination file: " + destPath;
        GameState::errorBuffer.push_back(message);
        // cerr << message << endl;
        return;
    }

    char ch;
    while (sourceFile.get(ch)) {
        destFile.put(ch); 
    }

    sourceFile.close();
    destFile.close();
}

string GameState::underScoreToSpace(string s){
    for (char& c : s) {
        if (c == '_') {
            c = ' ';
        }
    }
    return s;
}

bool GameState::parseBool(const std::string& str) {
    return (str == "1" || str == "true" || str == "True" || str == "TRUE");
}

void GameState::clearErrorBuffer(){
    GameState::getErrorBuffer().clear();
}

void GameState::printErrorBuffer(){
    cout << "| " << "\033[31m" << "LOADING ERROR LOG" << "\033[0m" << string(130, ' ') << '|' << endl;
    cout << '|' << string(148, ' ') << '|' << endl;
    for (const auto& entry : GameState::getErrorBuffer()){
        string displayLine;

        if (entry.rfind("[CRITICAL]", 0) == 0) {  // starts with [CRITICAL]
            string coloredPrefix = "\033[31m[CRITICAL]\033[0m";
            string rest = entry.substr(10);
            displayLine = coloredPrefix + rest;
        } else if (entry.size() > 0 && entry[0] == '[') {
            size_t closeBracket = entry.find(']');
            if (closeBracket != string::npos) {
                string prefix = entry.substr(0, closeBracket + 1);
                string rest = entry.substr(closeBracket + 1);
                displayLine = "\033[33m" + prefix + "\033[0m" + rest;  
            } else {
                displayLine = entry;
            }

        } else {
            displayLine = entry;
        }

        int len = UIHelper::visualLength(displayLine);
        if (len <= 147){
            cout << "| " << displayLine << string(147 - len, ' ') << '|' << endl;
        } else {
            cout << "| " << displayLine << endl;
        }
    }
    cout << '|' << string(148, ' ') << '|' << endl;
    cout << '+' << string(148, '-') << '+' << endl;
}