#include "../../include/GameState.hpp"

using namespace std;
using namespace std::filesystem;

// ----------- FUNGSI BANTU -----------
string replaceSpaces(string str) {
    std::replace(str.begin(), str.end(), ' ', '_');
    return str;
}

// ----------- SAVE METHODS -----------
void GameState::saveGame(string path){
    string saveFolderPath = dataPath + path;
    string configFolderPath = dataPath + "/config/fullconfig"; // Path ke konfigurasi dasar

    try {
        create_directories(saveFolderPath);
    } catch (const std::filesystem::filesystem_error& e) {
        cerr << "Error creating directory: " << saveFolderPath << " - " << e.what() << endl;
        return;
    }
    if (player != nullptr && player->getConsumableInventory() != nullptr) {
        consumableInventory = flattenMatrix(player->getConsumableInventory()->getBackpack());
    }

    if (player != nullptr && player->getConsumableInventory() != nullptr) {
        const auto& backpack = player->getConsumableInventory()->getBackpack();
        
        consumableInventory.clear();
        
        for (const auto& row : backpack) {
            for (const auto& slot : row) {
                if (slot.getConsumableItem() != nullptr) {
                    consumableInventory.push_back(slot);
                }
            }
        }

    }

    saveCharacter(player, saveFolderPath + "/character.txt");
    saveEquipment(equipment, saveFolderPath + "/equipment.txt");
    saveConsumableInventory(consumableInventory, saveFolderPath + "/consumableinventory.txt");
    saveEquipmentInventory(equipmentInventory, saveFolderPath + "/equipmentinventory.txt");

    //Salin file konfigurasi statis dari config/fullconfig/
    vector<string> staticFiles = {
        "effect.txt",
        "skill.txt",
        "consumableitem.txt",
        "equipmentitem.txt",
        "mob.txt",
        "mobloot.txt",
        "ally.txt",
        "shopitem.txt",
        "inventoryslot.txt"
    };

    for (const string& filename : staticFiles) {
        string sourceFilePath = configFolderPath + "/" + filename;
        string destFilePath = saveFolderPath + "/" + filename;

        if (exists(sourceFilePath)) {
            copyFile(sourceFilePath, destFilePath); 
        } else {
            // Opsi: Catat error jika file sumber tidak ditemukan
             cerr << "Warning: Static config file not found in " << configFolderPath << ": " << filename << endl;
            // GameState::errorBuffer.push_back("Warning: Static config file not found: " + sourceFilePath);
        }
    }
}

void GameState::saveCharacter(Character* car, string path){
    ofstream file(path);
    if (!file.is_open()) {
        cerr << "Failed to open file for writing character: " << path << endl;
        return;
    }
    
    string characterType = "Unknown";
    if (dynamic_cast<Assassin*>(car)) characterType = "Assassin";
    else if (dynamic_cast<Berserker*>(car)) characterType = "Berserker";
    else if (dynamic_cast<Mage*>(car)) characterType = "Mage";
    else if (dynamic_cast<Necromancer*>(car)) characterType = "Necromancer";
    else if (dynamic_cast<Fighter*>(car)) characterType = "Fighter";

    else{
        cerr << "Unknown character type during save." << endl;
        file.close();
        return;
    }

    file << characterType << endl;

    file << car->getName() << endl;
    file << car->getMaxHealth() << endl;
    file << car->getHealthRegen() << endl;
    file << car->getMaxMana() << endl;
    file << car->getManaRegen() << endl;
    file << car->getAttackDamage() << endl;
    file << car->getStrength() << " "
         << car->getIntelligence() << " "
         << car->getAgility() << " "
         << car->getDefense() << " "
         << car->getSpeed() << endl;
    file << car->getLevel() << endl;
    file << car->getExp() << endl;
    file << car->getMastery() << endl;
    file << car->getGold() << endl;

    // Atribut spesifik tipe (ganti spasi pada nama summon)
    if (Assassin* a = dynamic_cast<Assassin*>(car)) {
        file << a->getCriticalChance() << " " << a->getCriticalMultiplier() << endl;
    } else if (Berserker* b = dynamic_cast<Berserker*>(car)) {
        file << b->getRageMultiplier() << endl;
    } else if (Mage* m = dynamic_cast<Mage*>(car)) {
        file << m->getExtraMana() << endl;
    } else if (Necromancer* n = dynamic_cast<Necromancer*>(car)) {
        //  pada nama summon jika ada
        string summonName = (n->getSummon() != nullptr) ? replaceSpaces(n->getSummon()->getName()) : "No_Summon";
        file << summonName << " " << n->getSummonChance() << endl; // Perhatikan ada spasi pemisah
    } else if (Fighter* f = dynamic_cast<Fighter*>(car)) {
        file << f->getBlockChance() << endl;
    }
    // Tidak perlu blok 'else' di sini karena tipe sudah diperiksa di awal

    const auto& skills = car->getSkills();
    if (skills.empty()){
        file << 0 << endl;
    } else {
        for (size_t i = 0; i < skills.size(); ++i) {
            file << skills[i]->getSkillID();
            if (i < skills.size() - 1) {
                file << ";";
            }
            // Jika Anda ingin menulis ke file, seharusnya:
            // file << skills[i]->getSkillID();
            // if (i < skills.size() - 1) {
            //     file << ";";
            // } else {
            //     file << endl; // Menulis newline ke file
            // }
        }
        file << endl;
    }

    file.close();
}

