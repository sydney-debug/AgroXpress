#include "Payment.h"
#include <iostream>
#include <iomanip>
#include <ctime>
#include <sstream>
#include <cstdlib>

Payment::Payment(int id, int ordID, double amt, PaymentMethod meth)
    : paymentID(id), orderID(ordID), amount(amt), method(meth), status(PAYMENT_PENDING) {
    
    // Set current date as transaction date
    time_t now = time(0);
    tm* localTime = localtime(&now);
    
    std::ostringstream dateStream;
    dateStream << (localTime->tm_year + 1900) << "-" 
               << (localTime->tm_mon + 1) << "-" 
               << localTime->tm_mday;
    transactionDate = dateStream.str();
    
    // Generate transaction reference
    std::ostringstream refStream;
    refStream << "TXN" << paymentID << time(0) % 10000;
    transactionRef = refStream.str();
}

bool Payment::processPayment() {
    status = PAYMENT_PROCESSING;
    
    std::cout << "Processing payment of $" << std::fixed << std::setprecision(2) << amount << "\n";
    std::cout << "Payment Method: " << getMethodString() << "\n";
    std::cout << "Transaction Reference: " << transactionRef << "\n";
    
    // Simulate payment processing (90% success rate)
    srand(time(0));
    int success = rand() % 100;
    
    if (success < 90) {
        status = PAYMENT_COMPLETED;
        std::cout << "Payment processed successfully!\n";
        return true;
    } else {
        status = PAYMENT_FAILED;
        std::cout << "Payment processing failed. Please try again.\n";
        return false;
    }
}

bool Payment::validatePayment() {
    // Basic validation checks
    if (amount <= 0) {
        std::cout << "Invalid payment amount.\n";
        return false;
    }
    
    if (orderID <= 0) {
        std::cout << "Invalid order ID.\n";
        return false;
    }
    
    std::cout << "Payment validation passed.\n";
    return true;
}

void Payment::refundPayment() {
    if (status == PAYMENT_COMPLETED) {
        status = PAYMENT_REFUNDED;
        std::cout << "Payment refunded successfully. Refund Reference: REF" << transactionRef << "\n";
    } else {
        std::cout << "Cannot refund payment. Payment not completed.\n";
    }
}

void Payment::displayPaymentDetails() const {
    std::cout << "Payment ID: " << paymentID << "\n";
    std::cout << "Order ID: " << orderID << "\n";
    std::cout << "Amount: $" << std::fixed << std::setprecision(2) << amount << "\n";
    std::cout << "Method: " << getMethodString() << "\n";
    std::cout << "Status: " << getStatusString() << "\n";
    std::cout << "Transaction Date: " << transactionDate << "\n";
    std::cout << "Transaction Reference: " << transactionRef << "\n";
}

// Getters
int Payment::getPaymentID() const {
    return paymentID;
}

int Payment::getOrderID() const {
    return orderID;
}

double Payment::getAmount() const {
    return amount;
}

PaymentMethod Payment::getMethod() const {
    return method;
}

PaymentStatus Payment::getStatus() const {
    return status;
}

std::string Payment::getTransactionDate() const {
    return transactionDate;
}

std::string Payment::getTransactionRef() const {
    return transactionRef;
}

// Setters
void Payment::setPaymentMethod(PaymentMethod newMethod) {
    method = newMethod;
}

void Payment::setStatus(PaymentStatus newStatus) {
    status = newStatus;
}

void Payment::setTransactionRef(const std::string& ref) {
    transactionRef = ref;
}

// Utility methods
std::string Payment::getMethodString() const {
    switch (method) {
        case CASH: return "CASH";
        case MPESA: return "MPESA";
        case CARD: return "CARD";
        case BANK_TRANSFER: return "BANK_TRANSFER";
        default: return "UNKNOWN";
    }
}

std::string Payment::getStatusString() const {
    switch (status) {
        case PAYMENT_PENDING: return "PENDING";
        case PAYMENT_PROCESSING: return "PROCESSING";
        case PAYMENT_COMPLETED: return "COMPLETED";
        case PAYMENT_FAILED: return "FAILED";
        case PAYMENT_REFUNDED: return "REFUNDED";
        default: return "UNKNOWN";
    }
}

bool Payment::isSuccessful() const {
    return status == PAYMENT_COMPLETED;
}

bool Payment::canBeRefunded() const {
    return status == PAYMENT_COMPLETED;
}
