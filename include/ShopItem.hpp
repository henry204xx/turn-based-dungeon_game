#ifndef SHOPITEM_HPP
#define SHOPITEM_HPP

#include <string>
#include <iostream>
#include "IItem.hpp"
using namespace std;

class ShopItem{
    private:
        IItem* item;
        int price;
        int stock;

    public:
        // Class methods
        ShopItem();
        ShopItem(IItem* item, int pr, int st);
        ShopItem(const ShopItem& other);
        ~ShopItem();

        // Getter
        IItem* getShopItem() const;
        int getShopItemPrice() const;
        int getShopItemStock() const;

        // Setter
        void setShopItem(IItem* item);
        void setShopItemPrice(int p);
        void setShopItemStock(int s);

        void display();
};

#endif