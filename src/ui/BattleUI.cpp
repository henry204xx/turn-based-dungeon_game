#include "../../include/BattleUI.hpp"

vector<Unit*> BattleUI::activeAlly;
vector<Unit*> BattleUI::activeEnemies;
queue<Unit*> BattleUI::que;
int BattleUI::chamberNo = 1;
double BattleUI::chamberMultiplier = 0;
bool BattleUI::isDoubleDungeon = false;

void BattleUI::alliesTurn(Character* c, Unit* u){
    if (u == c){
        playerTurn(c);
    } else if (Ally* a = dynamic_cast<Ally*>(u)){
        companionTurn(c, a);
    } else {
        cout << "Error deciding whether ally or character turn" << endl;
        return;
    }
}

// 1 = Exit/Fail, 0 = Success
int BattleUI::playerTurn(Character* c){
    // EFFECT OBSERVER BEGINNING OF TURN (BACKEND)
    EffectObserver::applyEffectBeginningTurn(activeAlly);
    EffectObserver::applyEffectBeginningTurn(activeEnemies);

    // TURN
    bool exit = false;
    int choice;
    while (true && c->getStatus() == "Normal"){
        choice = characterOptions();

        if (choice == 0){ // DIRECT ATTACK
            int target = selectEnemyTarget();
            int attack;
            bool crit = false;

            if (target == -1){
                continue;
            }
            if (Assassin* a = dynamic_cast<Assassin*>(c)){
                double random = static_cast<double>(rand()) / RAND_MAX;
                if (a->getCriticalChance() > random) crit = true;
                attack = a->attack(*activeEnemies[target], crit);
            } else {
                attack = c->attack(*activeEnemies[target]);
            }

            int damageDealt = activeEnemies[target]->takeDamage(attack);

            if (damageDealt != 0){
                string message;
                if (crit){
                    message = c->getName() + " dealt " + to_string(damageDealt) + " CRITICAL damage to " + activeEnemies[target]->getName();
                } else {
                    message = c->getName() + " dealt " + to_string(damageDealt) + " damage to " + activeEnemies[target]->getName();
                }
                string extra;
                if (Mage* m = dynamic_cast<Mage*>(c)){
                    extra = m->getName() + " restored " + to_string(m->getExtraMana()) + " mana!";
                } else if (Berserker* b = dynamic_cast<Berserker*>(c)){
                    extra = b->getName() + " multiplier increased to " + to_string(b->getRageMultiplier()) + "!";
                }
                vector<string> vs;
                vs.push_back(message);
                if (!extra.empty()) vs.push_back(extra);
                vs.push_back("Press ENTER to continue");
                showSlowMessageBox(vs);

                if (EquipmentItem* w = c->getEquipment().getWeapon()){
                    for (int i = 0; i < 3; i++){
                        if (w->getEquipmentEffectsbyIndex(i)){
                            w->getEquipmentEffectsbyIndex(i)->attach(*c, *activeEnemies[target]);
                        }
                    }
                }
            } else {
                if (Fighter* f = dynamic_cast<Fighter*>(activeEnemies[target])){
                    showSlowMessageBox({"Attack blocked by "+ f->getName() +"!", "No damage was dealt to the enemy!", "Press ENTER to continue"});
                } else {
                    showSlowMessageBox({"Attack missed!", "No damage was dealt to the enemy!", "Press ENTER to continue"});
                }
            }
            
            Mob* m;
            if (Mob* temp = dynamic_cast<Mob*>(activeEnemies[target])){
                m = temp;
            }
            bool death = DeathObserver::checkDeath(activeEnemies, activeEnemies[target]);
            if (death){
                if (m){
                    processLevelUp(c, m);
                } else {
                    showSlowMessageBox({"An error occured that inhibits level up!", "Press ENTER to continue"});
                }
            } 
            break;
        } else if (choice == 1){ // SKILLS
            int skill = displaySkills(c);
            if (skill == -1){
                continue;
            } else {
                if (DamageSkill* ds = dynamic_cast<DamageSkill*>(c->getSkills()[skill])){
                    int target = selectEnemyTarget();
                    if (target == -1){
                        continue;
                    }
                    int damage = ds->useSkill(c, activeEnemies[target]);
                    int taken = activeEnemies[target]->takeDamage(damage);
                    if (taken != 0){
                        Mob* m;
                        if (Mob* temp = dynamic_cast<Mob*>(activeEnemies[target])){
                            m = temp;
                        }
                        bool death = DeathObserver::checkDeath(activeEnemies, activeEnemies[target]);
                        if (death){
                            if (m){
                                processLevelUp(c, m);
                            } else {
                                showSlowMessageBox({"An error occured that inhibits level up!", "Press ENTER to continue"});
                            }
                        } 
                    }
                    break;
                } else if (HealSkill* hs = dynamic_cast<HealSkill*>(c->getSkills()[skill])){
                    int target = selectAllyTarget();
                    if (target == -1){
                        continue;
                    }
                    hs->useSkill(c, activeAlly[target]);
                    break;
                } else if (TurnSkill* ts = dynamic_cast<TurnSkill*>(c->getSkills()[skill])){
                    int target = selectAllyTarget();
                    if (target == -1){
                        continue;
                    }
                    hs->useSkill(c, activeAlly[target]);
                    break;
                } else if (ModSkill* ms = dynamic_cast<ModSkill*>(c->getSkills()[skill])){
                    bool dex = selectSideTarget();
                    int target;
                    if (dex){
                        target = selectEnemyTarget();
                        if (target == -1){
                            continue;
                        }
                        ms->useSkill(c, activeEnemies[target]);
                    } else {
                        target = selectAllyTarget();
                        if (target == -1){
                            continue;
                        }
                        ms->useSkill(c, activeAlly[target]);
                    }
                    break;
                } else {
                    showSlowMessageBox({"Invalid skill, unable to use", "Press ENTER to continue"});
                    continue;
                }
            }
        } else if (choice == 2){ // POTIONS
            Potion* p = displayPotions(c);
            if (p){
                p->use(*c);
                c->getConsumableInventory()->removeItem(p, 1);
                vector<string> mes = {c->getName() + " used "+ p->getItemName() + "!"};
                for (int i = 0; i < 3; i++){
                    if (p->getPotionEffectByIndex(i)){
                        mes.push_back("Effect " + p->getPotionEffectByIndex(i)->getName() + " was applied to " + c->getName());
                    }
                }
                mes.push_back("Press ENTER to continue");
                showSlowMessageBox(mes);
                break;
            } else {
                continue;
            }
        } else if (choice == 3){ // GEAR
            // display worn and equipment inventory
            // able to pagination up and down
            // left/right to switch equipment inventory
            // enter on an equipment will confirm if they want to wear something
        } else if (choice == 4){ // ALLY INFORMATION
            int select = selectAllyTarget();
            if (select == -1){
                continue;
            }
            displayUnitInfomation(activeAlly[select]);
            continue;
        } else if (choice == 5){ // ENEMY INFORMATION
            int select = selectEnemyTarget();
            if (select == -1){
                continue;
            }
            displayUnitInfomation(activeEnemies[select]);
            continue;
        } else if (choice == 6){ // CHEATS
            // opens cheat menu
            // godmode
            // finish dungeon now
            // hesoyam -> good armor, get gold, full restore
            // reset buff
        } else { // EXIT
            bool conf = exitConfirmation();
            if (conf) {
                exit = true;
                break;
            } else{
                continue;
            }
        }
    }

    if (c->getStatus() != "Normal"){
        if (c->getStatus() == "Stunned"){
            showSlowMessageBox({c->getName() + " is stunned!", "Press ENTER to continue"});
        } else if (c->getStatus() == "WaitingSkill") {
            showSlowMessageBox({c->getName() + " is charging up a skill", "Press ENTER to continue"});
        } else if (c->getStatus() == "WaitingEffect"){
            showSlowMessageBox({c->getName() + " held up by and effect", "Press ENTER to continue"});
        }
    }

    if (!exit){
        EffectObserver::applyEffectAfterTurn(c);
        bool death = DeathObserver::checkDeath(activeAlly, c);
        if (death){
            showSlowMessageBox({"YOU DIED", "Negative effects were too much to handle and got the better of you", "Press ENTER to continue"});
            return 1;
        }

        if (choice == 0) {
            if (Necromancer* n = dynamic_cast<Necromancer*>(c)){
                double random = static_cast<double>(rand()) / RAND_MAX;
                if (n->getSummonChance() > random){
                    Ally* a = new Ally(*n->getSummon());
                    a->setLevel(n->getLevel());
                    BattleUI::activeAlly.push_back(a);
                    Battle::addUnitToPosition(BattleUI::que, a, 1);
                    string summonAllyMessage = "Ally " + a->getName() + " was successfully spawned";
                    showSlowMessageBox({summonAllyMessage, "Press ENTER to continue"});
                }
            }
        }
        
        return 0;
    } else {
        showSlowMessageBox({"You gathered up your belongings and fled the battle forgetting to pick up the loot you got along the dungeon", "Press ENTER to continue"});
        return 1;
    }
}

