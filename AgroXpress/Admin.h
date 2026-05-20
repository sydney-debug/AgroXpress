#ifndef ADMIN_H
#define ADMIN_H

#include "User.h"
#include "Product.h"
#include "Order.h"
#include "Payment.h"
#include <vector>

class Admin : public User {
public:
    Admin(int id, std::string n, std::string e, std::string p);
    ~Admin() = default;

    // Inherited virtual functions (polymorphism)
    void login() override;
    void displayDetails() const override;
    void displayMenu() override;

    // Product management
    void addProduct(std::vector<Product>& products);
    void removeProduct(std::vector<Product>& products);
    void updateProduct(std::vector<Product>& products);
    void viewAllProducts(const std::vector<Product>& products) const;
    void searchProduct(const std::vector<Product>& products) const;

    // Inventory management
    void updateInventory(std::vector<Product>& products);
    void viewLowStockProducts(const std::vector<Product>& products) const;
    void generateInventoryReport(const std::vector<Product>& products) const;

    // Order management
    void viewAllOrders(const std::vector<Order>& orders) const;
    void updateOrderStatus(std::vector<Order>& orders);
    void viewOrderDetails(const std::vector<Order>& orders, const std::vector<Product>& products) const;
    void cancelOrder(std::vector<Order>& orders, std::vector<Payment>& payments);

    // Payment management
    void viewAllPayments(const std::vector<Payment>& payments) const;
    void processRefund(std::vector<Payment>& payments);
    void generatePaymentReport(const std::vector<Payment>& payments) const;

    // User management
    void viewAllUsers(const std::vector<User*>& users) const;
    void manageUser(std::vector<User*>& users);

    // System management
    void generateSystemReport(const std::vector<Product>& products, 
                            const std::vector<Order>& orders, 
                            const std::vector<Payment>& payments) const;
    void backupData() const;
    void restoreData();

    // Analytics
    void viewSalesAnalytics(const std::vector<Order>& orders) const;
    void viewProductAnalytics(const std::vector<Product>& products, const std::vector<Order>& orders) const;
};

#endif
