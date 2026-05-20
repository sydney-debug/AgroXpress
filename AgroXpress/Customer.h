#ifndef CUSTOMER_H
#define CUSTOMER_H

#include "User.h"
#include "Cart.h"
#include "Order.h"
#include <vector>

class Customer : public User {
private:
    Cart cart;
    std::vector<Order> orderHistory;
    double accountBalance;

public:
    Customer(int id, std::string n, std::string e, std::string p);
    ~Customer() = default;

    // Inherited virtual functions (polymorphism)
    void login() override;
    void displayDetails() const override;
    void displayMenu() override;

    // Customer-specific methods
    void browseProducts(const std::vector<Product>& products) const;
    void addToCart(const std::vector<Product>& products, int productID, int quantity);
    void removeFromCart(int productID);
    void viewCart(const std::vector<Product>& products) const;
    void placeOrder(std::vector<Product>& products, std::vector<Order>& orders);
    void viewOrderHistory(const std::vector<Product>& products) const;
    void makePayment(Order& order);

    // Account management
    void updateBalance(double amount);
    double getBalance() const;
    void addOrderToHistory(const Order& order);

    // Cart operations
    void clearCart();
    double getCartTotal(const std::vector<Product>& products) const;

    // Profile management
    void updateProfile();
    void viewProfile() const;
};

#endif
