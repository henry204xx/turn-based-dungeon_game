#ifndef UIHELPER_HPP
#define UIHELPER_HPP

#include <string>
#include <cstdlib>
#include <iostream>
#include <limits>
#include <chrono>
#include <thread>
#include <termios.h>
#include <unistd.h>
static struct termios g_oldTerm;
using namespace std;

class UIHelper{
    private:
        static void disableInput();
        static void enableInput();
    public:
        static size_t visualLength(const std::string& text);
        static string centerString(const string& text, size_t width);
        static string toLowerCase(const string& text);
        static string toUpperCase(const string& text);
        static void slowPrint(const std::string& text, int delayMillis = 30);
        static void slowCenterPrint(const std::string& text, size_t width, int delayMillis = 30);
        static char getInput();
        static void clear();
};

#endif