#include "Inventory.h"
#include <algorithm>
#include <fstream>
#include <iostream>
#include <iomanip>
#include <stdexcept>
#include <limits>
#include <ctime>

Inventory::Inventory(const std::string& dataFile, const std::string& billFile)
    : dataFile(dataFile), billFile(billFile) {}

// ---------------------------------------------------------------------------
// File handling
// ---------------------------------------------------------------------------
void Inventory::loadFromFile() {
    std::ifstream in(dataFile);
    if (!in.is_open()) {
        // Not an error: on first run the data file simply doesn't exist yet.
        std::cout << "No existing data file found. Starting with an empty inventory.\n";
        return;
    }

    std::string line;
    int lineNumber = 0;
    int loadedCount = 0;
    while (std::getline(in, line)) {
        lineNumber++;
        if (line.empty()) continue;
        try {
            Product p = Product::fromCSV(line);
            products.push_back(p);
            idRegistry[p.getId()] = true;
            loadedCount++;
        } catch (const std::exception& e) {
            // Skip bad lines instead of crashing the whole program.
            std::cout << "Warning: skipped bad line " << lineNumber
                       << " in data file (" << e.what() << ")\n";
        }
    }
    in.close();
    std::cout << "Loaded " << loadedCount << " product(s) from " << dataFile << "\n";
}

void Inventory::saveToFile() const {
    std::ofstream out(dataFile);
    if (!out.is_open()) {
        throw std::runtime_error("Could not open data file for saving: " + dataFile);
    }
    for (const auto& p : products) {
        out << p.toCSV() << "\n";
    }
    out.close();
}

// ---------------------------------------------------------------------------
// Private helper
// ---------------------------------------------------------------------------
int Inventory::findIndexById(int id) const {
    for (size_t i = 0; i < products.size(); i++) {
        if (products[i].getId() == id) {
            return static_cast<int>(i);
        }
    }
    return -1;
}

bool Inventory::productExists(int id) const {
    return idRegistry.find(id) != idRegistry.end();
}

bool Inventory::isEmpty() const {
    return products.empty();
}

// ---------------------------------------------------------------------------
// CRUD
// ---------------------------------------------------------------------------
void Inventory::addProduct(int id, const std::string& name, const std::string& category,
                            double price, int quantity) {
    if (productExists(id)) {
        throw std::runtime_error("Product ID " + std::to_string(id) + " already exists.");
    }
    // Product constructor validates name/category/price/quantity and throws
    // std::invalid_argument if something is wrong.
    Product p(id, name, category, price, quantity);
    products.push_back(p);
    idRegistry[id] = true;
}

void Inventory::displayAllProducts() const {
    if (isEmpty()) {
        std::cout << "Inventory is empty.\n";
        return;
    }
    std::cout << std::left
               << std::setw(6)  << "ID"
               << std::setw(20) << "Name"
               << std::setw(15) << "Category"
               << std::setw(10) << "Price"
               << std::setw(10) << "Quantity"
               << "\n";
    std::cout << std::string(61, '-') << "\n";
    for (const auto& p : products) {
        p.printRow();
    }
}

void Inventory::updateProduct(int id, const std::string& name, const std::string& category,
                               double price, int quantity) {
    int index = findIndexById(id);
    if (index == -1) {
        throw std::runtime_error("Product ID " + std::to_string(id) + " not found.");
    }
    // Product ID itself never changes here, so there is no risk of creating
    // a duplicate ID through an update.
    products[index].setName(name);
    products[index].setCategory(category);
    products[index].setPrice(price);
    products[index].setQuantity(quantity);
}

void Inventory::deleteProduct(int id) {
    int index = findIndexById(id);
    if (index == -1) {
        throw std::runtime_error("Product ID " + std::to_string(id) + " not found.");
    }
    products.erase(products.begin() + index);
    idRegistry.erase(id);
}

// ---------------------------------------------------------------------------
// Search
// ---------------------------------------------------------------------------
std::vector<Product> Inventory::searchById(int id) const {
    std::vector<Product> result;
    int index = findIndexById(id);
    if (index == -1) {
        throw std::runtime_error("Product ID " + std::to_string(id) + " not found.");
    }
    result.push_back(products[index]);
    return result;
}

std::vector<Product> Inventory::searchByName(const std::string& keyword) const {
    std::vector<Product> result;
    for (const auto& p : products) {
        // Case-sensitive substring match keeps this simple for a beginner project.
        if (p.getName().find(keyword) != std::string::npos) {
            result.push_back(p);
        }
    }
    if (result.empty()) {
        throw std::runtime_error("No product found with name containing '" + keyword + "'.");
    }
    return result;
}

std::vector<Product> Inventory::searchByCategory(const std::string& keyword) const {
    std::vector<Product> result;
    for (const auto& p : products) {
        if (p.getCategory().find(keyword) != std::string::npos) {
            result.push_back(p);
        }
    }
    if (result.empty()) {
        throw std::runtime_error("No product found in category containing '" + keyword + "'.");
    }
    return result;
}

// ---------------------------------------------------------------------------
// Sorting (uses STL std::sort with lambda comparators)
// ---------------------------------------------------------------------------
void Inventory::sortById(bool ascending) {
    std::sort(products.begin(), products.end(), [ascending](const Product& a, const Product& b) {
        return ascending ? a.getId() < b.getId() : a.getId() > b.getId();
    });
}

void Inventory::sortByName(bool ascending) {
    std::sort(products.begin(), products.end(), [ascending](const Product& a, const Product& b) {
        return ascending ? a.getName() < b.getName() : a.getName() > b.getName();
    });
}

