#include "../../../include/Mob.hpp"
#include <iomanip> 
// ===== MOB IMPLEMENTATION =====
// Mob::Mob(string mobName, int maxHP, int regenHP, int maxMP, int regenMP, int atk,
//          Stats stats, int level, int experienceReward, bool boss)
//     : Unit(mobName, maxHP, regenHP, maxMP, regenMP, atk, stats),
//       level(level), experienceReward(experienceReward), isBoss(boss) {
//     skills.push_back(new Skill(1, "Heal", 20, 10, 0, 0.05, {}, { new HealthRegen(1) }));
//     skills.push_back(new Skill(2, "Rage", 15, 8, 0, 1, {}, { new DamageReduction(2) }));
// }

Mob::Mob()
    : Unit("", 0, 0, 0, 0, 0, Stats()), 
      mobID(""), level(0), baseExperience(0), isBoss(false), skillProbability(), lootTable() {}

Mob::Mob(string mobID, string mobName, int maxHP, int regenHP, int maxMP, int regenMP, int atk,
Stats stats, int experienceReward, bool isBoss)
    : Unit(mobName, maxHP, regenHP, maxMP, regenMP, atk, stats),
        mobID(mobID),level(1), baseExperience(experienceReward), isBoss(isBoss), skillProbability(), lootTable() {}

Mob::Mob(string mobID, string mobName, int maxHP, int regenHP, int maxMP, int regenMP, int atk,
Stats stats, int level, int experienceReward, bool isBoss)
    : Unit(mobName, maxHP, regenHP, maxMP, regenMP, atk, stats),
        mobID(mobID),level(level), baseExperience(experienceReward), isBoss(isBoss), skillProbability(), lootTable() {}

Mob::Mob(const Mob& other)
: Unit(other), mobID(other.mobID), level(other.level), baseExperience(other.baseExperience),
    isBoss(other.isBoss), skillProbability(), lootTable(other.lootTable)
{
    for (const auto& pair : other.skillProbability) {
        skillProbability[pair.first] = pair.second;
    }
}

// Getters
string Mob::getMobID() const {
    return mobID;
}

bool Mob::isBossMob() const {
    return isBoss;
}

int Mob::getBaseExperience() const {
    return baseExperience;
}

int Mob::getLevel() const {
    return level;
}

map<Skill*, double>& Mob::getSkills() {
    return skillProbability;
}

vector<MobLoot>& Mob::getLootTable() {
    return lootTable;
}

// Setters
void Mob::setMobID(string id) {
    mobID = id;
}

void Mob::setLevel(int level) {
    this->level = level;
}

void Mob::setBaseExperience(int expReward) {
    baseExperience = expReward;
}

void Mob::setBoss(bool boss) {
    isBoss = boss;
}

void Mob::setSkills(const map<Skill*, double>& sk){
    skillProbability = sk;
}

void Mob::setLootTablecons(const vector<MobLoot>& lt){
    lootTable = lt;
}

void print_health_bar(int current, int max, int width) {
    // Calculate the ratio of current HP to max HP
    float ratio = static_cast<float>(current) / max;
    
    // Determine how many blocks should be filled
    int filled = static_cast<int>(ratio * width);
    
    for (int i = 0; i < width; i++) {
        if (i < filled) {
            cout << "█";  // Filled portion
        } else {
            cout << "░";  // Empty portion
        }
    }
    
}

void print_mob_info(const Mob& m) {
    
    const int name_width = 19;
    const int level_width = 4;
    const int hp_bar_width = 20;
    
    // Print character's name and level
    cout << left << setw(name_width) << m.getName();
    cout << "Lv " << setw(level_width) << m.getLevel() << "\n";
    
    // Print the health bar and current HP
    cout << "HP: ";
    print_health_bar(m.getCurrentHealth(), m.getMaxHealth(), hp_bar_width);  // Width of health bar is 20
    cout << "  " << setw(3) << m.getCurrentHealth() << "/" << setw(3) << m.getMaxHealth() << "\n";
}

int Mob::calculateExpDrop(){
    return baseExperience * level * (1 + (isBoss * 0.8));
}

int Mob::calculateGoldDrop(){
    return level * (1 + (isBoss * 1));
}

vector<IItem*> Mob::calculateItemDrops(){
    vector<IItem*> drops;
    for (auto value:lootTable){
        double random = static_cast<double>(rand()) / RAND_MAX;
        if (value.getProbability() > random){
            drops.push_back(value.getItem());
        }
    }
    return drops;
}

void Mob::multiplyMobStats(double multMod) {
    double multiplier = 1.0 + multMod;

    setMaxHealth(static_cast<int>(getMaxHealth() * multiplier));
    setCurrentHealth(getMaxHealth());  

    setMaxMana(static_cast<int>(getMaxMana() * multiplier));
    setCurrentMana(getMaxMana());   

    setAttackDamage(static_cast<int>(getAttackDamage() * multiplier));
    setHealthRegen(static_cast<int>(getHealthRegen() * multiplier));
    setManaRegen(static_cast<int>(getManaRegen() * multiplier));

    setStrength(static_cast<int>(getStrength() * multiplier));
    setIntelligence(static_cast<int>(getIntelligence() * multiplier));
    setAgility(static_cast<int>(getAgility() * multiplier));
    setDefense(static_cast<int>(getDefense() * multiplier));
    setSpeed(static_cast<int>(getSpeed() * multiplier));
}

