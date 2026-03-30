#include "../../include/GameState.hpp"
using namespace std::filesystem;

bool GameState::loadCheck(){
    if (GameState::getPlayer() == nullptr){
        string message = "[CRITICAL] Character could not be found or could not be loaded.";
        getErrorBuffer().push_back(message);
        // cout << message << endl;
        return false;
    }

    if (GameState::getConsumableItems().empty()){
        string message = "[CRITICAL] Consumable items could not be found or could not be loaded.";
        getErrorBuffer().push_back(message);
        // cout << message << endl;
        return false;
    }

    if (GameState::getEquipmentItems().empty()){
        string message = "[CRITICAL] Equipment items could not be found or could not be loaded.";
        getErrorBuffer().push_back(message);
        // cout << message << endl;
        return false;
    }

    if (GameState::getInventorySlot().first <= 0 && GameState::getInventorySlot().second <= 0){
        string message = "[CRITICAL] Inventory slot could not be found or could not be loaded.";
        getErrorBuffer().push_back(message);
        // cout << message << endl;
        return false;
    }

    if (GameState::getMobs().empty()){
        string message = "[CRITICAL] Mobs could not be found or could not be loaded.";
        getErrorBuffer().push_back(message);
        // cout << message << endl;
        return false;
    }

    if (GameState::getAllies().empty()){
        string message = "[CRITICAL] Allies could not be found or could not be loaded.";
        getErrorBuffer().push_back(message);
        // cout << message << endl;
        return false;
    }

    if (GameState::getShopPool().empty()){
        string message = "[CRITICAL] Shop items could not be found or could not be loaded.";
        getErrorBuffer().push_back(message);
        // cout << message << endl;
        return false;
    }

    if (GameState::getEffects().empty()){
        string message = "[CRITICAL] Effects could not be found or could not be loaded.";
        getErrorBuffer().push_back(message);
        // cout << message << endl;
        return false;
    }

    if (GameState::getSkills().empty()){
        string message = "[CRITICAL] Skills could not be found or could not be loaded.";
        getErrorBuffer().push_back(message);
        // cout << message << endl;
        return false;
    }

    return true;
}

void GameState::loadInventorySlot(string path) {
    if (exists(path)) {
        ifstream file(path);
        string line;
        int row, col;

        // Read row (line 1)
        if (getline(file, line)) {
            if (!line.empty()) {
                try {
                    row = stoi(line);
                } catch (...) {
                    string message = "[inventoryslot.txt: line 1] Failed to parse Row";
                    GameState::errorBuffer.push_back(message);
                    // cerr << message << endl;
                    return;
                }
            } else {
                string message = "[inventoryslot.txt: line 1] Row is empty";
                GameState::errorBuffer.push_back(message);
                // cerr << message << endl;
                return;
            }
        } else {
            string message = "[inventoryslot.txt: line 1] Missing Row";
            GameState::errorBuffer.push_back(message);
            // cerr << message << endl;
            return;
        }

        // Read col (line 2)
        if (getline(file, line)) {
            if (!line.empty()) {
                try {
                    col = stoi(line);
                } catch (...) {
                    string message = "[inventoryslot.txt: line 2] Failed to parse Col";
                    GameState::errorBuffer.push_back(message);
                    // cerr << message << endl;
                    return;
                }
            } else {
                string message = "[inventoryslot.txt: line 2] Col is empty";
                GameState::errorBuffer.push_back(message);
                // cerr << message << endl;
                return;
            }
        } else {
            string message = "[inventoryslot.txt: line 2] Missing Col";
            GameState::errorBuffer.push_back(message);
            // cerr << message << endl;
            return;
        }

        inventorySlot = {row, col};
        file.close();
    } else {
        string message = "[FILE] File not found: " + path;
        GameState::errorBuffer.push_back(message);
        // cerr << message << endl;
    }
}

