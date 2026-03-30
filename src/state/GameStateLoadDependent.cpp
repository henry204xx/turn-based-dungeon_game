#include "../../include/GameState.hpp"
using namespace filesystem;

// ----------- LOAD METHODS -----------
void GameState::loadGame(string path){
    string folderPath = dataPath + path;
    loadInventorySlot(folderPath + "/inventoryslot.txt");
    loadEffect(folderPath + "/effect.txt");
    loadSkill(folderPath + "/skill.txt");
    loadConsumableItem(folderPath + "/consumableitem.txt");
    loadEquipmentItem(folderPath + "/equipmentitem.txt");

    loadConsumableInventory(folderPath + "/consumableinventory.txt");
    loadEquipmentInventory(folderPath + "/equipmentinventory.txt");
    loadEquipment(folderPath + "/equipment.txt");

    loadMobs(folderPath + "/mob.txt");
    loadMobLoot(folderPath + "/mobloot.txt");
    loadShop(folderPath + "/shopitem.txt");
    loadAllies(folderPath + "/ally.txt");

    loadCharacter(folderPath + "/character.txt");
}

void GameState::loadCharacter(string path){
    if (!exists(path)) {
        string message = "[FILE] File not found: " + path;
        GameState::errorBuffer.push_back(message);
        // cerr << message << endl;
        return;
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
    if (!nextLine(type)) return;

    // Validate type
    static const set<string> validTypes = {"Assassin", "Berserker", "Fighter", "Mage", "Necromancer"};
    if (validTypes.find(type) == validTypes.end()) {
        string message = "[character.txt: line " + to_string(lineNumber) + "] Invalid character type: " + type;
        GameState::errorBuffer.push_back(message);
        // cerr << message << endl;
        return;
    }

    string name;
    if (!nextLine(name)) return;

    int health, healthRegen, mana, manaRegen, attackDamage;
    try {
        if (!nextLine(line)) return; health = stoi(line);
        if (!nextLine(line)) return; healthRegen = stoi(line);
        if (!nextLine(line)) return; mana = stoi(line);
        if (!nextLine(line)) return; manaRegen = stoi(line);
        if (!nextLine(line)) return; attackDamage = stoi(line);
    } catch (...) {
        string message = "[character.txt: line " + to_string(lineNumber) +  "] Failed to parse base stats" + type;
        GameState::errorBuffer.push_back(message);
        // cerr << message << endl;
        return;
    }

    if (!nextLine(line)) return;
    istringstream issStats(line);
    int str, intel, agi, arm, spd;
    if (!(issStats >> str >> intel >> agi >> arm >> spd)) {
        string message = "[character.txt: line " + to_string(lineNumber) +  "] Failed to parse stat line";
        GameState::errorBuffer.push_back(message);
        // cerr << message << endl;
        return;
    }
    Stats s(str, intel, agi, arm, spd);

    int level, exp, mastery, gold;
    try {
        if (!nextLine(line)) return; level = stoi(line);
        if (!nextLine(line)) return; exp = stoi(line);
        if (!nextLine(line)) return; mastery = stoi(line);
        if (!nextLine(line)) return; gold = stoi(line);
    } catch (...) {
        string message = "[character.txt: line " + to_string(lineNumber) +  "] Failed to parse level/exp/mastery/gold";
        GameState::errorBuffer.push_back(message);
        // cerr << message << endl;
        return;
    }

    Character* p = nullptr;

    try {
        if (type == "Assassin") {
            if (!nextLine(line)) return;
            istringstream iss(line);
            double criChan, criMul;
            if (!(iss >> criChan >> criMul)) throw runtime_error("Invalid Assassin attributes " + line + " sentinel");
            p = new Assassin(name, health, healthRegen, mana, manaRegen, attackDamage, s, criChan, criMul);

        } else if (type == "Berserker") {
            if (!nextLine(line)) return;
            int rageMul = stoi(line);
            p = new Berserker(name, health, healthRegen, mana, manaRegen, attackDamage, s, rageMul);

        } else if (type == "Mage") {
            if (!nextLine(line)) return;
            int extraMana = stoi(line);
            p = new Mage(name, health, healthRegen, mana, manaRegen, attackDamage, s, extraMana);

        } else if (type == "Necromancer") {
            if (!nextLine(line)) return;
            istringstream iss(line);
            string summonName;
            double summonChance;
            if (!(iss >> summonName >> summonChance)) throw runtime_error("Invalid Necromancer attributes");

            auto summonIt = allies.find(summonName);
            if (summonIt == allies.end()) {
                string message = "[character.txt: line " + to_string(lineNumber) + "] Summon name cannot be found: " + summonName;
                GameState::errorBuffer.push_back(message);
                // cerr << message << endl;
                return;
            }
            p = new Necromancer(name, health, healthRegen, mana, manaRegen, attackDamage, s, summonIt->second, summonChance);

        } else if (type == "Fighter") {
            if (!nextLine(line)) return;
            double blockChance = stod(line);
            p = new Fighter(name, health, healthRegen, mana, manaRegen, attackDamage, s, blockChance);
        }
    } catch (const exception& e) {
        string message = "[character.txt: line " + to_string(lineNumber) + "] Error parsing specific attributes for type " + type + ": " + e.what();
        GameState::errorBuffer.push_back(message);
        // cerr << message << endl;
        return;
    }

    // Get skills
    vector<Skill*> charSkill;
    if (!nextLine(line)) return;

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
                        string message = "[character.txt: line " + to_string(lineNumber) + "] Skill with ID: " + to_string(skillID) + " cannot be found.";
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
        string message = "[character.txt: line " + to_string(lineNumber) +  "] Failed to parse skill list";
        GameState::errorBuffer.push_back(message);
        // cerr << message << endl;
        return;
    }

    if (p != nullptr){
        p->setLevel(level);
        p->setExp(exp);
        p->setMastery(mastery);
        p->setGold(gold);
        p->setSkill(charSkill);
        player = p;
    } else {
        string message = "[character.txt: line " + to_string(lineNumber) +  "] Failed to load character: nullptr";
        GameState::errorBuffer.push_back(message);
        // cerr << message << endl;
        return;
    }
}

