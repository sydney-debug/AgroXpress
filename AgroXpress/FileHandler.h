#ifndef FILEHANDLER_H
#define FILEHANDLER_H

#include <vector>
#include <string>
#include <fstream>
#include "User.h"
#include "Product.h"
#include "Order.h"
#include "Payment.h"

class FileHandler {
private:
    std::string usersFile;
    std::string productsFile;
    std::string ordersFile;
    std::string paymentsFile;

public:
    FileHandler();
    ~FileHandler() = default;

    // User file operations
    void saveUsers(const std::vector<User*>& users);
    std::vector<User*> loadUsers();
    
    // Product file operations
    void saveProducts(const std::vector<Product>& products);
    std::vector<Product> loadProducts();
    
    // Order file operations
    void saveOrders(const std::vector<Order>& orders);
    std::vector<Order> loadOrders();
    
    // Payment file operations
    void savePayments(const std::vector<Payment>& payments);
    std::vector<Payment> loadPayments();

    // Utility methods
    bool fileExists(const std::string& filename) const;
    void createEmptyFile(const std::string& filename) const;
    void backupData() const;
    void restoreData(const std::string& backupFile) const;

private:
    // Helper methods
    std::string getNextUserID();
    std::string getNextProductID();
    std::string getNextOrderID();
    std::string getNextPaymentID();
};

#endif
