#include "Product.h"
#include <iostream>
#include <iomanip>

Product::Product(int id, std::string n, double p, int q, std::string cat, std::string desc)
    : productID(id), name(n), price(p), quantity(q), category(cat), description(desc) {}

void Product::updateStock(int newQuantity) {
    quantity = newQuantity;
}

void Product::displayProduct() const {
    std::cout << std::left << std::setw(6) << productID
              << std::setw(25) << name
              << std::setw(15) << category
              << std::setw(10) << std::fixed << std::setprecision(2) << price
              << std::setw(10) << quantity
              << description << "\n";
}

bool Product::isAvailable() const {
    return quantity > 0;
}

// Getters
int Product::getProductID() const {
    return productID;
}

std::string Product::getName() const {
    return name;
}

double Product::getPrice() const {
    return price;
}

int Product::getQuantity() const {
    return quantity;
}

std::string Product::getCategory() const {
    return category;
}

std::string Product::getDescription() const {
    return description;
}

// Setters
void Product::setName(const std::string& newName) {
    name = newName;
}

void Product::setPrice(double newPrice) {
    price = newPrice;
}

void Product::setQuantity(int newQuantity) {
    quantity = newQuantity;
}

void Product::setCategory(const std::string& newCategory) {
    category = newCategory;
}

void Product::setDescription(const std::string& newDescription) {
    description = newDescription;
}

// Utility methods
void Product::reduceStock(int amount) {
    if (amount <= quantity) {
        quantity -= amount;
    }
}

void Product::increaseStock(int amount) {
    quantity += amount;
}