void GameState::loadConsumableInventory(string path) {
    if (exists(path)) {
        ifstream file(path);
        string line;
        int lineNumber = 0;

        const set<string> validCategories = {"Potion", "EnhanceExp"};

        while (getline(file, line)) {
            ++lineNumber;
            if (line.empty()) continue;

            istringstream iss(line);
            string word;

            string category, id, itemName;
            int amount = 0;

            // Parse category
            try {
                iss >> word;
                category = word;
                if (validCategories.find(category) == validCategories.end()) {
                    string message = "[consumableinventory.txt: line " + to_string(lineNumber) +  "] Invalid item category: " + category;
                    GameState::errorBuffer.push_back(message);
                    // cerr << message << endl;
                    continue;
                }
            } catch (...) {
                string message = "[consumableinventory.txt: line " + to_string(lineNumber) +  "] Failed to parse category";
                GameState::errorBuffer.push_back(message);
                // cerr << message << endl;
                continue;
            }

            // Parse ID
            try {
                iss >> word;
                id = word;
            } catch (...) {
                string message = "[consumableinventory.txt: line " + to_string(lineNumber) +  "] Failed to parse item ID";
                GameState::errorBuffer.push_back(message);
                // cerr << message << endl;
                continue;
            }

            // Parse itemName
            try {
                iss >> word;
                itemName = underScoreToSpace(word);
            } catch (...) {
                string message = "[consumableinventory.txt: line " + to_string(lineNumber) +  "] Failed to parse item name for ID '" + id + "'";
                GameState::errorBuffer.push_back(message);
                // cerr << message << endl;
                continue;
            }

            // Parse amount
            try {
                iss >> word;
                amount = stoi(word);
            } catch (...) {
                string message = "[consumableinventory.txt: line " + to_string(lineNumber) +  "] Failed to parse amount for item '" + itemName + "'";
                GameState::errorBuffer.push_back(message);
                // cerr << message << endl;
                continue;
            }

            if (category == "Potion") {
                auto itemIt = consumableItem.find(id);
                if (itemIt == consumableItem.end()) {
                    string message = "[consumableinventory.txt: line " + to_string(lineNumber) +  "] Potion could not be found: " + itemName;
                    GameState::errorBuffer.push_back(message);
                    // cerr << message << endl;
                    continue;
                }
                Potion* e = dynamic_cast<Potion*>(itemIt->second);
                if (!e) {
                    string message = "[consumableinventory.txt: line " + to_string(lineNumber) +  "] Item ID '" + id + "' is not a Potion!";
                    GameState::errorBuffer.push_back(message);
                    // cerr << message << endl;
                    continue;
                }
                consumableInventory.push_back(ConsumableInventorySlot(e, amount));
            } else if (category == "EnhanceExp") {
                auto itemIt = consumableItem.find(id);
                if (itemIt == consumableItem.end()) {
                    string message = "[consumableinventory.txt: line " + to_string(lineNumber) +  "] Exp enhance material could not be found: " + itemName;
                    GameState::errorBuffer.push_back(message);
                    // cerr << message << endl;
                    continue;
                }
                EnhanceExp* e = dynamic_cast<EnhanceExp*>(itemIt->second);
                if (!e) {
                    string message = "[consumableinventory.txt: line " + to_string(lineNumber) +  "] Item ID '" + id + "' is not an EnhanceExp!";
                    GameState::errorBuffer.push_back(message);
                    // cerr << message << endl;
                    continue;
                }
                consumableInventory.push_back(ConsumableInventorySlot(e, amount));
            } else {
                string message = "[consumableinventory.txt: line " + to_string(lineNumber) +  "] Unknown consumable category: " + category;
                GameState::errorBuffer.push_back(message);
                // cerr << message << endl;
                continue;
            }
        }

        file.close();
    } else {
        string message = "[FILE] File not found: " + path;
        GameState::errorBuffer.push_back(message);
        // cerr << message << endl;
    }
}

