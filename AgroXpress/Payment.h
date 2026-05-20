#ifndef PAYMENT_H
#define PAYMENT_H

#include <string>
#include <iostream>

enum PaymentMethod {
    CASH,
    MPESA,
    CARD,
    BANK_TRANSFER
};

enum PaymentStatus {
    PAYMENT_PENDING,
    PAYMENT_PROCESSING,
    PAYMENT_COMPLETED,
    PAYMENT_FAILED,
    PAYMENT_REFUNDED
};

class Payment {
private:
    int paymentID;
    int orderID;
    double amount;
    PaymentMethod method;
    PaymentStatus status;
    std::string transactionDate;
    std::string transactionRef;

public:
    Payment(int id, int ordID, double amt, PaymentMethod meth);
    ~Payment() = default;

    // Payment processing methods
    bool processPayment();
    bool validatePayment();
    void refundPayment();
    void displayPaymentDetails() const;

    // Getters and setters
    int getPaymentID() const;
    int getOrderID() const;
    double getAmount() const;
    PaymentMethod getMethod() const;
    PaymentStatus getStatus() const;
    std::string getTransactionDate() const;
    std::string getTransactionRef() const;

    void setPaymentMethod(PaymentMethod newMethod);
    void setStatus(PaymentStatus newStatus);
    void setTransactionRef(const std::string& ref);

    // Utility methods
    std::string getMethodString() const;
    std::string getStatusString() const;
    bool isSuccessful() const;
    bool canBeRefunded() const;
};

#endif
