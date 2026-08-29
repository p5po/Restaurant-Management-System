#ifndef ORDER_H
#define ORDER_H

#include <vector>
#include <string>
#include "MenuItem.h"

struct OrderItem {
    MenuItem item;
    int quantity;
};

class Order {
private:
    int orderId;
    std::vector<OrderItem> items;
    double taxRate;

public:
    Order(int id, double tax = 0.15);

    void addItem(const MenuItem& item, int qty);
    bool isEmpty() const;
    double calculateSubtotal() const;
    double calculateTax() const;
    double calculateTotal() const;
    void printReceipt() const;
    void saveReceiptToFile() const;
};

#endif