// true = Exit/Fail, false = Success
bool BattleUI::companionTurn(Character* c, Ally* a){
    // EFFECT OBSERVER BEGINNING OF TURN (BACKEND)
    EffectObserver::applyEffectBeginningTurn(activeAlly);
    EffectObserver::applyEffectBeginningTurn(activeEnemies);

    // TURN
    bool exit = false;
    int choice;
    while (true && c->getStatus() == "Normal"){
        choice = allyOptions();

        if (choice == 0){ // DIRECT ATTACK
            int target = selectEnemyTarget();
            if (target == -1){
                continue;
            }
            int attack = a->attack(*activeEnemies[target]);

            int damageDealt = activeEnemies[target]->takeDamage(attack);

            if (damageDealt != 0){
                string message = a->getName() + " dealt " + to_string(damageDealt) + " damage to " + activeEnemies[target]->getName();

                vector<string> vs;
                vs.push_back(message);
                vs.push_back("Press ENTER to continue");
                showSlowMessageBox(vs);
            } else {
                showSlowMessageBox({"Attack missed!", "No damage was dealt to the enemy!", "Press ENTER to continue"});
            }
            
            Mob* m;
            if (Mob* temp = dynamic_cast<Mob*>(activeEnemies[target])){
                m = temp;
            }
            bool death = DeathObserver::checkDeath(activeEnemies, activeEnemies[target]);
            if (death){
                if (m){
                    processLevelUp(c, m);
                } else {
                    showSlowMessageBox({"An error occured that inhibits level up!", "Press ENTER to continue"});
                }
            } 
            break;
        } else if (choice == 1){ // SKILLS
            int skill = displaySkills(c);
            if (skill == -1){
                continue;
            } else {
                if (DamageSkill* ds = dynamic_cast<DamageSkill*>(c->getSkills()[skill])){
                    int target = selectEnemyTarget();
                    if (target == -1){
                        continue;
                    }
                    ds->useSkill(a, activeEnemies[target]);
                    break;
                } else if (HealSkill* hs = dynamic_cast<HealSkill*>(c->getSkills()[skill])){
                    int target = selectAllyTarget();
                    if (target == -1){
                        continue;
                    }
                    hs->useSkill(a, activeAlly[target]);
                    break;
                } else if (TurnSkill* ts = dynamic_cast<TurnSkill*>(c->getSkills()[skill])){
                    int target = selectAllyTarget();
                    if (target == -1){
                        continue;
                    }
                    hs->useSkill(a, activeAlly[target]);
                    break;
                } else if (ModSkill* ms = dynamic_cast<ModSkill*>(c->getSkills()[skill])){
                    bool dex = selectSideTarget();
                    int target;
                    if (dex){
                        target = selectEnemyTarget();
                        if (target == -1){
                            continue;
                        }
                        ms->useSkill(a, activeEnemies[target]);
                    } else {
                        target = selectAllyTarget();
                        if (target == -1){
                            continue;
                        }
                        ms->useSkill(a, activeAlly[target]);
                    }
                    break;
                } else {
                    showSlowMessageBox({"Invalid skill, unable to use", "Press ENTER to continue"});
                    continue;
                }
            }
        }  else if (choice == 2){ // ALLY INFORMATION
            int select = selectAllyTarget();
            if (select == -1){
                continue;
            }
            displayUnitInfomation(activeAlly[select]);
            continue;
        } else if (choice == 3){ // ENEMY INFORMATION
            int select = selectEnemyTarget();
            if (select == -1){
                continue;
            }
            displayUnitInfomation(activeEnemies[select]);
            continue;
        }  else { // EXIT
            bool conf = exitConfirmation();
            if (conf) {
                exit = true;
                break;
            } else{
                continue;
            }
        }
    }

    if (c->getStatus() != "Normal"){
        if (c->getStatus() == "Stunned"){
            showSlowMessageBox({a->getName() + " is stunned!", "Press ENTER to continue"});
        } else if (c->getStatus() == "WaitingSkill") {
            showSlowMessageBox({a->getName() + " is charging up a skill", "Press ENTER to continue"});
        } else if (c->getStatus() == "WaitingEffect"){
            showSlowMessageBox({a->getName() + " held up by and effect", "Press ENTER to continue"});
        }
    }

    if (!exit){
        EffectObserver::applyEffectAfterTurn(c);
        bool death = DeathObserver::checkDeath(activeAlly, a);
        return false;
    } else {
        showSlowMessageBox({"You gathered up your belongings and fled the battle forgetting to pick up the loot you got along the dungeon", "Press ENTER to continue"});
        return true;
    }

    // AFTER TURN CONSIDERATIONS
    EffectObserver::applyEffectAfterTurn(c);
    Ally* aCopy = new Ally(*a);
    bool death = DeathObserver::checkDeath(activeAlly, a);
    if (death){
        showSlowMessageBox({aCopy->getName() + " succumbed to negative effects and payed the ultimate price!", "Press ENTER to continue"});
    } 
    return false;
}