void GameState::loadEquipmentInventory(string path) {
    if (exists(path)) {
        ifstream file(path);
        string line;
        int lineNumber = 0;

        const set<string> validCategories = {"Weapon", "Armor", "Pendant"};

        while (getline(file, line)) {
            ++lineNumber;
            if (line.empty()) continue; // Skip empty lines

            istringstream iss(line);
            string word;

            string category, id, itemName;
            int level = 0, exp = 0;

            // Get category
            try {
                iss >> word;
                category = word;
                if (validCategories.find(category) == validCategories.end()) {
                    string message = "[equipmentinventory.txt: line " + to_string(lineNumber) +  "] Invalid equipment category: " + category;
                    GameState::errorBuffer.push_back(message);
                    // cerr << message << endl;
                    continue;
                }
            } catch (...) {
                string message = "[equipmentinventory.txt: line " + to_string(lineNumber) +  "] Failed to parse category";
                GameState::errorBuffer.push_back(message);
                // cerr << message << endl;
                continue;
            }

            // Get id
            try {
                iss >> word;
                id = word;
            } catch (...) {
                string message = "[equipmentinventory.txt: line " + to_string(lineNumber) +  "] Failed to parse item ID for category " + category;
                GameState::errorBuffer.push_back(message);
                // cerr << message << endl;
                continue;
            }

            // Get itemName
            try {
                iss >> word;
                itemName = underScoreToSpace(word);
            } catch (...) {
                string message = "[equipmentinventory.txt: line " + to_string(lineNumber) +  "] Failed to parse item name for ID '" + id + "'"; 
                GameState::errorBuffer.push_back(message);
                // cerr << message << endl;
                continue;
            }

            // Get level
            try {
                iss >> word;
                level = stoi(word);
            } catch (...) {
                string message = "[equipmentinventory.txt: line " + to_string(lineNumber) +  "] Failed to parse level for item '" + itemName + "'"; 
                GameState::errorBuffer.push_back(message);
                // cerr << message << endl;
                continue;
            }

            // Get exp
            try {
                iss >> word;
                exp = stoi(word);
            } catch (...) {
                string message = "[equipmentinventory.txt: line " + to_string(lineNumber) +  "] Failed to parse exp for item '" + itemName + "'"; 
                GameState::errorBuffer.push_back(message);
                // cerr << message << endl;
                continue;
            }

            if (category == "Weapon") {
                auto itemIt = equipmentItem.find(id);
                if (itemIt == equipmentItem.end()) {
                    string message = "[equipmentinventory.txt: line " + to_string(lineNumber) +  "] Weapon could not be found: " + itemName; 
                    GameState::errorBuffer.push_back(message);
                    // cerr << message << endl;
                    continue;
                }
                Weapon* e = dynamic_cast<Weapon*>(itemIt->second);
                if (!e) {
                    string message = "[equipmentinventory.txt: line " + to_string(lineNumber) +  "] Item ID '" + id + "' is not a Weapon!"; 
                    GameState::errorBuffer.push_back(message);
                    // cerr << message << endl;
                    continue;
                }
                Weapon* newEntry = new Weapon(e->getItemID(), e->getItemName(), e->getAttack(), e->getRarity(), level, exp, e->getStats(),
                                              e->getEquipmentEffectsbyIndex(0), e->getEquipmentEffectsbyIndex(1), e->getEquipmentEffectsbyIndex(2));
                equipmentInventory.push_back(newEntry);
            } else if (category == "Armor") {
                auto itemIt = equipmentItem.find(id);
                if (itemIt == equipmentItem.end()) {
                    string message = "[equipmentinventory.txt: line " + to_string(lineNumber) +  "] Armor could not be found: " + itemName; 
                    GameState::errorBuffer.push_back(message);
                    // cerr << message << endl;
                    continue;
                }
                Armor* e = dynamic_cast<Armor*>(itemIt->second);
                if (!e) {
                    string message = "[equipmentinventory.txt: line " + to_string(lineNumber) +  "] Item ID '" + id + "' is not a Armor!"; 
                    GameState::errorBuffer.push_back(message);
                    // cerr << message << endl;
                    continue;
                }
                Armor* newEntry = new Armor(e->getItemID(), e->getItemName(), e->getRarity(), e->getArmorType(), level, exp, e->getStats(),
                                            e->getEquipmentEffectsbyIndex(0), e->getEquipmentEffectsbyIndex(1), e->getEquipmentEffectsbyIndex(2));
                equipmentInventory.push_back(newEntry);
            } else if (category == "Pendant") {
                auto itemIt = equipmentItem.find(id);
                if (itemIt == equipmentItem.end()) {
                    string message = "[equipmentinventory.txt: line " + to_string(lineNumber) +  "] Pendant could not be found: " + itemName; 
                    GameState::errorBuffer.push_back(message);
                    // cerr << message << endl;
                    continue;
                }
                Pendant* e = dynamic_cast<Pendant*>(itemIt->second);
                if (!e) {
                    string message = "[equipmentinventory.txt: line " + to_string(lineNumber) +  "] Item ID '" + id + "' is not a Pendant!"; 
                    GameState::errorBuffer.push_back(message);
                    // cerr << message << endl;
                    continue;
                }
                Pendant* newEntry = new Pendant(e->getItemID(), e->getItemName(), e->getRarity(), e->getExtraHealth(), e->getExtraMana(), e->getAttack(), level, exp, e->getStats(),
                                                e->getEquipmentEffectsbyIndex(0), e->getEquipmentEffectsbyIndex(1), e->getEquipmentEffectsbyIndex(2));
                equipmentInventory.push_back(newEntry);
            } else {
                string message = "[equipmentinventory.txt: line " + to_string(lineNumber) +  "] Unknown equipment category: " + category; 
                GameState::errorBuffer.push_back(message);
                // cerr << message << endl;
                continue;
            }
        }

        file.close();
    } else {
        string message = "[FILE] File not found: " + path;
        GameState::errorBuffer.push_back(message);
        // cerr << message << endl;
        return;
    }
}


