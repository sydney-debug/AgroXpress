#include "Admin.h"
#include "FileHandler.h"
#include <iostream>
#include <iomanip>
#include <ctime>
#include <sstream>
#include <algorithm>

Admin::Admin(int id, std::string n, std::string e, std::string p) 
    : User(id, n, e, p) {}

void Admin::login() {
    isLoggedIn = true;
    std::cout << "\n=== Welcome to AgroXpress Admin Panel, " << name << "! ===\n";
    std::cout << "You have successfully logged in as an Administrator.\n";
}

void Admin::displayDetails() const {
    std::cout << "\n--- Administrator Details ---\n";
    std::cout << "ID: " << userID << "\n";
    std::cout << "Name: " << name << "\n";
    std::cout << "Email: " << email << "\n";
    std::cout << "Role: System Administrator\n";
}

void Admin::displayMenu() {
    std::cout << "\n=== Admin Menu ===\n";
    std::cout << "1. Product Management\n";
    std::cout << "   1.1 Add Product\n";
    std::cout << "   1.2 Remove Product\n";
    std::cout << "   1.3 Update Product\n";
    std::cout << "   1.4 View All Products\n";
    std::cout << "   1.5 Search Product\n";
    std::cout << "2. Inventory Management\n";
    std::cout << "   2.1 Update Inventory\n";
    std::cout << "   2.2 View Low Stock Products\n";
    std::cout << "   2.3 Generate Inventory Report\n";
    std::cout << "3. Order Management\n";
    std::cout << "   3.1 View All Orders\n";
    std::cout << "   3.2 Update Order Status\n";
    std::cout << "   3.3 View Order Details\n";
    std::cout << "   3.4 Cancel Order\n";
    std::cout << "4. Payment Management\n";
    std::cout << "   4.1 View All Payments\n";
    std::cout << "   4.2 Process Refund\n";
    std::cout << "   4.3 Generate Payment Report\n";
    std::cout << "5. User Management\n";
    std::cout << "   5.1 View All Users\n";
    std::cout << "   5.2 Manage User\n";
    std::cout << "6. System Management\n";
    std::cout << "   6.1 Generate System Report\n";
    std::cout << "   6.2 Backup Data\n";
    std::cout << "   6.3 Restore Data\n";
    std::cout << "7. Analytics\n";
    std::cout << "   7.1 View Sales Analytics\n";
    std::cout << "   7.2 View Product Analytics\n";
    std::cout << "8. Logout\n";
    std::cout << "Enter your choice: ";
}

void Admin::addProduct(std::vector<Product>& products) {
    int id = products.empty() ? 1 : products.back().getProductID() + 1;
    
    std::string name, category, description;
    double price;
    int quantity;
    
    std::cout << "\n=== Add New Product ===\n";
    std::cout << "Product Name: ";
    std::cin.ignore();
    std::getline(std::cin, name);
    
    std::cout << "Category: ";
    std::getline(std::cin, category);
    
    std::cout << "Description: ";
    std::getline(std::cin, description);
    
    std::cout << "Price: $";
    std::cin >> price;
    
    std::cout << "Quantity: ";
    std::cin >> quantity;
    
    Product newProduct(id, name, price, quantity, category, description);
    products.push_back(newProduct);
    
    std::cout << "Product added successfully! Product ID: " << id << "\n";
}

void Admin::removeProduct(std::vector<Product>& products) {
    int productID;
    std::cout << "\nEnter Product ID to remove: ";
    std::cin >> productID;
    
    for (auto it = products.begin(); it != products.end(); ++it) {
        if (it->getProductID() == productID) {
            products.erase(it);
            std::cout << "Product removed successfully.\n";
            return;
        }
    }
    
    std::cout << "Product not found.\n";
}

void Admin::updateProduct(std::vector<Product>& products) {
    int productID;
    std::cout << "\nEnter Product ID to update: ";
    std::cin >> productID;
    
    for (auto& product : products) {
        if (product.getProductID() == productID) {
            std::cout << "Current Product Details:\n";
            product.displayProduct();
            
            std::string input;
            double price;
            int quantity;
            
            std::cout << "\nEnter new details (press Enter to keep current):\n";
            
            std::cout << "Name [" << product.getName() << "]: ";
            std::cin.ignore();
            std::getline(std::cin, input);
            if (!input.empty()) {
                product.setName(input);
            }
            
            std::cout << "Price [$" << product.getPrice() << "]: ";
            std::getline(std::cin, input);
            if (!input.empty()) {
                price = std::stod(input);
                product.setPrice(price);
            }
            
            std::cout << "Quantity [" << product.getQuantity() << "]: ";
            std::getline(std::cin, input);
            if (!input.empty()) {
                quantity = std::stoi(input);
                product.setQuantity(quantity);
            }
            
            std::cout << "Product updated successfully!\n";
            return;
        }
    }
    
    std::cout << "Product not found.\n";
}

