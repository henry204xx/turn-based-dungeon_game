#include "../../include/GameState.hpp"
#include "../../include/ShopUI.hpp"
#include "../../include/UIHelper.hpp"
#include "../../include/Shop.hpp"

void ShopUI::main(Character* character){ 
    UIHelper::clear();
    string input; 
    printHeader();
    // cin.ignore(1, '\n');
    while(true){
        try{            
            cout << "| > ";
            getline(cin, input);
            UIHelper::clear();
            printHeader();
            
            istringstream iss(input);
            string command, arg1, arg2;
            iss >> command >> arg1 >> arg2;
            command = UIHelper::toLowerCase(command);
            arg1 = UIHelper::toLowerCase(arg1);
            if(command == "display"){
                display(character, arg1);
            } else if(command == "buy"){
                arg1 = UIHelper::toUpperCase(arg1);
                int amount = stoi(arg2);
                buy(character, arg1, amount);
                cout << "| Pembelian sukses! Terima kasih telah bertransaksi di OWCA Shop :D" << endl;
            } else if(command == "sell"){
                arg1 = UIHelper::toUpperCase(arg1);
                int amount = stoi(arg2);
                sell(character, arg1, amount);
                cout << "| Penjualan sukses! Terima kasih telah bertransaksi di OWCA Shop :D" << endl;
            } else if(command == "help"){
                help();
            } else if(command == "exit"){
                break;
            } else{
                throw "Invalid command";
            }
            cout << "+" << string(148, '-') << "+" << endl;
        } catch(const char* e){
            cout << e << endl;
            cout << "+" << string(148, '-') << "+" << endl;
        } catch(...){
            cout << "Invalid command" << endl;
            cout << "+" << string(148, '-') << "+" << endl;
            continue;
        }
    }
}

void ShopUI::help(){
    cout << "| [LIST OF COMMANDS]" << endl;
    cout << "| display <category> - display available items to buy based on its category" << endl;
    cout << "| Available Category : HEAD, BODY, LEG, WEAPON, PENDANT, CONSUMABLE" << endl;
    cout << "| buy <id> <amount> - buy an item for a certain amount based on its id" << endl;
    cout << "| sell <id> <amount> - sell an item for a certain amount based on its id" << endl;
    cout << "| exit - return to main menu" << endl;
}

void ShopUI::buy(Character* character, string id, int amount){
    // Character* character = GameState::getPlayer();
    Shop& shop = GameState::getShop();
    shop.buy(*character, id, amount);
}

void ShopUI::sell(Character* character, string id, int amount){
    // Character* character = GameState::getPlayer();
    Shop& shop = GameState::getShop();
    shop.sell(*character, id, amount);
}

void ShopUI::display(Character* character, string cat){
    Shop& shop = GameState::getShop();
    // Character* character = GameState::getPlayer();
    int a;
    vector<ShopItem> currentCat;
    
    if(cat=="head"){
        currentCat = shop.getHeadShop();
    } else if(cat=="body"){
        currentCat = shop.getBodyShop();
    } else if(cat=="leg"){
        currentCat = shop.getLegShop();
    } else if(cat=="weapon"){
        currentCat = shop.getWeaponShop();
    } else if(cat=="pendant"){
        currentCat = shop.getPendantShop();
    } else if(cat=="consumable"){
        currentCat = shop.getConsumableShop();
    } else{
        throw "Kategori tidak valid";
    }

    for(int i=0;i<currentCat.size();i++){
        currentCat[i].display();
    }
    if(currentCat.size()==0){
        cout << "| Stok sudah habis..." << endl;
    }
    cout << "Gold Anda saat ini: " << character->getGold() << endl;
}

void ShopUI::printHeader(){
    cout << "+" << string(148, '-') << "+" << endl;
    string s1 = UIHelper::centerString(" ██████  ██     ██  ██████  █████      ███████ ██   ██  ██████  ██████  ", 148);
    string s2 = UIHelper::centerString("██    ██ ██     ██ ██      ██   ██     ██      ██   ██ ██    ██ ██   ██ ", 148);
    string s3 = UIHelper::centerString("██    ██ ██  █  ██ ██      ███████     ███████ ███████ ██    ██ ██████  ", 148);
    string s4 = UIHelper::centerString("██    ██ ██ ███ ██ ██      ██   ██          ██ ██   ██ ██    ██ ██      ", 148);
    string s5 = UIHelper::centerString(" ██████   ███ ███   ██████ ██   ██     ███████ ██   ██  ██████  ██      ", 148);
    string s6 = UIHelper::centerString("Welcome to OWCA Shop. Type HELP to get list of commands", 148);
    cout << '|' << "\033[31m" << s1 << "\033[0m" << '|' << endl;
    cout << '|' << "\033[31m" << s2 << "\033[0m" << '|' << endl;
    cout << '|' << "\033[31m" << s3 << "\033[0m" << '|' << endl;
    cout << '|' << "\033[31m" << s4 << "\033[0m" << '|' << endl;
    cout << '|' << "\033[31m" << s5 << "\033[0m" << '|' << endl;
    cout << "|" << string(148, ' ') << "|" << endl;
    cout << '|' << s6 << '|' << endl;
    cout << "+" << string(148, '-') << "+" << endl;
}