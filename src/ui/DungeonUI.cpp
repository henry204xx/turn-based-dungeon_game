#include "../../include/DungeonUI.hpp"
#include <iostream>
#include <string>
#include <vector>

void DungeonUI::displayWelcomeMessage() {
    const int totalWidth = 150;
    const int artWidth = 65;
    const int indent = (totalWidth - artWidth) / 2;
    string I(indent, ' ');

    vector<string> art = {
        "\033[35m██████  ██    ██ ███    ██  ██████  ███████  ██████  ███    ██\033[0m",
        "\033[35m██   ██ ██    ██ ████   ██ ██       ██      ██    ██ ████   ██\033[0m",
        "\033[35m██   ██ ██    ██ ██ ██  ██ ██   ███ █████   ██    ██ ██ ██  ██\033[0m",
        "\033[35m██   ██ ██    ██ ██  ██ ██ ██    ██ ██      ██    ██ ██  ██ ██\033[0m",
        "\033[35m██████   ██████  ██   ████  ██████  ███████  ██████  ██   ████\033[0m"
    };

    cout << "+" << string(totalWidth - 2, '-') << "+\n";
    for (const auto& line : art) {
        cout << I << line << "\n";
    }
    cout << "+" << string(totalWidth - 2, '-') << "+\n";
}

void DungeonUI::displaySDungeonHeader(Dungeon dungeon) {
    const int totalWidth = 150;
    const int artWidth = 80;
    const int indent = (totalWidth - artWidth) / 2;
    string I(indent, ' ');

    vector<string> art = {
        "\033[33m███████     ██████  ██    ██ ███    ██  ██████  ███████  ██████  ███    ██\033[0m",
        "\033[33m██          ██   ██ ██    ██ ████   ██ ██       ██      ██    ██ ████   ██\033[0m",
        "\033[33m███████     ██   ██ ██    ██ ██ ██  ██ ██   ███ █████   ██    ██ ██ ██  ██\033[0m",
        "\033[33m     ██     ██   ██ ██    ██ ██  ██ ██ ██    ██ ██      ██    ██ ██  ██ ██\033[0m",
        "\033[33m███████     ██████   ██████  ██   ████  ██████  ███████  ██████  ██   ████\033[0m"
    };

    cout << "+" << string(totalWidth - 2, '-') << "+\n";
    for (const auto& line : art) {
        cout << I << line << "\n";
    }
    cout << "+" << string(totalWidth - 2, '-') << "+\n";

    cout << "\033[33m  Entry Cost        : " << dungeon.getEntryCost() << " gold\033[0m\n";
    cout << "\033[33m  Required Level    : " << dungeon.getRequiredLevel() << "\033[0m\n";
    cout << "\033[33m  Number of Chambers: " << dungeon.getNumberOfChambers() << "\033[0m\n";
    cout << "\033[33m  Difficulty Scaling: " << dungeon.getDifficultyScaling() << "\033[0m\n";
    cout << "\033[33m  Mob Level Range   : " << dungeon.getMobLevelRange().first << "-" << dungeon.getMobLevelRange().second << "\033[0m\n";

    cout << "+" << string(totalWidth - 2, '-') << "+\n";
}

