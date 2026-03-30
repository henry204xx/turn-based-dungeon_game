#include "../../include/ShopItem.hpp"
using namespace std;

ShopItem::ShopItem() : item(nullptr), price(0), stock(0) {}

// Parameterized Constructor
ShopItem::ShopItem(IItem* i, int pr, int st) : item(i), price(pr), stock(st) {}

// Copy Constructor
ShopItem::ShopItem(const ShopItem& other) {
    item = other.item; 
    price = other.price;
    stock = other.stock;
}

// Destructor
ShopItem::~ShopItem() {}

// Getters
IItem* ShopItem::getShopItem() const {
    return item;
}

int ShopItem::getShopItemPrice() const {
    return price;
}

int ShopItem::getShopItemStock() const {
    return stock;
}

// Setters
void ShopItem::setShopItem(IItem* item) {
    this->item = item;
}

void ShopItem::setShopItemPrice(int p) {
    price = p;
}

void ShopItem::setShopItemStock(int s) {
    stock = s;
}

void ShopItem::display(){
    cout << "[" << item->getItemID() << "] " <<  item->getItemName() << " - Price: " <<  price  << " - Stock: " <<  stock  << endl;
}