// true = Exit/Fail, false = Success
bool BattleUI::mobTurn(Character* c, Mob* m){
      // EFFECT OBSERVER BEGINNING OF TURN (BACKEND)
    EffectObserver::applyEffectBeginningTurn(activeAlly);
    EffectObserver::applyEffectBeginningTurn(activeEnemies);

    // ACTION
    if (m->getStatus() == "Normal"){
        auto skillsMap = m->getSkills();                 
        double totalProb = 0.0;
        for (auto const& kv : skillsMap) {
            totalProb += kv.second;
        }

        double scale = (totalProb > 0.95) ? (0.95 / totalProb) : 1.0;
        vector<pair<Skill*,double>> buckets;
        buckets.reserve(skillsMap.size());

        double cumulative = 0.0;
        for (auto const& kv : skillsMap) {
            cumulative += kv.second * scale; 
            buckets.emplace_back(kv.first, cumulative);
        }

        // Roll a random in [0,1)
        double r = static_cast<double>(std::rand()) / RAND_MAX;

        // Pick the first bucket whose upper‐bound ≥ r
        bool usedSkill = false;
        for (auto const& pr : buckets) {
            Skill* sk    = pr.first;
            double upper = pr.second;
            if (r <= upper) {
                usedSkill = true;
                // DamageSkill 
                if (auto* ds = dynamic_cast<DamageSkill*>(sk)) {
                    int idx = std::rand() % activeAlly.size();
                    Unit* targetUnit = activeAlly[idx];
        
                    int damage = ds->useSkill(m, targetUnit);
                    int taken = targetUnit->takeDamage(damage);
                    if (taken == 0){
                        showSlowMessageBox({
                            targetUnit->getName() + " avoided " + m->getName() + "'s attack!",
                            "Press ENTER to continue"
                        });
                    } else {
                        showSlowMessageBox({
                            m->getName() + " used " + ds->getSkillName()
                            + " and dealt " + std::to_string(damage)
                            + " damage to " + targetUnit->getName(),
                            "Press ENTER to continue"
                        });
                    }
                    
                    
                    if (targetUnit == c){
                        bool death = DeathObserver::checkDeath(activeAlly, c);
                        if (death){
                            showSlowMessageBox({"YOU DIED", "The dungeon continues to claim more victims", "Press ENTER to continue"});
                            return true;
                        } 
                    } else {
                        Unit* bucketUnit = new Unit(*targetUnit);
                        bool death = DeathObserver::checkDeath(activeAlly, targetUnit);
                        if (death){
                            string allyDeathMessage = "Ally " + bucketUnit->getName() + " was killed";
                            showSlowMessageBox({allyDeathMessage, "Press ENTER to continue"});
                        } 
                    }
                    // apply any status effects
                    auto effRes = ds->applySkillEffect(m, targetUnit);
                    std::vector<std::string> effMes;
                    int i = 0;
                    for (bool triggered : effRes) {
                        if (triggered) {
                            auto it = ds->getSkillEffects().begin();
                            std::advance(it, i);
                            Effect* effPtr = it->first;
                            effMes.push_back(
                                targetUnit->getName()
                                + " was afflicted with "
                                + effPtr->getName()
                                + " effect"
                            );
                        }
                        ++i;
                    }
                    effMes.push_back("Press ENTER to continue");
                    showSlowMessageBox(effMes);
                }
                // ────────────────────────────────────────────────────────────────
                // HealSkill: targets an enemy slot (per your spec)
                else if (auto* hs = dynamic_cast<HealSkill*>(sk)) {
                    int idx = std::rand() % activeEnemies.size();
                    Unit* targetUnit = activeEnemies[idx];
        
                    int healed = hs->useSkill(m, targetUnit);
                    showSlowMessageBox({
                        m->getName() + " used " + hs->getSkillName()
                        + " and healed " + std::to_string(healed)
                        + " health of " + targetUnit->getName(),
                        "Press ENTER to continue"
                    });
        
                    auto effRes = hs->applySkillEffect(m, targetUnit);
                    std::vector<std::string> effMes;
                    int i = 0;
                    for (bool triggered : effRes) {
                        if (triggered) {
                            auto it = hs->getSkillEffects().begin();
                            std::advance(it, i);
                            Effect* effPtr = it->first;
                            effMes.push_back(
                                targetUnit->getName()
                                + " was affected by "
                                + effPtr->getName()
                                + " effect"
                            );
                        }
                        ++i;
                    }
                    effMes.push_back("Press ENTER to continue");
                    showSlowMessageBox(effMes);
                }
                // ────────────────────────────────────────────────────────────────
                // TurnSkill: also targets an enemy slot
                else if (auto* ts = dynamic_cast<TurnSkill*>(sk)) {
                    int idx = std::rand() % activeEnemies.size();
                    Unit* targetUnit = activeEnemies[idx];
        
                    ts->useSkill(m, targetUnit);
                    showSlowMessageBox({
                        m->getName() + " used " + ts->getSkillName()
                        + " on " + targetUnit->getName(),
                        "Press ENTER to continue"
                    });
        
                    auto effRes = ts->applySkillEffect(m, targetUnit);
                    std::vector<std::string> effMes;
                    int i = 0;
                    for (bool triggered : effRes) {
                        if (triggered) {
                            auto it = ts->getSkillEffects().begin();
                            std::advance(it, i);
                            Effect* effPtr = it->first;
                            effMes.push_back(
                                targetUnit->getName()
                                + " is under "
                                + effPtr->getName()
                                + " effect"
                            );
                        }
                        ++i;
                    }
                    effMes.push_back("Press ENTER to continue");
                    showSlowMessageBox(effMes);
                }
                // ────────────────────────────────────────────────────────────────
                // ModSkill: randomly buff an ally or debuff an enemy
                else if (auto* ms = dynamic_cast<ModSkill*>(sk)) {
                    bool targetAlly = (std::rand() % 2 == 0);
                    Unit* targetUnit = nullptr;
        
                    if (targetAlly && !activeAlly.empty()) {
                        int idx = std::rand() % activeAlly.size();
                        targetUnit = activeAlly[idx];
                        ms->useSkill(m, targetUnit);
                        showSlowMessageBox({
                            m->getName() + " used " + ms->getSkillName()
                            + " on " + targetUnit->getName(),
                            "Press ENTER to continue"
                        });
                    }
                    else if (!activeEnemies.empty()) {
                        int idx = std::rand() % activeEnemies.size();
                        targetUnit = activeEnemies[idx];
                        ms->useSkill(m, targetUnit);
                        showSlowMessageBox({
                            m->getName() + " used " + ms->getSkillName()
                            + " on " + targetUnit->getName(),
                            "Press ENTER to continue"
                        });
                    }
        
                    if (targetUnit) {
                        auto effRes = ms->applySkillEffect(m, targetUnit);
                        std::vector<std::string> effMes;
                        int i = 0;
                        for (bool triggered : effRes) {
                            if (triggered) {
                                auto it = ms->getSkillEffects().begin();
                                std::advance(it, i);
                                Effect* effPtr = it->first;
                                effMes.push_back(
                                    targetUnit->getName()
                                    + " is under "
                                    + effPtr->getName()
                                    + " effect"
                                );
                            }
                            ++i;
                        }
                        effMes.push_back("Press ENTER to continue");
                        showSlowMessageBox(effMes);
                    }
                }
            } 
        }

        if (!usedSkill) {
            int idx = std::rand() % activeAlly.size();
            Unit* targetUnit = activeAlly[idx];

            int dmg = m->attack(*targetUnit);
            int taken = targetUnit->takeDamage(dmg);
            if (taken == 0){
                char ch;
                do {
                    ch = UIHelper::getInput();
                } while (ch != '\n');
                showSlowMessageBox({
                    targetUnit->getName() + " avoided " + m->getName() + "'s attack!",
                    "Press ENTER to continue"
                });
            } else {
                showSlowMessageBox({
                    m->getName() + " attacked " + targetUnit->getName()
                        + " dealing " + to_string(taken) + " DMG",
                    "Press ENTER to continue"
                });
            }
            
            if (targetUnit == c){
                bool death = DeathObserver::checkDeath(activeAlly, c);
                if (death){
                    showSlowMessageBox({"YOU DIED", "The dungeon continues to claim more victims", "Press ENTER to continue"});
                    return true;
                } 
            } else {
                Unit* bucketUnit = new Unit(*targetUnit);
                bool death = DeathObserver::checkDeath(activeAlly, targetUnit);
                if (death){
                    string allyDeathMessage = "Ally " + bucketUnit->getName() + " was killed";
                    showSlowMessageBox({allyDeathMessage, "Press ENTER to continue"});
                } 
            }
        }
    }

    // AFTER TURN
    if (m->getStatus() != "Normal"){
        if (c->getStatus() == "Stunned"){
            showSlowMessageBox({m->getName() + " is stunned!", "Press ENTER to continue"});
        } else if (c->getStatus() == "WaitingSkill") {
            showSlowMessageBox({m->getName() + " is charging up a skill", "Press ENTER to continue"});
        } else if (c->getStatus() == "WaitingEffect"){
            showSlowMessageBox({m->getName() + " held up by and effect", "Press ENTER to continue"});
        }
    }

    EffectObserver::applyEffectAfterTurn(c);
    Mob* mCopy = new Mob(*m);
    bool death = DeathObserver::checkDeath(activeEnemies, m);
    if (death){
        showSlowMessageBox({mCopy->getName() + " succumbed to negative effects and payed the ultimate price!", "Press ENTER to continue"});
        processLevelUp(c, m);
    } else {
        if (m->getCurrentHealth() <= 0.2 * m->getMaxHealth() && m->isBossMob()){
            Rage* r = new Rage();
            r->attach(*m, *m);
            showSlowMessageBox({m->getName() + " got extremely furious and activated rage effect!", "Press ENTER to continue"});
        }
    }

    return false;
}