void GameState::loadEquipment(string path){
    if (!exists(path)) {
        string message = "[FILE] File not found: " + path;
        GameState::errorBuffer.push_back(message);
        // cerr << message << endl;
        return;
    }

    ifstream file(path);
    string line;
    int lineNumber = 0;

    const set<string> validCategories = {"WEAPON", "HEAD", "BODY", "LEG", "PENDANT"};
    const set<string> validRarities = {"S", "A", "B", "C", "D", "E"};

    while (getline(file, line)) {
        ++lineNumber;
        if (line.empty()) continue;

        istringstream iss(line);
        string word;

        string cat;
        try {
            iss >> word;
            cat = word;
            if (validCategories.find(cat) == validCategories.end()) {
                string message = "[equipmentinventory.txt: line " + to_string(lineNumber) +  "] Invalid equipment category: " + cat;
                GameState::errorBuffer.push_back(message);
                // cerr << message << endl;
                continue;
            }
        } catch (...) {
            string message = "[equipmentinventory.txt: line " + to_string(lineNumber) +  "] Failed to parse category";
            GameState::errorBuffer.push_back(message);
            // cerr << message << endl;
            continue;
        }

        string id;
        try {
            iss >> word;
            id = word;
        } catch (...) {
            string message = "[equipmentinventory.txt: line " + to_string(lineNumber) +  "] Failed to parse item ID for category " + cat;
            GameState::errorBuffer.push_back(message);
            // cerr << message << endl;
            continue;
        }

        string itemName;
        try {
            iss >> word;
            itemName = underScoreToSpace(word);
        } catch (...) {
            string message = "[equipmentinventory.txt: line " + to_string(lineNumber) +  "] Failed to parse item name for ID " + id;
            GameState::errorBuffer.push_back(message);
            // cerr << message << endl;
            continue;
        }

        int level;
        try {
            iss >> word;
            level = stoi(word);
        } catch (...) {
            string message = "[equipmentinventory.txt: line " + to_string(lineNumber) +  "] Failed to parse level for item " + itemName;
            GameState::errorBuffer.push_back(message);
            // cerr << message << endl;
            continue;
        }

        int exp;
        try {
            iss >> word;
            exp = stoi(word);
        } catch (...) {
            string message = "[equipmentinventory.txt: line " + to_string(lineNumber) +  "] Failed to parse experience for item " + itemName;
            GameState::errorBuffer.push_back(message);
            // cerr << message << endl;
            continue;
        }

        bool wear = !(id == "-" || itemName == "-");

        auto itemIt = equipmentItem.find(id);
        if (wear && itemIt == equipmentItem.end()) {
            string message = "[equipmentinventory.txt: line " + to_string(lineNumber) +  "] Item not found: " + itemName + " (ID: " + id + ")";
            GameState::errorBuffer.push_back(message);
            // cerr << message << endl;
            continue;
        }

        if (cat == "WEAPON") {
            if (wear) {
                Weapon* e = dynamic_cast<Weapon*>(itemIt->second);
                if (!e) {
                    string message = "[equipmentinventory.txt: line " + to_string(lineNumber) +  "] Item ID " + id + " is not a Weapon!";
                    GameState::errorBuffer.push_back(message);
                    // cerr << message << endl;
                    continue;
                }
                if (validRarities.find(string(1, e->getRarity())) == validRarities.end()) {
                    string message = "[equipmentinventory.txt: line " + to_string(lineNumber) +  "] Invalid rarity '" + e->getRarity() + "' for Weapon: " + itemName;
                    GameState::errorBuffer.push_back(message);
                    // cerr << message << endl;
                    continue;
                }
                Weapon* newEntry = new Weapon(e->getItemID(), e->getItemName(), e->getAttack(), e->getRarity(), level, exp, e->getStats(),
                                              e->getEquipmentEffectsbyIndex(0), e->getEquipmentEffectsbyIndex(1), e->getEquipmentEffectsbyIndex(2));
                equipment.setWeapon(newEntry);
            } else {
                equipment.setWeapon(nullptr);
            }
        } else if (cat == "HEAD" || cat == "BODY" || cat == "LEG") {
            if (wear) {
                Armor* e = dynamic_cast<Armor*>(itemIt->second);
                if (!e) {
                    string message = "[equipmentinventory.txt: line " + to_string(lineNumber) +  "] Item ID " + id + " is not Armor!";
                    GameState::errorBuffer.push_back(message);
                    // cerr << message << endl;
                    continue;
                }
                if (validRarities.find(string(1, e->getRarity())) == validRarities.end()) {
                    string message = "[equipmentinventory.txt: line " + to_string(lineNumber) +  "] Invalid rarity '" + e->getRarity() + "' for Armor: " + itemName;
                    GameState::errorBuffer.push_back(message);
                    // cerr << message << endl;
                    continue;
                }
                Armor* newEntry = new Armor(e->getItemID(), e->getItemName(), e->getRarity(), cat, level, exp, e->getStats(),
                                            e->getEquipmentEffectsbyIndex(0), e->getEquipmentEffectsbyIndex(1), e->getEquipmentEffectsbyIndex(2));
                if (cat == "HEAD") equipment.setHeadArmor(newEntry);
                else if (cat == "BODY") equipment.setBodyArmor(newEntry);
                else if (cat == "LEG") equipment.setLegArmor(newEntry);
            } else {
                if (cat == "HEAD") equipment.setHeadArmor(nullptr);
                else if (cat == "BODY") equipment.setBodyArmor(nullptr);
                else if (cat == "LEG") equipment.setLegArmor(nullptr);
            }
        } else if (cat == "PENDANT") {
            if (wear) {
                Pendant* e = dynamic_cast<Pendant*>(itemIt->second);
                if (!e) {
                    string message = "[equipmentinventory.txt: line " + to_string(lineNumber) +  "] Item ID " + id + " is not a Pendant!";
                    GameState::errorBuffer.push_back(message);
                    // cerr << message << endl;
                    continue;
                }
                if (validRarities.find(string(1, e->getRarity())) == validRarities.end()) {
                    string message = "[equipmentinventory.txt: line " + to_string(lineNumber) +  "] Invalid rarity '" + e->getRarity() + "' for Pendant: " + itemName;
                    GameState::errorBuffer.push_back(message);
                    // cerr << message << endl;
                    continue;
                }
                Pendant* newEntry = new Pendant(e->getItemID(), e->getItemName(), e->getRarity(), e->getExtraHealth(), e->getExtraMana(), e->getAttack(),
                                                level, exp, e->getStats(), e->getEquipmentEffectsbyIndex(0), e->getEquipmentEffectsbyIndex(1), e->getEquipmentEffectsbyIndex(2));
                equipment.setPendant(newEntry);
            } else {
                equipment.setPendant(nullptr);
            }
        }
    }

    file.close();
}
void GameState::loadGameStateInventoryToCharacter(Character* car){
    // Load ConsumableInventory
    ConsumableInventory* ci = new ConsumableInventory(GameState::inventorySlot.first, GameState::inventorySlot.second);
    ci->setBackpack(reshapeToMatrix(GameState::consumableInventory, GameState::inventorySlot.first, GameState::inventorySlot.second));

    // Load EquipmentInventory 
    EquipmentInventory* ei = new EquipmentInventory(GameState::inventorySlot.first, GameState::inventorySlot.second);
    vector<EquipmentItem*> buff = GameState::equipmentInventory;
    for (auto entry : buff){
        ei->addItem(entry);
    }

    // Load to character
    car->setConsumableInventory(ci);
    car->setEquipmentInventory(ei);
    car->setEquipment(equipment);
}

