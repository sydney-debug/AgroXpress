#include "Order.h"
#include <iostream>
#include <iomanip>
#include <ctime>
#include <sstream>

Order::Order(int id, int custID, std::map<int, int> orderItems, double total)
    : orderID(id), customerID(custID), items(orderItems), totalAmount(total), status(PENDING) {
    
    // Set current date as order date
    time_t now = time(0);
    tm* localTime = localtime(&now);
    
    std::ostringstream dateStream;
    dateStream << (localTime->tm_year + 1900) << "-" 
               << (localTime->tm_mon + 1) << "-" 
               << localTime->tm_mday;
    orderDate = dateStream.str();
    
    deliveryDate = "Not set";
}

void Order::createOrder() {
    std::cout << "Order #" << orderID << " created successfully!\n";
    std::cout << "Customer ID: " << customerID << "\n";
    std::cout << "Total Amount: $" << std::fixed << std::setprecision(2) << totalAmount << "\n";
    std::cout << "Status: " << getStatusString() << "\n";
}

void Order::updateStatus(OrderStatus newStatus) {
    status = newStatus;
    
    // Set delivery date when order is delivered
    if (newStatus == DELIVERED) {
        time_t now = time(0);
        tm* localTime = localtime(&now);
        
        std::ostringstream dateStream;
        dateStream << (localTime->tm_year + 1900) << "-" 
                   << (localTime->tm_mon + 1) << "-" 
                   << localTime->tm_mday;
        deliveryDate = dateStream.str();
    }
}

void Order::displayOrder(const std::vector<Product>& products) const {
    std::cout << "\n=== Order Details ===\n";
    std::cout << "Order ID: " << orderID << "\n";
    std::cout << "Customer ID: " << customerID << "\n";
    std::cout << "Order Date: " << orderDate << "\n";
    std::cout << "Delivery Date: " << deliveryDate << "\n";
    std::cout << "Status: " << getStatusString() << "\n";
    std::cout << "Total Amount: $" << std::fixed << std::setprecision(2) << totalAmount << "\n";
    
    std::cout << "\nOrder Items:\n";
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

void Order::displayOrderSummary() const {
    std::cout << "Order ID: " << orderID 
              << " | Customer: " << customerID 
              << " | Amount: $" << std::fixed << std::setprecision(2) << totalAmount
              << " | Status: " << getStatusString()
              << " | Date: " << orderDate << "\n";
}

// Getters
int Order::getOrderID() const {
    return orderID;
}

int Order::getCustomerID() const {
    return customerID;
}

std::map<int, int> Order::getItems() const {
    return items;
}

double Order::getTotalAmount() const {
    return totalAmount;
}

OrderStatus Order::getStatus() const {
    return status;
}

std::string Order::getOrderDate() const {
    return orderDate;
}

std::string Order::getDeliveryDate() const {
    return deliveryDate;
}

// Setters
void Order::setTotalAmount(double amount) {
    totalAmount = amount;
}

void Order::setDeliveryDate(const std::string& date) {
    deliveryDate = date;
}

// Utility methods
std::string Order::getStatusString() const {
    switch (status) {
        case PENDING: return "PENDING";
        case CONFIRMED: return "CONFIRMED";
        case PROCESSING: return "PROCESSING";
        case SHIPPED: return "SHIPPED";
        case DELIVERED: return "DELIVERED";
        case CANCELLED: return "CANCELLED";
        default: return "UNKNOWN";
    }
}

bool Order::isCompleted() const {
    return status == DELIVERED || status == CANCELLED;
}

bool Order::canBeCancelled() const {
    return status == PENDING || status == CONFIRMED;
}
