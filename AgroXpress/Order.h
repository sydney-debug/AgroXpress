#ifndef ORDER_H
#define ORDER_H

#include <vector>
#include <string>
#include <map>
#include "Product.h"

enum OrderStatus {
    PENDING,
    CONFIRMED,
    PROCESSING,
    SHIPPED,
    DELIVERED,
    CANCELLED
};

class Order {
private:
    int orderID;
    int customerID;
    std::map<int, int> items; // productID -> quantity
    double totalAmount;
    OrderStatus status;
    std::string orderDate;
    std::string deliveryDate;

public:
    Order(int id, int custID, std::map<int, int> orderItems, double total);
    ~Order() = default;

    // Order management methods
    void createOrder();
    void updateStatus(OrderStatus newStatus);
    void displayOrder(const std::vector<Product>& products) const;
    void displayOrderSummary() const;

    // Getters and setters
    int getOrderID() const;
    int getCustomerID() const;
    std::map<int, int> getItems() const;
    double getTotalAmount() const;
    OrderStatus getStatus() const;
    std::string getOrderDate() const;
    std::string getDeliveryDate() const;

    void setTotalAmount(double amount);
    void setDeliveryDate(const std::string& date);

    // Utility methods
    std::string getStatusString() const;
    bool isCompleted() const;
    bool canBeCancelled() const;
};

#endif
