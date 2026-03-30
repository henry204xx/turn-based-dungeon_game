#include "../../include/UIHelper.hpp"

void UIHelper::disableInput() {
#ifdef _WIN32
    HANDLE hIn = GetStdHandle(STD_INPUT_HANDLE);
    GetConsoleMode(hIn, &g_oldMode);
    // turn off line input & echo
    SetConsoleMode(hIn, g_oldMode & ~(ENABLE_LINE_INPUT | ENABLE_ECHO_INPUT));
#else
    tcgetattr(STDIN_FILENO, &g_oldTerm);
    termios t = g_oldTerm;
    t.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &t);
#endif
}

void UIHelper::enableInput() {
#ifdef _WIN32
    HANDLE hIn = GetStdHandle(STD_INPUT_HANDLE);
    SetConsoleMode(hIn, g_oldMode);
    FlushConsoleInputBuffer(hIn);
#else
    tcsetattr(STDIN_FILENO, TCSANOW, &g_oldTerm);
    tcflush(STDIN_FILENO, TCIFLUSH);
#endif
}
    

size_t UIHelper::visualLength(const std::string& text) {
    size_t length = 0;
    bool inEscape = false;

    for (size_t i = 0; i < text.length(); ++i) {
        char c = text[i];

        if (c == '\033') {
            inEscape = true;
            continue;
        }

        if (inEscape) {
            if (c == 'm') {
                inEscape = false;
            }
            continue;  
        }

        if ((static_cast<unsigned char>(c) & 0xC0) == 0x80) {
            continue;
        }

        length++;
    }

    return length;
}


string UIHelper::centerString(const string& text, size_t width) {
    size_t textLength = visualLength(text);  
        
        if (textLength >= width) {
            return text;
        }

        size_t totalPadding = width - textLength;
        size_t paddingLeft = totalPadding / 2;  
        size_t paddingRight = totalPadding - paddingLeft; 

        string result(paddingLeft, ' ');
        result = result + text + string(paddingRight, ' ');

        return result;
}

string UIHelper::toLowerCase(const string& text){
    string result = text; 
    for (size_t i = 0; i < result.size(); i++) {
        if (result[i] >= 'A' && result[i] <= 'Z') {
            result[i] = result[i] - 'A' + 'a';
        }
    }
    return result;
}

string UIHelper::toUpperCase(const string& text){
    string result = text; 
    for (size_t i = 0; i < result.size(); i++) {
        if (result[i] >= 'a' && result[i] <= 'z') {
            result[i] = result[i] - 'a' + 'A';
        }
    }
    return result;
}

void UIHelper::slowPrint(const std::string& text, int delayMillis) {
    disableInput();
    for (char c : text) {
        std::cout << c << std::flush;
        std::this_thread::sleep_for(std::chrono::milliseconds(delayMillis));
    }
    enableInput();
}

void UIHelper::slowCenterPrint(const std::string& text, size_t width, int delayMillis) {
    std::string centered = centerString(text, width);

    size_t leftPadding = centered.find_first_not_of(' ');
    size_t rightPadding = centered.find_last_not_of(' ');

    std::string leadingSpaces = centered.substr(0, leftPadding);
    std::string visible = centered.substr(leftPadding, rightPadding - leftPadding + 1);
    std::string trailingSpaces = centered.substr(rightPadding + 1);

    std::cout << leadingSpaces;
    slowPrint(visible, delayMillis);
    // std::cout << trailingSpaces;
}

char UIHelper::getInput() {
    struct termios oldt, newt;
    char ch;
    tcgetattr(STDIN_FILENO, &oldt);           
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);         
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);  
    read(STDIN_FILENO, &ch, 1);               
    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);  
    return ch;
}

void UIHelper::clear() {
    // Check for OS
    #ifdef _WIN32
        // Windows
        system("cls");
    #elif __unix__ || __APPLE__ || __linux__
        // Unix/Linux/macOS
        system("clear");
    #else
        // If we can't determine the OS, fallback to clearing screen using ANSI codes
        std::cout << "\033[2J\033[1;1H"; // ANSI escape sequence
    #endif
}