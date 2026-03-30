#ifndef INTRO_HPP
#define INTRO_HPP

#include "GameState.hpp"
#include "UIHelper.hpp"

class IntroUI{
    public :
        static string startGame(bool loadValid, bool firstInput);
        static string enterCharacterName();
        static string chooseCharacterType();
        static string newGameDirectory(bool valid);
        static string continueGame(bool valid);
        static string gameMainPage();
        static void printHeader();
        static void printOptionsAsButtons(const vector<string>& options);
        static string saveGameDirectory(bool valid);
        static void printHeaderSave();
        static void saveGameSuccessful();

};

# endif