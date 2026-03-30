#include "../../include/IntroUI.hpp"

string IntroUI::startGame(bool loadValid, bool firstInput){
    bool valid = false;
    bool reenter = false;
    string input;
    while (!valid){
        UIHelper::clear();
        // PRINTING FRAME
        printHeader();
        cout << '|' << string(148, ' ') << '|' << endl;
        // Loading error
        if (!loadValid && !GameState::getErrorBuffer().empty()){
            GameState::printErrorBuffer();
        }
        // Invalid error check
        if (reenter){
            cout << '|' << "\033[31m" << UIHelper::centerString("Invalid option!", 148) << "\033[0m" << '|' << endl;
            cout << '|' << string(148, ' ') << '|' << endl;
        }
        cout << '|' << UIHelper::centerString("START", 148) << '|' << endl;
        cout << '|' << UIHelper::centerString("CONTINUE", 148) << '|' << endl;
        cout << '|' << UIHelper::centerString("EXIT", 148) << '|' << endl;
        cout << '|' << string(148, ' ') << '|' << endl;
        cout << '+' << string(148, '-') << '+' << endl;
        cout << "| > " << string(145, ' ') << '|' << endl;
        cout << '+' << string(148, '-') << '+' << endl;

        // GET USER INPUT
        cout << "\033[2A" << "\033[4C";
        if (firstInput){
            while (cin.peek() == '\n') {
                std::cin.get();
            }
            firstInput = false;
        }
        getline(cin >> ws, input); 

        input = UIHelper::toLowerCase(input);
        if (input == "start" || input == "continue" || input == "exit") valid = true;
        else reenter = true;
    }
    
    return input;
}

string IntroUI::newGameDirectory(bool valid){
    string save;
    UIHelper::clear();
    // ENTER SAVE NAME
    printHeader();
    cout << '|' << string(148, ' ') << '|' << endl;
    cout << '|' << "\033[34m" << UIHelper::centerString("CREATING A NEW GAME", 148) << "\033[0m" << '|' << endl;
    cout << '|' << string(148, ' ') << '|' << endl;
    if (!valid){
        cout << '|' << "\033[31m" << UIHelper::centerString("Invalid save directory!", 148) << "\033[0m" << '|' << endl;
    }
    cout << '|' << UIHelper::centerString("Enter the directory for your new save", 148) << '|' << endl;
    cout << '|' << UIHelper::centerString("Or... enter 'return' to return to the main page", 148) << '|' << endl;
    cout << '|' << string(148, ' ') << '|' << endl;
    cout << '+' << string(148, '-') << '+' << endl;
    cout << "| > " << string(145, ' ') << '|' << endl;
    cout << '+' << string(148, '-') << '+' << endl;

    cout << "\033[2A" << "\033[4C";
    getline(cin, save); 

    if (UIHelper::toLowerCase(save) == "return"){
        save = UIHelper::toLowerCase(save);
    }

    return save;
}

string IntroUI::enterCharacterName(){
    bool confirm = false;
    bool reenter = false;
    string name;
    string conf;
    while (!confirm){
        UIHelper::clear();
        // ENTER NAME
        printHeader();
        cout << '|' << string(148, ' ') << '|' << endl;
        cout << '|' << "\033[34m" << UIHelper::centerString("CREATING A NEW GAME", 148) << "\033[0m" << '|' << endl;
        if (reenter){
            cout << '|' << "\033[31m" << UIHelper::centerString("Character name too long!", 148) << "\033[0m" << '|' << endl;
            reenter = false;
        }
        cout << '|' << UIHelper::centerString("Please enter your character name below 30 characters", 148) << '|' << endl;
        cout << '|' << string(148, ' ') << '|' << endl;
        cout << '+' << string(148, '-') << '+' << endl;
        cout << "| > " << string(145, ' ') << '|' << endl;
        cout << '+' << string(148, '-') << '+' << endl;

        cout << "\033[2A" << "\033[4C";
        // cin.ignore(numeric_limits<streamsize>::max(), '\n');
        getline(cin, name); 

        // CHECK NAME VALIDITY
        UIHelper::clear();
        if (name.size() > 30){
            reenter = true;
            continue;
        }

        // CONFIRM NAME
        printHeader();
        cout << '|' << string(148, ' ') << '|' << endl;
        cout << '|' << "\033[34m" << UIHelper::centerString("CREATING A NEW GAME", 148) << "\033[0m" << '|' << endl;
        cout << '|' << UIHelper::centerString("Are you sure that your new name is:", 148) << '|' << endl;
        cout << '|' << "\033[32m" << UIHelper::centerString(name, 148) << "\033[0m" << endl;
        cout << '|' << UIHelper::centerString("Enter Y to confirm", 148) << '|' << endl;
        cout << '|' << string(148, ' ') << '|' << endl;
        cout << '+' << string(148, '-') << '+' << endl;
        cout << "| > " << string(145, ' ') << '|' << endl;
        cout << '+' << string(148, '-') << '+' << endl;

        cout << "\033[2A" << "\033[4C";
        getline(cin, conf); 
        if (UIHelper::toLowerCase(conf) == "y"){
            confirm = true;
        }
    }

    return name;
}