void DungeonUI::displayADungeonHeader(Dungeon dungeon) {
    const int totalWidth = 150;
    const int artWidth = 80;
    const int indent = (totalWidth - artWidth) / 2;
    string I(indent, ' ');

    vector<string> art = {
        "\033[95m █████      ██████  ██    ██ ███    ██  ██████  ███████  ██████  ███    ██\033[0m",
        "\033[95m██   ██     ██   ██ ██    ██ ████   ██ ██       ██      ██    ██ ████   ██\033[0m",
        "\033[95m███████     ██   ██ ██    ██ ██ ██  ██ ██   ███ █████   ██    ██ ██ ██  ██\033[0m",
        "\033[95m██   ██     ██   ██ ██    ██ ██  ██ ██ ██    ██ ██      ██    ██ ██  ██ ██\033[0m",
        "\033[95m██   ██     ██████   ██████  ██   ████  ██████  ███████  ██████  ██   ████\033[0m"
    };

    cout << "+" << string(totalWidth - 2, '-') << "+\n";
    for (const auto& line : art) {
        cout << I << line << "\n";
    }
    cout << "+" << string(totalWidth - 2, '-') << "+\n";

    cout << "\033[95m  Entry Cost        : " << dungeon.getEntryCost() << " gold\033[0m\n";
    cout << "\033[95m  Required Level    : " << dungeon.getRequiredLevel() << "\033[0m\n";
    cout << "\033[95m  Number of Chambers: " << dungeon.getNumberOfChambers() << "\033[0m\n";
    cout << "\033[95m  Difficulty Scaling: " << dungeon.getDifficultyScaling() << "\033[0m\n";
    cout << "\033[95m  Mob Level Range   : " << dungeon.getMobLevelRange().first << "-" << dungeon.getMobLevelRange().second << "\033[0m\n";

    cout << "+" << string(totalWidth - 2, '-') << "+\n";
}

void DungeonUI::displayBDungeonHeader(Dungeon dungeon) {
    const int totalWidth = 150;
    const int artWidth = 80;
    const int indent = (totalWidth - artWidth) / 2;
    string I(indent, ' ');

    vector<string> art = {
        "\033[34m██████      ██████  ██    ██ ███    ██  ██████  ███████  ██████  ███    ██\033[0m",
        "\033[34m██   ██     ██   ██ ██    ██ ████   ██ ██       ██      ██    ██ ████   ██\033[0m",
        "\033[34m██████      ██   ██ ██    ██ ██ ██  ██ ██   ███ █████   ██    ██ ██ ██  ██\033[0m",
        "\033[34m██   ██     ██   ██ ██    ██ ██  ██ ██ ██    ██ ██      ██    ██ ██  ██ ██\033[0m",
        "\033[34m██████      ██████   ██████  ██   ████  ██████  ███████  ██████  ██   ████\033[0m"
    };

    cout << "+" << string(totalWidth - 2, '-') << "+\n";
    for (const auto& line : art) {
        cout << I << line << "\n";
    }
    cout << "+" << string(totalWidth - 2, '-') << "+\n";

    cout << "\033[34m  Entry Cost        : " << dungeon.getEntryCost() << " gold\033[0m\n";
    cout << "\033[34m  Required Level    : " << dungeon.getRequiredLevel() << "\033[0m\n";
    cout << "\033[34m  Number of Chambers: " << dungeon.getNumberOfChambers() << "\033[0m\n";
    cout << "\033[34m  Difficulty Scaling: " << dungeon.getDifficultyScaling() << "\033[0m\n";
    cout << "\033[34m  Mob Level Range   : " << dungeon.getMobLevelRange().first << "-" << dungeon.getMobLevelRange().second << "\033[0m\n";

    cout << "+" << string(totalWidth - 2, '-') << "+\n";
}

