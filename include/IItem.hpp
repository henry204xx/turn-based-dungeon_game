#ifndef ILOOTABLEITEM_HPP
#define ILOOTABLEITEM_HPP

#include <string>
using namespace std;

class IItem {
    public:
        virtual string getItemID() const = 0;
        virtual string getItemName() const = 0;
};
    

#endif