void GameState::loadEffect(string path) {
    if (exists(path)) {
        ifstream file(path);
        string line;
        int lineNumber = 0;

        while (getline(file, line)) {
            ++lineNumber;
            if (line.empty()) continue; // Skip empty lines

            istringstream iss(line);
            string word;

            try{
                // Get type
                string type;
                try{
                    iss >> word;
                    type = word;
                } catch(...){
                    string message = "[effect.txt: line " + to_string(lineNumber) + "] Failed to parse Type";
                    GameState::errorBuffer.push_back(message);
                    // cerr << message << endl;
                    continue;
                }
    
                // Get effect name
                string name;
                try{
                    iss >> word;
                    name = underScoreToSpace(word);
                } catch(...){
                    string message = "[effect.txt: line " + to_string(lineNumber) + "] Failed to parse Name";
                    GameState::errorBuffer.push_back(message);
                    // cerr << message << endl;
                    continue;
                }
    
                // Get delay
                int delay;
                try{
                    iss >> word;
                    delay = stoi(word);
                } catch(...){
                    string message = "[effect.txt: line " + to_string(lineNumber) + "] Failed to parse Delay";
                    GameState::errorBuffer.push_back(message);
                    // cerr << message << endl;
                    continue;
                }
    
                // Get duration
                int duration;
                try{
                    iss >> word;
                    duration = stoi(word);
                } catch(...){
                    string message = "[effect.txt: line " + to_string(lineNumber) + "] Failed to parse Duration";
                    GameState::errorBuffer.push_back(message);
                    // cerr << message << endl;
                    continue;
                }
                
    
                // Get effector mods
                map<string, double> effectorMod;
                try{

                    iss >> word;
                    if (word != "-" && word != "0") {
                        istringstream modStream(word);
                        string modEntry;
                        while (getline(modStream, modEntry, ',')) {
                            size_t semiPos = modEntry.find(';');
                            if (semiPos != string::npos) {
                                string attr = modEntry.substr(0, semiPos);
                                double mod = stod(modEntry.substr(semiPos + 1));
                                effectorMod[attr] = mod;
                            }
                        }
                    }
                } catch(...){
                    string message = "[effect.txt: line " + to_string(lineNumber) + "] Failed to parse EffectorMods";
                    GameState::errorBuffer.push_back(message);
                    // cerr << message << endl;
                    continue;
                }
    
                // Get target mods
                map<string, double> targetMod;
                try{
                    iss >> word;
                    if (word != "-" && word != "0") {
                        istringstream modStream(word);
                        string modEntry;
                        while (getline(modStream, modEntry, ',')) {
                            size_t semiPos = modEntry.find(';');
                            if (semiPos != string::npos) {
                                string attr = modEntry.substr(0, semiPos);
                                double mod = stod(modEntry.substr(semiPos + 1));
                                targetMod[attr] = mod;
                            }
                        }
                    }
                } catch(...){
                    string message = "[effect.txt: line " + to_string(lineNumber) + "] Failed to parse TargetMods";
                    GameState::errorBuffer.push_back(message);
                    // cerr << message << endl;
                    continue;
                }
    
                // Get description
                string desc;
                try{
                    if (iss >> word) {
                        desc = underScoreToSpace(word);
                    }
                } catch(...){
                    string message = "[effect.txt: line " + to_string(lineNumber) + "] Failed to parse Description";
                    GameState::errorBuffer.push_back(message);
                    // cerr << message << endl;
                    continue;
                }
    
                // Create the appropriate effect
                if (type == "Single") {
                    Effect* entry = new Effect(name, desc, delay, duration, effectorMod, targetMod);
                    if (entry){
                        effects.insert({entry->getName(), entry});
                    } else {
                        string message = "[loadEffect] Failed to load single effect: " + name;
                        GameState::errorBuffer.push_back(message);
                        // cerr << message << endl;
                    }
                } else {
                    TurnBasedEffect* entry = new TurnBasedEffect(name, desc, delay, duration, effectorMod, targetMod);
                    if (entry){
                        effects.insert({entry->getName(), entry});
                    } else {
                        string message = "[loadEffect] Failed to load turn based effect: " + name;
                        GameState::errorBuffer.push_back(message);
                        // cerr << message << endl;
                    }
                }
            } catch (const invalid_argument& e) {
                string message = "[effect.txt: line " + to_string(lineNumber) + "] Invalid number format: " + e.what();
                GameState::errorBuffer.push_back(message);
                // cerr << message << endl;
            } catch (const runtime_error& e) {
                string message = "[effect.txt: line " + to_string(lineNumber) + "] " + e.what();
                GameState::errorBuffer.push_back(message);
                // cerr << message << endl;
            } catch(...){
                string message = "[effect.txt: line " + to_string(lineNumber) + "] Unknown error while parsing effect";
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

void GameState::loadSkill(string path) {
    if (exists(path)) {
        ifstream file(path);
        string line;
        int lineNumber = 0;
        while (getline(file, line)) {
            ++lineNumber;
            if (line.empty()) continue; // Skip empty lines

            istringstream iss(line);
            string word;
            try{

                // Get type
                string type;
                try {
                    iss >> word;
                    type = word;
                    if (type != "Damage" && type != "Heal" && type != "Turn" && type != "Mod"){
                        string message = "[skill.txt: line " + to_string(lineNumber) + "] Invalid skill Type: " + type;
                        GameState::errorBuffer.push_back(message);
                        // cerr << message << endl;
                    }
                } catch (...) {
                    string message = "[skill.txt: line " + to_string(lineNumber) + "] Failed to parse Type";
                    GameState::errorBuffer.push_back(message);
                    // cerr << message << endl;
                    continue;
                }
    
                // Get id
                int id;
                try {
                    iss >> word;
                    id = stoi(word);
                } catch (...) {
                    string message = "[skill.txt: line " + to_string(lineNumber) + "] Failed to parse ID";
                    GameState::errorBuffer.push_back(message);
                    // cerr << message << endl;
                    continue;
                }
    
                // Get skill name
                string name;
                try {
                    iss >> word;
                    name = underScoreToSpace(word);
                } catch (...) {
                    string message = "[skill.txt: line " + to_string(lineNumber) + "] Failed to parse name of skill with ID: " + to_string(id);
                    GameState::errorBuffer.push_back(message);
                    // cerr << message << endl;
                    continue;
                }
    
                // Get mana cost
                int manaCost;
                try {
                    iss >> word;
                    manaCost = stoi(word);
                } catch (...) {
                    string message = "[skill.txt: line " + to_string(lineNumber) + "] Failed to parse manacost of skill: " + name;
                    GameState::errorBuffer.push_back(message);
                    // cerr << message << endl;
                    continue;
                }
    
                // Get masterycost
                int masteryCost;
                try {
                    iss >> word;
                    masteryCost = stoi(word);
                } catch (...) {
                    string message = "[skill.txt: line " + to_string(lineNumber) + "] Failed to parse master cost of skill: " + name;
                    GameState::errorBuffer.push_back(message);
                    // cerr << message << endl;
                    continue;
                }
    
                // Get delay
                int delay;
                try {
                    iss >> word;
                    delay = stoi(word);
                } catch (...) {
                    string message = "[skill.txt: line " + to_string(lineNumber) + "] Failed to parse delay of skill: " + name;
                    GameState::errorBuffer.push_back(message);
                    // cerr << message << endl;
                    continue;
                }
    
                // Get targettype
                string targetType;
                try {
                    iss >> word;
                    targetType = word;
                } catch (...) {
                    string message = "[skill.txt: line " + to_string(lineNumber) + "] Failed to parse targetType of skill: " + name;
                    GameState::errorBuffer.push_back(message);
                    // cerr << message << endl;
                    continue;
                }
    
                // Get skill advancements
                vector<int> skillAdv;
                try{
                    iss >> word;
                    if (word != "0"){
                            stringstream advStream(word);
                        while (getline(advStream, word, ';')) {
                            skillAdv.push_back(stoi(word));
                        }
                    }
                } catch(...){
                    string message = "[skill.txt: line " + to_string(lineNumber) + "] Failed to parse skillAdv of skill: " + name;
                    GameState::errorBuffer.push_back(message);
                    // cerr << message << endl;
                    continue;
                }
    
                // Get skill prerequisites
                vector<int> skillPrereq;
                try{
                    iss >> word;
                    if (word != "0"){
                        stringstream prereqStream(word);
                        while (getline(prereqStream, word, ';')) {
                            skillPrereq.push_back(stoi(word));
                        }
                    }
                } catch(...){
                    string message = "[skill.txt: line " + to_string(lineNumber) + "] Failed to parse skillPrereq of skill: " + name;
                    GameState::errorBuffer.push_back(message);
                    // cerr << message << endl;
                    continue;
                }
                
                // Get caster mod
                map<string, double> casterMod;
                try{
                    iss >> word;
                    if (word != "-" && word != "0") {
                        istringstream modStream(word);
                        string modEntry;
                        while (getline(modStream, modEntry, ',')) {
                            size_t semiPos = modEntry.find(';');
                            if (semiPos != string::npos) {
                                string attr = modEntry.substr(0, semiPos);
                                double mod = stod(modEntry.substr(semiPos + 1));
                                casterMod[attr] = mod;
                            }
                        }
                    }
                } catch(...){
                    string message = "[skill.txt: line " + to_string(lineNumber) + "] Failed to parse casterMod of skill: " + name;
                    GameState::errorBuffer.push_back(message);
                    // cerr << message << endl;
                    continue;
                }
    
                // Get target mods
                map<string, double> targetMod;
                try{
                    iss >> word;
                    if (word != "-" && word != "0") {
                        istringstream modStream(word);
                        string modEntry;
                        while (getline(modStream, modEntry, ',')) {
                            size_t semiPos = modEntry.find(';');
                            if (semiPos != string::npos) {
                                string attr = modEntry.substr(0, semiPos);
                                double mod = stod(modEntry.substr(semiPos + 1));
                                targetMod[attr] = mod;
                            }
                        }
                    }
                } catch(...){
                    string message = "[skill.txt: line " + to_string(lineNumber) + "] Failed to parse targetMod of skill: " + name;
                    GameState::errorBuffer.push_back(message);
                    // cerr << message << endl;
                    continue;
                }
    
                // Get effects
                map<Effect*, double> eff;
                try{
                    iss >> word;
                    if (word != "-" && word != "0") {
                        stringstream effStream(word);
                        string effectEntry;
                        while (getline(effStream, effectEntry, ',')) {
                            size_t semiPos = effectEntry.find(';');
                            if (semiPos != string::npos) {
                                string effectName = underScoreToSpace(effectEntry.substr(0, semiPos));  // Effect name
                                double prob = stod(effectEntry.substr(semiPos + 1));  // Probability
        
                                auto effectIt = effects.find(effectName);
                                if (effectIt != effects.end()) {
                                    eff[effectIt->second] = prob;  // Insert to map
                                } else {
                                    string message = "[skill.txt: line " + to_string(lineNumber) + "] Effect: " + effectName + " cannot be found.";
                                    GameState::errorBuffer.push_back(message);
                                    // cerr << message << endl;
                                }
                            }
                        }
                    }
                } catch(...){
                    string message = "[skill.txt: line " + to_string(lineNumber) + "] Failed to parse skill Effects";
                    GameState::errorBuffer.push_back(message);
                    // cerr << message << endl;
                    continue;
                }
    
                // Get typeSpecificMod
                int typeModifier;
                try{
                    if (type == "Damage" || type == "Heal" || type == "Turn"){
                        iss >> word;
                        typeModifier = stoi(word);
                    }
                } catch(...){
                    string message = "[skill.txt: line " + to_string(lineNumber) + "] Failed to parse typeSpecificMod";
                    GameState::errorBuffer.push_back(message);
                    // cerr << message << endl;
                    continue;
                }
    
                // Get description
                string desc;
                try{
                    if (iss >> word) {
                        desc = underScoreToSpace(word);
                    }
                } catch(...){
                    string message = "[skill.txt: line " + to_string(lineNumber) + "] Failed to parse Description";
                    GameState::errorBuffer.push_back(message);
                    // cerr << message << endl;
                    continue;
                }
    
                // Create the appropriate skill
                Skill* entry = nullptr;
        
                if (type == "Damage") {
                    entry = new DamageSkill(id, name, manaCost, masteryCost, delay, targetType, desc, typeModifier);
                } else if (type == "Heal") {
                    entry = new HealSkill(id, name, manaCost, masteryCost, delay, targetType, desc, typeModifier);
                } else if (type == "Turn") {
                    entry = new TurnSkill(id, name, manaCost, masteryCost, delay, targetType, desc, typeModifier);
                } else { // Default to ModSkill
                    entry = new ModSkill(id, name, manaCost, masteryCost, delay, targetType, desc);
                }
        
                if (entry) {
                    entry->setSkillAdv(skillAdv);
                    entry->setSkillPrereq(skillPrereq);
                    entry->setCasterMods(casterMod);
                    entry->setTargetMods(targetMod);
                    entry->setEffectsAssign(eff);
                    skills.insert({entry->getSkillID(), entry});
                } else {
                    string message = "[skill.txt: line " + to_string(lineNumber) + "] Failed to load skill";
                    GameState::errorBuffer.push_back(message);
                    // cerr << message << endl;
                }
            } catch (const invalid_argument& e) {
                string message = "[skill.txt: line " + to_string(lineNumber) +  "] Invalid number format: " + e.what();
                GameState::errorBuffer.push_back(message);
                // cerr << message << endl;
            } catch (const runtime_error& e) {
                string message = "[skill.txt: line " + to_string(lineNumber) +  "] " + e.what();
                GameState::errorBuffer.push_back(message);
                // cerr << message << endl;
            } catch(...){
                string message = "[skill.txt: line " + to_string(lineNumber) +  "] Unknown error while parsing skill.";
                GameState::errorBuffer.push_back(message);
                // cerr << message << endl;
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

void GameState::loadConsumableItem(string path){
    if (exists(path)) {
        ifstream file(path);
        string line;
        int lineNumber = 0;

        while (getline(file, line)) {
            ++lineNumber;
            if (line.empty()) continue; // Skip empty lines

            istringstream iss(line);
            string word;

            const set<string> validRarities = {"S", "A", "B", "C", "D", "E"};

            try{

                // Get type
                string type;
                try {
                    iss >> word;
                    type = word;
                    if (type != "Potion" && type != "EnhanceExp"){
                        string message = "[consumableitem.txt: line " + to_string(lineNumber) +  "] Invalid consumable item type: " + type;
                        GameState::errorBuffer.push_back(message);
                        // cerr << message << endl;
                    }
                } catch (...) {
                    string message = "[consumableitem.txt: line " + to_string(lineNumber) +  "] Failed to parse Type";
                    GameState::errorBuffer.push_back(message);
                    // cerr << message << endl;
                    continue;
                }
    
                // Get id
                string id;
                try {
                    iss >> word;
                    id = word;
                } catch (...) {
                    string message = "[consumableitem.txt: line " + to_string(lineNumber) +  "] Failed to parse ID";
                    GameState::errorBuffer.push_back(message);
                    // cerr << message << endl;
                    continue;
                }
    
                // Get item name
                string name;
                try {
                    iss >> word;
                    name = underScoreToSpace(word);
                } catch (...) {
                    string message = "[consumableitem.txt: line " + to_string(lineNumber) +  "] Failed to parse name of consumable item with ID: " + id;
                    GameState::errorBuffer.push_back(message);
                    // cerr << message << endl;
                    continue;
                }
    
                // Get rarity
                char rarity;
                try {
                    iss >> word;
                    rarity = word[0];
                    string strRarity(1, rarity);
                    if(validRarities.find(strRarity) == validRarities.end()){
                        string message = "[consumableitem.txt: line " + to_string(lineNumber) +  "] " + name + " has invalid rarity: " + rarity;
                        GameState::errorBuffer.push_back(message);
                        // cerr << message << endl;
                        continue;
                    }
                } catch (...) {
                    string message = "[consumableitem.txt: line " + to_string(lineNumber) +  "] Failed to parse rarity of item: " + name;
                    GameState::errorBuffer.push_back(message);
                    // cerr << message << endl;
                    continue;
                }
    
                // Type specific attributes
                int amount;
                map<string, double> mods;
                array<Effect*, 3> eff = {nullptr, nullptr, nullptr};
                
                try {
                    if (type == "Potion"){
                        // Get mods
                        iss >> word;
                        if (word != "-" && word != "0") {
                            istringstream modStream(word);
                            string modEntry;
                            while (getline(modStream, modEntry, ',')) {
                                size_t semiPos = modEntry.find(';');
                                if (semiPos != string::npos) {
                                    string attr = modEntry.substr(0, semiPos);
                                    double mod = stod(modEntry.substr(semiPos + 1));
                                    mods[attr] = mod;
                                }
                            }
                        }
        
                        // Get effects
                        iss >> word;
                        if (word != "-" && word != "0") {
                            stringstream effStream(word);
                            string effectEntry;
                            int idx = 0;
        
                            while (getline(effStream, effectEntry, ';') && idx < 3) {
                                string effectName = underScoreToSpace(effectEntry);
                                auto effectIt = effects.find(effectName);
                                if (effectIt != effects.end()) {
                                    eff[idx] = effectIt->second; 
                                    ++idx;
                                } else {
                                    string message = "[consumableitem.txt: line " + to_string(lineNumber) +  "] Effect: " + effectName + " could not be found";
                                    GameState::errorBuffer.push_back(message);
                                    // cerr << message << endl;
                                }
                            }
                        } 
                    } else {
                        iss >> word;
                        amount = stoi(word);
                    }   
                } catch (...) {
                    string message = "[consumableitem.txt: line " + to_string(lineNumber) +   "] Failed to parse type specific attribute of item: " + name;
                    GameState::errorBuffer.push_back(message);
                    // cerr << message << endl;
                    continue;
                }
                
                // Create the appropriate consumable item
                if (type == "Potion") {
                    Potion* entry = new Potion(id, name, rarity, mods, eff[0], eff[1], eff[2]);
                    consumableItem.insert({entry->getItemID(), entry});
                } else if (type == "EnhanceExp") {
                    EnhanceExp* entry =  new EnhanceExp(id, name, rarity, amount);
                    consumableItem.insert({entry->getItemID(), entry});
                } else {
                    string message = "[consumableitem.txt: line " + to_string(lineNumber) +   "] " + name + " has unknown consumable item type: "+ type;
                    GameState::errorBuffer.push_back(message);
                    // cerr << message << endl;
                }
            } catch (const invalid_argument& e) {
                string message = "[consumableitem.txt: line " + to_string(lineNumber) + "] Invalid number format: "+ e.what();
                GameState::errorBuffer.push_back(message);
                // cerr << message << endl;
            } catch (const runtime_error& e) {
                string message = "[consumableitem.txt: line " + to_string(lineNumber) + "] "+ e.what();
                GameState::errorBuffer.push_back(message);
                // cerr << message << endl;
            } catch(...){
                string message = "[consumableitem.txt: line " + to_string(lineNumber) +  "] Unknown error while parsing consumable item.";
                GameState::errorBuffer.push_back(message);
                // cerr << message << endl;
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

void GameState::loadEquipmentItem(string path){
    if (exists(path)) {
        ifstream file(path);
        string line;
        int lineNumber = 0;

        const set<string> validRarities = {"S", "A", "B", "C", "D", "E"};
        while (getline(file, line)) {
            ++lineNumber;
            if (line.empty()) continue; // Skip empty lines

            istringstream iss(line);
            string word;
            try{
                // Get type
                string type;
                try {
                    iss >> word;
                    type = word;
                    if (type != "Weapon" && type != "Armor" && type != "Pendant"){
                        string message = "[equipmentitem.txt: line " + to_string(lineNumber) +  "] Invalid equipment item type: " + type;
                        GameState::errorBuffer.push_back(message);
                        // cerr << message << endl;
                    }
                } catch (...) {
                    cerr << "[equipmentItem.txt: line " << lineNumber << "] Failed to parse Type" << endl;
                    string message = "[equipmentitem.txt: line " + to_string(lineNumber) +  "] Failed to parse Type";
                    GameState::errorBuffer.push_back(message);
                    // cerr << message << endl;
                    continue;
                }
    
                // Get id
                string id;
                try {
                    iss >> word;
                    id = word;
                } catch (...) {
                    string message = "[equipmentitem.txt: line " + to_string(lineNumber) +  "] Failed to parse ID";
                    GameState::errorBuffer.push_back(message);
                    // cerr << message << endl;
                    continue;
                }
    
                // Get item name
                string name;
                try {
                    iss >> word;
                    name = underScoreToSpace(word);
                } catch (...) {
                    string message = "[equipmentitem.txt: line " + to_string(lineNumber) +  "] Failed to parse itemName with ID: " + id;
                    GameState::errorBuffer.push_back(message);
                    // cerr << message << endl;
                    continue;
                }
    
                // Get rarity
                char rarity;
                try {
                    iss >> word;
                    rarity = word[0];
                    string strRarity(1, rarity);
                    if(validRarities.find(strRarity) == validRarities.end()){
                        string message = "[equipmentitem.txt: line " + to_string(lineNumber) +  "] " + name + " has invalid rarity:" + rarity;
                        GameState::errorBuffer.push_back(message);
                        // cerr << message << endl;
                        continue;
                    }
                } catch (...) {
                    string message = "[equipmentitem.txt: line " + to_string(lineNumber) +  "] Failed to parse rarity of item: " + name;
                    GameState::errorBuffer.push_back(message);
                    // cerr << message << endl;
                    continue;
                }
    
                // Get stats
                int str, intl, agi, def, spd;
                Stats s;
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
                            default: break;
                        }
                        ++idx;
                    }
                    s.setStrength(str);
                    s.setIntelligence(intl);
                    s.setAgility(agi);
                    s.setDefense(def);
                    s.setSpeed(spd);
                } catch (...) {
                    string message = "[equipmentitem.txt: line " + to_string(lineNumber) +  "] Failed to parse stats of item: " + name;
                    GameState::errorBuffer.push_back(message);
                    // cerr << message << endl;
                    continue;
                }
    
                // Get effects
                array<Effect*, 3> eff = {nullptr, nullptr, nullptr};
                try {
                    iss >> word;
                    if (word != "-" && word != "0") {
                        stringstream effStream(word);
                        string effectEntry;
                        int idx = 0;
        
                        while (getline(effStream, effectEntry, ';') && idx < 3) {
                            string effectName = underScoreToSpace(effectEntry);
                            auto effectIt = effects.find(effectName);
                            if (effectIt != effects.end()) {
                                eff[idx] = effectIt->second; 
                                ++idx;
                            } else {
                                string message = "[equipmentitem.txt: line " + to_string(lineNumber) +  "] Effect with name: " + effectName + " could not be found";
                                GameState::errorBuffer.push_back(message);
                                // cerr << message << endl;
                            }
                        }
                    }
                } catch (...) {
                    string message = "[equipmentitem.txt: line " + to_string(lineNumber) +  "] Failed to parse Effects of item: " + name;
                    GameState::errorBuffer.push_back(message);
                    // cerr << message << endl;
                    continue;
                }
    
                // Get type specific attribute
                string armorType;
                int attackPower;
                int extraHealth;
                int extraMana;
                iss >> word;
                
                try {
                    if (type == "Weapon"){
                        attackPower = stoi(word);
                    } else if (type == "Armor"){
                        armorType = word;
                    } else if (type == "Pendant"){
                        istringstream statsStream(word);
                        string pendantAtt;
                        
                        int idx = 0;
        
                        while (getline(statsStream, pendantAtt, ';')) {
                            // cout << pendantAtt << endl;
                            int att = stoi(pendantAtt);  
                            switch (idx) {
                                case 0: attackPower = att; break;
                                case 1: extraHealth = att; break;
                                case 2: extraMana = att; break;
                                default: break;
                            }
                            ++idx;
                        }
                    }
                } catch (...) {
                    string message = "[equipmentitem.txt: line " + to_string(lineNumber) +  "] Failed to parse type specific attribute of item: " + name;
                    GameState::errorBuffer.push_back(message);
                    // cerr << message << endl;
                    continue;
                }
                
                // Create the appropriate consumable item
                if (type == "Weapon"){
                    Weapon* entry = new Weapon(id, name, attackPower, rarity, s, eff[0], eff[1], eff[2]);
                    equipmentItem.insert({entry->getItemID(), entry});
                } else if (type == "Armor"){
                    Armor* entry = new Armor(id, name, rarity, armorType, s, eff[0], eff[1], eff[2]);
                    equipmentItem.insert({entry->getItemID(), entry});
                } else if (type == "Pendant"){
                    Pendant* entry = new Pendant(id, name, rarity, extraHealth, extraMana, attackPower, s, eff[0], eff[1], eff[2]);
                    equipmentItem.insert({entry->getItemID(), entry});
                } else {
                    cerr << name << " has unknown consumable item type: " << type << endl;
                }
            } catch (const invalid_argument& e) {
                string message = "[equipmentitem.txt: line " + to_string(lineNumber) +  "] Invalid number format: " + e.what();
                GameState::errorBuffer.push_back(message);
                // cerr << message << endl;
            } catch (const runtime_error& e) {
                string message = "[equipmentitem.txt: line " + to_string(lineNumber) +  "] " + e.what();
                GameState::errorBuffer.push_back(message);
                // cerr << message << endl;
            } catch(...){
                string message = "[equipmentitem.txt: line " + to_string(lineNumber) +  "] Unknown error while parsing equipment item.";
                GameState::errorBuffer.push_back(message);
                // cerr << message << endl;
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