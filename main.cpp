// Inventory Management System
// A console-based C++ project demonstrating OOP, STL, file handling,
// exception handling and input validation.

#include "Inventory.h"
#include <iostream>
#include <iomanip>
#include <limits>
#include <string>
#include <vector>

// ---------------------------------------------------------------------------
// Input validation helpers
// ---------------------------------------------------------------------------

// Reads an integer safely. Keeps asking until valid input is given.
int getValidatedInt(const std::string& prompt) {
    int value;
    while (true) {
        std::cout << prompt;
        if (std::cin >> value) {
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            return value;
        }
        std::cout << "Invalid input. Please enter a whole number.\n";
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }
}

// Reads a double safely.
double getValidatedDouble(const std::string& prompt) {
    double value;
    while (true) {
        std::cout << prompt;
        if (std::cin >> value) {
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            return value;
        }
        std::cout << "Invalid input. Please enter a number.\n";
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }
}

// Reads a non-empty line of text.
std::string getValidatedString(const std::string& prompt) {
    std::string value;
    while (true) {
        std::cout << prompt;
        std::getline(std::cin, value);
        if (!value.empty()) {
            return value;
        }
        std::cout << "Input cannot be empty. Please try again.\n";
    }
}

void printMenu() {
    std::cout << "\n========================================\n";
    std::cout << "        INVENTORY MANAGEMENT SYSTEM\n";
    std::cout << "========================================\n";
    std::cout << "1.  Add Product\n";
    std::cout << "2.  Display Products\n";
    std::cout << "3.  Search Product\n";
    std::cout << "4.  Update Product\n";
    std::cout << "5.  Delete Product\n";
    std::cout << "6.  Sort Products\n";
    std::cout << "7.  Increase Stock\n";
    std::cout << "8.  Decrease Stock\n";
    std::cout << "9.  Generate Bill\n";
    std::cout << "10. Low Stock Report\n";
    std::cout << "11. Save Data\n";
    std::cout << "12. Exit\n";
    std::cout << "----------------------------------------\n";
    std::cout << "Enter your choice: ";
}

void handleAddProduct(Inventory& inventory) {
    try {
        int id = getValidatedInt("Enter Product ID: ");
        std::string name = getValidatedString("Enter Product Name: ");
        std::string category = getValidatedString("Enter Category: ");
        double price = getValidatedDouble("Enter Price: ");
        int quantity = getValidatedInt("Enter Quantity: ");

        inventory.addProduct(id, name, category, price, quantity);
        std::cout << "Product added successfully.\n";
    } catch (const std::exception& e) {
        std::cout << "Error adding product: " << e.what() << "\n";
    }
}

void handleSearchProduct(Inventory& inventory) {
    std::cout << "Search by: 1. ID  2. Name  3. Category\n";
    int option = getValidatedInt("Enter your choice: ");
    try {
        std::vector<Product> results;
        if (option == 1) {
            int id = getValidatedInt("Enter Product ID: ");
            results = inventory.searchById(id);
        } else if (option == 2) {
            std::string name = getValidatedString("Enter Product Name (or part of it): ");
            results = inventory.searchByName(name);
        } else if (option == 3) {
            std::string category = getValidatedString("Enter Category (or part of it): ");
            results = inventory.searchByCategory(category);
        } else {
            std::cout << "Invalid choice.\n";
            return;
        }

        std::cout << std::left << std::setw(6) << "ID" << std::setw(20) << "Name"
                   << std::setw(15) << "Category" << std::setw(10) << "Price"
                   << std::setw(10) << "Quantity" << "\n";
        std::cout << std::string(61, '-') << "\n";
        for (const auto& p : results) {
            p.printRow();
        }
    } catch (const std::exception& e) {
        std::cout << "Search failed: " << e.what() << "\n";
    }
}

void handleUpdateProduct(Inventory& inventory) {
    try {
        int id = getValidatedInt("Enter Product ID to update: ");
        if (!inventory.productExists(id)) {
            std::cout << "Product ID " << id << " not found.\n";
            return;
        }
        std::string name = getValidatedString("Enter new Name: ");
        std::string category = getValidatedString("Enter new Category: ");
        double price = getValidatedDouble("Enter new Price: ");
        int quantity = getValidatedInt("Enter new Quantity: ");

        inventory.updateProduct(id, name, category, price, quantity);
        std::cout << "Product updated successfully.\n";
    } catch (const std::exception& e) {
        std::cout << "Error updating product: " << e.what() << "\n";
    }
}