void Inventory::sortByPrice(bool ascending) {
    std::sort(products.begin(), products.end(), [ascending](const Product& a, const Product& b) {
        return ascending ? a.getPrice() < b.getPrice() : a.getPrice() > b.getPrice();
    });
}

void Inventory::sortByQuantity(bool ascending) {
    std::sort(products.begin(), products.end(), [ascending](const Product& a, const Product& b) {
        return ascending ? a.getQuantity() < b.getQuantity() : a.getQuantity() > b.getQuantity();
    });
}

// ---------------------------------------------------------------------------
// Stock management
// ---------------------------------------------------------------------------
void Inventory::increaseStock(int id, int amount) {
    int index = findIndexById(id);
    if (index == -1) {
        throw std::runtime_error("Product ID " + std::to_string(id) + " not found.");
    }
    products[index].increaseQuantity(amount);
}

void Inventory::decreaseStock(int id, int amount) {
    int index = findIndexById(id);
    if (index == -1) {
        throw std::runtime_error("Product ID " + std::to_string(id) + " not found.");
    }
    products[index].decreaseQuantity(amount); // throws if insufficient stock
}

// ---------------------------------------------------------------------------
// Billing
// ---------------------------------------------------------------------------
void Inventory::generateBill() {
    if (isEmpty()) {
        std::cout << "Inventory is empty. Nothing to bill.\n";
        return;
    }

    struct BillLine {
        int id;
        std::string name;
        int quantity;
        double unitPrice;
        double lineTotal;
    };

    std::vector<BillLine> lines;
    bool addingMore = true;

    while (addingMore) {
        std::cout << "\nEnter Product ID to add to bill: ";
        int id;
        if (!(std::cin >> id)) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Invalid input. Please enter a numeric Product ID.\n";
            continue;
        }

        int index = findIndexById(id);
        if (index == -1) {
            std::cout << "Product ID " << id << " not found. Try again.\n";
            continue;
        }

        std::cout << "Enter quantity to purchase: ";
        int qty;
        if (!(std::cin >> qty)) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Invalid input. Please enter a numeric quantity.\n";
            continue;
        }

        try {
            // This will throw std::runtime_error if stock is insufficient,
            // which is caught below without losing the rest of the bill.
            products[index].decreaseQuantity(qty);
            BillLine line;
            line.id = products[index].getId();
            line.name = products[index].getName();
            line.quantity = qty;
            line.unitPrice = products[index].getPrice();
            line.lineTotal = line.unitPrice * qty;
            lines.push_back(line);
            std::cout << "Added: " << line.name << " x " << qty
                       << " = " << std::fixed << std::setprecision(2) << line.lineTotal << "\n";
        } catch (const std::exception& e) {
            std::cout << "Could not add item: " << e.what() << "\n";
        }

        std::cout << "Add another product to this bill? (y/n): ";
        char choice;
        std::cin >> choice;
        if (choice == 'n' || choice == 'N') {
            addingMore = false;
        }
    }

    if (lines.empty()) {
        std::cout << "No items were billed.\n";
        return;
    }

    double subtotal = 0.0;
    for (const auto& line : lines) subtotal += line.lineTotal;

    const double TAX_RATE = 0.05; // simple flat 5% tax
    double tax = subtotal * TAX_RATE;
    double finalTotal = subtotal + tax;

    std::cout << "\n----- BILL SUMMARY -----\n";
    std::cout << std::left << std::setw(20) << "Product" << std::setw(10) << "Qty"
               << std::setw(12) << "Unit Price" << "Line Total\n";
    for (const auto& line : lines) {
        std::cout << std::left << std::setw(20) << line.name << std::setw(10) << line.quantity
                   << std::setw(12) << std::fixed << std::setprecision(2) << line.unitPrice
                   << line.lineTotal << "\n";
    }
    std::cout << "Subtotal: " << subtotal << "\n";
    std::cout << "Tax (5%): " << tax << "\n";
    std::cout << "Final Total: " << finalTotal << "\n";
    std::cout << "-------------------------\n";

    // Save the bill to the bill file (append mode) so past bills are kept.
    std::ofstream out(billFile, std::ios::app);
    if (out.is_open()) {
        std::time_t now = std::time(nullptr);
        out << "Bill generated on: " << std::asctime(std::localtime(&now));
        for (const auto& line : lines) {
            out << line.id << "," << line.name << "," << line.quantity << ","
                << line.unitPrice << "," << line.lineTotal << "\n";
        }
        out << "Subtotal," << subtotal << "\n";
        out << "Tax," << tax << "\n";
        out << "Total," << finalTotal << "\n";
        out << "----------------------------------------\n";
        out.close();
    } else {
        std::cout << "Warning: could not save bill to file (" << billFile << ").\n";
    }
}

// ---------------------------------------------------------------------------
// Reporting
// ---------------------------------------------------------------------------
void Inventory::lowStockReport(int threshold) const {
    bool found = false;
    std::cout << "\nProducts with quantity below " << threshold << ":\n";
    std::cout << std::left
               << std::setw(6)  << "ID"
               << std::setw(20) << "Name"
               << std::setw(15) << "Category"
               << std::setw(10) << "Price"
               << std::setw(10) << "Quantity"
               << "\n";
    std::cout << std::string(61, '-') << "\n";
    for (const auto& p : products) {
        if (p.getQuantity() < threshold) {
            p.printRow();
            found = true;
        }
    }
    if (!found) {
        std::cout << "No low-stock products found.\n";
    }
}
