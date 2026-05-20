#include "FileHandler.h"
#include "Customer.h"
#include "Admin.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <ctime>

FileHandler::FileHandler() {
    usersFile = "users.dat";
    productsFile = "products.dat";
    ordersFile = "orders.dat";
    paymentsFile = "payments.dat";
}

void FileHandler::saveUsers(const std::vector<User*>& users) {
    std::ofstream outFile(usersFile);
    if (!outFile) {
        std::cout << "Error opening users file for writing.\n";
        return;
    }
    
    for (const auto& user : users) {
        outFile << user->getUserID() << ","
                << user->getName() << ","
                << user->getEmail() << ","
                << user->getLoginStatus() << "\n";
    }
    
    outFile.close();
    std::cout << "Users data saved successfully.\n";
}

std::vector<User*> FileHandler::loadUsers() {
    std::vector<User*> users;
    std::ifstream inFile(usersFile);
    
    if (!inFile) {
        std::cout << "No existing users file found. Starting with empty user list.\n";
        return users;
    }
    
    std::string line;
    while (std::getline(inFile, line)) {
        std::stringstream ss(line);
        std::string token;
        std::vector<std::string> tokens;
        
        while (std::getline(ss, token, ',')) {
            tokens.push_back(token);
        }
        
        if (tokens.size() >= 4) {
            int id = std::stoi(tokens[0]);
            std::string name = tokens[1];
            std::string email = tokens[2];
            bool loginStatus = (tokens[3] == "1");
            
            // Default password for loaded users (in real system, this would be encrypted)
            std::string password = "password123";
            
            // Create user based on ID (simple logic: ID 1-100 are admins, others are customers)
            if (id >= 1 && id <= 100) {
                User* admin = new Admin(id, name, email, password);
                if (loginStatus) admin->login();
                users.push_back(admin);
            } else {
                User* customer = new Customer(id, name, email, password);
                if (loginStatus) customer->login();
                users.push_back(customer);
            }
        }
    }
    
    inFile.close();
    std::cout << "Users data loaded successfully.\n";
    return users;
}

void FileHandler::saveProducts(const std::vector<Product>& products) {
    std::ofstream outFile(productsFile);
    if (!outFile) {
        std::cout << "Error opening products file for writing.\n";
        return;
    }
    
    for (const auto& product : products) {
        outFile << product.getProductID() << ","
                << product.getName() << ","
                << product.getPrice() << ","
                << product.getQuantity() << ","
                << product.getCategory() << ","
                << product.getDescription() << "\n";
    }
    
    outFile.close();
    std::cout << "Products data saved successfully.\n";
}

std::vector<Product> FileHandler::loadProducts() {
    std::vector<Product> products;
    std::ifstream inFile(productsFile);
    
    if (!inFile) {
        std::cout << "No existing products file found. Starting with empty product list.\n";
        return products;
    }
    
    std::string line;
    while (std::getline(inFile, line)) {
        std::stringstream ss(line);
        std::string token;
        std::vector<std::string> tokens;
        
        while (std::getline(ss, token, ',')) {
            tokens.push_back(token);
        }
        
        if (tokens.size() >= 6) {
            int id = std::stoi(tokens[0]);
            std::string name = tokens[1];
            double price = std::stod(tokens[2]);
            int quantity = std::stoi(tokens[3]);
            std::string category = tokens[4];
            std::string description = tokens[5];
            
            Product product(id, name, price, quantity, category, description);
            products.push_back(product);
        }
    }
    
    inFile.close();
    std::cout << "Products data loaded successfully.\n";
    return products;
}

void FileHandler::saveOrders(const std::vector<Order>& orders) {
    std::ofstream outFile(ordersFile);
    if (!outFile) {
        std::cout << "Error opening orders file for writing.\n";
        return;
    }
    
    for (const auto& order : orders) {
        outFile << order.getOrderID() << ","
                << order.getCustomerID() << ","
                << order.getTotalAmount() << ","
                << static_cast<int>(order.getStatus()) << ","
                << order.getOrderDate() << ","
                << order.getDeliveryDate() << ",";
        
        // Save items
        auto items = order.getItems();
        bool first = true;
        for (const auto& item : items) {
            if (!first) outFile << ";";
            outFile << item.first << ":" << item.second;
            first = false;
        }
        outFile << "\n";
    }
    
    outFile.close();
    std::cout << "Orders data saved successfully.\n";
}

