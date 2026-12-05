#ifndef INVENTORY_H
#define INVENTORY_H

#include "Product.h"
#include <vector>
#include <map>
#include <string>

// Manages the full collection of products: add, search, update, delete,
// sort, stock management, billing, reporting and file persistence.
class Inventory {
private:
    std::vector<Product> products;

    // Maps a product ID -> true if that ID is currently in use.
    // Used for fast duplicate-ID checks (demonstrates std::map usage).
    std::map<int, bool> idRegistry;

    std::string dataFile;
    std::string billFile;

    // Returns the index of a product in 'products' by ID, or -1 if not found.
    int findIndexById(int id) const;

public:
    Inventory(const std::string& dataFile = "data/products.csv",
              const std::string& billFile = "bills/bills.txt");

    // ---------- File handling ----------
    void loadFromFile();
    void saveToFile() const;

    // ---------- CRUD ----------
    void addProduct(int id, const std::string& name, const std::string& category,
                     double price, int quantity);
    void displayAllProducts() const;
    void updateProduct(int id, const std::string& name, const std::string& category,
                        double price, int quantity);
    void deleteProduct(int id); // throws if product not found

    // ---------- Search ----------
    // Each of these returns the matching products so the caller decides how
    // to display them. Throws std::runtime_error if nothing is found.
    std::vector<Product> searchById(int id) const;
    std::vector<Product> searchByName(const std::string& keyword) const;
    std::vector<Product> searchByCategory(const std::string& keyword) const;

    // ---------- Sorting ----------
    void sortById(bool ascending);
    void sortByName(bool ascending);
    void sortByPrice(bool ascending);
    void sortByQuantity(bool ascending);

    // ---------- Stock management ----------
    void increaseStock(int id, int amount);
    void decreaseStock(int id, int amount);

    // ---------- Billing ----------
    // Handles the full interactive billing flow (menu-driven), and appends
    // the finished bill to the bill file.
    void generateBill();

    // ---------- Reporting ----------
    void lowStockReport(int threshold) const;

    // ---------- Helpers ----------
    bool isEmpty() const;
    bool productExists(int id) const;
};

#endif // INVENTORY_H
