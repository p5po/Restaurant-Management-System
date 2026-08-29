#include "../include/MenuItem.h"
#include <iostream>
#include <iomanip>

MenuItem::MenuItem() : id(0), name(""), price(0.0), stockQuantity(0) {}

MenuItem::MenuItem(int id, std::string name, double price, int stock)
    : id(id), name(name), price(price), stockQuantity(stock) {}

int MenuItem::getId() const { return id; }
std::string MenuItem::getName() const { return name; }
double MenuItem::getPrice() const { return price; }
int MenuItem::getStock() const { return stockQuantity; }

void MenuItem::setPrice(double newPrice) { price = newPrice; }
void MenuItem::addStock(int qty) { stockQuantity += qty; }

bool MenuItem::reduceStock(int qty) {
    if (stockQuantity >= qty) {
        stockQuantity -= qty;
        return true;
    }
    return false;
}

void MenuItem::displayRow() const {
    std::cout << std::left << std::setw(8) << id 
              << std::setw(25) << name 
              << "$" << std::setw(11) << std::fixed << std::setprecision(2) << price 
              << std::setw(10) << stockQuantity;
    if (stockQuantity < 5) {
        std::cout << " [LOW STOCK]";
    }
    std::cout << "\n";
}