std::vector<Order> FileHandler::loadOrders() {
    std::vector<Order> orders;
    std::ifstream inFile(ordersFile);
    
    if (!inFile) {
        std::cout << "No existing orders file found. Starting with empty order list.\n";
        return orders;
    }
    
    std::string line;
    while (std::getline(inFile, line)) {
        std::stringstream ss(line);
        std::string token;
        std::vector<std::string> tokens;
        
        while (std::getline(ss, token, ',')) {
            tokens.push_back(token);
        }
        
        if (tokens.size() >= 6) {
            int id = std::stoi(tokens[0]);
            int customerID = std::stoi(tokens[1]);
            double totalAmount = std::stod(tokens[2]);
            OrderStatus status = static_cast<OrderStatus>(std::stoi(tokens[3]));
            std::string orderDate = tokens[4];
            std::string deliveryDate = tokens[5];
            
            // Parse items
            std::map<int, int> items;
            if (tokens.size() > 6 && !tokens[6].empty()) {
                std::stringstream itemStream(tokens[6]);
                std::string itemToken;
                
                while (std::getline(itemStream, itemToken, ';')) {
                    size_t colonPos = itemToken.find(':');
                    if (colonPos != std::string::npos) {
                        int productID = std::stoi(itemToken.substr(0, colonPos));
                        int quantity = std::stoi(itemToken.substr(colonPos + 1));
                        items[productID] = quantity;
                    }
                }
            }
            
            Order order(id, customerID, items, totalAmount);
            order.updateStatus(status);
            order.setDeliveryDate(deliveryDate);
            orders.push_back(order);
        }
    }
    
    inFile.close();
    std::cout << "Orders data loaded successfully.\n";
    return orders;
}

void FileHandler::savePayments(const std::vector<Payment>& payments) {
    std::ofstream outFile(paymentsFile);
    if (!outFile) {
        std::cout << "Error opening payments file for writing.\n";
        return;
    }
    
    for (const auto& payment : payments) {
        outFile << payment.getPaymentID() << ","
                << payment.getOrderID() << ","
                << payment.getAmount() << ","
                << static_cast<int>(payment.getMethod()) << ","
                << static_cast<int>(payment.getStatus()) << ","
                << payment.getTransactionDate() << ","
                << payment.getTransactionRef() << "\n";
    }
    
    outFile.close();
    std::cout << "Payments data saved successfully.\n";
}

std::vector<Payment> FileHandler::loadPayments() {
    std::vector<Payment> payments;
    std::ifstream inFile(paymentsFile);
    
    if (!inFile) {
        std::cout << "No existing payments file found. Starting with empty payment list.\n";
        return payments;
    }
    
    std::string line;
    while (std::getline(inFile, line)) {
        std::stringstream ss(line);
        std::string token;
        std::vector<std::string> tokens;
        
        while (std::getline(ss, token, ',')) {
            tokens.push_back(token);
        }
        
        if (tokens.size() >= 7) {
            int id = std::stoi(tokens[0]);
            int orderID = std::stoi(tokens[1]);
            double amount = std::stod(tokens[2]);
            PaymentMethod method = static_cast<PaymentMethod>(std::stoi(tokens[3]));
            PaymentStatus status = static_cast<PaymentStatus>(std::stoi(tokens[4]));
            std::string transactionDate = tokens[5];
            std::string transactionRef = tokens[6];
            
            Payment payment(id, orderID, amount, method);
            payment.setStatus(status);
            payment.setTransactionRef(transactionRef);
            payments.push_back(payment);
        }
    }
    
    inFile.close();
    std::cout << "Payments data loaded successfully.\n";
    return payments;
}

bool FileHandler::fileExists(const std::string& filename) const {
    std::ifstream file(filename);
    return file.good();
}

void FileHandler::createEmptyFile(const std::string& filename) const {
    std::ofstream file(filename);
    file.close();
}

void FileHandler::backupData() const {
    std::string timestamp = std::to_string(std::time(0));
    
    // Copy all data files with timestamp
    std::ifstream src(usersFile);
    std::ofstream dst(usersFile + ".backup." + timestamp);
    dst << src.rdbuf();
    src.close();
    dst.close();
    
    src.open(productsFile);
    dst.open(productsFile + ".backup." + timestamp);
    dst << src.rdbuf();
    src.close();
    dst.close();
    
    src.open(ordersFile);
    dst.open(ordersFile + ".backup." + timestamp);
    dst << src.rdbuf();
    src.close();
    dst.close();
    
    src.open(paymentsFile);
    dst.open(paymentsFile + ".backup." + timestamp);
    dst << src.rdbuf();
    src.close();
    dst.close();
    
    std::cout << "Data backup completed with timestamp: " << timestamp << "\n";
}

void FileHandler::restoreData(const std::string& backupFile) const {
    // This is a simplified restore function
    // In a real system, you'd need to specify which backup to restore
    std::cout << "Data restore from backup: " << backupFile << "\n";
    std::cout << "Note: This is a simplified restore function.\n";
}
