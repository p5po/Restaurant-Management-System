#include "../include/RestaurantSystem.h"
#include <iostream>
#include <limits>

int main() {
    RestaurantSystem sys;
    int choice = 0;

    while (true) {
        std::cout << "\n========================================\n";
        std::cout << "      RESTAURANT MANAGEMENT SYSTEM      \n";
        std::cout << "========================================\n";
        std::cout << "1. View Menu & Inventory\n";
        std::cout << "2. Create New Order & Bill\n";
        std::cout << "3. Restock Existing Item\n";
        std::cout << "4. Add New Item to Menu\n";
        std::cout << "5. Exit\n";
        std::cout << "Enter your choice (1-5): ";

        if (!(std::cin >> choice)) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Invalid input. Please enter a number.\n";
            continue;
        }

        switch (choice) {
            case 1:
                sys.displayMenu();
                break;
            case 2:
                sys.processNewOrder();
                break;
            case 3:
                sys.restockItem();
                break;
            case 4:
                sys.addInventoryItem();
                break;
            case 5:
                std::cout << "Exiting system. Data saved.\n";
                return 0;
            default:
                std::cout << "Invalid choice. Please select from 1 to 5.\n";
        }
    }

    return 0;
}