void Mob::levelTo(int targetLevel){ // ASUMSI DIMULAI DARI LEVEL 1
    if (level > targetLevel){
        return;
    } else {
        int currentLevel = level;
        for (int i = currentLevel; i <= targetLevel; i++){
            level++;
            setMaxHealth(static_cast<int>(getMaxHealth() + 9.09));
            setCurrentHealth(getMaxHealth());  

            setMaxMana(static_cast<int>(getMaxMana() + 2));
            setCurrentMana(getMaxMana());   

            setAttackDamage(static_cast<int>(getAttackDamage()));
            setHealthRegen(static_cast<int>(getHealthRegen() + (1 * i%4 == 0)));
            setManaRegen(getManaRegen() + (1 * i%10 == 0));

            setStrength(static_cast<int>(round(getStrength() + (i-1) * 3.54)));
            setIntelligence(static_cast<int>(getIntelligence() + 5));
            setAgility(static_cast<int>(0.07007 * pow(i, 1.5) + 9.9299));
            setSpeed(static_cast<int>(getSpeed() + 1));
        }
    }
}

// ===== BASIC MOBS =====
// Slime::Slime(int maxHP, int regenHP, int maxMP, int regenMP, int atk,
//              Stats stats, int level, int experienceReward)
//     : BasicMob("Slime", maxHP, regenHP, maxMP, regenMP, atk, stats, level, experienceReward) {
//     skills.push_back(new Skill(3, "Acidic Corrosion", 10, 5, atk*getIntelligence(), 0.2, {}, { new Burn(3) }));
// }

// Goblin::Goblin(int maxHP, int regenHP, int maxMP, int regenMP, int atk,
//                Stats stats, int level, int experienceReward)
//     : BasicMob("Goblin", maxHP, regenHP, maxMP, regenMP, atk, stats, level, experienceReward) {
//     skills.push_back(new Skill(4, "Sneaky Stab", 10, 3, 2*atk, 0.2, {}, { new CriticalStrike(1) }));
// }

// Skeleton::Skeleton(int maxHP, int regenHP, int maxMP, int regenMP, int atk,
//                    Stats stats, int level, int experienceReward)
//     : BasicMob("Skeleton", maxHP, regenHP, maxMP, regenMP, atk, stats, level, experienceReward) {
//     skills.push_back(new Skill(5, "Bone Shard", 8, 4, 0, 0.25, {}, { new Bleed(2) }));
// }

// Orc::Orc(int maxHP, int regenHP, int maxMP, int regenMP, int atk,
//          Stats stats, int level, int experienceReward)
//     : BasicMob("Orc", maxHP, regenHP, maxMP, regenMP, atk, stats, level, experienceReward) {
//     skills.push_back(new Skill(6, "Brutal Strike", 12, 6, 0, 0.15, {}, { new Bleed(1) }));
// }

// // ===== BOSS MOBS =====
// Ogre::Ogre(int maxHP, int regenHP, int maxMP, int regenMP, int atk,
//            Stats stats, int level, int experienceReward)
//     : BossMob("Ogre", maxHP, regenHP, maxMP, regenMP, atk, stats, level, experienceReward) {
//     skills.push_back(new Skill(7, "Pulverize", 20, 10, 0, 30, {}, { new DamageReduction(3) }));
// }

// DarkKnight::DarkKnight(int maxHP, int regenHP, int maxMP, int regenMP, int atk,
//                        Stats stats, int level, int experienceReward)
//     : BossMob("Dark Knight", maxHP, regenHP, maxMP, regenMP, atk, stats, level, experienceReward) {
//     skills.push_back(new Skill(8, "Soul Siphon", 15, 8, 0, 35, {}, { new HealthRegen(1) }));
// }

// DemonLord::DemonLord(int maxHP, int regenHP, int maxMP, int regenMP, int atk,
//                      Stats stats, int level, int experienceReward)
//     : BossMob("Demon Lord", maxHP, regenHP, maxMP, regenMP, atk, stats, level, experienceReward) {
//     skills.push_back(new Skill(9, "Hellfire", 25, 15, 0, 40, {}, { new Burn(5) }));
// }

// Lich::Lich(int maxHP, int regenHP, int maxMP, int regenMP, int atk,
//            Stats stats, int level, int experienceReward)
//     : BossMob("Lich", maxHP, regenHP, maxMP, regenMP, atk, stats, level, experienceReward) {
//     skills.push_back(new Skill(10, "Death Curse", 18, 12, 0, 38, {}, { new Poison(4) }));
// }