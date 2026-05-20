#ifndef PRODUCT_H
#define PRODUCT_H

#include <string>
#include <iostream>

class Product {
private:
    int productID;
    std::string name;
    double price;
    int quantity;
    std::string category;
    std::string description;

public:
    Product(int id, std::string n, double p, int q, std::string cat, std::string desc);
    ~Product() = default;

    // Product management methods
    void updateStock(int newQuantity);
    void displayProduct() const;
    bool isAvailable() const;

    // Getters and setters (encapsulation)
    int getProductID() const;
    std::string getName() const;
    double getPrice() const;
    int getQuantity() const;
    std::string getCategory() const;
    std::string getDescription() const;

    void setName(const std::string& newName);
    void setPrice(double newPrice);
    void setQuantity(int newQuantity);
    void setCategory(const std::string& newCategory);
    void setDescription(const std::string& newDescription);

    // Utility functions
    void reduceStock(int amount);
    void increaseStock(int amount);
};

#endif