void Admin::viewAllProducts(const std::vector<Product>& products) const {
    std::cout << "\n=== All Products ===\n";
    std::cout << std::left << std::setw(6) << "ID" << std::setw(25) << "Name" 
              << std::setw(15) << "Category" << std::setw(10) << "Price" 
              << std::setw(10) << "Stock" << "Description\n";
    std::cout << std::string(80, '-') << "\n";
    
    for (const auto& product : products) {
        std::cout << std::left << std::setw(6) << product.getProductID()
                  << std::setw(25) << product.getName()
                  << std::setw(15) << product.getCategory()
                  << std::setw(10) << std::fixed << std::setprecision(2) << product.getPrice()
                  << std::setw(10) << product.getQuantity()
                  << product.getDescription() << "\n";
    }
}

void Admin::searchProduct(const std::vector<Product>& products) const {
    std::string searchTerm;
    std::cout << "\nEnter product name or category to search: ";
    std::cin.ignore();
    std::getline(std::cin, searchTerm);
    
    bool found = false;
    std::cout << "\n=== Search Results ===\n";
    
    for (const auto& product : products) {
        if (product.getName().find(searchTerm) != std::string::npos ||
            product.getCategory().find(searchTerm) != std::string::npos) {
            product.displayProduct();
            std::cout << "\n";
            found = true;
        }
    }
    
    if (!found) {
        std::cout << "No products found matching '" << searchTerm << "'.\n";
    }
}

void Admin::updateInventory(std::vector<Product>& products) {
    int productID, newQuantity;
    std::cout << "\nEnter Product ID to update inventory: ";
    std::cin >> productID;
    
    for (auto& product : products) {
        if (product.getProductID() == productID) {
            std::cout << "Current stock: " << product.getQuantity() << "\n";
            std::cout << "Enter new quantity: ";
            std::cin >> newQuantity;
            
            product.updateStock(newQuantity);
            std::cout << "Inventory updated successfully!\n";
            return;
        }
    }
    
    std::cout << "Product not found.\n";
}

void Admin::viewLowStockProducts(const std::vector<Product>& products) const {
    const int LOW_STOCK_THRESHOLD = 10;
    bool found = false;
    
    std::cout << "\n=== Low Stock Products (Below " << LOW_STOCK_THRESHOLD << ") ===\n";
    
    for (const auto& product : products) {
        if (product.getQuantity() < LOW_STOCK_THRESHOLD && product.getQuantity() > 0) {
            product.displayProduct();
            std::cout << "\n";
            found = true;
        }
    }
    
    if (!found) {
        std::cout << "No products with low stock found.\n";
    }
}

void Admin::generateInventoryReport(const std::vector<Product>& products) const {
    std::cout << "\n=== Inventory Report ===\n";
    std::cout << "Total Products: " << products.size() << "\n";
    
    int availableProducts = 0;
    int outOfStock = 0;
    double totalValue = 0.0;
    
    for (const auto& product : products) {
        if (product.isAvailable()) {
            availableProducts++;
            totalValue += (product.getPrice() * product.getQuantity());
        } else {
            outOfStock++;
        }
    }
    
    std::cout << "Available Products: " << availableProducts << "\n";
    std::cout << "Out of Stock Products: " << outOfStock << "\n";
    std::cout << "Total Inventory Value: $" << std::fixed << std::setprecision(2) << totalValue << "\n";
}

void Admin::viewAllOrders(const std::vector<Order>& orders) const {
    std::cout << "\n=== All Orders ===\n";
    for (const auto& order : orders) {
        order.displayOrderSummary();
        std::cout << "\n";
    }
}

