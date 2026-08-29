#include "../include/Order.h"
#include <iostream>
#include <fstream>
#include <iomanip>

Order::Order(int id, double tax) : orderId(id), taxRate(tax) {}

void Order::addItem(const MenuItem& item, int qty) {
    items.push_back({item, qty});
}

bool Order::isEmpty() const { return items.empty(); }

double Order::calculateSubtotal() const {
    double subtotal = 0.0;
    for (const auto& entry : items) {
        subtotal += entry.item.getPrice() * entry.quantity;
    }
    return subtotal;
}

double Order::calculateTax() const {
    return calculateSubtotal() * taxRate;
}

double Order::calculateTotal() const {
    return calculateSubtotal() + calculateTax();
}

void Order::printReceipt() const {
    std::cout << "\n========================================\n";
    std::cout << "            RECEIPT - ORDER #" << orderId << "\n";
    std::cout << "========================================\n";
    std::cout << std::left << std::setw(20) << "Item" << std::setw(8) << "Qty" << std::setw(10) << "Price" << std::setw(10) << "Total" << "\n";
    std::cout << "----------------------------------------\n";
    for (const auto& entry : items) {
        double lineTotal = entry.item.getPrice() * entry.quantity;
        std::cout << std::left << std::setw(20) << entry.item.getName()
                  << std::setw(8) << entry.quantity
                  << "$" << std::setw(9) << std::fixed << std::setprecision(2) << entry.item.getPrice()
                  << "$" << std::setw(9) << lineTotal << "\n";
    }
    std::cout << "----------------------------------------\n";
    std::cout << std::left << std::setw(28) << "Subtotal:" << "$" << calculateSubtotal() << "\n";
    std::cout << std::left << std::setw(28) << "Tax (15%):" << "$" << calculateTax() << "\n";
    std::cout << std::left << std::setw(28) << "Grand Total:" << "$" << calculateTotal() << "\n";
    std::cout << "========================================\n\n";
}

void Order::saveReceiptToFile() const {
    std::ofstream outFile("receipt_order_" + std::to_string(orderId) + ".txt");
    if (!outFile) return;

    outFile << "========================================\n";
    outFile << "            RECEIPT - ORDER #" << orderId << "\n";
    outFile << "========================================\n";
    outFile << std::left << std::setw(20) << "Item" << std::setw(8) << "Qty" << std::setw(10) << "Price" << std::setw(10) << "Total" << "\n";
    outFile << "----------------------------------------\n";
    for (const auto& entry : items) {
        double lineTotal = entry.item.getPrice() * entry.quantity;
        outFile << std::left << std::setw(20) << entry.item.getName()
                << std::setw(8) << entry.quantity
                << "$" << std::setw(9) << std::fixed << std::setprecision(2) << entry.item.getPrice()
                << "$" << std::setw(9) << lineTotal << "\n";
    }
    outFile << "----------------------------------------\n";
    outFile << std::left << std::setw(28) << "Subtotal:" << "$" << calculateSubtotal() << "\n";
    outFile << std::left << std::setw(28) << "Tax (15%):" << "$" << calculateTax() << "\n";
    outFile << std::left << std::setw(28) << "Grand Total:" << "$" << calculateTotal() << "\n";
    outFile << "========================================\n";
    outFile.close();
}