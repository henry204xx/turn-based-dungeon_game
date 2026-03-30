#include "../../include/Skill.hpp"
#include "../../include/GameState.hpp"
#include "../../include/SkillUI.hpp"
#include "../../include/UIHelper.hpp"

void SkillUI::main(Character* character){ 
    UIHelper::clear();
    string input; 
    string arg;
    // Character* character = GameState::getPlayer();
    printHeader();
    cin.ignore(1, '\n');
    while(true){
        try{            
            cout << "| > ";
            getline(cin, input);
            UIHelper::clear();
            printHeader();
            
            istringstream iss(input);
            string command, arg;
            iss >> command >> arg;
            command = UIHelper::toLowerCase(command);
            arg = UIHelper::toLowerCase(arg);
            if(command == "display"){
                if(arg == "all"){
                    displaySkillTree(); 
                } else{
                    map<int, Skill*>& allSkills = GameState::getSkills();
                    int id = stoi(arg);
                    if(id<=0 || id >= allSkills.size()) throw "ID Skill Tidak Valid"; // TODO: PROPER EXCEPTION HANDLING
                    visualizeSkillTree(allSkills[id], -999, "", true);
                }
            } else if(command == "details"){
                if(arg == "learnt"){
                    displayLearntSkill(character);
                } else if(arg == "adv"){
                    skillAdvancementsInfo(character);
                }else{
                    int id = stoi(arg);
                    displaySkillInfo(id);
                }
            } else if(command == "advance"){
                int id = stoi(arg);
                advanceSkill(character, id);
            } else if(command == "help"){
                help();
            } else if(command == "exit"){
                break;
            } else{
                throw "Invalid";
            }
            cout << "+" << string(148, '-') << "+" << endl;
        } catch(...){
            cout << "| Invalid input. Type HELP for to get list of commands." << endl;
            cout << "+" << string(148, '-') << "+" << endl;
            continue;
        }
    }
}

void SkillUI::help(){
    cout << "| [LIST OF COMMANDS]" << endl;
    cout << "| display all - display all skill tree  " << endl;
    cout << "| display <id> - display skill tree from a specific skill ID" << endl;
    cout << "| details learnt - display all skills learnt by the user" << endl;
    cout << "| details <id> - show details of a skill " << endl;
    cout << "| details adv - show advancements info " << endl;
    cout << "| advance <id> - advance to a skill based on its id" << endl;
    cout << "| exit - return to main menu" << endl;
}

void SkillUI::displayLearntSkill(Character* character){
    cout << "[" << character->getName() << "'s Learnt Skills]" << endl;
    const vector<Skill*>& skills = character->getSkills();
    for(int i=0;i<skills.size();i++){
        cout << i+1 << "." << endl;
        skills[i]->displayInfo();
    }
}

void SkillUI::displaySkillInfo(int id){
    map<int, Skill*>& allSkills = GameState::getSkills();
    if(id<=0 || id >= allSkills.size()) throw "ID Skill Tidak Valid"; // TODO: PROPER EXCEPTION HANDLING
    Skill* skill = allSkills[id];

    cout << "[Skill Details]" << endl;
    skill->displayInfo();
}

vector<Skill*> SkillUI::findBaseSkill(){
    vector<Skill*> res;
    map<int, Skill*>& allSkills = GameState::getSkills();

    for(auto it=allSkills.begin(); it!=allSkills.end();it++){
        if(it->second->getSkillPrereq().empty()){
            res.push_back(it->second);
        }
    }
    return res;
}

void SkillUI::visualizeSkillTree(Skill* skill, int parentID, string prefix, bool isLast){
    map<int, Skill*>& allSkills = GameState::getSkills();

    cout << prefix;
    if(prefix.empty() == false){
        if(isLast){cout << " └── ";}
        else{cout << " ├── ";}
    }
    cout << "[" << skill->getSkillID() << "] " <<skill->getSkillName();

    vector<int> prereq = skill->getSkillPrereq();
    if(prereq.size()>1){
        for(int i=0;i<prereq.size();i++){
            cout << " ("<<prereq[i]<<")";
        }
        if(prereq[0] != parentID && parentID !=-999){
            cout << endl;
            return;
        }
    }
    cout << endl;

    vector<int> adv = skill->getSkillAdv();
    for(int i=0;i<adv.size();i++){
        bool newIsLast;
        if(i==adv.size()-1){newIsLast=true;}
        else{newIsLast=false;}

        string newPrefix = prefix;
        
        newPrefix += " │   ";
        
        visualizeSkillTree(allSkills[adv[i]], skill->getSkillID(), newPrefix, newIsLast);
    }
}

