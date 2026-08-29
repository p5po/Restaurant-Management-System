#ifndef MENUITEM_H
#define MENUITEM_H

#include <string>

class MenuItem {
private:
    int id;
    std::string name;
    double price;
    int stockQuantity;

public:
    MenuItem();
    MenuItem(int id, std::string name, double price, int stock);

    int getId() const;
    std::string getName() const;
    double getPrice() const;
    int getStock() const;

    void setPrice(double newPrice);
    void addStock(int qty);
    bool reduceStock(int qty);
    void displayRow() const;
};

#endif