#ifndef GLOBALCOUNTER_HPP
#define GLOBALCOUNTER_HPP

#include <string>
#include <vector>
#include <map>
using namespace std;

class DungeonCounter {
    private:
        int sDungeonCounter;
        int aDungeonCounter;
        int bDungeonCounter;
        int cDungeonCounter;
        int dDungeonCounter;
        int eDungeonCounter;
        int hDungeonCounter; // special
        int doubleDungeonCounter;
    
    public:
        // Class methods
        DungeonCounter();
        DungeonCounter(int s, int a, int b, int c, int d, int e, int h, int doub);
        ~DungeonCounter();
    
        // Getters
        int getSDungeonCounter() const;
        int getADungeonCounter() const;
        int getBDungeonCounter() const;
        int getCDungeonCounter() const;
        int getDDungeonCounter() const;
        int getEDungeonCounter() const;
        int getHDungeonCounter() const;
        int getDoubleDungeonCounter() const;
    
        // Setters
        void setSDungeonCounter(int val);
        void setADungeonCounter(int val);
        void setBDungeonCounter(int val);
        void setCDungeonCounter(int val);
        void setDDungeonCounter(int val);
        void setEDungeonCounter(int val);
        void setHDungeonCounter(int val);
        void setDoubleDungeonCounter(int val);
};
    

class ConsumableItemCounter {
    private:
        int sObtainedCounter, aObtainedCounter, bObtainedCounter, cObtainedCounter, dObtainedCounter, eObtainedCounter;
        int sConsumedCounter, aConsumedCounter, bConsumedCounter, cConsumedCounter, dConsumedCounter, eConsumedCounter;
    
    public:
        ConsumableItemCounter();
        ConsumableItemCounter(int sObt, int aObt, int bObt, int cObt, int dObt, int eObt,
                              int sCon, int aCon, int bCon, int cCon, int dCon, int eCon);
        ~ConsumableItemCounter();
    
        // Getters
        int getSObtainedCounter() const;
        int getAObtainedCounter() const;
        int getBObtainedCounter() const;
        int getCObtainedCounter() const;
        int getDObtainedCounter() const;
        int getEObtainedCounter() const;
    
        int getSConsumedCounter() const;
        int getAConsumedCounter() const;
        int getBConsumedCounter() const;
        int getCConsumedCounter() const;
        int getDConsumedCounter() const;
        int getEConsumedCounter() const;
    
        // Setters
        void setSObtainedCounter(int val);
        void setAObtainedCounter(int val);
        void setBObtainedCounter(int val);
        void setCObtainedCounter(int val);
        void setDObtainedCounter(int val);
        void setEObtainedCounter(int val);
    
        void setSConsumedCounter(int val);
        void setAConsumedCounter(int val);
        void setBConsumedCounter(int val);
        void setCConsumedCounter(int val);
        void setDConsumedCounter(int val);
        void setEConsumedCounter(int val);
};
    

class EquipmentItemCounter {
private:
    map<int, int> levelThresholdCounter;
    int sObtainedCounter;
    int aObtainedCounter;
    int bObtainedCounter;
    int cObtainedCounter;
    int dObtainedCounter;
    int eObtainedCounter;

public:
    // Class methods
    EquipmentItemCounter();
    EquipmentItemCounter(int s, int a, int b, int c, int d, int e);
    ~EquipmentItemCounter();

    // Getters
    map<int, int>& getLevelThresholdCounter(); // acts as setter too
    int getSObtainedCounter() const;
    int getAObtainedCounter() const;
    int getBObtainedCounter() const;
    int getCObtainedCounter() const;
    int getDObtainedCounter() const;
    int getEObtainedCounter() const;

    // Setters
    void setSObtainedCounter(int val);
    void setAObtainedCounter(int val);
    void setBObtainedCounter(int val);
    void setCObtainedCounter(int val);
    void setDObtainedCounter(int val);
    void setEObtainedCounter(int val);
};

class GlobalCounter{
    private:
        DungeonCounter dungeonCounter;
        ConsumableItemCounter consumableCounter;
        EquipmentItemCounter equipmentCounter;
        map<string, int> mobKills;
    
    public:
        GlobalCounter();
        virtual ~GlobalCounter();

        // Getter and Setter
        DungeonCounter& getDungeonCounter();
        ConsumableItemCounter& getConsumableCounter();
        EquipmentItemCounter& getEquipmentCounter();
        map<string, int>& getMobKills();
};
        


#endif