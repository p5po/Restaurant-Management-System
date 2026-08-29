#include "../include/RestaurantSystem.h"
#include <iostream>
#include <fstream>
#include <iomanip>
#include <limits>

RestaurantSystem::RestaurantSystem() : nextOrderId(1001), filename("inventory_data.txt") {
    loadInventoryFromFile();
}

RestaurantSystem::~RestaurantSystem() {
    saveInventoryToFile();
}

void RestaurantSystem::loadInventoryFromFile() {
    std::ifstream inFile(filename);
    if (!inFile) {
        inventory.push_back(MenuItem(101, "Chicken Burger", 8.50, 20));
        inventory.push_back(MenuItem(102, "Beef Burger", 10.00, 15));
        inventory.push_back(MenuItem(103, "French Fries", 3.50, 4));
        inventory.push_back(MenuItem(104, "Soda Drink", 2.00, 30));
        saveInventoryToFile();
        return;
    }

    inventory.clear();
    int id, stock;
    std::string name;
    double price;

    while (inFile >> id) {
        inFile.ignore();
        std::getline(inFile, name, ',');
        inFile >> price;
        inFile.ignore();
        inFile >> stock;
        inventory.push_back(MenuItem(id, name, price, stock));
    }
    inFile.close();
}

void RestaurantSystem::saveInventoryToFile() {
    std::ofstream outFile(filename);
    if (!outFile) return;

    for (const auto& item : inventory) {
        outFile << item.getId() << "," 
                << item.getName() << "," 
                << item.getPrice() << "," 
                << item.getStock() << "\n";
    }
    outFile.close();
}

MenuItem* RestaurantSystem::findItemById(int id) {
    for (auto& item : inventory) {
        if (item.getId() == id) return &item;
    }
    return nullptr;
}

void RestaurantSystem::displayMenu() const {
    std::cout << "\n--------------------- CURRENT MENU & STOCK ---------------------\n";
    std::cout << std::left << std::setw(8) << "ID" << std::setw(25) << "Item Name" << std::setw(12) << "Price" << std::setw(10) << "Stock" << "Status\n";
    std::cout << "----------------------------------------------------------------\n";
    for (const auto& item : inventory) {
        item.displayRow();
    }
    std::cout << "----------------------------------------------------------------\n";
}

void RestaurantSystem::processNewOrder() {
    displayMenu();
    Order newOrder(nextOrderId++);

    while (true) {
        int itemId, quantity;
        std::cout << "\nEnter Item ID to order (or 0 to finish): ";
        if (!(std::cin >> itemId) || itemId == 0) break;

        MenuItem* item = findItemById(itemId);
        if (!item) {
            std::cout << "Item ID not found. Try again.\n";
            continue;
        }

        std::cout << "Enter quantity for [" << item->getName() << "]: ";
        std::cin >> quantity;

        if (quantity <= 0) {
            std::cout << "Invalid quantity.\n";
            continue;
        }

        if (item->reduceStock(quantity)) {
            newOrder.addItem(*item, quantity);
            std::cout << "Added " << quantity << "x " << item->getName() << " to order.\n";
        } else {
            std::cout << "Insufficient stock! Only " << item->getStock() << " available.\n";
        }
    }

    if (!newOrder.isEmpty()) {
        newOrder.printReceipt();
        newOrder.saveReceiptToFile();
        saveInventoryToFile();
        std::cout << "Order processed and receipt saved to file.\n";
    } else {
        std::cout << "Order cancelled or empty.\n";
    }
}

void RestaurantSystem::addInventoryItem() {
    int id, stock;
    std::string name;
    double price;

    std::cout << "\nEnter new Item ID: ";
    std::cin >> id;
    if (findItemById(id) != nullptr) {
        std::cout << "Item with this ID already exists!\n";
        return;
    }

    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    std::cout << "Enter Item Name: ";
    std::getline(std::cin, name);

    std::cout << "Enter Unit Price: ";
    std::cin >> price;

    std::cout << "Enter Initial Stock Quantity: ";
    std::cin >> stock;

    inventory.push_back(MenuItem(id, name, price, stock));
    saveInventoryToFile();
    std::cout << "Item added successfully!\n";
}

void RestaurantSystem::restockItem() {
    displayMenu();
    int id, qty;
    std::cout << "\nEnter Item ID to restock: ";
    std::cin >> id;

    MenuItem* item = findItemById(id);
    if (!item) {
        std::cout << "Item not found.\n";
        return;
    }

    std::cout << "Enter quantity to add: ";
    std::cin >> qty;
    if (qty > 0) {
        item->addStock(qty);
        saveInventoryToFile();
        std::cout << "Stock updated. Current stock: " << item->getStock() << "\n";
    } else {
        std::cout << "Invalid quantity.\n";
    }
}