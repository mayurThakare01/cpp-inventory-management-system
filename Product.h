#ifndef PRODUCT_H
#define PRODUCT_H

#include <string>

// Represents a single item in the inventory.
// Encapsulation: all data members are private and can only be
// changed through validated setter functions.
class Product {
private:
    int id;
    std::string name;
    std::string category;
    double price;
    int quantity;

public:
    // Default constructor (needed so Product can be stored in std::vector easily)
    Product();

    // Parameterized constructor
    Product(int id, const std::string& name, const std::string& category,
            double price, int quantity);

    // ---------- Getters ----------
    int getId() const;
    std::string getName() const;
    std::string getCategory() const;
    double getPrice() const;
    int getQuantity() const;

    // ---------- Setters (validate before changing state) ----------
    void setName(const std::string& newName);
    void setCategory(const std::string& newCategory);
    void setPrice(double newPrice);
    void setQuantity(int newQuantity);

    // ---------- Stock helpers ----------
    void increaseQuantity(int amount);
    void decreaseQuantity(int amount); // throws if amount > current quantity

    // ---------- File handling helpers ----------
    // Converts this product into one CSV line: id,name,category,price,quantity
    std::string toCSV() const;

    // Builds a Product object back from a CSV line. Throws std::runtime_error
    // if the line is malformed.
    static Product fromCSV(const std::string& line);

    // ---------- Display ----------
    void printRow() const; // prints one formatted table row
};

#endif // PRODUCT_H
