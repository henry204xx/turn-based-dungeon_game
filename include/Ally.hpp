#ifndef ALLY_HPP
#define ALLY_HPP

#include "Unit.hpp"

class Ally : public Unit{
    private:
        int level;
    
    public:
        Ally();
        Ally(string allyName, int maxHP, int regenHP, int maxMP, int regenMP, int atk, Stats stats);
        Ally(string allyName, int maxHP, int regenHP, int maxMP, int regenMP, int atk, int level, Stats stats);
        Ally(const Ally &other);
        
        // Getter
        int getLevel() const;

        // Setter
        void setLevel(int l);
};

#endif