void DungeonUI::displayCDungeonHeader(Dungeon dungeon) {
    const int totalWidth = 150;
    const int artWidth = 80;
    const int indent = (totalWidth - artWidth) / 2;
    string I(indent, ' ');

    vector<string> art = {
        "\033[36m ██████     ██████  ██    ██ ███    ██  ██████  ███████  ██████  ███    ██ \033[0m",
        "\033[36m██          ██   ██ ██    ██ ████   ██ ██       ██      ██    ██ ████   ██ \033[0m",
        "\033[36m██          ██   ██ ██    ██ ██ ██  ██ ██   ███ █████   ██    ██ ██ ██  ██ \033[0m",
        "\033[36m██          ██   ██ ██    ██ ██  ██ ██ ██    ██ ██      ██    ██ ██  ██ ██ \033[0m",
        "\033[36m ██████     ██████   ██████  ██   ████  ██████  ███████  ██████  ██   ████ \033[0m"
    };

    cout << "+" << string(totalWidth - 2, '-') << "+\n";
    for (const auto& line : art) {
        cout << I << line << "\n";
    }
    cout << "+" << string(totalWidth - 2, '-') << "+\n";

    cout << "\033[36m  Entry Cost        : " << dungeon.getEntryCost() << " gold\033[0m\n";
    cout << "\033[36m  Required Level    : " << dungeon.getRequiredLevel() << "\033[0m\n";
    cout << "\033[36m  Number of Chambers: " << dungeon.getNumberOfChambers() << "\033[0m\n";
    cout << "\033[36m  Difficulty Scaling: " << dungeon.getDifficultyScaling() << "\033[0m\n";
    cout << "\033[36m  Mob Level Range   : " << dungeon.getMobLevelRange().first << "-" << dungeon.getMobLevelRange().second << "\033[0m\n";

    cout << "+" << string(totalWidth - 2, '-') << "+\n";
}

void DungeonUI::displayDDungeonHeader(Dungeon dungeon) {
    const int totalWidth = 150;
    const int artWidth = 80;
    const int indent = (totalWidth - artWidth) / 2;
    string I(indent, ' ');

    vector<string> art = {
        "\033[91m██████      ██████  ██    ██ ███    ██  ██████  ███████  ██████  ███    ██\033[0m",
        "\033[91m██   ██     ██   ██ ██    ██ ████   ██ ██       ██      ██    ██ ████   ██\033[0m",
        "\033[91m██   ██     ██   ██ ██    ██ ██ ██  ██ ██   ███ █████   ██    ██ ██ ██  ██\033[0m",
        "\033[91m██   ██     ██   ██ ██    ██ ██  ██ ██ ██    ██ ██      ██    ██ ██  ██ ██\033[0m",
        "\033[91m██████      ██████   ██████  ██   ████  ██████  ███████  ██████  ██   ████\033[0m"
    };

    cout << "+" << string(totalWidth - 2, '-') << "+\n";
    for (const auto& line : art) {
        cout << I << line << "\n";
    }
    cout << "+" << string(totalWidth - 2, '-') << "+\n";

    cout << "\033[91m  Entry Cost        : " << dungeon.getEntryCost() << " gold\033[0m\n";
    cout << "\033[91m  Required Level    : " << dungeon.getRequiredLevel() << "\033[0m\n";
    cout << "\033[91m  Number of Chambers: " << dungeon.getNumberOfChambers() << "\033[0m\n";
    cout << "\033[91m  Difficulty Scaling: " << dungeon.getDifficultyScaling() << "\033[0m\n";
    cout << "\033[91m  Mob Level Range   : " << dungeon.getMobLevelRange().first << "-" << dungeon.getMobLevelRange().second << "\033[0m\n";

    cout << "+" << string(totalWidth - 2, '-') << "+\n";
}

void DungeonUI::displayEDungeonHeader(Dungeon dungeon) {
    const int totalWidth = 150;
    const int artWidth = 80;
    const int indent = (totalWidth - artWidth) / 2;
    string I(indent, ' ');

    vector<string> art = {
        "\033[90m███████     ██████  ██    ██ ███    ██  ██████  ███████  ██████  ███    ██\033[0m",
        "\033[90m██          ██   ██ ██    ██ ████   ██ ██       ██      ██    ██ ████   ██\033[0m",
        "\033[90m█████       ██   ██ ██    ██ ██ ██  ██ ██   ███ █████   ██    ██ ██ ██  ██\033[0m",
        "\033[90m██          ██   ██ ██    ██ ██  ██ ██ ██    ██ ██      ██    ██ ██  ██ ██\033[0m",
        "\033[90m███████     ██████   ██████  ██   ████  ██████  ███████  ██████  ██   ████\033[0m"
    };

    cout << "+" << string(totalWidth - 2, '-') << "+\n";
    for (const auto& line : art) {
        cout << I << line << "\n";
    }
    cout << "+" << string(totalWidth - 2, '-') << "+\n";

    cout << "\033[90m  Entry Cost        : " << dungeon.getEntryCost() << " gold\033[0m\n";
    cout << "\033[90m  Required Level    : " << dungeon.getRequiredLevel() << "\033[0m\n";
    cout << "\033[90m  Number of Chambers: " << dungeon.getNumberOfChambers() << "\033[0m\n";
    cout << "\033[90m  Difficulty Scaling: " << dungeon.getDifficultyScaling() << "\033[0m\n";
    cout << "\033[90m  Mob Level Range   : " << dungeon.getMobLevelRange().first << "-" << dungeon.getMobLevelRange().second << "\033[0m\n";

    cout << "+" << string(totalWidth - 2, '-') << "+\n";
}

