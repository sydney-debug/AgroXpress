#ifndef CART_H
#define CART_H

#include <vector>
#include <map>
#include "Product.h"

class Cart {
private:
    std::map<int, int> items; // productID -> quantity
    mutable double totalAmount;

public:
    Cart();
    ~Cart() = default;

    // Cart operations
    void addItem(const Product& product, int quantity);
    void removeItem(int productID);
    void updateQuantity(int productID, int newQuantity);
    void clearCart();
    
    // Calculation methods
    double calculateTotal(const std::vector<Product>& products) const;
    double getTotalAmount() const;
    
    // Display methods
    void displayCart(const std::vector<Product>& products) const;
    bool isEmpty() const;
    int getItemCount() const;
    
    // Getters
    std::map<int, int> getItems() const;
    int getItemQuantity(int productID) const;
};

#endif
