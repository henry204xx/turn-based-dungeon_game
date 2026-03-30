#include "../../include/GameState.hpp"
#include "../../include/MobUI.hpp"
#include "../../include/UIHelper.hpp"

MobUI::MobUI():entryPerPage(2), currentPage(1){}
MobUI::MobUI(int page):entryPerPage(page), currentPage(1){}

void MobUI::main(){ 
    UIHelper::clear();
    string input; 
    string arg;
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
            if(command == "start"){
                start();
            } else if(command == "next"){
                next();
            } else if(command == "prev"){
                prev();
            } else if(command == "goto"){
                int pageNumber = stoi(arg);
                goToPage(pageNumber);
            } else if(command == "details"){
                details(arg);
            } else if(command == "help"){
                help();
            } else if(command == "exit"){
                break;
            } else{
                throw "Invalid";
            }
            cout << "+" << string(148, '-') << "+" << endl;
        } catch(...){
            cout << "Invalid command" << endl;
            cout << "+" << string(148, '-') << "+" << endl;
            continue;
        }
    }
}

void MobUI::displayMobs(){
    map<string, Mob*> mobs = GameState::getMobs();
    int startIdx = (currentPage-1)*entryPerPage;
    auto it = mobs.begin();
    advance(it, startIdx);
    
    int i = 0;
    for (;it!=mobs.end() && i < entryPerPage; it++) {
        details(it->first);
        cout << "+" << string(148, '-') << "+" << endl;
        i++;
    }

    int pageCount = (mobs.size()+entryPerPage-1)/entryPerPage;

    cout << "| [Page " << currentPage << "/" << pageCount <<"]" << endl;
}

void MobUI::start(){
    currentPage = 1;
    displayMobs();
}

void MobUI::next(){
    map<string, Mob*> mobs = GameState::getMobs();
    int pageCount = (mobs.size()+entryPerPage-1)/entryPerPage;
    if(currentPage + 1 > pageCount){
        displayMobs();
    } else{
        currentPage++;
        displayMobs();
    }
    
}

void MobUI::prev(){
    map<string, Mob*> mobs = GameState::getMobs();
    int pageCount = (mobs.size()+entryPerPage-1)/entryPerPage;
    if(currentPage - 1 < 1){
        displayMobs();
    } else{
        currentPage--;
        displayMobs();
    }
    
}

void MobUI::goToPage(int pageNumber){
    map<string, Mob*> mobs = GameState::getMobs();
    int pageCount = (mobs.size()+entryPerPage-1)/entryPerPage;
    if(pageNumber > pageCount ){
        pageNumber = pageCount;
        displayMobs();
    } else if(pageNumber < 1){
        start();
    } else{
        currentPage = pageNumber;
        displayMobs();
    }
    
}

void MobUI::details(string id){
    map<string, Mob*> mobs = GameState::getMobs();
    map<int, Skill*>& allSkills = GameState::getSkills();
    id = UIHelper::toUpperCase(id);
    if (mobs.find(id) == mobs.end()) throw "Invalid";

    Mob* currentMob = mobs[id];
    cout << "Mob ID  : " << id << endl;
    cout << "Name    : " << currentMob->getName() << endl;
    cout << "Is Boss : " << (currentMob->isBossMob() ? "Yes" : "No") << "\n";
    cout << "Max Health / Health Regen : " << currentMob->getMaxHealth() << " / " << currentMob->getManaRegen() << endl;
    cout << "Max Mana / Mana regen     : " << currentMob->getMaxMana() << " / " << currentMob->getManaRegen() << endl;
    cout << "Attack Damage: " << currentMob->getAttackDamage() << endl;
    cout << "Stats" << endl;
    cout << "  STR : " << currentMob->getStrength() << endl;
    cout << "  INT : " << currentMob->getIntelligence() << endl;
    cout << "  AGI : " << currentMob->getAgility() << endl;
    cout << "  DEF : " << currentMob->getDefense() << endl;
    cout << "  SPD : " << currentMob->getSpeed() << endl;
    
    cout << "Skills" << endl;
    map<Skill*, double> skills = currentMob->getSkills();
    int i = 1;
    for(auto it=skills.begin();it!=skills.end();it++){
        cout << "  " << i << ". " << it->first->getSkillName() << " (" << it->second * 100 << "%)" << endl;
        cout << "  " << "   " << it->first->getDescription() << endl;
        i++;
    }

    cout << "Loot" << endl;
    vector<MobLoot> currentMobLoot = currentMob->getLootTable();
    for(int i=0;i<currentMobLoot.size();i++){
        cout << "  " <<(i+1) << ". " << currentMobLoot[i].getItem()->getItemName() << " (" << currentMobLoot[i].getProbability() * 100 << "%)" << endl;
    }
}
void MobUI::help(){
    cout << "| [LIST OF COMMANDS]" << endl;
    cout << "| start - display first page of mob encyclopedia" << endl;
    cout << "| next - display next page of mob encyclopedia" << endl;
    cout << "| prev - display previous page of mob encyclopedia" << endl;
    cout << "| goto <pagenumber> - display specific page" << endl;
    cout << "| details <id> - show details of a mob" << endl;
    cout << "| exit - return to main menu" << endl;
}

void MobUI::printHeader(){
    cout << "+" << string(148, '-') << "+" << endl;
    string s1 = UIHelper::centerString("███    ███  ██████  ██████      ███████ ███    ██  ██████ ██    ██  ██████ ██       ██████  ██████  ███████ ██████  ██  █████  ", 148);
    string s2 = UIHelper::centerString("████  ████ ██    ██ ██   ██     ██      ████   ██ ██       ██  ██  ██      ██      ██    ██ ██   ██ ██      ██   ██ ██ ██   ██ ", 148);
    string s3 = UIHelper::centerString("██ ████ ██ ██    ██ ██████      █████   ██ ██  ██ ██        ████   ██      ██      ██    ██ ██████  █████   ██   ██ ██ ███████ ", 148);
    string s4 = UIHelper::centerString("██  ██  ██ ██    ██ ██   ██     ██      ██  ██ ██ ██         ██    ██      ██      ██    ██ ██      ██      ██   ██ ██ ██   ██ ", 148);
    string s5 = UIHelper::centerString("██      ██  ██████  ██████      ███████ ██   ████  ██████    ██     ██████ ███████  ██████  ██      ███████ ██████  ██ ██   ██ ", 148);
    string s6 = UIHelper::centerString("Welcome to Mob Encyclopedia. Type HELP to get list of commands", 148);
    cout << '|' << "\033[31m" << s1 << "\033[0m" << '|' << endl;
    cout << '|' << "\033[31m" << s2 << "\033[0m" << '|' << endl;
    cout << '|' << "\033[31m" << s3 << "\033[0m" << '|' << endl;
    cout << '|' << "\033[31m" << s4 << "\033[0m" << '|' << endl;
    cout << '|' << "\033[31m" << s5 << "\033[0m" << '|' << endl;
    cout << "|" << string(148, ' ') << "|" << endl;
    cout << '|' << s6 << '|' << endl;
    cout << "+" << string(148, '-') << "+" << endl;
}