void DungeonUI::displaySpecialDungeonHeader(Dungeon dungeon) {
    const int totalWidth = 150;
    const int artWidth = 65;
    const int indent = (totalWidth - artWidth) / 2 - 30;
    string I(indent, ' ');

    vector<string> art = {
        "███████ ██████  ███████  ██████ ██  █████  ██          ██████  ██    ██ ███    ██  ██████  ███████  ██████  ███    ██ ",
        "██      ██   ██ ██      ██      ██ ██   ██ ██          ██   ██ ██    ██ ████   ██ ██       ██      ██    ██ ████   ██ ",
        "███████ ██████  █████   ██      ██ ███████ ██          ██   ██ ██    ██ ██ ██  ██ ██   ███ █████   ██    ██ ██ ██  ██ ",
        "     ██ ██      ██      ██      ██ ██   ██ ██          ██   ██ ██    ██ ██  ██ ██ ██    ██ ██      ██    ██ ██  ██ ██ ",
        "███████ ██      ███████  ██████ ██ ██   ██ ███████     ██████   ██████  ██   ████  ██████  ███████  ██████  ██   ████ ",
    };

    // Top border
    cout << "+" << string(totalWidth - 2, '-') << "+\n";
    // ASCII art lines
    for (const auto& line : art) {
        cout << I << line << "\n";
    }
    // Bottom border
    cout << "+" << string(totalWidth - 2, '-') << "+\n";

    cout << "  Entry Cost        : " << dungeon.getEntryCost() << " gold\n";
    cout << "  Required Level    : " << dungeon.getRequiredLevel() << "\n";
    cout << "  Number of Chambers: " << dungeon.getNumberOfChambers() << "\n";
    cout << "  Difficulty Scaling: " << dungeon.getDifficultyScaling() << "\n";
    cout << "  Mob Level Range   : " << dungeon.getMobLevelRange().first << "-" << "?" << "\n";

    cout << "+" << string(totalWidth - 2, '-') << "+\n";
}

void DungeonUI::displayDungeonOptions() {
    const int totalWidth = 150;
    const int boxWidth = 34;
    const int indent = (totalWidth - boxWidth) / 2;
    string I(indent, ' ');

    vector<string> menu = {
        "╔══════════════════════════════╗",
        "║        DUNGEON OPTIONS       ║",
        "╠══════════════════════════════╣",
        "║ 1. S Dungeon                 ║",
        "║ 2. A Dungeon                 ║",
        "║ 3. B Dungeon                 ║",
        "║ 4. C Dungeon                 ║",
        "║ 5. D Dungeon                 ║",
        "║ 6. E Dungeon                 ║",
        "║ 7. Special Dungeon           ║",
        "║ 8. Exit                      ║",
        "╚══════════════════════════════╝"
    };

    for (const auto& line : menu) {
        cout << I << line << "\n";
    }

    cout << "+" << string(totalWidth - 2, '-') << "+\n";
}

