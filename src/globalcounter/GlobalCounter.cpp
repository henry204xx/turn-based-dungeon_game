#include "../../include/GlobalCounter.hpp"

// ---------------- GlobalCounter ----------------

GlobalCounter::GlobalCounter(){
    dungeonCounter = DungeonCounter();
    consumableCounter = ConsumableItemCounter();
    equipmentCounter = EquipmentItemCounter();
}

GlobalCounter::~GlobalCounter(){}

DungeonCounter& GlobalCounter::getDungeonCounter(){ return this->dungeonCounter;}
ConsumableItemCounter& GlobalCounter::getConsumableCounter(){ return this->consumableCounter;}
EquipmentItemCounter& GlobalCounter::getEquipmentCounter(){return this->equipmentCounter;}
map<string, int>& GlobalCounter::getMobKills(){return mobKills;}

// ---------------- DungeonCounter ----------------

DungeonCounter::DungeonCounter()
    : sDungeonCounter(0), aDungeonCounter(0), bDungeonCounter(0), cDungeonCounter(0),
      dDungeonCounter(0), eDungeonCounter(0), hDungeonCounter(0), doubleDungeonCounter(0) {}

DungeonCounter::DungeonCounter(int s, int a, int b, int c, int d, int e, int h, int doub)
    : sDungeonCounter(s), aDungeonCounter(a), bDungeonCounter(b), cDungeonCounter(c),
      dDungeonCounter(d), eDungeonCounter(e), hDungeonCounter(h), doubleDungeonCounter(doub) {}

DungeonCounter::~DungeonCounter() {}

// Getters
int DungeonCounter::getSDungeonCounter() const { return sDungeonCounter; }
int DungeonCounter::getADungeonCounter() const { return aDungeonCounter; }
int DungeonCounter::getBDungeonCounter() const { return bDungeonCounter; }
int DungeonCounter::getCDungeonCounter() const { return cDungeonCounter; }
int DungeonCounter::getDDungeonCounter() const { return dDungeonCounter; }
int DungeonCounter::getEDungeonCounter() const { return eDungeonCounter; }
int DungeonCounter::getHDungeonCounter() const { return hDungeonCounter; }
int DungeonCounter::getDoubleDungeonCounter() const { return doubleDungeonCounter; }

// Setters
void DungeonCounter::setSDungeonCounter(int val) { sDungeonCounter = val; }
void DungeonCounter::setADungeonCounter(int val) { aDungeonCounter = val; }
void DungeonCounter::setBDungeonCounter(int val) { bDungeonCounter = val; }
void DungeonCounter::setCDungeonCounter(int val) { cDungeonCounter = val; }
void DungeonCounter::setDDungeonCounter(int val) { dDungeonCounter = val; }
void DungeonCounter::setEDungeonCounter(int val) { eDungeonCounter = val; }
void DungeonCounter::setHDungeonCounter(int val) { hDungeonCounter = val; }
void DungeonCounter::setDoubleDungeonCounter(int val) { doubleDungeonCounter = val; }

/////////////////////////////////////////////////////////

// ---------------- ConsumableItemCounter ----------------

ConsumableItemCounter::ConsumableItemCounter()
    : sObtainedCounter(0), aObtainedCounter(0), bObtainedCounter(0), cObtainedCounter(0),
      dObtainedCounter(0), eObtainedCounter(0),
      sConsumedCounter(0), aConsumedCounter(0), bConsumedCounter(0), cConsumedCounter(0),
      dConsumedCounter(0), eConsumedCounter(0) {}

ConsumableItemCounter::ConsumableItemCounter(
    int sObt, int aObt, int bObt, int cObt, int dObt, int eObt,
    int sCon, int aCon, int bCon, int cCon, int dCon, int eCon)
    : sObtainedCounter(sObt), aObtainedCounter(aObt), bObtainedCounter(bObt), cObtainedCounter(cObt),
      dObtainedCounter(dObt), eObtainedCounter(eObt),
      sConsumedCounter(sCon), aConsumedCounter(aCon), bConsumedCounter(bCon), cConsumedCounter(cCon),
      dConsumedCounter(dCon), eConsumedCounter(eCon) {}

ConsumableItemCounter::~ConsumableItemCounter() {}