void Admin::updateOrderStatus(std::vector<Order>& orders) {
    int orderID;
    int statusChoice;
    
    std::cout << "\nEnter Order ID to update: ";
    std::cin >> orderID;
    
    for (auto& order : orders) {
        if (order.getOrderID() == orderID) {
            std::cout << "Current Status: " << order.getStatusString() << "\n";
            std::cout << "Available Status Updates:\n";
            std::cout << "1. CONFIRMED\n";
            std::cout << "2. PROCESSING\n";
            std::cout << "3. SHIPPED\n";
            std::cout << "4. DELIVERED\n";
            std::cout << "5. CANCELLED\n";
            std::cout << "Enter new status: ";
            std::cin >> statusChoice;
            
            OrderStatus newStatus;
            switch (statusChoice) {
                case 1: newStatus = CONFIRMED; break;
                case 2: newStatus = PROCESSING; break;
                case 3: newStatus = SHIPPED; break;
                case 4: newStatus = DELIVERED; break;
                case 5: newStatus = CANCELLED; break;
                default:
                    std::cout << "Invalid status choice.\n";
                    return;
            }
            
            order.updateStatus(newStatus);
            std::cout << "Order status updated successfully!\n";
            return;
        }
    }
    
    std::cout << "Order not found.\n";
}

void Admin::viewOrderDetails(const std::vector<Order>& orders, const std::vector<Product>& products) const {
    int orderID;
    std::cout << "\nEnter Order ID to view details: ";
    std::cin >> orderID;
    
    for (const auto& order : orders) {
        if (order.getOrderID() == orderID) {
            order.displayOrder(products);
            return;
        }
    }
    
    std::cout << "Order not found.\n";
}

void Admin::cancelOrder(std::vector<Order>& orders, std::vector<Payment>& payments) {
    int orderID;
    std::cout << "\nEnter Order ID to cancel: ";
    std::cin >> orderID;
    
    for (auto& order : orders) {
        if (order.getOrderID() == orderID) {
            if (order.canBeCancelled()) {
                order.updateStatus(CANCELLED);
                std::cout << "Order cancelled successfully.\n";
                
                // Process refund for associated payment
                for (auto& payment : payments) {
                    if (payment.getOrderID() == orderID && payment.isSuccessful()) {
                        payment.refundPayment();
                        std::cout << "Payment refunded successfully.\n";
                        break;
                    }
                }
            } else {
                std::cout << "Order cannot be cancelled at this stage.\n";
            }
            return;
        }
    }
    
    std::cout << "Order not found.\n";
}

void Admin::viewAllPayments(const std::vector<Payment>& payments) const {
    std::cout << "\n=== All Payments ===\n";
    for (const auto& payment : payments) {
        payment.displayPaymentDetails();
        std::cout << "\n";
    }
}

void Admin::processRefund(std::vector<Payment>& payments) {
    int paymentID;
    std::cout << "\nEnter Payment ID to refund: ";
    std::cin >> paymentID;
    
    for (auto& payment : payments) {
        if (payment.getPaymentID() == paymentID) {
            if (payment.canBeRefunded()) {
                payment.refundPayment();
                std::cout << "Refund processed successfully.\n";
            } else {
                std::cout << "Payment cannot be refunded.\n";
            }
            return;
        }
    }
    
    std::cout << "Payment not found.\n";
}

void Admin::generatePaymentReport(const std::vector<Payment>& payments) const {
    std::cout << "\n=== Payment Report ===\n";
    
    int totalPayments = payments.size();
    int successfulPayments = 0;
    int failedPayments = 0;
    double totalRevenue = 0.0;
    
    for (const auto& payment : payments) {
        if (payment.getStatus() == PAYMENT_COMPLETED) {
            successfulPayments++;
            totalRevenue += payment.getAmount();
        } else if (payment.getStatus() == PAYMENT_FAILED) {
            failedPayments++;
        }
    }
    
    std::cout << "Total Payments: " << totalPayments << "\n";
    std::cout << "Successful Payments: " << successfulPayments << "\n";
    std::cout << "Failed Payments: " << failedPayments << "\n";
    std::cout << "Total Revenue: $" << std::fixed << std::setprecision(2) << totalRevenue << "\n";
}

void Admin::viewAllUsers(const std::vector<User*>& users) const {
    std::cout << "\n=== All Users ===\n";
    for (const auto& user : users) {
        user->displayDetails();
        std::cout << "\n";
    }
}

void Admin::manageUser(std::vector<User*>& users) {
    int userID;
    std::cout << "\nEnter User ID to manage: ";
    std::cin >> userID;
    
    for (auto& user : users) {
        if (user->getUserID() == userID) {
            user->displayDetails();
            
            std::string input;
            std::cout << "\nEnter new email (or press Enter to keep): ";
            std::cin.ignore();
            std::getline(std::cin, input);
            if (!input.empty()) {
                user->setEmail(input);
            }
            
            std::cout << "User updated successfully!\n";
            return;
        }
    }
    
    std::cout << "User not found.\n";
}

