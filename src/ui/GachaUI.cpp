#include "../../include/GameState.hpp"
#include "../../include/UIHelper.hpp"
#include "../../include/Shop.hpp"
#include "../../include/GachaUI.hpp"

GachaUI::GachaUI(){price = 150;}

void GachaUI::main(Character* character){ 
    UIHelper::clear();
    string input; 
    printHeader(character);
    // cin.ignore(1, '\n');
    while(true){
        try{            
            cout << "| > ";
            getline(cin, input);
            UIHelper::clear();
            printHeader(character);
            
            istringstream iss(input);
            string command;
            iss >> command;
            command = UIHelper::toLowerCase(command);
            
            if(command == "pull"){
                cout << "| ";
                gacha(character);
            } else if(command == "help"){
                help();
            } else if(command == "exit"){
                break;
            } else{
                throw "Invalid";
            }
            cout << "+" << string(148, '-') << "+" << endl;
        } catch(const char* e){
            cout << e << endl;
            cout << "+" << string(148, '-') << "+" << endl;
            // Character* character = GameState::getPlayer();
            character->setGold(character->getGold()+price);
        } catch(...){
            cout << "Invalid command" << endl;
            cout << "+" << string(148, '-') << "+" << endl;
            continue;
        }
    }
}

void GachaUI::gacha(Character* character){
    // Character* character = GameState::getPlayer();
    Shop shop = GameState::getShop();
    map<string, EquipmentItem*> ei = GameState::getEquipmentItems();
    map<string, ConsumableItem*> ci = GameState::getConsumableItems();
    
    if(character->getGold() < price){
        cout << "Gold Anda tidak cukup." << endl;
    } else{
        character->setGold(character->getGold()-price);
        shop.gacha(ci, ei, *character);
    }
}

void GachaUI::help(){
    cout << "| [LIST OF COMMANDS]" << endl;
    cout << "| pull - get a random item. May luck be on your side ;)" << endl;
    cout << "| exit - return to main menu" << endl;
}

void GachaUI::printHeader(Character* character){
    // Character* character = GameState::getPlayer();
    cout << "+" << string(148, '-') << "+" << endl;
    
    string s1 = UIHelper::centerString(" ██████  ██     ██  ██████  █████  ██████       ██████   █████   ██████ ██   ██  █████  ██ ", 148);
    string s2 = UIHelper::centerString("██    ██ ██     ██ ██      ██   ██      ██     ██       ██   ██ ██      ██   ██ ██   ██ ██ ", 148);
    string s3 = UIHelper::centerString("██    ██ ██  █  ██ ██      ███████   ▄███      ██   ███ ███████ ██      ███████ ███████ ██ ", 148);
    string s4 = UIHelper::centerString("██    ██ ██ ███ ██ ██      ██   ██   ▀▀        ██    ██ ██   ██ ██      ██   ██ ██   ██    ", 148);
    string s5 = UIHelper::centerString(" ██████   ███ ███   ██████ ██   ██   ██         ██████  ██   ██  ██████ ██   ██ ██   ██ ██ ", 148);                                                                                                                         
    string s6 = UIHelper::centerString("Welcome to OWCA Gacha. Type HELP to get list of commands", 148);
    string s7 = UIHelper::centerString("( Developer's note: Please gacha responsibly :) )", 148);
    cout << '|' << "\033[32m" << s1 << "\033[0m" << '|' << endl;
    cout << '|' << "\033[32m" << s2 << "\033[0m" << '|' << endl;
    cout << '|' << "\033[32m" << s3 << "\033[0m" << '|' << endl;
    cout << '|' << "\033[32m" << s4 << "\033[0m" << '|' << endl;
    cout << '|' << "\033[32m" << s5 << "\033[0m" << '|' << endl;
    cout << "|" << string(148, ' ') << "|" << endl;
    cout << '|' << s6 << '|' << endl;
    cout << '|' << s7 << '|' << endl;
    cout << "+" << string(148, '-') << "+" << endl;
    cout << "| Gold Anda saat ini: " << character->getGold() << endl;
    cout << "+" << string(148, '-') << "+" << endl;
}