void BattleUI::displayUnits(){
    vector<int> displayOrder = {3, 1, 0, 2, 4};

    // Preprocess unit display strings for allies and enemies
    auto formatUnit = [](Unit* u) {
        string name = u->getName();
        if (name.length() > 30) name = name.substr(0, 27) + "...";
        else name += string(30 - name.length(), ' ');
        ostringstream oss;

        int level = 0;

        if (Character* c = dynamic_cast<Character*>(u)) {
            level = c->getLevel();
        } else if (Mob* m = dynamic_cast<Mob*>(u)) {
            level = m->getLevel();
        } else if (Ally* a = dynamic_cast<Ally*>(u)) {
            level = a->getLevel();
        }

        oss << name << string(5, ' ') << "Lv" << setw(3) << setfill('0') << level;
        return oss.str();
    };

    auto queueUnit = [](Unit* u) {
        string name = u->getName();
        if (name.length() > 30) name = name.substr(0, 27) + "...";
        else name += string(30 - name.length(), ' ');
        ostringstream oss;

        int level = 0;

        if (Character* c = dynamic_cast<Character*>(u)) {
            level = c->getLevel();
        } else if (Mob* m = dynamic_cast<Mob*>(u)) {
            level = m->getLevel();
        } else if (Ally* a = dynamic_cast<Ally*>(u)) {
            level = a->getLevel();
        }

        oss << ' ' << name << ' ' << "Lv" << setw(3) << setfill('0') << level << ' ';
        return oss.str();
    };

    auto formatHPBar = [](Unit* u) {
        double hpRatio = static_cast<double>(u->getCurrentHealth()) / u->getMaxHealth();
        hpRatio = std::clamp(hpRatio, 0.0, 1.0);
        int filledLength = static_cast<int>(round(hpRatio * 38));
        string bar;
        for (int i = 0; i < filledLength; i++){
            bar += "█";
        }
        bar += string(38-filledLength, ' ');
        string hp = "[" + bar + "]";
        return hp;
    };

    // Queue
    queue<Unit*> copy = que;  
    vector<Unit*> queueLines;

    while (!copy.empty()) {
        Unit* u = copy.front();
        copy.pop();
        queueLines.push_back(u);
    }

    int visualEnemyIndex = 0;
        int visualAllyIndex = 0;

    vector<string> leftLines;
    leftLines.push_back("|" + string(108, ' '));
    for (int i = 0; i < 5; ++i) {
        int idx = displayOrder[i];

        // Info line
        ostringstream infoLine;
        infoLine << "| ";
        if (idx < activeAlly.size() && activeAlly[idx])
            infoLine << formatUnit(activeAlly[idx]) << string(27, ' ');
        else
            infoLine << string(67, ' ');

        if (idx < activeEnemies.size() && activeEnemies[idx])
            infoLine << "\e[0;37m" << formatUnit(activeEnemies[idx]) << "\033[0m";
        else
            infoLine << string(40, ' ');
        leftLines.push_back(infoLine.str());

        // HP bar line
        ostringstream hpLine;
        hpLine << "| ";
        if (idx < activeAlly.size() && activeAlly[idx])
            hpLine << "\033[32m" << formatHPBar(activeAlly[idx]) << "\033[0m" << string(27, ' ');
        else
            hpLine << string(67, ' ');

        if (idx < activeEnemies.size() && activeEnemies[idx])
            hpLine << "\033[31m" << formatHPBar(activeEnemies[idx]) << "\033[0m";
        else
            hpLine << string(40, ' ');
        leftLines.push_back(hpLine.str());

        leftLines.push_back("|" + string(108, ' '));
    }
    leftLines.push_back("|" + string(108, ' '));
    leftLines.push_back("|" + string(108, ' '));
    leftLines.push_back("|" + string(108, ' '));

    // Queue rendering: max 10 lines
    vector<string> rightLines;
    for (int i = 0; i < 10; ++i) {
        ostringstream oss;
    
        if (i < queueLines.size()) {
            oss << "|";
            Unit* u = queueLines[i];
            if (dynamic_cast<Mob*>(u)) {
                oss << "\033[0;31m"; // red
            } else {
                oss << "\033[0;36m"; // cyan
            }
            oss << queueUnit(u) << "\033[0m" << "|"; 
        } else {
            oss << "|" << string(38, ' ') << "|";
        }
    
        rightLines.push_back(oss.str());
    
        if (i < 9) {
            ostringstream sep;
            sep << "+" << string(38, '-') << "+";
            rightLines.push_back(sep.str());
        }
    }

    for (int i = 0; i < 19; ++i) {
        cout << leftLines[i] << ' ' << rightLines[i] << endl;
    }

    cout << '+' << string(109, '-') << '+' << string(38, '-') << '+' << endl;
}

void BattleUI::displayUnitsSelectEnemy(int selectedIndex, bool selectingEnemy) {
    vector<int> displayOrder = {3, 1, 0, 2, 4};

    // Preprocess unit display strings for allies and enemies
    auto formatUnit = [](Unit* u) {
        string name = u->getName();
        if (name.length() > 30) name = name.substr(0, 27) + "...";
        else name += string(30 - name.length(), ' ');
        ostringstream oss;

        int level = 0;

        if (Character* c = dynamic_cast<Character*>(u)) {
            level = c->getLevel();
        } else if (Mob* m = dynamic_cast<Mob*>(u)) {
            level = m->getLevel();
        } else if (Ally* a = dynamic_cast<Ally*>(u)) {
            level = a->getLevel();
        }

        oss << name << string(5, ' ') << "Lv" << setw(3) << setfill('0') << level;
        return oss.str();
    };

    auto queueUnit = [](Unit* u) {
        string name = u->getName();
        if (name.length() > 30) name = name.substr(0, 27) + "...";
        else name += string(30 - name.length(), ' ');
        ostringstream oss;

        int level = 0;

        if (Character* c = dynamic_cast<Character*>(u)) {
            level = c->getLevel();
        } else if (Mob* m = dynamic_cast<Mob*>(u)) {
            level = m->getLevel();
        } else if (Ally* a = dynamic_cast<Ally*>(u)) {
            level = a->getLevel();
        }

        oss << ' ' << name << ' ' << "Lv" << setw(3) << setfill('0') << level << ' ';
        return oss.str();
    };

    auto formatHPBar = [](Unit* u) {
        double hpRatio = static_cast<double>(u->getCurrentHealth()) / u->getMaxHealth();
        int filledLength = static_cast<int>(round(hpRatio * 38));
        string bar;
        for (int i = 0; i < filledLength; i++){
            bar += "█";
        }
        bar += string(38-filledLength, ' ');
        string hp = "[" + bar + "]";
        return hp;
    };

    // Save queue units
    queue<Unit*> copy = que;  
    vector<Unit*> queueLines;

    while (!copy.empty()) {
        Unit* u = copy.front();
        copy.pop();
        queueLines.push_back(u);
    }

    vector<string> leftLines;
    leftLines.push_back("|" + string(108, ' '));
    for (int i = 0; i < 5; ++i) {
        int idx = displayOrder[i];
        bool isAllyValid = idx >= 0 && idx < activeAlly.size() && activeAlly[idx];
        bool isEnemyValid = idx >= 0 && idx < activeEnemies.size() && activeEnemies[idx];
        bool isSelected = (selectingEnemy && isEnemyValid && idx == selectedIndex)
                    || (!selectingEnemy && isAllyValid && idx == selectedIndex);

        // Info Line
        ostringstream infoLine;
        infoLine << "| ";
        if (isAllyValid) {
            if (!selectingEnemy && idx == selectedIndex)
                infoLine << "\033[7m"; 
            infoLine << formatUnit(activeAlly[idx]);
            if (!selectingEnemy && idx == selectedIndex)
                infoLine << "\033[0m";
            infoLine << string(27, ' ');
        } else {
            infoLine << string(67, ' ');
        }

        if (isEnemyValid) {
            if (selectingEnemy && idx == selectedIndex){
                infoLine << "\033[47m\033[30m"; 
            } else {
                infoLine << "\e[0;10m";
            }
            infoLine << formatUnit(activeEnemies[idx]) << "\033[0m";
        } else {
            infoLine << string(40, ' ');
        }

        leftLines.push_back(infoLine.str());

        // HP Line
        ostringstream hpLine;
        hpLine << "| ";
        if (isAllyValid) {
            hpLine << "\033[32m" << formatHPBar(activeAlly[idx]) << "\033[0m";
            hpLine << string(27, ' ');
        } else {
            hpLine << string(67, ' ');
        }

        if (isEnemyValid) {
            if (selectingEnemy && idx == selectedIndex){
                hpLine << "\033[47m\033[33m"; 
            } else {
                hpLine << "\e[0;31m";
            }
            hpLine << formatHPBar(activeEnemies[idx]) << "\033[0m";
        } else {
            hpLine << string(40, ' ');
        }

        leftLines.push_back(hpLine.str());
        leftLines.push_back("|" + string(108, ' ')); // spacer
    }
    leftLines.push_back("|" + string(108, ' '));
    leftLines.push_back("|" + string(108, ' '));
    leftLines.push_back("|" + string(108, ' '));

    // Build rightLines for queue
    vector<string> rightLines;
    for (int i = 0; i < 10; ++i) {
        ostringstream oss;
        if (i < queueLines.size()) {
            oss << "|";
            if (dynamic_cast<Mob*>(queueLines[i]))
                oss << "\033[0;31m";
            else
                oss << "\033[0;36m";
            oss << queueUnit(queueLines[i]) << "\033[0m|";
        } else {
            oss << "|" << string(38, ' ') << "|";
        }
        rightLines.push_back(oss.str());
        if (i < 9)
            rightLines.push_back("+" + string(38, '-') + "+");
    }

    for (int i = 0; i < 19; ++i) {
        cout << leftLines[i] << ' ' << rightLines[i] << endl;
    }

    cout << '+' << string(109, '-') << '+' << string(38, '-') << '+' << endl;
}