string IntroUI::chooseCharacterType(){
    bool confirm = false;
    bool reenter = false;
    string type;
    string conf;
    while (!confirm){
        UIHelper::clear();
        // ENTER TYPE SELECTION
        printHeader();
        cout << '|' << string(148, ' ') << '|' << endl;
        cout << '|' << "\033[34m" << UIHelper::centerString("CHOOSE CHARACTER ROLE", 148) << "\033[0m" << '|' << endl;
        if (reenter){
            cout << '|' << "\033[31m" << UIHelper::centerString("Invalid character role!", 148) << "\033[0m" << '|' << endl;
            reenter = false;
        }
        cout << '|' << UIHelper::centerString("Choose which role you want your character to be:", 148) << '|' << endl;
        cout << '|' << string(148, ' ') << '|' << endl;
        cout << "| "
             << UIHelper::centerString("Assassin", 29)
             << UIHelper::centerString("Berserker", 29)
             << UIHelper::centerString("Mage", 29)
             << UIHelper::centerString("Necromancer", 29)
             << UIHelper::centerString("Fighter", 29)
             << "  |" << endl;
        cout << '|' << string(148, ' ') << '|' << endl;
        cout << '+' << string(148, '-') << '+' << endl;
        cout << "| > " << string(145, ' ') << '|' << endl;
        cout << '+' << string(148, '-') << '+' << endl;

        cout << "\033[2A" << "\033[4C";
        // cin.ignore(numeric_limits<streamsize>::max(), '\n');
        getline(cin, type); 
        
        // CHECK IF INPUT CORRECT
        type = UIHelper::toLowerCase(type);
        if (type != "assassin" && type != "mage" && type != "necromancer" && type != "berserker" && type != "fighter"){
            reenter = true;
            continue;
        }
        // CONFIRM TYPE SELECTION
        UIHelper::clear();
        printHeader();
        cout << '|' << string(148, ' ') << '|' << endl;
        cout << '|' << "\033[34m" << UIHelper::centerString("CHOOSE CHARACTER ROLE", 148) << "\033[0m" << '|' << endl;
        cout << '|' << UIHelper::centerString("Are you sure you want your role to be:", 148) << '|' << endl;
        type[0] = type[0] - 'a' + 'A';
        cout << '|' << "\033[32m" << UIHelper::centerString(type, 148) << "\033[0m" << '|' << endl;
        cout << '|' << UIHelper::centerString("Enter Y to confirm", 148) << '|' << endl;
        cout << '|' << string(148, ' ') << '|' << endl;
        cout << '+' << string(148, '-') << '+' << endl;
        cout << "| > " << string(145, ' ') << '|' << endl;
        cout << '+' << string(148, '-') << '+' << endl;

        cout << "\033[2A" << "\033[4C";
        getline(cin, conf); 
        if (UIHelper::toLowerCase(conf) == "y"){
            confirm = true;
        }
    }

    return type;
}

string IntroUI::continueGame(bool valid){
    string save;
    UIHelper::clear();
    // ENTER SAVE NAME
    printHeader();
    cout << '|' << string(148, ' ') << '|' << endl;
    cout << '|' << "\033[34m" << UIHelper::centerString("LOADING PREVIOUS SAVE", 148) << "\033[0m" << '|' << endl;
    if (!valid){
        cout << '|' << "\033[31m" << UIHelper::centerString("Invalid save directory!", 148) << "\033[0m" << '|' << endl;
    }
    cout << '|' << UIHelper::centerString("Enter the directory of your save", 148) << '|' << endl;
    cout << '|' << string(148, ' ') << '|' << endl;
    cout << '+' << string(148, '-') << '+' << endl;
    cout << "| > " << string(145, ' ') << '|' << endl;
    cout << '+' << string(148, '-') << '+' << endl;

    cout << "\033[2A" << "\033[4C";
    getline(cin, save); 

    return save;
}