void handleDeleteProduct(Inventory& inventory) {
    try {
        int id = getValidatedInt("Enter Product ID to delete: ");
        if (!inventory.productExists(id)) {
            std::cout << "Product ID " << id << " not found.\n";
            return;
        }
        std::string confirm = getValidatedString("Are you sure you want to delete this product? (y/n): ");
        if (confirm == "y" || confirm == "Y") {
            inventory.deleteProduct(id);
            std::cout << "Product deleted successfully.\n";
        } else {
            std::cout << "Deletion cancelled.\n";
        }
    } catch (const std::exception& e) {
        std::cout << "Error deleting product: " << e.what() << "\n";
    }
}

void handleSortProducts(Inventory& inventory) {
    std::cout << "Sort by: 1. ID  2. Name  3. Price  4. Quantity\n";
    int field = getValidatedInt("Enter your choice: ");
    std::cout << "Order: 1. Ascending  2. Descending\n";
    int order = getValidatedInt("Enter your choice: ");
    bool ascending = (order == 1);

    switch (field) {
        case 1: inventory.sortById(ascending); break;
        case 2: inventory.sortByName(ascending); break;
        case 3: inventory.sortByPrice(ascending); break;
        case 4: inventory.sortByQuantity(ascending); break;
        default:
            std::cout << "Invalid choice.\n";
            return;
    }
    std::cout << "Products sorted successfully.\n";
    inventory.displayAllProducts();
}

void handleIncreaseStock(Inventory& inventory) {
    try {
        int id = getValidatedInt("Enter Product ID: ");
        int amount = getValidatedInt("Enter amount to add: ");
        inventory.increaseStock(id, amount);
        std::cout << "Stock increased successfully.\n";
    } catch (const std::exception& e) {
        std::cout << "Error increasing stock: " << e.what() << "\n";
    }
}

void handleDecreaseStock(Inventory& inventory) {
    try {
        int id = getValidatedInt("Enter Product ID: ");
        int amount = getValidatedInt("Enter amount to remove: ");
        inventory.decreaseStock(id, amount);
        std::cout << "Stock decreased successfully.\n";
    } catch (const std::exception& e) {
        std::cout << "Error decreasing stock: " << e.what() << "\n";
    }
}

void handleLowStockReport(Inventory& inventory) {
    int threshold = getValidatedInt("Enter low stock threshold (e.g. 5): ");
    inventory.lowStockReport(threshold);
}

int main() {
    Inventory inventory("data/products.csv", "bills/bills.txt");

    try {
        inventory.loadFromFile();
    } catch (const std::exception& e) {
        std::cout << "Warning: could not fully load data (" << e.what() << ")\n";
    }

    bool running = true;
    while (running) {
        printMenu();
        int choice = getValidatedInt("");

        switch (choice) {
            case 1:
                handleAddProduct(inventory);
                break;
            case 2:
                inventory.displayAllProducts();
                break;
            case 3:
                handleSearchProduct(inventory);
                break;
            case 4:
                handleUpdateProduct(inventory);
                break;
            case 5:
                handleDeleteProduct(inventory);
                break;
            case 6:
                handleSortProducts(inventory);
                break;
            case 7:
                handleIncreaseStock(inventory);
                break;
            case 8:
                handleDecreaseStock(inventory);
                break;
            case 9:
                inventory.generateBill();
                break;
            case 10:
                handleLowStockReport(inventory);
                break;
            case 11:
                try {
                    inventory.saveToFile();
                    std::cout << "Data saved successfully.\n";
                } catch (const std::exception& e) {
                    std::cout << "Error saving data: " << e.what() << "\n";
                }
                break;
            case 12:
                try {
                    inventory.saveToFile();
                    std::cout << "Data saved. Exiting program. Goodbye!\n";
                } catch (const std::exception& e) {
                    std::cout << "Error saving data on exit: " << e.what() << "\n";
                }
                running = false;
                break;
            default:
                std::cout << "Invalid menu choice. Please enter a number between 1 and 12.\n";
        }
    }

    return 0;
}