void BattleUI::displayUnitsSelectAlly(int selectedIndex, bool selectingAlly) {
    vector<int> displayOrder = {3, 1, 0, 2, 4};

    // Preprocess unit display strings for allies and enemies
    auto formatUnit = [](Unit* u) {
        string name = u->getName();
        if (name.length() > 30) name = name.substr(0, 27) + "...";
        else name += string(30 - name.length(), ' ');
        ostringstream oss;

        int level = 0;

        if (Character* c = dynamic_cast<Character*>(u)) {
            level = c->getLevel();
        } else if (Mob* m = dynamic_cast<Mob*>(u)) {
            level = m->getLevel();
        } else if (Ally* a = dynamic_cast<Ally*>(u)) {
            level = a->getLevel();
        }

        oss << name << string(5, ' ') << "Lv" << setw(3) << setfill('0') << level;
        return oss.str();
    };

    auto queueUnit = [](Unit* u) {
        string name = u->getName();
        if (name.length() > 30) name = name.substr(0, 27) + "...";
        else name += string(30 - name.length(), ' ');
        ostringstream oss;

        int level = 0;

        if (Character* c = dynamic_cast<Character*>(u)) {
            level = c->getLevel();
        } else if (Mob* m = dynamic_cast<Mob*>(u)) {
            level = m->getLevel();
        } else if (Ally* a = dynamic_cast<Ally*>(u)) {
            level = a->getLevel();
        }

        oss << ' ' << name << ' ' << "Lv" << setw(3) << setfill('0') << level << ' ';
        return oss.str();
    };

    auto formatHPBar = [](Unit* u) {
        double hpRatio = static_cast<double>(u->getCurrentHealth()) / u->getMaxHealth();
        int filledLength = static_cast<int>(round(hpRatio * 38));
        string bar;
        for (int i = 0; i < filledLength; i++){
            bar += "█";
        }
        bar += string(38-filledLength, ' ');
        string hp = "[" + bar + "]";
        return hp;
    };

    // Save queue units
    queue<Unit*> copy = que;  
    vector<Unit*> queueLines;

    while (!copy.empty()) {
        Unit* u = copy.front();
        copy.pop();
        queueLines.push_back(u);
    }

    vector<string> leftLines;
    leftLines.push_back("|" + string(108, ' '));
    for (int i = 0; i < 5; ++i) {
        int idx = displayOrder[i];
        bool isAllyValid = idx >= 0 && idx < activeAlly.size() && activeAlly[idx];
        bool isEnemyValid = idx >= 0 && idx < activeEnemies.size() && activeEnemies[idx];
        bool isSelected = (selectingAlly && isEnemyValid && idx == selectedIndex)
                    || (!selectingAlly && isAllyValid && idx == selectedIndex);

        // Info Line
        ostringstream infoLine;
        infoLine << "| ";
        if (isAllyValid) {
            if (selectingAlly && idx == selectedIndex){
                infoLine << "\033[47m\033[30m"; 
            } else {
                infoLine << "\e[0;10m";
            }
            infoLine << formatUnit(activeAlly[idx]);
            infoLine << "\033[0m";
            infoLine << string(27, ' ');
        } else {
            infoLine << string(67, ' ');
        }

        if (isEnemyValid) {
            infoLine << "\e[0;10m" << formatUnit(activeEnemies[idx]) << "\033[0m";
        } else {
            infoLine << string(40, ' ');
        }

        leftLines.push_back(infoLine.str());

        // HP Line
        ostringstream hpLine;
        hpLine << "| ";
        if (isAllyValid) {
            if (selectingAlly && idx == selectedIndex){
                hpLine << "\033[47m\033[94m"; 
            } else {
                hpLine << "\e[0;32m";
            }
            hpLine << formatHPBar(activeAlly[idx]) << "\033[0m";
            hpLine << string(27, ' ');
        } else {
            hpLine << string(67, ' ');
        }

        if (isEnemyValid) {
            hpLine << "\e[0;31m" << formatHPBar(activeEnemies[idx]) << "\033[0m";
        } else {
            hpLine << string(40, ' ');
        }

        leftLines.push_back(hpLine.str());
        leftLines.push_back("|" + string(108, ' ')); // spacer
    }
    leftLines.push_back("|" + string(108, ' '));
    leftLines.push_back("|" + string(108, ' '));
    leftLines.push_back("|" + string(108, ' '));

    // Build rightLines for queue
    vector<string> rightLines;
    for (int i = 0; i < 10; ++i) {
        ostringstream oss;
        if (i < queueLines.size()) {
            oss << "|";
            if (dynamic_cast<Mob*>(queueLines[i]))
                oss << "\033[0;31m";
            else
                oss << "\033[0;36m";
            oss << queueUnit(queueLines[i]) << "\033[0m|";
        } else {
            oss << "|" << string(38, ' ') << "|";
        }
        rightLines.push_back(oss.str());
        if (i < 9)
            rightLines.push_back("+" + string(38, '-') + "+");
    }

    for (int i = 0; i < 19; ++i) {
        cout << leftLines[i] << ' ' << rightLines[i] << endl;
    }

    cout << '+' << string(109, '-') << '+' << string(38, '-') << '+' << endl;
}

int BattleUI::allyOptions() {
    vector<string> options = { "ATTACK", "SKILLS", "ALLY INFORMATION", "MONSTER INFORMATION", "EXIT" };
    int selected = 0;

    while (true) {
        UIHelper::clear();
        header(chamberNo);
        displayUnits();
        cout << '|' << string(148, ' ') << '|' << endl;
        cout << '|' << "\033[0;36m" << UIHelper::centerString("What will you do?" ,148) << "\033[0m" << '|' << endl;
        cout << '|' << string(148, ' ') << '|' << endl;

        for (int i = 0; i < options.size(); ++i) {
            // \033[7m \033[48;5;30m\033[38;5;15m
            cout << '\r' << '|' 
                 << (i == selected ? "\033[7m" : "") 
                 << UIHelper::centerString(options[i], 148) 
                 << "\033[0m"
                 << '|' << endl;
        }
        cout << '|' << string(148, ' ') << '|' << endl;
        cout << '+' << string(148, '-') << '+' << endl;

        char ch = UIHelper::getInput();
        if (ch == '\033') {
            char ch1 = UIHelper::getInput();
            char ch2 = UIHelper::getInput();
            if (ch2 == 'A') selected = (selected - 1 + options.size()) % options.size();
            else if (ch2 == 'B') selected = (selected + 1) % options.size();
        } else if (ch == '\n' || ch == '\r') {
            return selected;
        }
    }
}