void GameState::saveEquipment(Equipment eq, string path){
    ofstream file(path);
    if (!file.is_open()) {
        cerr << "Failed to open file for writing equipment: " << path << endl;
        return;
    }

    auto writeEquipmentLine = [&](const string& type, EquipmentItem* item) {
        if (item == nullptr){
            file << type << " - - 0 0" << endl;
        } else {
            file << type << " "
                 << item->getItemID() << " "
                 << replaceSpaces(item->getItemName()) << " "
                 << item->getLevel() << " "
                 << item->getExp() << endl;
        }
    };

    writeEquipmentLine("WEAPON", eq.getWeapon());
    writeEquipmentLine("HEAD", eq.getHeadArmor());
    writeEquipmentLine("BODY", eq.getBodyArmor());
    writeEquipmentLine("LEG", eq.getLegArmor());
    writeEquipmentLine("PENDANT", eq.getPendant());

    file.close();
}

void GameState::saveConsumableInventory(vector<ConsumableInventorySlot> ci, string path){
    ofstream file(path);
    if (!file.is_open()) {
        cerr << "Failed to open file for writing consumable item inventory: " << path << endl;
        return;
    }

    for (const auto& entry : ci){
        ConsumableItem* item = entry.getConsumableItem();
        int amount = entry.getItemAmount();

        if (item == nullptr) continue;

        string itemType = "UnknownConsumable";
        if (dynamic_cast<Potion*>(item)) itemType = "Potion";
        else if (dynamic_cast<EnhanceExp*>(item)) itemType = "EnhanceExp";

        if (itemType != "UnknownConsumable") {
             file << itemType << " "
                  << item->getItemID() << " "
                  << replaceSpaces(item->getItemName()) << " "
                  << amount << endl;
        } else {
             cerr << "Warning: Skipping unknown consumable item type during save: ID "
                  << item->getItemID() << ", Name " << item->getItemName() << endl;
        }
        // Tambahkan else if untuk tipe consumable lain jika ada
    }

    file.close();
}

void GameState::saveEquipmentInventory(vector<EquipmentItem*> ei, string path){
    ofstream file(path);
    if (!file.is_open()) {
        cerr << "Failed to open file for writing equipment item inventory: " << path << endl;
        return;
    }

    for (const auto* item : ei){
        if (item == nullptr) continue;

        string itemType = "UnknownEquipment";
        if (dynamic_cast<const Weapon*>(item)) itemType = "Weapon";
        else if (dynamic_cast<const Armor*>(item)) itemType = "Armor";
        else if (dynamic_cast<const Pendant*>(item)) itemType = "Pendant";

        if (itemType != "UnknownEquipment") {
             file << itemType << " "
                  << item->getItemID() << " "
                  << replaceSpaces(item->getItemName()) << " "
                  << item->getLevel() << " "
                  << item->getExp() << endl;
        } else {
             cerr << "Warning: Skipping unknown equipment item type during save: ID "
                  << item->getItemID() << ", Name " << item->getItemName() << endl;
        }
        // Tambahkan else if untuk tipe equipment lain jika ada
    }

    file.close();
}