void GameState::loadInventoryToCharacter(Character* car, EquipmentInventory* ei, ConsumableInventory* ci, Equipment eq){
    car->setConsumableInventory(ci);
    car->setEquipmentInventory(ei);
    car->setEquipment(eq);
}

void GameState::loadMobs(string path) {
    if (!exists(path)) {
        string message = "[FILE] File not found: " + path;
        GameState::errorBuffer.push_back(message);
        // cerr << message << endl;
        return;
    }

    ifstream file(path);
    string line;
    int lineNumber = 0;

    while (getline(file, line)) {
        ++lineNumber;
        if (line.empty()) continue;

        istringstream iss(line);
        string word;

        string id;
        try {
            iss >> word;
            id = word;
        } catch (...) {
            string message = "[mob.txt: line " + to_string(lineNumber) +  "] Failed to parse mobID";
            GameState::errorBuffer.push_back(message);
            // cerr << message << endl;
            continue;
        }

        string name;
        try {
            iss >> word;
            name = underScoreToSpace(word);
        } catch (...) {
            string message = "[mob.txt: line " + to_string(lineNumber) +  "] Failed to parse mobName for mob with ID '" + id + "'";
            GameState::errorBuffer.push_back(message);
            // cerr << message << endl;
            continue;
        }

        int health, healthRegen, mana, manaRegen, attack;
        try {
            iss >> word; health = stoi(word);
            iss >> word; healthRegen = stoi(word);
            iss >> word; mana = stoi(word);
            iss >> word; manaRegen = stoi(word);
            iss >> word; attack = stoi(word);
        } catch (...) {
            string message = "[mob.txt: line " + to_string(lineNumber) +  "] Failed to parse numeric stat(s) for mob: " + name;
            GameState::errorBuffer.push_back(message);
            // cerr << message << endl;
            continue;
        }

        Stats s(0, 0, 0, 0, 0);
        try {
            iss >> word;
            int str, intl, agi, def, spd;
            istringstream statsStream(word);
            string statEntry;
            int idx = 0;

            while (getline(statsStream, statEntry, ';') && idx < 5) {
                int stat = stoi(statEntry);  
                switch (idx) {
                    case 0: str = stat; break;
                    case 1: intl = stat; break;
                    case 2: agi = stat; break;
                    case 3: def = stat; break;
                    case 4: spd = stat; break;
                }
                ++idx;
            }

            if (idx != 5) {
                throw runtime_error("Incomplete stat set");
            }

            s = Stats(str, intl, agi, def, spd);
        } catch (...) {
            string message = "[mob.txt: line " + to_string(lineNumber) +  "] Failed to parse stats for mob: " + name;
            GameState::errorBuffer.push_back(message);
            // cerr << message << endl;
            continue;
        }

        int expReward;
        try {
            iss >> word;
            expReward = stoi(word);
        } catch (...) {
            string message = "[mob.txt: line " + to_string(lineNumber) +  "] Failed to parse experience reward for mob: " + name;
            GameState::errorBuffer.push_back(message);
            // cerr << message << endl;
            continue;
        }

        bool isBoss;
        try {
            iss >> word;
            isBoss = parseBool(word);
        } catch (...) {
            string message = "[mob.txt: line " + to_string(lineNumber) +  "] Failed to parse isBoss flag for mob: " + name;
            GameState::errorBuffer.push_back(message);
            // cerr << message << endl;
            continue;
        }

        map<Skill*, double> mobSkill;
        try {
            iss >> word;
            if (word != "-" && word != "0") {
                stringstream skillStream(word);
                string skillEntry;
                while (getline(skillStream, skillEntry, ',')) {
                    size_t commaPos = skillEntry.find(';');
                    if (commaPos != string::npos) {
                        int skillID = stoi(skillEntry.substr(0, commaPos));
                        double prob = stod(skillEntry.substr(commaPos + 1));

                        auto skillMob = skills.find(skillID);
                        if (skillMob != skills.end()) {
                            mobSkill[skillMob->second] = prob;
                        } else {
                            string message = "[mob.txt: line " + to_string(lineNumber) +  "] Skill with ID: " + to_string(skillID) + " cannot be found for mob: " + name;
                            GameState::errorBuffer.push_back(message);
                            // cerr << message << endl;
                        }
                    } else {
                        string message = "[mob.txt: line " + to_string(lineNumber) +  "] Invalid skill entry format for mob: " + name;
                        GameState::errorBuffer.push_back(message);
                        // cerr << message << endl;
                    }
                }
            }
        } catch (...) {
            string message = "[mob.txt: line " + to_string(lineNumber) +  "] Failed to parse skill list for mob: " + name;
            GameState::errorBuffer.push_back(message);
            // cerr << message << endl;
        }

        Mob* entry = new Mob(id, name, health, healthRegen, mana, manaRegen, attack, s, expReward, isBoss);
        entry->setSkills(mobSkill);
        if (entry) {
            mobs.insert({entry->getMobID(), entry});
        } else {
            string message = "[mob.txt: line " + to_string(lineNumber) +  "] Failed to create mob instance: " + name;
            GameState::errorBuffer.push_back(message);
            // cerr << message << endl;
        }
    }

    file.close();
}