int BattleUI::characterOptions() {
    vector<string> options = { "ATTACK", "SKILLS", "POTIONS", "GEAR", "ALLY INFORMATION", "MONSTER INFORMATION", "CHEATS", "EXIT" };
    int selected = 0;

    while (true) {
        UIHelper::clear();
        header(chamberNo);
        displayUnits();
        cout << '|' << string(148, ' ') << '|' << endl;
        cout << '|' << "\033[0;36m" << UIHelper::centerString("What will you do?" ,148) << "\033[0m" << '|' << endl;
        cout << '|' << string(148, ' ') << '|' << endl;

        for (int i = 0; i < options.size(); ++i) {
            // \033[7m \033[48;5;30m\033[38;5;15m
            cout << '\r' << '|' 
                 << (i == selected ? "\033[7m" : "") 
                 << UIHelper::centerString(options[i], 148) 
                 << "\033[0m"
                 << '|' << endl;
        }
        cout << '|' << string(148, ' ') << '|' << endl;
        cout << '+' << string(148, '-') << '+' << endl;

        char ch = UIHelper::getInput();
        if (ch == '\033') {
            char ch1 = UIHelper::getInput();
            char ch2 = UIHelper::getInput();
            if (ch2 == 'A') selected = (selected - 1 + options.size()) % options.size();
            else if (ch2 == 'B') selected = (selected + 1) % options.size();
        } else if (ch == '\n' || ch == '\r') {
            return selected;
        }
    }
}

void BattleUI::displayUnitInfomation(Unit* u){
    if (Character* c = dynamic_cast<Character*>(u)){
        UIHelper::clear();
        header(chamberNo);
        CharUI::displayCharacterInfo(*c);
        cout << '|' << string(148, ' ') << '|' << endl;
        cout << '|' << UIHelper::centerString("Press ENTER to continue.", 148) << '|' << endl;
        cout << '|' << string(148, ' ') << '|' << endl;
        cout << '+' << string(148, '-') << '+' << endl;
        char ch;
        do {
            ch = UIHelper::getInput();
        } while (ch != '\n');
    } else if (Mob* m = dynamic_cast<Mob*>(u)){
        UIHelper::clear();
        header(chamberNo);
        CharUI::displayMobInfo(*m);
        cout << '|' << string(148, ' ') << '|' << endl;
        cout << '|' << UIHelper::centerString("Press ENTER to continue.", 148) << '|' << endl;
        cout << '|' << string(148, ' ') << '|' << endl;
        cout << '+' << string(148, '-') << '+' << endl;
        char ch;
        do {
            ch = UIHelper::getInput();
        } while (ch != '\n');
    } else if (Ally* a = dynamic_cast<Ally*>(u)){
        UIHelper::clear();
        header(chamberNo);
        CharUI::displayAllyInfo(*a);
        cout << '|' << string(148, ' ') << '|' << endl;
        cout << '|' << UIHelper::centerString("Press ENTER to continue.", 148) << '|' << endl;
        cout << '|' << string(148, ' ') << '|' << endl;
        cout << '+' << string(148, '-') << '+' << endl;
        char ch;
        do {
            ch = UIHelper::getInput();
        } while (ch != '\n');
    } else {
        UIHelper::clear();  
        header(chamberNo);
        CharUI::displayUnitInfo(*u);
        cout << '|' << string(148, ' ') << '|' << endl;
        cout << '|' << UIHelper::centerString("Press ENTER to continue.", 148) << '|' << endl;
        cout << '|' << string(148, ' ') << '|' << endl;
        cout << '+' << string(148, '-') << '+' << endl;
        char ch;
        do {
            ch = UIHelper::getInput();
        } while (ch != '\n');
    }
}

int BattleUI::displaySkills(Unit* u){
    if (!u) return -1;

    vector<Skill*> skills = u->getSkills();
    if (skills.empty()){
        showSlowMessageBox({"Player unable to use skills! Player has no skills.", "Press ENTER to continue"});
        return -1;
    }
    vector<string> options;
    int width = 60;
    int i = 1;
    for (auto value : skills){
        string no = to_string(i);
        string skillName = value->getSkillName();
        string entry = no + string(7-no.size(), ' ')+ skillName + string(width-skillName.size(), ' ') + to_string(value->getManaCost());
        options.push_back(entry);
        i++;
    }

    int selected = 0;
    const int pageSize = 5;
    int offset = 0;             

    while (true) {
        UIHelper::clear();
        header(chamberNo);
        displayUnits();
        // cout << "\033[s"; 

        cout << '|' << string(148, ' ') << '|' << endl;
        cout << '|' << UIHelper::centerString("Current Mana: " + to_string(u->getCurrentMana()) + "/" + to_string(u->getMaxMana()), 148) << '|' << endl;
        cout << '|' << "\033[1;37m" << UIHelper::centerString("No" + string(5, ' ') + "Skills" + string(width-6, ' ') + "Mana Cost", 148) << "\033[0m" << '|' << endl;

        int end = min(offset + pageSize, (int)options.size());
        for (int i = offset; i < end; ++i) {
            bool isSelected = (i == selected);
            bool insufficient = (u->getCurrentMana() < skills[i]->getManaCost());
            cout << '\r' << '|' 
                << (isSelected ? "\033[7m" : "")            
                << string(36, ' ')  
                << "\033[0m";                

            const char* style;
            if (isSelected) {
                style = insufficient ? "\033[47;31m"    // selected & insufficient → red on white
                                    : "\033[7m";        // selected & sufficient   → black on white
            } else {
                style = insufficient ? "\033[31m"       // unselected & insufficient → red text
                                    : "\033[37m";       // unselected & sufficient   → white text
            }

            // Skill text, possibly in red-on-white
            cout << style
                 << options[i]
                 << "\033[0m";
                                    

            // Right padding up to fixed width, then close border
            cout << (isSelected ? "\033[7m" : "")       
                 << string(112 - options[i].size(), ' ')       
                 << "\033[0m"                                
                 << "|\n";
        }

        cout << '|' << string(148, ' ') << '|' << endl;
        cout << '|' << UIHelper::centerString("Press ESC to return", 148) << '|' << endl;
    
        for (int i = end; i < offset + pageSize; ++i) {
            cout << "|" << string(148,' ') << "|\n";
        }
        cout << '|' << string(148, ' ') << '|' << endl;
        cout << '+' << string(148, '-') << '+' << endl;
        // cout << "\033[u"; 

        // handle input
        char ch = UIHelper::getInput();
        if (ch == '\033') {
            char next = UIHelper::getInput();
            if (next == '[') {
                char dir = UIHelper::getInput();
                if (dir == 'B') {       // Down
                    if (selected == (int)options.size() - 1) {
                        selected = 0;
                        offset   = 0;
                    }
                    else {
                        selected++;
                        if (selected >= offset + pageSize) {
                            offset = selected - pageSize + 1;
                        }
                    }
                }
                else if (dir == 'A') {  // Up
                    if (selected == 0) {
                        selected = options.size() - 1;
                        offset = max(0, (int)options.size() - pageSize);
                    }
                    else {
                        selected--;
                        if (selected < offset) {
                            offset = selected;
                        }
                    }
                }
            } else {
                return -1;
            }
        }
        else if (ch == '\n' || ch == '\r') {
            if (u->getCurrentMana() < skills[selected]->getManaCost()){
                vector<string> str;
                str.push_back("Cannot use " + skills[selected]->getSkillName() + " — insufficient mana");
                str.push_back("Press ENTER to continue");
                showSlowMessageBox(str);
                continue;
            }
            return selected;
        }
    }
}

