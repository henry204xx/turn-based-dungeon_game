#ifndef QUEST_HPP
#define QUEST_HPP

#include <string>
#include <map>
using namespace std;

class Quest{
    private:
        string name;
        string description;
        map<string, double> conditions; // 
        map<string, double> rewards; // gold, mastery, stats
    
    public:
        virtual void redeem() const = 0;


};

class PermanentQuest : public Quest{
    private:
        int status; // 0 not completed
                    // 1 redeemable
                    // 2 completed
    public:
        void redeem() const override;
};

class LimitedQuest : public Quest {
    private:
        int startConditionCount;
        int status; // 0 not completed
                    // 1 redeemable

    public:
        void redeem() const override;
};

#endif