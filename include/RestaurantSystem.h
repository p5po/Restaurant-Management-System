#ifndef RESTAURANTSYSTEM_H
#define RESTAURANTSYSTEM_H

#include <vector>
#include <string>
#include "MenuItem.h"
#include "Order.h"

class RestaurantSystem {
private:
    std::vector<MenuItem> inventory;
    int nextOrderId;
    const std::string filename;

    void loadInventoryFromFile();
    void saveInventoryToFile();
    MenuItem* findItemById(int id);

public:
    RestaurantSystem();
    ~RestaurantSystem();

    void displayMenu() const;
    void processNewOrder();
    void addInventoryItem();
    void restockItem();
};

#endif