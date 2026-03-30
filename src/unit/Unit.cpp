#include "../../include/Unit.hpp"
#include <algorithm>

using namespace std;

Unit :: Unit() : name(""), status("Normal"), maxHealth(0), healthRegen(0), maxMana(0), manaRegen(0), 
                attackDamage(0), currentHealth(0), currentMana(0), stats() {}

Unit :: Unit(string name, int maxHP, int regenHP, int maxMP, int regenMP, int atk, Stats stats) : 
    name(name), status("Normal"), maxHealth(maxHP), healthRegen(regenHP), maxMana(maxMP), manaRegen(regenMP), 
    attackDamage(atk), currentHealth(maxHP), currentMana(maxMP), stats(stats) {}

Unit :: Unit(const Unit& other)
    : name(other.name), status(other.status), maxHealth(other.maxHealth), healthRegen(other.healthRegen), 
      maxMana(other.maxMana), manaRegen(other.manaRegen), attackDamage(other.attackDamage), 
      currentHealth(other.currentHealth), currentMana(other.currentMana), stats(other.stats) {}

Unit ::  ~Unit(){}

bool Unit::operator==(Unit const& o) const {
    return
        name            == o.name
     && status          == o.status

     && currentHealth   == o.currentHealth
     && maxHealth       == o.maxHealth
     && healthRegen     == o.healthRegen

     && currentMana     == o.currentMana
     && maxMana         == o.maxMana
     && manaRegen       == o.manaRegen

     && attackDamage    == o.attackDamage

     && stats           == o.stats              

     && skills          == o.skills             
     && activeEffects   == o.activeEffects;     
}

// Getter
string Unit :: getName() const{return name;}
string Unit :: getStatus() const {return status;}
int Unit :: getCurrentHealth() const{return currentHealth;}
int Unit :: getMaxHealth() const{return maxHealth;}
int Unit :: getHealthRegen() const{return healthRegen;}
int Unit :: getCurrentMana() const{return currentMana;}
int Unit :: getMaxMana() const{return maxMana;}
int Unit :: getManaRegen() const{return manaRegen;}
int Unit :: getAttackDamage() const{return attackDamage;}

int Unit :: getStrength() const{return stats.getStrength();}
int Unit :: getIntelligence() const{return stats.getIntelligence();}
int Unit :: getAgility() const{return stats.getAgility();}
int Unit :: getDefense() const{return stats.getDefense();}
int Unit :: getSpeed() const {return stats.getSpeed();}

const vector<Skill*>& Unit :: getSkills() const{return skills;}
const vector<UnitEffect*>& Unit:: getActiveEffects() const { return activeEffects; }


// Setter
void Unit :: setStatus(string s){ status = s; }
void Unit :: setCurrentHealth(int hp){currentHealth = hp;}
void Unit :: setCurrentMana(int mp){currentMana = mp;}
void Unit :: setAttackDamage(int atk){attackDamage = atk;}
void Unit :: setMaxMana(int mana){maxMana = mana;}
void Unit :: setMaxHealth(int hp){maxHealth = hp;}
void Unit :: setHealthRegen(int hr){healthRegen = hr;}
void Unit :: setManaRegen(int mr){manaRegen = mr;}

void Unit ::setStrength(int str){stats.setStrength(str);}
void Unit ::setIntelligence(int intl){stats.setIntelligence(intl);}
void Unit :: setAgility(int agi){stats.setAgility(agi);}
void Unit :: setDefense(int def){stats.setDefense(def);}
void Unit :: setSpeed(int spd){stats.setSpeed(spd);}

void Unit :: setSkill(vector<Skill*> sk){ skills = sk; }

// Battle
int Unit :: attack(Unit& target){
    try {
        if(status == "Stun"){
            throw runtime_error("Unit tidak dapat menyerang karena status Stun");
        }
        
        return attackDamage + stats.getStrength();
    } catch (const runtime_error& e) {
        // Tangkap error status stun
        cout << "Error: " << e.what() << endl;
        return 0;
    } catch (const exception& e) {
        // Tangkap error lainnya
        cout << "Terjadi kesalahan saat menyerang: " << e.what() << endl;
        return 0;
    }
}

int Unit :: takeDamage(int dmg){
    try {
        const double k = 90.0;
        const double p = 1.2;

        double reductionFactor;
        double normalized = std::abs(stats.getDefense()) / k;          
        double scaled     = std::pow(normalized, p);        

        if (stats.getDefense() >= 0) {
            reductionFactor = 1.0 + scaled;
        } else {
            reductionFactor = 1.0 - scaled;
            if (reductionFactor < 0.1)     
                reductionFactor = 0.1;
        }

        double resultD = dmg / reductionFactor;
        int result = static_cast<int>(round(resultD));

        currentHealth -= result;
        if(currentHealth < 0) currentHealth = 0;
        return result;
    } catch (const exception& e) {
        cout << "Terjadi kesalahan saat menerima damage: " << e.what() << endl;
        return 0;
    }
}