Potion* BattleUI::displayPotions(Character* c){
    if (!c) return nullptr;

    ConsumableInventory* ci = c->getConsumableInventory();
    if (!ci) {
        showSlowMessageBox({
            "Unable to use potions! The player has no inventory",
            "Press ENTER to continue"
        });
        return nullptr;
    }
    auto buff = GameState::flattenMatrix(ci->getBackpack());
    vector<string> options;
    vector<int> potionIndices;

    int numWidth = 7;
    int idWidth = 12;
    int nameWidth = 40;
    int i = 1;
    for (int idx = 0, displayNo = 1; idx < (int)buff.size(); ++idx) {
        auto& slot = buff[idx];
        auto* item = slot.getConsumableItem();
        if (!item) continue;

        if (Potion* p = dynamic_cast<Potion*>(item)) {
            string no        = to_string(displayNo++);
            string itemID    = p->getItemID();
            string itemName  = p->getItemName();
            string entry =
                no
                + string(numWidth - no.size(), ' ')
                + itemID
                + string(idWidth - itemID.size(), ' ')
                + itemName
                + string(nameWidth - itemName.size(), ' ')
                + to_string(slot.getItemAmount());

            options.push_back(entry);
            potionIndices.push_back(idx);
        }
    }

    if (options.empty()) {
        showSlowMessageBox({
            "No potions available!",
            "Press ENTER to continue"
        });
        return nullptr;
    }

    int selected = 0;
    const int pageSize = 5;
    int offset = 0;             

    while (true) {
        UIHelper::clear();
        header(chamberNo);
        displayUnits();

        // header lines
        cout << '|' << string(148, ' ') << "|\n";
        cout << '|' << UIHelper::centerString(
            "Current Health: " 
            + to_string(c->getCurrentHealth()) + "/" + to_string(c->getMaxHealth())
            + string(10, ' ')
            + "Current Mana: "
            + to_string(c->getCurrentMana()) + "/" + to_string(c->getMaxMana())
        , 148) << "|\n";
        cout << '|' << string(148, ' ') << "|\n";
        cout << '|' << "\033[1;37m"
            << UIHelper::centerString(
                "No" + string(numWidth-2, ' ')
                + "Potion ID" + string(idWidth-10, ' ')
                + "Potion Name" + string(nameWidth-12, ' ')
                + "Amount"
            , 148)
            << "\033[0m" << "|\n";

        // display page of options
        int end = min(offset + pageSize, (int)options.size());
        for (int i = offset; i < end; ++i) {
            bool isSelected = (i == selected);
            const char* style = isSelected ? "\033[7m" : "\033[37m";

            cout << '|' 
                << style
                << string(42, ' ') << options[i]
                << string(148 - 43 - options[i].size(), ' ')
                << "\033[0m"
                << "|\n";
        }

        // fill out empty rows
        for (int i = end; i < offset + pageSize; ++i) {
            cout << "|" << string(148, ' ') << "|\n";
        }

        // footer
        cout << '|' << string(148, ' ') << "|\n";
        cout << '|' << UIHelper::centerString("Press ESC to return", 148) << "|\n";
        cout << '+' << string(148, '-') << '+' << "\n";

        // handle input
        char ch = UIHelper::getInput();
        if (ch == '\033') {            // arrow keys or ESC
            char next = UIHelper::getInput();
            if (next == '[') {
                char dir = UIHelper::getInput();
                if (dir == 'B') {       // Down
                    selected = (selected + 1) % options.size();
                    if (selected >= offset + pageSize)
                        offset = selected - pageSize + 1;
                }
                else if (dir == 'A') {  // Up
                    selected = (selected + options.size() - 1) % options.size();
                    if (selected < offset)
                        offset = selected;
                }
            } else {
                // ESC pressed
                return nullptr;
            }
        }
        else if (ch == '\n' || ch == '\r') {
            int buffIdx = potionIndices[selected];
            auto* item = buff[buffIdx].getConsumableItem();
            if (!item) {
                continue;
            }

            bool conf = potionConfirmation(item->getItemName());
            if (!conf) {
                continue;
            }

            return static_cast<Potion*>(item);
        }
    }

    return 0;
}

void BattleUI::processLevelUp(Character* c, Mob* m){
    // CALCULATIONS
    int exp = 0;
    int gold = 0;
    vector<IItem*> drops;

    exp = m->calculateExpDrop() * (1 + chamberMultiplier + (isDoubleDungeon * 2));
    gold = m->calculateGoldDrop() * (1 + (isDoubleDungeon * 2));
    drops = m->calculateItemDrops();

    // CHARACTER GAINS
    vector<string> res = {"Enemy defeated!"};
    res.push_back(c->getName() + " gained " + to_string(exp) + " EXP and " + to_string(gold) + " GOLD!");
    c->addExp(exp);
    c->addGold(gold);
    for (auto value : drops){
        res.push_back("Enemy dropped " + value->getItemName() + "! Item storred into inventory.");
        if (EquipmentItem* ei = dynamic_cast<EquipmentItem*>(value)){
            c->getEquipmentInventory()->addItem(ei);
        } else if (ConsumableItem* ci = dynamic_cast<ConsumableItem*>(value)){
            c->getConsumableInventory()->addItem(ci, 1);
        }
    }
    res.push_back("Press ENTER to continue");
    showSlowMessageBox(res);

    while (c->getExp() > c->getLevel() * 100 && c->getLevel() < 100){
        c->levelUp();
        showSlowMessageBox({c->getName() + " level increased to " + to_string(c->getLevel()), "Press ENTER to continue"});
    }

    // GEAR LEVEL UP
    struct GearSlot { EquipmentItem* ptr; const char* label; };

    GearSlot gear[] = {
        { c->getEquipment().getHeadArmor(), "Head armor" },
        { c->getEquipment().getBodyArmor(), "Body armor" },
        { c->getEquipment().getLegArmor(),  "Leg armor"  },
        { c->getEquipment().getWeapon(),    "Weapon"     },
        { c->getEquipment().getPendant(),   "Pendant"    },
    };

    // Apply EXP and build your message lines in one pass:
    vector<string> gearRes;
    for (auto& slot : gear) {
        if (!slot.ptr) continue;
        int gained = static_cast<int>(std::round(exp * 0.5));
        slot.ptr->addExp(gained);
        gearRes.push_back(string(slot.label) + ": " + slot.ptr->getItemName() + " gained " + to_string(gained) + " EXP");
    }
    gearRes.push_back("Press ENTER to continue");
    showSlowMessageBox(gearRes);

    // Then do leveling in another pass:
    for (auto& slot : gear) {
        auto* item = slot.ptr;
        if (!item) continue;
        while (item->getExp() > item->getLevel() * 100 && item->getLevel() < 100) {
            item->levelUp();
            showSlowMessageBox({
                item->getItemName() + " level increased to " + 
                to_string(item->getLevel()),
                "Press ENTER to continue"
            });
        }
    }

}

bool BattleUI::potionConfirmation(string potionName){
    vector<string> options = { "YES", "NO"};
    int selected = 0;

    while (true) {
        UIHelper::clear();
        header(chamberNo);
        displayUnits();
        cout << '|' << string(148, ' ') << '|' << endl;
        cout << '|' << "\033[94m" << UIHelper::centerString("Use 1x " + potionName + "?" ,148) << "\033[0m" << '|' << endl;
        cout << '|' << string(148, ' ') << '|' << endl;

        for (int i = 0; i < options.size(); ++i) {
            cout << '\r' << '|' 
                 << (i == selected ? "\033[7m" : "") 
                 << UIHelper::centerString(options[i], 148) 
                 << "\033[0m"
                 << '|' << endl;
        }
        cout << '|' << string(148, ' ') << '|' << endl;
        cout << '+' << string(148, '-') << '+' << endl;

        char ch = UIHelper::getInput();
        if (ch == '\033') {
            char ch1 = UIHelper::getInput();
            char ch2 = UIHelper::getInput();
            if (ch2 == 'A') selected = (selected - 1 + options.size()) % options.size();
            else if (ch2 == 'B') selected = (selected + 1) % options.size();
        } else if (ch == '\n' || ch == '\r') {
            if (selected == 0) return 1;
            else if (selected == 1) return 0;
            else return 0;
        }
    }
}