void GameState::loadMobLoot(string path) {
    if (!exists(path)) {
        string message = "[FILE] File not found: " + path;
        GameState::errorBuffer.push_back(message);
        // cerr << message << endl;
        return;
    }

    ifstream file(path);
    string line;
    int lineNumber = 0;

    while (getline(file, line)) {
        ++lineNumber;
        if (line.empty()) continue;

        istringstream iss(line);
        string word;

        try {
            // Get mobID
            string mobID;
            try {
                iss >> word;
                mobID = word;
            } catch (...) {
                string message = "[mob.txt: line " + to_string(lineNumber) +  "] Failed to parse mobID ";
                GameState::errorBuffer.push_back(message);
                // cerr << message << endl;
                continue;
            }

            // Get mobName
            string mobName;
            try {
                iss >> word;
                mobName = underScoreToSpace(word);
            } catch (...) {
                string message = "[mob.txt: line " + to_string(lineNumber) +  "] Failed to parse mobName for mob with ID '" + mobID + "'";
                GameState::errorBuffer.push_back(message);
                // cerr << message << endl;
                continue;
            }

            // Get itemID
            string itemID;
            try {
                iss >> word;
                itemID = word;
            } catch (...) {
                string message = "[mob.txt: line " + to_string(lineNumber) +  "] Failed to parse itemID for mob: " + mobName;
                GameState::errorBuffer.push_back(message);
                // cerr << message << endl;
                continue;
            }

            // Get drop probability
            double prob;
            try {
                iss >> word;
                prob = stod(word);
            } catch (...) {
                string message = "[mob.txt: line " + to_string(lineNumber) +  "] Failed to parse item drop probability for mob: " + mobName;
                GameState::errorBuffer.push_back(message);
                // cerr << message << endl;
                continue;
            }

            // Check if mob exists
            auto mobIt = mobs.find(mobID);
            if (mobIt == mobs.end()) {
                string message = "[mob.txt: line " + to_string(lineNumber) +  "] Mob not found: " + mobName;
                GameState::errorBuffer.push_back(message);
                // cerr << message << endl;
                continue;
            }
            Mob* mob = mobIt->second;

            // Check if item exists (consumable or equipment)
            auto itemConsIt = consumableItem.find(itemID);
            auto itemEquipIt = equipmentItem.find(itemID);
            if (itemConsIt != consumableItem.end()) {
                MobLoot entry;
                entry.setItem(itemConsIt->second);
                entry.setProbability(prob);
                mob->getLootTable().push_back(entry);
            } else if (itemEquipIt != equipmentItem.end()) {
                MobLoot entry;
                entry.setItem(itemEquipIt->second);
                entry.setProbability(prob);
                mob->getLootTable().push_back(entry);
            } else {
                string message = "[mob.txt: line " + to_string(lineNumber) +  "] Item with ID '" + itemID + "' cannot be found";
                GameState::errorBuffer.push_back(message);
                // cerr << message << endl;
                continue;
            }

        } catch (const invalid_argument& e) {
            string message = "[mob.txt: line " + to_string(lineNumber) +  "] Invalid number format: " + e.what();
            GameState::errorBuffer.push_back(message);
            // cerr << message << endl;
        } catch (const runtime_error& e) {
            string message = "[mob.txt: line " + to_string(lineNumber) +  "] " + e.what();
            GameState::errorBuffer.push_back(message);
            // cerr << message << endl;
        } catch (...) {
            string message = "[mob.txt: line " + to_string(lineNumber) +  "] Unknown error while parsing mob loot.";
            GameState::errorBuffer.push_back(message);
            // cerr << message << endl;
        }
    }

    file.close();
}