string IntroUI::gameMainPage(){
    bool valid = false;
    // bool firstInput = true;
    bool reenter= false;
    string choose;

    while (!valid){
        UIHelper::clear();
        printHeader();
    
        // PRINT ERROR BUFFER
        if (!GameState::getErrorBuffer().empty()){
            GameState::printErrorBuffer();
        }

        // PRINT MAIN MENU
        cout << '|' << string(148, ' ') << '|' << endl;
        cout << '|' << "\033[34m" << UIHelper::centerString("MAIN MENU", 148) << "\033[0m" << '|' << endl;
        if (reenter){
            cout << '|' << "\033[31m" << UIHelper::centerString("Invalid option!", 148) << "\033[0m" << '|' << endl;
            reenter = false;
        }
        cout << '|' << string(148, ' ') << '|' << endl;
        vector<string> options = {
            "Battle",
            "Character Information",
            "Skills",
            "Equipment",
            "Equipment Inventory",
            "Consumable Inventory",
            "Save",
            "Shop", 
            "Gacha",
            "Mob Information",
            "Cheats",
            "Exit"
        };
        printOptionsAsButtons(options);

        // USER INPUT
        cout << '|' << string(148, ' ') << '|' << endl;
        cout << '+' << string(148, '-') << '+' << endl;
        cout << "| > " << string(145, ' ') << '|' << endl;
        cout << '+' << string(148, '-') << '+' << endl;

        cout << "\033[2A" << "\033[4C";
        // if (firstInput){
        //     cin.ignore(numeric_limits<streamsize>::max(), '\n');
        //     firstInput = false;
        // }
        getline(cin, choose); 
        choose = UIHelper::toLowerCase(choose);
        for (const auto& option : options) {
            string lowerOption = UIHelper::toLowerCase(option);
            if (choose == lowerOption) {
                valid = true;
                break;
            }
        } 

        if (!valid){
            try {
                int intChoose = stoi(choose);
                if (intChoose >= 1 && intChoose <= options.size()) valid = true;
                else reenter = true; // not in range
            } catch (...){
                reenter = true; // not an integer
                continue;
            }
        } 
    }

    return choose;
}

string IntroUI::saveGameDirectory(bool valid){
    string save;
    UIHelper::clear();
    printHeaderSave();
    cout << '|' << string(148, ' ') << '|' << endl;
    cout << '|' << "\033[34m" << UIHelper::centerString("SAVING GAME", 148) << "\033[0m" << '|' << endl;
    cout << '|' << string(148, ' ') << '|' << endl;
    if (!valid){
        cout << '|' << "\033[31m" << UIHelper::centerString("Invalid save directory!", 148) << "\033[0m" << '|' << endl;
    }
    cout << '|' << UIHelper::centerString("Enter the directory for your new save", 148) << '|' << endl;
    cout << '|' << UIHelper::centerString("Or... enter 'return' to return to the main page", 148) << '|' << endl;
    cout << '|' << string(148, ' ') << '|' << endl;
    cout << '+' << string(148, '-') << '+' << endl;
    cout << "| > " << string(145, ' ') << '|' << endl;
    cout << '+' << string(148, '-') << '+' << endl;

    cout << "\033[2A" << "\033[4C";
    getline(cin, save); 

    if (UIHelper::toLowerCase(save) == "return"){
        save = UIHelper::toLowerCase(save);
    }

    return save;
}

void IntroUI::saveGameSuccessful(){
    string save;
    UIHelper::clear();
    printHeaderSave();
    cout << '|' << string(148, ' ') << '|' << endl;
    cout << '|' << "\033[32m" << UIHelper::centerString("SAVE SUCCESSFUL!", 148) << "\033[0m" << '|' << endl;
    cout << '|' << string(148, ' ') << '|' << endl;
    cout << '|' << UIHelper::centerString("Press any key to continue", 148) << '|' << endl;
    cout << '|' << string(148, ' ') << '|' << endl;
    cout << '+' << string(148, '-') << '+' << endl;

    cout << "\033[2A" << "\033[4C";
    getline(cin, save); 
}