bool BattleUI::selectSideTarget(){
    vector<string> options = { "ALLY", "ENEMIES"};
    int selected = 0;

    while (true) {
        UIHelper::clear();
        header(chamberNo);
        displayUnits();
        cout << '|' << string(148, ' ') << '|' << endl;
        cout << '|' << "\033[94m" << UIHelper::centerString("Which side do you want to target?" ,148) << "\033[0m" << '|' << endl;
        cout << '|' << string(148, ' ') << '|' << endl;

        for (int i = 0; i < options.size(); ++i) {
            cout << '\r' << '|' 
                 << (i == selected ? "\033[7m" : "") 
                 << UIHelper::centerString(options[i], 148) 
                 << "\033[0m"
                 << '|' << endl;
        }
        cout << '|' << string(148, ' ') << '|' << endl;
        cout << '+' << string(148, '-') << '+' << endl;

        char ch = UIHelper::getInput();
        if (ch == '\033') {
            char ch1 = UIHelper::getInput();
            char ch2 = UIHelper::getInput();
            if (ch2 == 'A') selected = (selected - 1 + options.size()) % options.size();
            else if (ch2 == 'B') selected = (selected + 1) % options.size();
        } else if (ch == '\n' || ch == '\r') {
            if (selected == 0) return false;
            else if (selected == 1) return true;
            else false;
        }
    }
}

int BattleUI::selectEnemyTarget() {
    vector<int> displayOrder = {3, 1, 0, 2, 4};
    int selected = 0;
    int validEnemies = activeEnemies.size();

    while (true) {
        UIHelper::clear();
        header(chamberNo);
        displayUnitsSelectEnemy(selected, true);

        cout << "|" << string(148, ' ') << "|\n";
        cout << "|" << UIHelper::centerString("Choose enemy target", 148) << "|" << endl;
        cout << "|" << string(148, ' ') << "|\n";
        cout << "+" << string(148, '-') << "+\n";

        char ch = UIHelper::getInput();
        if (ch == '\033') {
            char next = UIHelper::getInput();
            if (next == '[') {
                char dir = UIHelper::getInput();
                if (dir == 'A') selected = (selected - 1 + validEnemies) % validEnemies; // Up
                else if (dir == 'B') selected = (selected + 1) % validEnemies; // Down
            } else {
                return -1;
            }
        } else if (ch == '\n' || ch == '\r') {
            int actualIndex = displayOrder[selected];
            if (selected < activeEnemies.size() && activeEnemies[actualIndex]){
                // cout << selected << endl;
                return selected;
            }
        }
    }
}

int BattleUI::selectAllyTarget() {
    vector<int> displayOrder = {3, 1, 0, 2, 4};
    int selected = 0;
    int validAlly = activeAlly.size();

    while (true) {
        UIHelper::clear();
        header(chamberNo);
        displayUnitsSelectAlly(selected, true);

        cout << "|" << string(148, ' ') << "|\n";
        cout << "|" << UIHelper::centerString("Choose ally target", 148) << "|" << endl;
        cout << "|" << string(148, ' ') << "|\n";
        cout << "+" << string(148, '-') << "+\n";

        char ch = UIHelper::getInput();
        if (ch == '\033') {
            char next = UIHelper::getInput();
            if (next == '[') {
                char dir = UIHelper::getInput();
                if (dir == 'A') selected = (selected - 1 + validAlly) % validAlly; // Up
                else if (dir == 'B') selected = (selected + 1) % validAlly; // Down
            } else {
                return -1;
            }
        } else if (ch == '\n' || ch == '\r') {
            int actualIndex = displayOrder[selected];
            if (selected < activeEnemies.size() && activeEnemies[actualIndex]){
                // cout << selected << endl;
                return selected;
            }
        }
    }
}

bool BattleUI::exitConfirmation(){
    vector<string> options = { "YES", "NO"};
    int selected = 0;

    while (true) {
        UIHelper::clear();
        header(chamberNo);
        displayUnits();
        cout << '|' << string(148, ' ') << '|' << endl;
        cout << '|' << "\033[31m" << UIHelper::centerString("Are you sure you want to exit? All rewards gained through this dungeon will be lost!" ,148) << "\033[0m" << '|' << endl;
        cout << '|' << string(148, ' ') << '|' << endl;

        for (int i = 0; i < options.size(); ++i) {
            cout << '\r' << '|' 
                 << (i == selected ? "\033[7m" : "") 
                 << UIHelper::centerString(options[i], 148) 
                 << "\033[0m"
                 << '|' << endl;
        }
        cout << '|' << string(148, ' ') << '|' << endl;
        cout << '+' << string(148, '-') << '+' << endl;

        char ch = UIHelper::getInput();
        if (ch == '\033') {
            char ch1 = UIHelper::getInput();
            char ch2 = UIHelper::getInput();
            if (ch2 == 'A') selected = (selected - 1 + options.size()) % options.size();
            else if (ch2 == 'B') selected = (selected + 1) % options.size();
        } else if (ch == '\n' || ch == '\r') {
            if (selected == 0) return 1;
            else if (selected == 1) return 0;
            else return 0;
        }
    }
}

void BattleUI::showSlowMessageBox(const vector<string>& messages){
    UIHelper::clear();
    header(chamberNo);
    displayUnits();
    cout << "|" << string(148, ' ') << "|\n";
    for (int i = 0; i < messages.size(); i++){
        cout << "|" << string(148, ' ') << "|\n"; 
    }
    cout << "|" << string(148, ' ') << "|\n";
    cout << "+" << string(148, '-') << "+\n";

    const int boxWidth = 148;
    int N = (int)messages.size();
    cout << "\033[" << N + 2 << "A";
    for (int i = 0; i < N; ++i) {
        cout << "\033[2G";
        // cout << "Number " << i << endl;
        UIHelper::slowCenterPrint(messages[i], 148);
        if (i < N-1){
            cout << "\033[1B";
        }
    }

    char ch;
    do {
        ch = UIHelper::getInput();
    } while (ch != '\n');
}

void BattleUI::header(int i){
    // Print upper border
    cout << '+' << string(148, '-') << '+' << endl;

    // Title
    string s1 = " ██████ ██   ██  █████  ███    ███ ██████  ███████ ██████     ";
    string s2 = "██      ██   ██ ██   ██ ████  ████ ██   ██ ██      ██   ██    ";
    string s3 = "██      ███████ ███████ ██ ████ ██ ██████  █████   ██████     ";
    string s4 = "██      ██   ██ ██   ██ ██  ██  ██ ██   ██ ██      ██   ██    ";
    string s5 = " ██████ ██   ██ ██   ██ ██      ██ ██████  ███████ ██   ██    ";

    string n1[] = {" ██████  ", " ██ ", "██████  ", "██████  ", "██   ██ ", "███████ ", " ██████  ", "███████ ", " █████  ", "█████  "};
    string n2[] = {"██  ████ ", "███ ", "     ██ ", "     ██ ", "██   ██ ", "██      ", "██       ", "     ██ ", "██   ██ ", "██   ██ "};
    string n3[] = {"██ ██ ██ ", " ██ ", " █████  ", " █████  ", "███████ ", "███████ ", "███████  ", "    ██  ", " █████  ", " ██████ "};
    string n4[] = {"████  ██ ", " ██ ", "██      ", "     ██ ", "     ██ ", "     ██ ", "██    ██ ", "   ██   ", "██   ██ ", "     ██ "};
    string n5[] = {" ██████  ", " ██ ", "███████ ", "██████  ", "     ██ ", "███████ ", " ██████  ", "   ██   ", " █████  ", " █████  "};

    stringstream ss;
    ss << setw(3) << setfill('0') << i;
    string digits = ss.str();

    for (char ch : digits) {
        int d = ch - '0';
        s1 += n1[d];
        s2 += n2[d];
        s3 += n3[d];
        s4 += n4[d];
        s5 += n5[d];
    }

    s1 = UIHelper::centerString(s1, 148);
    s2 = UIHelper::centerString(s2, 148);
    s3 = UIHelper::centerString(s3, 148);
    s4 = UIHelper::centerString(s4, 148);
    s5 = UIHelper::centerString(s5, 148);

    cout << '|' << "\033[38;5;27m" << s1 << "\033[0m" << '|' << endl;
    cout << '|' << "\033[38;5;27m" << s2 << "\033[0m" << '|' << endl;
    cout << '|' << "\033[38;5;27m" << s3 << "\033[0m" << '|' << endl;
    cout << '|' << "\033[38;5;27m" << s4 << "\033[0m" << '|' << endl;
    cout << '|' << "\033[38;5;27m" << s5 << "\033[0m" << '|' << endl;
    cout << '+' << string(109, '-') << '+' << string(38, '-') << '+' << endl;
}  
