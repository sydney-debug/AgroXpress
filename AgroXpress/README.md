# AgroXpress - Agrovet Ordering & Management System

A comprehensive C++ backend system for agrovet product ordering and management, demonstrating Object-Oriented Programming principles.

## Overview

AgroXpress is a console-based agrovet management system that allows customers to browse products, place orders, and manage their accounts, while administrators can manage inventory, orders, payments, and generate reports.

## Features

### Customer Features
- User registration and login
- Product browsing with search functionality
- Shopping cart management (add/remove items)
- Order placement and tracking
- Payment processing simulation
- Order history viewing
- Profile management

### Admin Features
- Product management (add/remove/update)
- Inventory management with low-stock alerts
- Order management and status updates
- Payment processing and refunds
- User management
- System reports and analytics
- Data backup and restore

## OOP Implementation

### 1. Encapsulation
- All data members are private
- Public getter/setter methods for controlled access
- Sensitive data (passwords, balances) is protected

### 2. Abstraction
- `User` is an abstract base class
- Pure virtual functions define common interface
- Implementation details hidden from users

### 3. Inheritance
- `Customer` inherits from `User`
- `Admin` inherits from `User`
- Code reuse and hierarchical relationships

### 4. Polymorphism
- Virtual functions with method overriding
- Different behavior for derived classes
- Dynamic binding at runtime

## Class Structure

```
User (Abstract Base Class)
    |
    |--- Customer
    |
    |--- Admin

Product
Cart
Order
Payment
FileHandler
```

## Project Structure

```
AgroXpress/
|
|-- main.cpp                 # Main application entry point
|
|-- User.h / User.cpp        # Abstract base user class
|-- Customer.h / Customer.cpp # Customer class implementation
|-- Admin.h / Admin.cpp      # Admin class implementation
|-- Product.h / Product.cpp  # Product management
|-- Cart.h / Cart.cpp        # Shopping cart functionality
|-- Order.h / Order.cpp      # Order management
|-- Payment.h / Payment.cpp  # Payment processing
|-- FileHandler.h / FileHandler.cpp # Data persistence
|
-- README.md                 # This documentation
```

## System Requirements

- C++11 compatible compiler
- Windows/Linux/macOS
- Terminal/console access

## Installation & Compilation

1. Clone or download the project files
2. Navigate to the AgroXpress directory
3. Compile using g++:
   ```bash
   g++ -std=c++11 -o AgroXpress main.cpp User.cpp Customer.cpp Admin.cpp Product.cpp Cart.cpp Order.cpp Payment.cpp FileHandler.cpp
   ```

## Usage

### Default Accounts

The system initializes with sample data including:

**Admin Account:**
- Email: admin@agroxpress.com
- Password: admin123

**Customer Accounts:**
- Email: john@farm.com, Password: pass123
- Email: mary@farm.com, Password: pass123

### Running the System

```bash
./AgroXpress
```

### Sample Workflow

1. **Login** with existing credentials or **Register** as new customer
2. **Browse Products** to view available agrovet items
3. **Add to Cart** desired products with quantities
4. **View Cart** to review selections
5. **Place Order** to confirm purchase
6. **Make Payment** (simulated with 90% success rate)
7. **View Order History** to track orders

## Data Persistence

The system automatically saves data to files:
- `users.dat` - User accounts
- `products.dat` - Product inventory
- `orders.dat` - Order records
- `payments.dat` - Payment history

Data is loaded on startup and saved on exit.

## Payment Methods

The system supports multiple payment methods:
- Cash
- M-Pesa
- Card
- Bank Transfer

## Order Status Flow

```
PENDING -> CONFIRMED -> PROCESSING -> SHIPPED -> DELIVERED
    |
    v
CANCELLED
```

## Sample Products

The system includes sample agrovet products:
- Fertilizers (Urea, NPK)
- Herbicides (Atrazine, Glyphosate)
- Seeds (Hybrid Maize, Wheat)
- Pesticides & Fungicides

## Error Handling

- Input validation for all user inputs
- Range checking for numeric values
- File I/O error handling
- Memory management with proper cleanup

## Future Enhancements

- GUI interface
- Multi-threading for concurrent users
- Network support for client-server architecture
- Database integration
- Mobile app integration
- Advanced analytics dashboard

## Technical Specifications

- **Language**: C++11
- **Architecture**: Object-Oriented
- **Data Storage**: File-based (CSV format)
- **Memory Management**: RAII principles
- **Design Patterns**: Template Method, Strategy

## License

This project is for educational purposes to demonstrate OOP concepts in C++.

## Contributing

Feel free to extend the system with additional features or improve existing functionality.

---

**Note**: This is a console-based educational project focused on demonstrating OOP principles. For production use, consider adding security measures, database integration, and a proper GUI interface.