void IntroUI::printHeaderSave(){
    // Print upper border
    cout << '+' << string(148, '-') << '+' << endl;

    // Title
    string s1 = UIHelper::centerString("███████  █████  ██    ██ ███████      ██████   █████  ███    ███ ███████ ", 148);
    string s2 = UIHelper::centerString("██      ██   ██ ██    ██ ██          ██       ██   ██ ████  ████ ██      ", 148);
    string s3 = UIHelper::centerString("███████ ███████ ██    ██ █████       ██   ███ ███████ ██ ████ ██ █████   ", 148);
    string s4 = UIHelper::centerString("     ██ ██   ██  ██  ██  ██          ██    ██ ██   ██ ██  ██  ██ ██      ", 148);
    string s5 = UIHelper::centerString("███████ ██   ██   ████   ███████      ██████  ██   ██ ██      ██ ███████    ", 148);
    cout << '|' << "\033[38;2;0;128;128m" << s1 << "\033[0m" << '|' << endl;
    cout << '|' << "\033[38;2;0;128;128m" << s2 << "\033[0m" << '|' << endl;
    cout << '|' << "\033[38;2;0;128;128m" << s3 << "\033[0m" << '|' << endl;
    cout << '|' << "\033[38;2;0;128;128m" << s4 << "\033[0m" << '|' << endl;
    cout << '|' << "\033[38;2;0;128;128m" << s5 << "\033[0m" << '|' << endl;

    // Print lower border
    cout << '+' << string(148, '-') << '+' << endl;
}



void IntroUI::printHeader(){
    // Print upper border
    cout << '+' << string(148, '-') << '+' << endl;

    // Title
    string s1 = UIHelper::centerString("██████  ██    ██ ██████  ██████  ██    ██     ██      ███████ ██    ██ ███████ ██      ██ ███    ██  ██████   ", 148);
    string s2 = UIHelper::centerString("██   ██ ██    ██ ██   ██ ██   ██  ██  ██      ██      ██      ██    ██ ██      ██      ██ ████   ██ ██        ", 148);
    string s3 = UIHelper::centerString("██████  ██    ██ ██████  ██████    ████       ██      █████   ██    ██ █████   ██      ██ ██ ██  ██ ██   ███  ", 148);
    string s4 = UIHelper::centerString("██      ██    ██ ██   ██ ██   ██    ██        ██      ██       ██  ██  ██      ██      ██ ██  ██ ██ ██    ██  ", 148);
    string s5 = UIHelper::centerString("██       ██████  ██   ██ ██   ██    ██        ███████ ███████   ████   ███████ ███████ ██ ██   ████  ██████   ", 148);
    string s6 = UIHelper::centerString("Made by: AriseMikeHawk (XXI)", 148);
    cout << '|' << "\033[38;2;0;128;128m" << s1 << "\033[0m" << '|' << endl;
    cout << '|' << "\033[38;2;0;128;128m" << s2 << "\033[0m" << '|' << endl;
    cout << '|' << "\033[38;2;0;128;128m" << s3 << "\033[0m" << '|' << endl;
    cout << '|' << "\033[38;2;0;128;128m" << s4 << "\033[0m" << '|' << endl;
    cout << '|' << "\033[38;2;0;128;128m" << s5 << "\033[0m" << '|' << endl;
    cout << '|' << string(148, ' ') << '|' << endl;
    cout << '|' << "\033[38;2;255;215;0m" << s6 << "\033[0m" << '|' << endl;


    // Print lower border
    cout << '+' << string(148, '-') << '+' << endl;
}

void IntroUI::printOptionsAsButtons(const vector<string>& options) {
    int total = options.size();
    int half = (total + 1) / 2;  // Split vertically
    int width = 54;

    for (int i = 0; i < half; ++i) {
        string left, right;

        // Format left option
        left = "[";
        left += to_string(i + 1);
        left += "] ";
        left += options[i];

        // Format right option if available
        if (i + half < total) {
            right = "[";
            right += to_string(i + half + 1);
            right += "] ";
            right += options[i + half];
        } else {
            right = ""; // No item
        }

        // Pad both to a fixed width
        cout << '|' 
             << string(20, ' ') 
             << left << string(width - left.length(), ' ')
             << string(20, ' ') 
             << right << string(width - right.length(), ' ')
             << '|' << endl;
    }
}

