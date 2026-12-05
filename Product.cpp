#include "Product.h"
#include <sstream>
#include <stdexcept>
#include <iostream>
#include <iomanip>

Product::Product() : id(0), name(""), category(""), price(0.0), quantity(0) {}

Product::Product(int id, const std::string& name, const std::string& category,
                  double price, int quantity) {
    this->id = id; // Product ID does not change after creation
    setName(name);
    setCategory(category);
    setPrice(price);
    setQuantity(quantity);
}

// ---------- Getters ----------
int Product::getId() const { return id; }
std::string Product::getName() const { return name; }
std::string Product::getCategory() const { return category; }
double Product::getPrice() const { return price; }
int Product::getQuantity() const { return quantity; }

// ---------- Setters ----------
void Product::setName(const std::string& newName) {
    if (newName.empty()) {
        throw std::invalid_argument("Product name cannot be empty.");
    }
    name = newName;
}

void Product::setCategory(const std::string& newCategory) {
    if (newCategory.empty()) {
        throw std::invalid_argument("Category cannot be empty.");
    }
    category = newCategory;
}

void Product::setPrice(double newPrice) {
    if (newPrice < 0) {
        throw std::invalid_argument("Price cannot be negative.");
    }
    price = newPrice;
}

void Product::setQuantity(int newQuantity) {
    if (newQuantity < 0) {
        throw std::invalid_argument("Quantity cannot be negative.");
    }
    quantity = newQuantity;
}

// ---------- Stock helpers ----------
void Product::increaseQuantity(int amount) {
    if (amount <= 0) {
        throw std::invalid_argument("Increase amount must be positive.");
    }
    quantity += amount;
}

void Product::decreaseQuantity(int amount) {
    if (amount <= 0) {
        throw std::invalid_argument("Decrease amount must be positive.");
    }
    if (amount > quantity) {
        throw std::runtime_error("Insufficient stock for product ID " + std::to_string(id) +
                                  ". Available: " + std::to_string(quantity));
    }
    quantity -= amount;
}

// ---------- File handling ----------
// NOTE: This is a beginner-friendly CSV format. It assumes product name and
// category do not contain commas, which is fine for a student project.
std::string Product::toCSV() const {
    std::ostringstream out;
    out << id << "," << name << "," << category << "," << price << "," << quantity;
    return out.str();
}

Product Product::fromCSV(const std::string& line) {
    std::stringstream ss(line);
    std::string idStr, name, category, priceStr, quantityStr;

    if (!std::getline(ss, idStr, ',') ||
        !std::getline(ss, name, ',') ||
        !std::getline(ss, category, ',') ||
        !std::getline(ss, priceStr, ',') ||
        !std::getline(ss, quantityStr, ',')) {
        throw std::runtime_error("Malformed line in data file: " + line);
    }

    try {
        int id = std::stoi(idStr);
        double price = std::stod(priceStr);
        int quantity = std::stoi(quantityStr);
        return Product(id, name, category, price, quantity);
    } catch (const std::exception&) {
        throw std::runtime_error("Malformed numeric data in line: " + line);
    }
}

// ---------- Display ----------
void Product::printRow() const {
    std::cout << std::left
               << std::setw(6)  << id
               << std::setw(20) << name
               << std::setw(15) << category
               << std::setw(10) << std::fixed << std::setprecision(2) << price
               << std::setw(10) << quantity
               << "\n";
}