void SkillUI::displaySkillTree(){
    vector<Skill*> baseSkills = findBaseSkill();
    bool isLast;
    cout << "[SKILL LIST]" << endl;
    for(int i=0;i<baseSkills.size();i++){
        if(i==baseSkills.size()-1){isLast=true;}
        else{isLast=false;}
        visualizeSkillTree(baseSkills[i], 0, "", isLast);
    }
}

void SkillUI::skillAdvancementsInfo(Character* character){
    map<int, Skill*>& allSkills = GameState::getSkills();
    // Character* character = GameState::getPlayer();

    string available =""; 
    string notEnoughMastery =""; 
    string missingPrereq ="";
    
    vector<Skill* > charSkills = character->getSkills();
    // cek semua skill milik karakter
    for(int i=0;i<charSkills.size();i++){
        vector<int> adv = charSkills[i]->getSkillAdv();
        // cek semua advancements masing-masing skill
        for(int j=0;j<adv.size();j++){
            bool exists = false;
            // cek, udah punya skillnya atau belum
            for(int k=0;k<charSkills.size() && !exists;k++){
                if(charSkills[k]->getSkillID() == adv[j]){
                    exists = true;                    
                }
            }
            if(exists){
                continue;
                cout << "[" << charSkills[i]->getSkillID() << "] " << charSkills[i]->getSkillName() 
                <<" --> [" << allSkills[adv[j]]->getSkillID() << "] " << allSkills[adv[j]]->getSkillName() 
                << " (Mastery cost: "<< character->getMastery() <<")" << endl;
            } else{
                Skill* currSkill = allSkills[adv[j]];
                vector<int> prereq = currSkill->getSkillPrereq();
                // cek apakah udah punya setiap prereq
                bool complete = true;
                for(int l=0;l<prereq.size();l++){
                    bool found = false;
                    for(int m=0;m<charSkills.size() && !found;m++){
                        if(charSkills[m]->getSkillID() == prereq[l]){
                            found = true;
                        }
                    }
                    if(!found){
                        complete = false;
                        missingPrereq += "[" + to_string(prereq[l]) + "] ";
                    }
                }
                if(!complete){
                    missingPrereq += "-> [" + to_string(currSkill->getSkillID()) + "] " 
                    + currSkill->getSkillName() + "\n";
                } else{
                    // cek kecukupan mastery
                    if(currSkill->getMasteryCost() > character->getMastery()){
                        notEnoughMastery += "[" + to_string(charSkills[i]->getSkillID()) + "] " + charSkills[i]->getSkillName() 
                        + " --> [" + to_string(currSkill->getSkillID()) + "] " + currSkill->getSkillName() 
                        + " (Mastery Cost: " + to_string(currSkill->getMasteryCost()) + ")\n";
                    } else{
                        available += "[" + to_string(charSkills[i]->getSkillID()) + "] " + charSkills[i]->getSkillName() 
                        + " --> [" + to_string(currSkill->getSkillID()) + "] " + currSkill->getSkillName() 
                        + " (Mastery Cost: " + to_string(currSkill->getMasteryCost()) + ")\n";
                    }
                }
            }
        }
    }

    cout << "[AVAILABLE SKILL ADVANCEMENTS]" << endl;
    cout << "Current mastery: " << character->getMastery() << endl;
    cout << "Ready for Advancements: " << endl;
    if(available==""){
        cout << " -" << endl;
    } else{
        cout << available;
    }
    
    cout << "Not Enough Mastery: " << endl;
    if(notEnoughMastery==""){
        cout << " -" << endl;
    } else{
        cout << notEnoughMastery;
    }

    cout << "Missing Prerequisite(s): " << endl;
    if(missingPrereq==""){
        cout << " -" << endl;
    } else{
        cout << missingPrereq;
    }
}

