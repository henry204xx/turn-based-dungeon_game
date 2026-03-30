#ifndef GACHA_UI_HPP
#define GACHA_UI_HPP

#include <cstdlib>
#include <map>
#include <string>
#include <vector>
using namespace std;

class GachaUI{
private:
    int price;
public:
    GachaUI();
    void main(Character* character);
    void gacha(Character* character);
    void help();
    
    // helper
    void printHeader(Character* character);
};

#endif