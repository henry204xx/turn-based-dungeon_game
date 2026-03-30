#ifndef MOB_UI_HPP
#define MOB_UI_HPP

#include <cstdlib>
#include <map>
#include <string>
using namespace std;

class MobUI{
private:
    int entryPerPage;
    int currentPage;
public:
    MobUI();
    MobUI(int page);
    void main();
    void displayMobs();
    void start();
    void next();
    void prev();
    void goToPage(int pageNumber);
    void details(string id);
    void help();

    // helper
    void printHeader();
};

#endif