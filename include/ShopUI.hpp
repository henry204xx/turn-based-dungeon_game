#ifndef SHOP_UI_HPP
#define SHOP_UI_HPP

#include <cstdlib>
#include <map>
#include <string>
#include <vector>
using namespace std;

class ShopUI{
public:
    void main(Character* character);
    void display(Character* character, string cat);
    void buy(Character* character, string id, int amount);
    void sell(Character* character, string id, int amount);
    void help();
    
    // perlu nampilin inventory ngga?
    
    // helper
    void printHeader();
};

#endif