void Unit :: heal(int amount){
    try {
        if(amount < 0) {
            throw invalid_argument("Jumlah healing tidak boleh negatif");
        }
        
        if(currentHealth + amount <= maxHealth){
            currentHealth += amount;
        }
        else{
            currentHealth = maxHealth;
        }
    } catch (const invalid_argument& e) {
        cout << "Error healing: " << e.what() << endl;
    } catch (const exception& e) {
        cout << "Terjadi kesalahan saat healing: " << e.what() << endl;
    }
}

void Unit :: restoreMana(int amount){
    try {
        if(amount < 0) {
            throw invalid_argument("Jumlah mana restore tidak boleh negatif");
        }
        
        if(currentMana + amount <= maxMana){
            currentMana += amount;
        }
        else{
            currentMana = maxMana;
        }
    } catch (const invalid_argument& e) {
        cout << "Error restore mana: " << e.what() << endl;
    } catch (const exception& e) {
        cout << "Terjadi kesalahan saat restore mana: " << e.what() << endl;
    }
}

void Unit::useSkill(int skillIndex, Unit& target) {
    try {
        if (status == "Stun") {
            throw runtime_error("Unit tidak dapat menggunakan skill karena status Stun");
        }
    
        if (skillIndex < 0 || skillIndex >= skills.size()) {
            throw out_of_range("Indeks skill di luar jangkauan");
        }

        Skill* skill = getSkills()[skillIndex];
        if (!skill) {
            throw runtime_error("Skill tidak tersedia");
        }

        //cek mana
        if (currentMana < skill->getManaCost()) { 
            throw runtime_error("Mana tidak mencukupi");
        } 

        currentMana -= skill->getManaCost();
        skill->useSkill(this, &target); 
        //keadaan sudah menggunakan skil tergantung pada jenis skill
        //kalau heal -> heal nambah
        //kalau damage -> damage nambah
        //dst
    } catch (const out_of_range& e) {
        cout << "Error: " << e.what() << endl;
    } catch (const runtime_error& e) {
        cout << "Error: " << e.what() << endl;
    } catch (const exception& e) {
        cout << "Terjadi kesalahan saat menggunakan skill: " << e.what() << endl;
    }
}


// Skill 
void Unit::addSkill(Skill* skill) {
    try {
        if (!skill) {
            throw invalid_argument("Skill tidak boleh null");
        }
        skills.push_back(skill);
    } catch (const invalid_argument& e) {
        cout << "Error saat menambah skill: " << e.what() << endl;
    } catch (const exception& e) {
        cout << "Terjadi kesalahan saat menambah skill: " << e.what() << endl;
    }
}

//hapus skill dari daftar skill.
void Unit::removeSkill(const string& skillName) {
    try {
        if (skillName.empty()) {
            throw invalid_argument("Nama skill tidak boleh kosong");
        }
        
        for (auto it = skills.begin(); it != skills.end(); ) {
            if ((*it)->getSkillName() == skillName) {
                it = skills.erase(it);  // Menghapus skill dari daftar
            } else {
                ++it;
            }
        }
    } catch (const invalid_argument& e) {
        cout << "Error saat menghapus skill: " << e.what() << endl;
    } catch (const exception& e) {
        cout << "Terjadi kesalahan saat menghapus skill: " << e.what() << endl;
    }
}


// Effect 
void Unit::addEffect(UnitEffect* effect) {
    try {
        if (effect == nullptr) {
            throw invalid_argument("Effect cannot be null");
        }
        activeEffects.push_back(effect);
    } catch (const invalid_argument& e) {
        cout << "Error when adding effect to " + name + ": " << e.what() << endl;
    } catch (const exception& e) {
        cout << "Problem occured when applying effect to " + name + ": " << e.what() << endl;
    } catch (...){
        
    }
}

//hapus efek yang dialami unit
void Unit::removeEffect(const string& effectName) {
    try {
        if (effectName.empty()) {
            throw invalid_argument("Nama effect tidak boleh kosong");
        }
        
        for (auto it = activeEffects.begin(); it != activeEffects.end();) {
            UnitEffect* effect = *it;
            if (effect->getEffect()->getName() == effectName) {
                effect->getEffect()->remove(*this, *this);
                delete effect;
                it = activeEffects.erase(it);
            } else {
                ++it;
            }
        }
    } catch (const invalid_argument& e) {
        cout << "Error saat menghapus effect: " << e.what() << endl;
    } catch (const exception& e) {
        cout << "Terjadi kesalahan saat menghapus effect: " << e.what() << endl;
    }
}

// Reset state
void Unit::reset() {
    try {
        // Hapus semua effect yang aktif
        for (UnitEffect* effect : activeEffects) {
            if (effect != nullptr) {
                effect->getEffect()->remove(*this, *this);
                delete effect;
            }
        }
        activeEffects.clear();

        // Reset status dan nilai health/mana
        status = "Normal";
        currentHealth = maxHealth;
        currentMana = maxMana;
    } catch (const exception& e) {
        cout << "Terjadi kesalahan saat reset unit: " << e.what() << endl;
    }
}

//TODO : memastikan damage berdasarkan efek sesuai