void SkillUI::advanceSkill(Character* character, int id){
    map<int, Skill*>& allSkills = GameState::getSkills();
    // Character* character = GameState::getPlayer();

    skillAdvancementsInfo(character);
    cout << "+" << string(148, '-') << "+" << endl;

    vector<Skill* > charSkills = character->getSkills();
    vector<int> prereq = allSkills[id]->getSkillPrereq();

    bool complete = true;
    for(int l=0;l<prereq.size() && complete;l++){
        bool found = false;
        for(int m=0;m<charSkills.size() && !found;m++){
            if(charSkills[m]->getSkillID() == prereq[l]){
                found = true;
            }
        }
        if(!found){
            complete = false;
        }
    }
    if(prereq.size()==0){
        cout << "Invalid Input" << endl;
        return;
    }
    if(!complete){
        cout << "Can't advance skill due to missing prerequisites." << endl;
        return;
    }
    if(allSkills[id]->getMasteryCost() > character->getMastery()){
        cout << "Not enough mastery point to advance to skill " << to_string(id) << endl;
        return;
    }
    cout << "| Advance skill to " << allSkills[id]->getSkillName() << "? (Y/N)" << endl;
    cout << "| > ";
    string input; 
    getline(cin, input);
    istringstream iss(input);
    string command;
    iss >> command;
    command = UIHelper::toLowerCase(command);
    if(command == "y"){
        character->unlockSkill(*allSkills[id], allSkills[id]->getMasteryCost());
        deleteOutdatedPrereq(character, allSkills[id]);
        cout << "| Skill Advancement Success!" << endl;
    } else{
        cout << "| Returning to Skill Page." << endl;
    }
}

void SkillUI::deleteOutdatedPrereq(Character* character, Skill* skill){
    map<int, Skill*>& allSkills = GameState::getSkills();
    // Character* character = GameState::getPlayer();
    
    vector<int> prereq = skill->getSkillPrereq();
    for(int i=0;i<prereq.size();i++){
        Skill* currentSkill = allSkills[prereq[i]];
        // cek advancement setiap prereq
        int count = 0;
        vector<int> adv = currentSkill->getSkillAdv();
        vector<Skill *> availableSkills = character->getSkills();
        for(int j=0;j<adv.size();j++){
            for(int k=0;k<availableSkills.size();k++){
                if(availableSkills[k]->getSkillID() == adv[j]){
                    count++;
                }
            }
        }
        if(count==adv.size() && count > 0){
            character->removeSkill(currentSkill->getSkillName());
            cout << "| " << currentSkill->getSkillName() << " is deleted from skill list." << endl;
        }
    } 
}


void SkillUI::printHeader(){
    cout << "+" << string(148, '-') << "+" << endl;
    string s1 = UIHelper::centerString("███████ ██   ██ ██ ██      ██      ███████     ██████   █████   ██████  ███████ ", 148);
    string s2 = UIHelper::centerString("██      ██  ██  ██ ██      ██      ██          ██   ██ ██   ██ ██       ██      ", 148);
    string s3 = UIHelper::centerString("███████ █████   ██ ██      ██      ███████     ██████  ███████ ██   ███ █████   ", 148);
    string s4 = UIHelper::centerString("     ██ ██  ██  ██ ██      ██           ██     ██      ██   ██ ██    ██ ██      ", 148);
    string s5 = UIHelper::centerString("███████ ██   ██ ██ ███████ ███████ ███████     ██      ██   ██  ██████  ███████ ", 148);
    string s6 = UIHelper::centerString("Welcome to Skills Page. Type HELP to get list of commands", 148);
    cout << '|' << "\033[33m" << s1 << "\033[0m" << '|' << endl;
    cout << '|' << "\033[33m" << s2 << "\033[0m" << '|' << endl;
    cout << '|' << "\033[33m" << s3 << "\033[0m" << '|' << endl;
    cout << '|' << "\033[33m" << s4 << "\033[0m" << '|' << endl;
    cout << '|' << "\033[33m" << s5 << "\033[0m" << '|' << endl;
    cout << "|" << string(148, ' ') << "|" << endl;
    cout << '|' << s6 << '|' << endl;
    cout << "+" << string(148, '-') << "+" << endl;
}