void GameState::loadShop(string path) {
    if (!exists(path)) {
        string message = "[FILE] File not found: " + path;
        GameState::errorBuffer.push_back(message);
        // cerr << message << endl;
        return;
    }

    ifstream file(path);
    string line;
    int lineNumber = 0;

    while (getline(file, line)) {
        ++lineNumber;
        if (line.empty()) continue; // Skip empty lines

        istringstream iss(line);
        string word;

        try {
            // Get category
            iss >> word;
            string cat = word;

            // Validate category
            if (cat != "Weapon" && cat != "Armor" && cat != "Pendant" && cat != "Consumable") {
                string message = "[shopitem.txt: line " + to_string(lineNumber) +  "] Invalid item category: " + cat;
                GameState::errorBuffer.push_back(message);
                // cerr << message << endl;
                continue;
            }

            // Get itemID
            string itemID;
            try {
                iss >> word;
                itemID = word;
            } catch (...) {
                string message = "[shopitem.txt: line " + to_string(lineNumber) +  "] Failed to parse itemID";
                GameState::errorBuffer.push_back(message);
                // cerr << message << endl;
                continue;
            }

            // Get itemName
            string itemName;
            try {
                iss >> word;
                itemName = underScoreToSpace(word);
            } catch (...) {
                cerr << "[shopitem.txt: line " << lineNumber << "] Failed to parse itemName for item with ID '" << itemID << "'" << endl;
                string message = "[shopitem.txt: line " + to_string(lineNumber) +  "] Failed to parse itemName for item with ID '" + itemID + "'";
                GameState::errorBuffer.push_back(message);
                // cerr << message << endl;
                continue;
            }

            // Get price
            int price;
            try {
                iss >> word;
                price = stoi(word);
            } catch (...) {
                string message = "[shopitem.txt: line " + to_string(lineNumber) +  "] Failed to parse price for item: " + itemName;
                GameState::errorBuffer.push_back(message);
                // cerr << message << endl;
                continue;
            }

            // Get stock
            int stock;
            try {
                iss >> word;
                stock = stoi(word);
            } catch (...) {
                string message = "[shopitem.txt: line " + to_string(lineNumber) +  "] Failed to parse stock for item: " + itemName;
                GameState::errorBuffer.push_back(message);
                // cerr << message << endl;
                continue;
            }

            if (cat == "Consumable") {
                auto itemConsIt = consumableItem.find(itemID);
                if (itemConsIt == consumableItem.end()) {
                    string message = "[shopitem.txt: line " + to_string(lineNumber) +  "] Consumable item with ID '" + itemID + "' not found.";
                    GameState::errorBuffer.push_back(message);
                    // cerr << message << endl;
                    continue;
                }
                IItem* itemCons = itemConsIt->second;
                shopPool.emplace_back(itemCons, price, stock);
            } else {
                auto itemEquipIt = equipmentItem.find(itemID);
                if (itemEquipIt == equipmentItem.end()) {
                    string message = "[shopitem.txt: line " + to_string(lineNumber) +  "] Equipment item with ID '" + itemID + "' not found.";
                    GameState::errorBuffer.push_back(message);
                    // cerr << message << endl;
                    continue;
                }
                IItem* itemEquip = itemEquipIt->second;
                shopPool.emplace_back(itemEquip, price, stock);
            }
        } catch (const invalid_argument& e) {
            cerr << "[shopitem.txt: line " << lineNumber << "] Invalid number format: " << e.what() << endl;
            string message = "[shopitem.txt: line " + to_string(lineNumber) +  "] Invalid number format: " + e.what();
            GameState::errorBuffer.push_back(message);
            // cerr << message << endl;
        } catch (const runtime_error& e) {
            string message = "[shopitem.txt: line " + to_string(lineNumber) +  "] " + e.what();
            GameState::errorBuffer.push_back(message);
            // cerr << message << endl;
        } catch (...) {
            string message = "[shopitem.txt: line " + to_string(lineNumber) +  "] Unknown error while parsing shop item.";
            GameState::errorBuffer.push_back(message);
            // cerr << message << endl;
        }
    }
    shop.restock(GameState::shopPool);
    file.close();
}