// Gets user input with a prompt and a line separator below
int DungeonUI::mainMenu() {
    string input;
    bool valid = true;

    while (true){
        UIHelper::clear();
        displayWelcomeMessage();
        displayDungeonOptions();
        if (!valid){
            cout << "\033[31m" << "Invalid option" << "\033[0m" << endl;
        }
        cout << " > Choose option (1-8): ";
        getline(cin, input);

        try{
            int choiceInt = stoi(input);
            if (choiceInt < 1 || choiceInt > 8){
                valid = false;
                continue;
            }
            return choiceInt;
        } catch(...) {
            valid = false;
        }
    }
}

bool DungeonUI::displayDungeonDetail(Character* c, Dungeon d, int choice){
    bool valid = true;

    while (true) {
        UIHelper::clear();
        if (choice == 1){ // S Choice
            displaySDungeonHeader(d);
        } else if (choice == 2){ // A Choice
            displayADungeonHeader(d);
        } else if (choice == 3){ // B Choice
            displayBDungeonHeader(d);
        } else if (choice == 4){ // C Choice
            displayCDungeonHeader(d);
        } else if (choice == 5){ // D Choice
            displayDDungeonHeader(d);
        } else if (choice == 6){ // E Choice
            displayEDungeonHeader(d);
        } else if (choice == 7){ // Special Choice
            displaySpecialDungeonHeader(d);
        } else {
            displayWelcomeMessage();
            cout << "Error in loading dungeon" << endl;
            cout << "Press ENTER to continue" << endl;
            char ch;
            do {
                ch = UIHelper::getInput();
                } while (ch != '\n');
            return false;
        }

        if (!valid){
            cout << "\033[31m" << "Invalid option" << "\033[0m" << endl;
        }
        cout << " > Enter the dungeon (yes/no): ";
        string input;
        getline(cin, input);
        input = UIHelper::toLowerCase(input);
        if (input != "yes" && input != "no") {
            valid = false;
            continue;
        } 

        if (input == "yes"){
            if (d.getEntryCost() > c->getGold()){
                cout << "\033[31m" << "Not enough gold to enter!" << "\033[0m" << endl;
                cout << "Press ENTER to continue" << endl;
                char ch;
                do {
                    ch = UIHelper::getInput();
                } while (ch != '\n');
                return false;
            }
            if (d.getRequiredLevel() > c->getLevel()){
                cout << "\033[31m" << "Level not high enough to enter!" << "\033[0m" << endl;
                cout << "Press ENTER to continue" << endl;
                char ch;
                do {
                    ch = UIHelper::getInput();
                } while (ch != '\n');
                return false;
            }
            c->setGold(c->getGold() - d.getEntryCost());
            return true;
        } else {
            return false;
        }
    }
}

void DungeonUI::displaySuccess() {
    UIHelper::clear();
    cout << "\033[92m+" << string(150 - 2, '-') << "+\033[0m\n";
    cout << "\033[92m" 
         << UIHelper::centerString("You have conquered the dungeon!", 150) 
         << "\033[0m\n";
    cout << "\033[92m+" << string(150 - 2, '-') << "+\033[0m\n";
    cout << '|' << UIHelper::centerString("Press ENTER to continue.", 148) << '|' << endl;
    cout << '|' << string(148, ' ') << '|' << endl;
    cout << '+' << string(148, '-') << '+' << endl;
    char ch;
    do {
        ch = UIHelper::getInput();
    } while (ch != '\n');
}

void DungeonUI::displayFailure() {
    UIHelper::clear();

    cout << "\033[91m+" << string(150 - 2, '-') << "+\033[0m\n";

    cout << "\033[91m" 
         << UIHelper::centerString("You have failed to conquer the dungeon!", 150) 
         << "\033[0m\n";

    cout << "\033[91m+" << string(150 - 2, '-') << "+\033[0m\n";
    cout << '|' << UIHelper::centerString("Press ENTER to continue.", 148) << '|' << endl;
    cout << '|' << string(148, ' ') << '|' << endl;
    cout << '+' << string(148, '-') << '+' << endl;
    char ch;
    do {
        ch = UIHelper::getInput();
    } while (ch != '\n');
}