// Getters
int ConsumableItemCounter::getSObtainedCounter() const { return sObtainedCounter; }
int ConsumableItemCounter::getAObtainedCounter() const { return aObtainedCounter; }
int ConsumableItemCounter::getBObtainedCounter() const { return bObtainedCounter; }
int ConsumableItemCounter::getCObtainedCounter() const { return cObtainedCounter; }
int ConsumableItemCounter::getDObtainedCounter() const { return dObtainedCounter; }
int ConsumableItemCounter::getEObtainedCounter() const { return eObtainedCounter; }

int ConsumableItemCounter::getSConsumedCounter() const { return sConsumedCounter; }
int ConsumableItemCounter::getAConsumedCounter() const { return aConsumedCounter; }
int ConsumableItemCounter::getBConsumedCounter() const { return bConsumedCounter; }
int ConsumableItemCounter::getCConsumedCounter() const { return cConsumedCounter; }
int ConsumableItemCounter::getDConsumedCounter() const { return dConsumedCounter; }
int ConsumableItemCounter::getEConsumedCounter() const { return eConsumedCounter; }

// Setters
void ConsumableItemCounter::setSObtainedCounter(int val) { sObtainedCounter = val; }
void ConsumableItemCounter::setAObtainedCounter(int val) { aObtainedCounter = val; }
void ConsumableItemCounter::setBObtainedCounter(int val) { bObtainedCounter = val; }
void ConsumableItemCounter::setCObtainedCounter(int val) { cObtainedCounter = val; }
void ConsumableItemCounter::setDObtainedCounter(int val) { dObtainedCounter = val; }
void ConsumableItemCounter::setEObtainedCounter(int val) { eObtainedCounter = val; }

void ConsumableItemCounter::setSConsumedCounter(int val) { sConsumedCounter = val; }
void ConsumableItemCounter::setAConsumedCounter(int val) { aConsumedCounter = val; }
void ConsumableItemCounter::setBConsumedCounter(int val) { bConsumedCounter = val; }
void ConsumableItemCounter::setCConsumedCounter(int val) { cConsumedCounter = val; }
void ConsumableItemCounter::setDConsumedCounter(int val) { dConsumedCounter = val; }
void ConsumableItemCounter::setEConsumedCounter(int val) { eConsumedCounter = val; }

/////////////////////////////////////////////////////////

// ---------------- EquipmentItemCounter ----------------

EquipmentItemCounter::EquipmentItemCounter()
    : sObtainedCounter(0), aObtainedCounter(0), bObtainedCounter(0), cObtainedCounter(0),
      dObtainedCounter(0), eObtainedCounter(0) {}

EquipmentItemCounter::EquipmentItemCounter(int s, int a, int b, int c, int d, int e)
    : sObtainedCounter(s), aObtainedCounter(a), bObtainedCounter(b), cObtainedCounter(c),
      dObtainedCounter(d), eObtainedCounter(e) {}

EquipmentItemCounter::~EquipmentItemCounter() {}

// Getters
map<int, int>& EquipmentItemCounter::getLevelThresholdCounter() { return levelThresholdCounter; }
int EquipmentItemCounter::getSObtainedCounter() const { return sObtainedCounter; }
int EquipmentItemCounter::getAObtainedCounter() const { return aObtainedCounter; }
int EquipmentItemCounter::getBObtainedCounter() const { return bObtainedCounter; }
int EquipmentItemCounter::getCObtainedCounter() const { return cObtainedCounter; }
int EquipmentItemCounter::getDObtainedCounter() const { return dObtainedCounter; }
int EquipmentItemCounter::getEObtainedCounter() const { return eObtainedCounter; }

// Setters
void EquipmentItemCounter::setSObtainedCounter(int val) { sObtainedCounter = val; }
void EquipmentItemCounter::setAObtainedCounter(int val) { aObtainedCounter = val; }
void EquipmentItemCounter::setBObtainedCounter(int val) { bObtainedCounter = val; }
void EquipmentItemCounter::setCObtainedCounter(int val) { cObtainedCounter = val; }
void EquipmentItemCounter::setDObtainedCounter(int val) { dObtainedCounter = val; }
void EquipmentItemCounter::setEObtainedCounter(int val) { eObtainedCounter = val; }