void GameState::loadAllies(string path) {
    if (exists(path)) {
        ifstream file(path);
        string line;
        int lineNumber = 0;

        while (getline(file, line)) {
            ++lineNumber;
            if (line.empty()) continue;

            try {
                istringstream iss(line);
                string word;

                // Get name
                iss >> word;
                string name = underScoreToSpace(word);

                int health, healthRegen, mana, manaRegen, attack;
                try {
                    iss >> word;
                    health = stoi(word);
                } catch (...) {
                    string message = "[ally.txt: line " + to_string(lineNumber) +  "] Failed to parse health for ally: " + name;
                    GameState::errorBuffer.push_back(message);
                    // cerr << message << endl;
                    continue;
                }

                try {
                    iss >> word;
                    healthRegen = stoi(word);
                } catch (...) {
                    string message = "[ally.txt: line " + to_string(lineNumber) +  "] Failed to parse healthRegen for ally: " + name;
                    GameState::errorBuffer.push_back(message);
                    // cerr << message << endl;
                    continue;
                }

                try {
                    iss >> word;
                    mana = stoi(word);
                } catch (...) {
                    string message = "[ally.txt: line " + to_string(lineNumber) +  "] Failed to parse mana for ally: " + name;
                    GameState::errorBuffer.push_back(message);
                    // cerr << message << endl;
                    continue;
                }

                try {
                    iss >> word;
                    manaRegen = stoi(word);
                } catch (...) {
                    string message = "[ally.txt: line " + to_string(lineNumber) +  "] Failed to parse manaRegen for ally: " + name;
                    GameState::errorBuffer.push_back(message);
                    // cerr << message << endl;
                    continue;
                }

                try {
                    iss >> word;
                    attack = stoi(word);
                } catch (...) {
                    string message = "[ally.txt: line " + to_string(lineNumber) +  "] Failed to parse attack for ally: " + name;
                    GameState::errorBuffer.push_back(message);
                    // cerr << message << endl;
                    continue;
                }

                // Parse stats
                int str = 0, intl = 0, agi = 0, def = 0, spd = 0;
                try {
                    iss >> word;
                    istringstream statsStream(word);
                    string statEntry;
                    int idx = 0;

                    while (getline(statsStream, statEntry, ';') && idx < 5) {
                        int stat = stoi(statEntry);
                        switch (idx) {
                            case 0: str = stat; break;
                            case 1: intl = stat; break;
                            case 2: agi = stat; break;
                            case 3: def = stat; break;
                            case 4: spd = stat; break;
                        }
                        ++idx;
                    }

                    if (idx < 5) {
                        string message = "[ally.txt: line " + to_string(lineNumber) +  "] Uncomplete stats for ally: " + name;
                        GameState::errorBuffer.push_back(message);
                        // cerr << message << endl;
                        continue;
                    }
                } catch (...) {
                    string message = "[ally.txt: line " + to_string(lineNumber) +  "] Failed to parse stats for ally: " + name;
                    GameState::errorBuffer.push_back(message);
                    // cerr << message << endl;
                    continue;
                }

                Stats s(str, intl, agi, def, spd);

                // Parse skills
                vector<Skill*> allySkill;
                if (iss >> word && word != "-" && word != "0") {
                    try {
                        stringstream skillStream(word);
                        string skillEntry;

                        while (getline(skillStream, skillEntry, ';')) {
                            int skillID = stoi(skillEntry);
                            auto skillIt = skills.find(skillID);
                            if (skillIt != skills.end()) {
                                allySkill.push_back(skillIt->second);
                            } else {
                                string message = "[ally.txt: line " + to_string(lineNumber) +  "] Skill ID (" + to_string(skillID) + ") not found for ally: " + name;
                                GameState::errorBuffer.push_back(message);
                                // cerr << message << endl;
                            }
                        }
                    } catch (...) {
                        string message = "[ally.txt: line " + to_string(lineNumber) +  "] Failed to parse skill list for ally: " + name;
                        GameState::errorBuffer.push_back(message);
                        // cerr << message << endl;
                        continue;
                    }
                }

                Ally* entry = new Ally(name, health, healthRegen, mana, manaRegen, attack, s);
                entry->setSkill(allySkill);
                allies.insert({entry->getName(), entry});
            } catch (const exception& e) {
                string message = "[ally.txt: line " + to_string(lineNumber) +  "] Unexpected error: " + e.what();
                GameState::errorBuffer.push_back(message);
                // cerr << message << endl;
                continue;
            }
        }

        file.close();
    } else {
        string message = "[FILE] File not found: " + path;
        GameState::errorBuffer.push_back(message);
        // cerr << message << endl;
    }
}