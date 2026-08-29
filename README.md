# 🍽️ Restaurant Management System (C++)

A robust, console-based Restaurant Management System built in modern C++ utilizing Object-Oriented Programming (OOP) principles, modular architecture, and file-based data persistence.

## 🚀 Key Features

- **Menu & Inventory Tracking:** Live stock management with automated low-stock warnings (`< 5` units).
- **Dynamic Order Processing:** Cart-based item addition with real-time stock verification.
- **Automated Billing Pipeline:** Calculates line totals, sub-totals, and 15% VAT, exporting receipts as `.txt` files.
- **Data Persistence:** Automatic flat-file serialization and loading of menu and stock state.

## 🛠️ Architecture & Concepts

- **Language:** C++ (C++17 standard)
- **OOP Concepts:** Encapsulation, Modular Architecture, Separation of Concerns.
- **Data Handling:** Standard Template Library (`std::vector`, `std::string`).
- **File I/O:** `std::ifstream` and `std::ofstream` for data persistence.

## 💻 Build & Run

### Using Makefile:
```bash
make
./restaurant_system