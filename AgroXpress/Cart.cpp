#include "Cart.h"
#include <iostream>
#include <iomanip>

Cart::Cart() : totalAmount(0.0) {}

void Cart::addItem(const Product& product, int quantity) {
    if (quantity <= 0) {
        std::cout << "Invalid quantity. Please enter a positive number.\n";
        return;
    }
    
    if (product.getQuantity() < quantity) {
        std::cout << "Insufficient stock. Available: " << product.getQuantity() << "\n";
        return;
    }
    
    // Check if item already exists in cart
    auto it = items.find(product.getProductID());
    if (it != items.end()) {
        // Update existing item quantity
        int newQuantity = it->second + quantity;
        if (product.getQuantity() >= newQuantity) {
            it->second = newQuantity;
            std::cout << "Updated quantity for " << product.getName() << " to " << newQuantity << "\n";
        } else {
            std::cout << "Cannot add more items. Maximum available: " << product.getQuantity() << "\n";
        }
    } else {
        // Add new item
        items[product.getProductID()] = quantity;
        std::cout << "Added " << quantity << " x " << product.getName() << " to cart.\n";
    }
}

void Cart::removeItem(int productID) {
    auto it = items.find(productID);
    if (it != items.end()) {
        items.erase(it);
        std::cout << "Item removed from cart.\n";
    } else {
        std::cout << "Item not found in cart.\n";
    }
}

void Cart::updateQuantity(int productID, int newQuantity) {
    if (newQuantity <= 0) {
        removeItem(productID);
        return;
    }
    
    auto it = items.find(productID);
    if (it != items.end()) {
        it->second = newQuantity;
        std::cout << "Updated item quantity to " << newQuantity << "\n";
    } else {
        std::cout << "Item not found in cart.\n";
    }
}

void Cart::clearCart() {
    items.clear();
    totalAmount = 0.0;
}

double Cart::calculateTotal(const std::vector<Product>& products) const {
    totalAmount = 0.0;
    
    for (const auto& item : items) {
        for (const auto& product : products) {
            if (product.getProductID() == item.first) {
                totalAmount += (product.getPrice() * item.second);
                break;
            }
        }
    }
    
    return totalAmount;
}

double Cart::getTotalAmount() const {
    return totalAmount;
}

void Cart::displayCart(const std::vector<Product>& products) const {
    if (items.empty()) {
        std::cout << "Your cart is empty.\n";
        return;
    }
    
    std::cout << std::left << std::setw(6) << "ID" << std::setw(25) << "Name" 
              << std::setw(10) << "Price" << std::setw(10) << "Qty" 
              << std::setw(10) << "Total" << "\n";
    std::cout << std::string(70, '-') << "\n";
    
    for (const auto& item : items) {
        for (const auto& product : products) {
            if (product.getProductID() == item.first) {
                double itemTotal = product.getPrice() * item.second;
                std::cout << std::left << std::setw(6) << product.getProductID()
                          << std::setw(25) << product.getName()
                          << std::setw(10) << std::fixed << std::setprecision(2) << product.getPrice()
                          << std::setw(10) << item.second
                          << std::setw(10) << std::fixed << std::setprecision(2) << itemTotal << "\n";
                break;
            }
        }
    }
}

bool Cart::isEmpty() const {
    return items.empty();
}

int Cart::getItemCount() const {
    int count = 0;
    for (const auto& item : items) {
        count += item.second;
    }
    return count;
}

std::map<int, int> Cart::getItems() const {
    return items;
}

int Cart::getItemQuantity(int productID) const {
    auto it = items.find(productID);
    if (it != items.end()) {
        return it->second;
    }
    return 0;
}