void Admin::generateSystemReport(const std::vector<Product>& products, 
                                const std::vector<Order>& orders, 
                                const std::vector<Payment>& payments) const {
    std::cout << "\n=== System Report ===\n";
    
    // Product statistics
    std::cout << "Product Statistics:\n";
    std::cout << "  Total Products: " << products.size() << "\n";
    
    int availableProducts = 0;
    for (const auto& product : products) {
        if (product.isAvailable()) availableProducts++;
    }
    std::cout << "  Available Products: " << availableProducts << "\n";
    
    // Order statistics
    std::cout << "\nOrder Statistics:\n";
    std::cout << "  Total Orders: " << orders.size() << "\n";
    
    int completedOrders = 0;
    double totalOrderValue = 0.0;
    for (const auto& order : orders) {
        if (order.isCompleted()) completedOrders++;
        totalOrderValue += order.getTotalAmount();
    }
    std::cout << "  Completed Orders: " << completedOrders << "\n";
    std::cout << "  Total Order Value: $" << std::fixed << std::setprecision(2) << totalOrderValue << "\n";
    
    // Payment statistics
    std::cout << "\nPayment Statistics:\n";
    std::cout << "  Total Payments: " << payments.size() << "\n";
    
    int successfulPayments = 0;
    for (const auto& payment : payments) {
        if (payment.isSuccessful()) successfulPayments++;
    }
    std::cout << "  Successful Payments: " << successfulPayments << "\n";
}

void Admin::backupData() const {
    FileHandler fileHandler;
    fileHandler.backupData();
    std::cout << "Data backup completed successfully.\n";
}

void Admin::restoreData() {
    std::string backupFile;
    std::cout << "Enter backup file name: ";
    std::cin.ignore();
    std::getline(std::cin, backupFile);
    
    FileHandler fileHandler;
    fileHandler.restoreData(backupFile);
    std::cout << "Data restore completed successfully.\n";
}

void Admin::viewSalesAnalytics(const std::vector<Order>& orders) const {
    std::cout << "\n=== Sales Analytics ===\n";
    
    int totalOrders = orders.size();
    double totalRevenue = 0.0;
    std::map<OrderStatus, int> statusCount;
    
    for (const auto& order : orders) {
        totalRevenue += order.getTotalAmount();
        statusCount[order.getStatus()]++;
    }
    
    std::cout << "Total Orders: " << totalOrders << "\n";
    std::cout << "Total Revenue: $" << std::fixed << std::setprecision(2) << totalRevenue << "\n";
    std::cout << "Average Order Value: $" << std::fixed << std::setprecision(2) 
              << (totalOrders > 0 ? totalRevenue / totalOrders : 0.0) << "\n";
    
    std::cout << "\nOrders by Status:\n";
    for (const auto& pair : statusCount) {
        OrderStatus status = pair.first;
        std::string statusStr;
        switch (status) {
            case PENDING: statusStr = "PENDING"; break;
            case CONFIRMED: statusStr = "CONFIRMED"; break;
            case PROCESSING: statusStr = "PROCESSING"; break;
            case SHIPPED: statusStr = "SHIPPED"; break;
            case DELIVERED: statusStr = "DELIVERED"; break;
            case CANCELLED: statusStr = "CANCELLED"; break;
        }
        std::cout << "  " << statusStr << ": " << pair.second << "\n";
    }
}

void Admin::viewProductAnalytics(const std::vector<Product>& products, const std::vector<Order>& orders) const {
    std::cout << "\n=== Product Analytics ===\n";
    
    // Calculate product popularity
    std::map<int, int> productSales; // productID -> total quantity sold
    
    for (const auto& order : orders) {
        for (const auto& item : order.getItems()) {
            productSales[item.first] += item.second;
        }
    }
    
    std::cout << "Top Selling Products:\n";
    std::vector<std::pair<int, int>> sortedProducts(productSales.begin(), productSales.end());
    std::sort(sortedProducts.begin(), sortedProducts.end(), 
              [](const std::pair<int, int>& a, const std::pair<int, int>& b) { return a.second > b.second; });
    
    int count = 0;
    for (const auto& pair : sortedProducts) {
        if (count >= 5) break; // Show top 5
        
        for (const auto& product : products) {
            if (product.getProductID() == pair.first) {
                std::cout << "  " << product.getName() << ": " << pair.second << " units sold\n";
                count++;
                break;
            }
        }
    }
}
