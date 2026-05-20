#include "Customer.h"
#include "Payment.h"
#include <iostream>
#include <iomanip>
#include <ctime>
#include <sstream>

Customer::Customer(int id, std::string n, std::string e, std::string p) 
    : User(id, n, e, p), accountBalance(0.0) {}

void Customer::login() {
    isLoggedIn = true;
    std::cout << "\n=== Welcome to AgroXpress, " << name << "! ===\n";
    std::cout << "You have successfully logged in as a Customer.\n";
}

void Customer::displayDetails() const {
    std::cout << "\n--- Customer Details ---\n";
    std::cout << "ID: " << userID << "\n";
    std::cout << "Name: " << name << "\n";
    std::cout << "Email: " << email << "\n";
    std::cout << "Account Balance: $" << std::fixed << std::setprecision(2) << accountBalance << "\n";
    std::cout << "Order History: " << orderHistory.size() << " orders\n";
    std::cout << "Cart Items: " << cart.getItemCount() << "\n";
}

void Customer::displayMenu() {
    std::cout << "\n=== Customer Menu ===\n";
    std::cout << "1. Browse Products\n";
    std::cout << "2. View Cart\n";
    std::cout << "3. Add to Cart\n";
    std::cout << "4. Remove from Cart\n";
    std::cout << "5. Place Order\n";
    std::cout << "6. View Order History\n";
    std::cout << "7. Update Profile\n";
    std::cout << "8. View Profile\n";
    std::cout << "9. Logout\n";
    std::cout << "Enter your choice: ";
}

void Customer::browseProducts(const std::vector<Product>& products) const {
    std::cout << "\n=== Available Products ===\n";
    std::cout << std::left << std::setw(6) << "ID" << std::setw(25) << "Name" 
              << std::setw(15) << "Category" << std::setw(10) << "Price" 
              << std::setw(10) << "Stock" << "Description\n";
    std::cout << std::string(80, '-') << "\n";
    
    for (const auto& product : products) {
        if (product.isAvailable()) {
            std::cout << std::left << std::setw(6) << product.getProductID()
                      << std::setw(25) << product.getName()
                      << std::setw(15) << product.getCategory()
                      << std::setw(10) << std::fixed << std::setprecision(2) << product.getPrice()
                      << std::setw(10) << product.getQuantity()
                      << product.getDescription() << "\n";
        }
    }
}

void Customer::addToCart(const std::vector<Product>& products, int productID, int quantity) {
    // Find the product
    for (const auto& product : products) {
        if (product.getProductID() == productID) {
            if (product.isAvailable() && product.getQuantity() >= quantity) {
                cart.addItem(product, quantity);
                std::cout << "Added " << quantity << " x " << product.getName() << " to cart.\n";
            } else {
                std::cout << "Product not available or insufficient stock.\n";
            }
            return;
        }
    }
    std::cout << "Product not found.\n";
}

void Customer::removeFromCart(int productID) {
    cart.removeItem(productID);
    std::cout << "Item removed from cart.\n";
}

void Customer::viewCart(const std::vector<Product>& products) const {
    if (cart.isEmpty()) {
        std::cout << "Your cart is empty.\n";
        return;
    }
    
    std::cout << "\n=== Your Shopping Cart ===\n";
    cart.displayCart(products);
    std::cout << "Total: $" << std::fixed << std::setprecision(2) << cart.getTotalAmount() << "\n";
}

void Customer::placeOrder(std::vector<Product>& products, std::vector<Order>& orders) {
    if (cart.isEmpty()) {
        std::cout << "Your cart is empty. Cannot place order.\n";
        return;
    }
    
    // Calculate total
    double total = cart.calculateTotal(products);
    
    // Create order
    int orderID = orders.size() + 1;
    Order newOrder(orderID, userID, cart.getItems(), total);
    
    // Update product stock
    for (const auto& item : cart.getItems()) {
        for (auto& product : products) {
            if (product.getProductID() == item.first) {
                product.reduceStock(item.second);
                break;
            }
        }
    }
    
    // Add to orders and history
    orders.push_back(newOrder);
    orderHistory.push_back(newOrder);
    
    // Clear cart
    cart.clearCart();
    
    std::cout << "Order placed successfully! Order ID: " << orderID << "\n";
    std::cout << "Total amount: $" << std::fixed << std::setprecision(2) << total << "\n";
}

void Customer::viewOrderHistory(const std::vector<Product>& products) const {
    if (orderHistory.empty()) {
        std::cout << "You have no order history.\n";
        return;
    }
    
    std::cout << "\n=== Order History ===\n";
    for (const auto& order : orderHistory) {
        order.displayOrder(products);
        std::cout << "\n";
    }
}

void Customer::makePayment(Order& order) {
    std::cout << "Processing payment for Order #" << order.getOrderID() << "\n";
    std::cout << "Amount: $" << std::fixed << std::setprecision(2) << order.getTotalAmount() << "\n";
    
    // Create payment
    int paymentID = 1; // This should be managed properly
    Payment payment(paymentID, order.getOrderID(), order.getTotalAmount(), MPESA);
    
    if (payment.processPayment()) {
        order.updateStatus(CONFIRMED);
        std::cout << "Payment successful! Order confirmed.\n";
    } else {
        std::cout << "Payment failed. Please try again.\n";
    }
}

void Customer::updateBalance(double amount) {
    accountBalance += amount;
}

double Customer::getBalance() const {
    return accountBalance;
}

void Customer::addOrderToHistory(const Order& order) {
    orderHistory.push_back(order);
}

void Customer::clearCart() {
    cart.clearCart();
}

double Customer::getCartTotal(const std::vector<Product>& products) const {
    return cart.calculateTotal(products);
}

void Customer::updateProfile() {
    std::string input;
    std::cout << "\n=== Update Profile ===\n";
    
    std::cout << "Current Name: " << name << "\nEnter new name (or press Enter to keep): ";
    std::cin.ignore();
    std::getline(std::cin, input);
    if (!input.empty()) {
        setName(input);
    }
    
    std::cout << "Current Email: " << email << "\nEnter new email (or press Enter to keep): ";
    std::getline(std::cin, input);
    if (!input.empty()) {
        setEmail(input);
    }
    
    std::cout << "Profile updated successfully!\n";
}

void Customer::viewProfile() const {
    displayDetails();
}
