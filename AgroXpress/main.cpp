#include <iostream>
#include <vector>
#include <string>
#include <limits>
#include <cstdlib>
#include <ctime>

#include "User.h"
#include "Customer.h"
#include "Admin.h"
#include "Product.h"
#include "Cart.h"
#include "Order.h"
#include "Payment.h"
#include "FileHandler.h"

// Function prototypes
void displayWelcomeScreen();
void displayMainMenu();
void initializeSampleData(std::vector<User*>& users, std::vector<Product>& products);
User* login(std::vector<User*>& users);
User* registerUser(std::vector<User*>& users);
void handleCustomerMenu(Customer* customer, std::vector<Product>& products, std::vector<Order>& orders, std::vector<Payment>& payments);
void handleAdminMenu(Admin* admin, std::vector<User*>& users, std::vector<Product>& products, std::vector<Order>& orders, std::vector<Payment>& payments);
void clearInputBuffer();
int getValidatedInput(const std::string& prompt, int min, int max);
double getValidatedDouble(const std::string& prompt, double min);

int main() {
    // Initialize random seed
    srand(time(0));
    
    // Data containers
    std::vector<User*> users;
    std::vector<Product> products;
    std::vector<Order> orders;
    std::vector<Payment> payments;
    
    // File handler for data persistence
    FileHandler fileHandler;
    
    // Load existing data or initialize with sample data
    users = fileHandler.loadUsers();
    products = fileHandler.loadProducts();
    orders = fileHandler.loadOrders();
    payments = fileHandler.loadPayments();
    
    // If no data exists, initialize with sample data
    if (users.empty()) {
        initializeSampleData(users, products);
    }
    
    User* currentUser = nullptr;
    bool running = true;
    
    displayWelcomeScreen();
    
    while (running) {
        if (currentUser == nullptr) {
            displayMainMenu();
            int choice = getValidatedInput("Enter your choice: ", 1, 3);
            
            switch (choice) {
                case 1: // Login
                    currentUser = login(users);
                    break;
                case 2: // Register
                    currentUser = registerUser(users);
                    break;
                case 3: // Exit
                    running = false;
                    std::cout << "Thank you for using AgroXpress. Goodbye!\n";
                    break;
            }
        } else {
            // User is logged in, display appropriate menu
            Customer* customer = dynamic_cast<Customer*>(currentUser);
            Admin* admin = dynamic_cast<Admin*>(currentUser);
            
            if (customer) {
                handleCustomerMenu(customer, products, orders, payments);
            } else if (admin) {
                handleAdminMenu(admin, users, products, orders, payments);
            }
            
            // Check if user logged out
            if (currentUser != nullptr && !currentUser->getLoginStatus()) {
                currentUser = nullptr;
            }
        }
    }
    
    // Save data before exiting
    fileHandler.saveUsers(users);
    fileHandler.saveProducts(products);
    fileHandler.saveOrders(orders);
    fileHandler.savePayments(payments);
    
    // Clean up memory
    for (auto user : users) {
        delete user;
    }
    
    return 0;
}

void displayWelcomeScreen() {
    std::cout << "\n";
    std::cout << "========================================\n";
    std::cout << "    WELCOME TO AGROXPRESS SYSTEM      \n";
    std::cout << "    Agrovet Ordering & Management      \n";
    std::cout << "========================================\n";
    std::cout << "      Your Trusted Agricultural Partner\n";
    std::cout << "========================================\n\n";
}

void displayMainMenu() {
    std::cout << "\n=== MAIN MENU ===\n";
    std::cout << "1. Login\n";
    std::cout << "2. Register as New Customer\n";
    std::cout << "3. Exit System\n";
}

void initializeSampleData(std::vector<User*>& users, std::vector<Product>& products) {
    // Create default admin
    Admin* admin = new Admin(1, "System Admin", "admin@agroxpress.com", "admin123");
    users.push_back(admin);
    
    // Create sample customers
    Customer* customer1 = new Customer(101, "John Farmer", "john@farm.com", "pass123");
    Customer* customer2 = new Customer(102, "Mary Grower", "mary@farm.com", "pass123");
    users.push_back(customer1);
    users.push_back(customer2);
    
    // Create sample products
    products.push_back(Product(1, "Urea Fertilizer", 45.99, 100, "Fertilizer", "High-quality nitrogen fertilizer for crops"));
    products.push_back(Product(2, "NPK 20-20-20", 55.50, 75, "Fertilizer", "Balanced fertilizer for general use"));
    products.push_back(Product(3, "Atrazine Herbicide", 120.00, 50, "Herbicide", "Pre-emergence weed control"));
    products.push_back(Product(4, "Glyphosate Weed Killer", 85.75, 60, "Herbicide", "Broad-spectrum weed control"));
    products.push_back(Product(5, "Hybrid Maize Seeds", 35.25, 200, "Seeds", "High-yield hybrid maize variety"));
    products.push_back(Product(6, "Wheat Seeds", 28.50, 150, "Seeds", "Premium wheat variety"));
    products.push_back(Product(7, "Pesticide Spray", 65.00, 40, "Pesticide", "Broad-spectrum pest control"));
    products.push_back(Product(8, "Fungicide Treatment", 95.25, 30, "Fungicide", "Prevents fungal diseases"));
    
    std::cout << "Sample data initialized successfully!\n";
}

User* login(std::vector<User*>& users) {
    std::string email, password;
    
    std::cout << "\n=== LOGIN ===\n";
    std::cout << "Email: ";
    std::cin.ignore();
    std::getline(std::cin, email);
    
    std::cout << "Password: ";
    std::getline(std::cin, password);
    
    for (auto user : users) {
        if (user->getEmail() == email && user->authenticate(password)) {
            user->login();
            std::cout << "Login successful!\n";
            return user;
        }
    }
    
    std::cout << "Invalid email or password. Please try again.\n";
    return nullptr;
}

User* registerUser(std::vector<User*>& users) {
    std::string name, email, password, confirmPassword;
    
    std::cout << "\n=== REGISTRATION ===\n";
    
    std::cout << "Full Name: ";
    std::cin.ignore();
    std::getline(std::cin, name);
    
    std::cout << "Email: ";
    std::getline(std::cin, email);
    
    // Check if email already exists
    for (auto user : users) {
        if (user->getEmail() == email) {
            std::cout << "Email already registered. Please use a different email.\n";
            return nullptr;
        }
    }
    
    std::cout << "Password: ";
    std::getline(std::cin, password);
    
    std::cout << "Confirm Password: ";
    std::getline(std::cin, confirmPassword);
    
    if (password != confirmPassword) {
        std::cout << "Passwords do not match. Registration failed.\n";
        return nullptr;
    }
    
    // Generate new user ID
    int newID = 101; // Start customer IDs from 101
    for (auto user : users) {
        if (user->getUserID() >= newID) {
            newID = user->getUserID() + 1;
        }
    }
    
    // Create new customer
    Customer* newCustomer = new Customer(newID, name, email, password);
    users.push_back(newCustomer);
    
    std::cout << "Registration successful! You can now login.\n";
    return nullptr; // Return nullptr so user can login separately
}

void handleCustomerMenu(Customer* customer, std::vector<Product>& products, std::vector<Order>& orders, std::vector<Payment>& payments) {
    int choice;
    bool inCustomerMenu = true;
    
    while (inCustomerMenu && customer->getLoginStatus()) {
        customer->displayMenu();
        choice = getValidatedInput("", 1, 9);
        
        switch (choice) {
            case 1: // Browse Products
                customer->browseProducts(products);
                break;
                
            case 2: // View Cart
                customer->viewCart(products);
                break;
                
            case 3: // Add to Cart
                {
                    int productID, quantity;
                    customer->browseProducts(products);
                    productID = getValidatedInput("Enter Product ID: ", 1, 999);
                    quantity = getValidatedInput("Enter Quantity: ", 1, 100);
                    customer->addToCart(products, productID, quantity);
                }
                break;
                
            case 4: // Remove from Cart
                {
                    int productID;
                    customer->viewCart(products);
                    if (!customer->getCartTotal(products) == 0) {
                        productID = getValidatedInput("Enter Product ID to remove: ", 1, 999);
                        customer->removeFromCart(productID);
                    }
                }
                break;
                
            case 5: // Place Order
                customer->placeOrder(products, orders);
                break;
                
            case 6: // View Order History
                customer->viewOrderHistory(products);
                break;
                
            case 7: // Update Profile
                customer->updateProfile();
                break;
                
            case 8: // View Profile
                customer->viewProfile();
                break;
                
            case 9: // Logout
                customer->logout();
                inCustomerMenu = false;
                break;
        }
    }
}

void handleAdminMenu(Admin* admin, std::vector<User*>& users, std::vector<Product>& products, std::vector<Order>& orders, std::vector<Payment>& payments) {
    int choice;
    bool inAdminMenu = true;
    
    while (inAdminMenu && admin->getLoginStatus()) {
        admin->displayMenu();
        choice = getValidatedInput("", 1, 8);
        
        switch (choice) {
            case 1: // Product Management
                {
                    std::cout << "\n=== Product Management ===\n";
                    std::cout << "1.1 Add Product\n";
                    std::cout << "1.2 Remove Product\n";
                    std::cout << "1.3 Update Product\n";
                    std::cout << "1.4 View All Products\n";
                    std::cout << "1.5 Search Product\n";
                    std::cout << "Enter choice: ";
                    int subChoice = getValidatedInput("", 1, 5);
                    
                    switch (subChoice) {
                        case 1: admin->addProduct(products); break;
                        case 2: admin->removeProduct(products); break;
                        case 3: admin->updateProduct(products); break;
                        case 4: admin->viewAllProducts(products); break;
                        case 5: admin->searchProduct(products); break;
                    }
                }
                break;
                
            case 2: // Inventory Management
                {
                    std::cout << "\n=== Inventory Management ===\n";
                    std::cout << "2.1 Update Inventory\n";
                    std::cout << "2.2 View Low Stock Products\n";
                    std::cout << "2.3 Generate Inventory Report\n";
                    std::cout << "Enter choice: ";
                    int subChoice = getValidatedInput("", 1, 3);
                    
                    switch (subChoice) {
                        case 1: admin->updateInventory(products); break;
                        case 2: admin->viewLowStockProducts(products); break;
                        case 3: admin->generateInventoryReport(products); break;
                    }
                }
                break;
                
            case 3: // Order Management
                {
                    std::cout << "\n=== Order Management ===\n";
                    std::cout << "3.1 View All Orders\n";
                    std::cout << "3.2 Update Order Status\n";
                    std::cout << "3.3 View Order Details\n";
                    std::cout << "3.4 Cancel Order\n";
                    std::cout << "Enter choice: ";
                    int subChoice = getValidatedInput("", 1, 4);
                    
                    switch (subChoice) {
                        case 1: admin->viewAllOrders(orders); break;
                        case 2: admin->updateOrderStatus(orders); break;
                        case 3: admin->viewOrderDetails(orders, products); break;
                        case 4: admin->cancelOrder(orders, payments); break;
                    }
                }
                break;
                
            case 4: // Payment Management
                {
                    std::cout << "\n=== Payment Management ===\n";
                    std::cout << "4.1 View All Payments\n";
                    std::cout << "4.2 Process Refund\n";
                    std::cout << "4.3 Generate Payment Report\n";
                    std::cout << "Enter choice: ";
                    int subChoice = getValidatedInput("", 1, 3);
                    
                    switch (subChoice) {
                        case 1: admin->viewAllPayments(payments); break;
                        case 2: admin->processRefund(payments); break;
                        case 3: admin->generatePaymentReport(payments); break;
                    }
                }
                break;
                
            case 5: // User Management
                {
                    std::cout << "\n=== User Management ===\n";
                    std::cout << "5.1 View All Users\n";
                    std::cout << "5.2 Manage User\n";
                    std::cout << "Enter choice: ";
                    int subChoice = getValidatedInput("", 1, 2);
                    
                    switch (subChoice) {
                        case 1: admin->viewAllUsers(users); break;
                        case 2: admin->manageUser(users); break;
                    }
                }
                break;
                
            case 6: // System Management
                {
                    std::cout << "\n=== System Management ===\n";
                    std::cout << "6.1 Generate System Report\n";
                    std::cout << "6.2 Backup Data\n";
                    std::cout << "6.3 Restore Data\n";
                    std::cout << "Enter choice: ";
                    int subChoice = getValidatedInput("", 1, 3);
                    
                    switch (subChoice) {
                        case 1: admin->generateSystemReport(products, orders, payments); break;
                        case 2: admin->backupData(); break;
                        case 3: admin->restoreData(); break;
                    }
                }
                break;
                
            case 7: // Analytics
                {
                    std::cout << "\n=== Analytics ===\n";
                    std::cout << "7.1 View Sales Analytics\n";
                    std::cout << "7.2 View Product Analytics\n";
                    std::cout << "Enter choice: ";
                    int subChoice = getValidatedInput("", 1, 2);
                    
                    switch (subChoice) {
                        case 1: admin->viewSalesAnalytics(orders); break;
                        case 2: admin->viewProductAnalytics(products, orders); break;
                    }
                }
                break;
                
            case 8: // Logout
                admin->logout();
                inAdminMenu = false;
                break;
        }
    }
}

void clearInputBuffer() {
    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

int getValidatedInput(const std::string& prompt, int min, int max) {
    int value;
    while (true) {
        if (!prompt.empty()) {
            std::cout << prompt;
        }
        std::cin >> value;
        
        if (std::cin.fail() || value < min || value > max) {
            std::cout << "Invalid input. Please enter a number between " << min << " and " << max << ".\n";
            clearInputBuffer();
        } else {
            clearInputBuffer();
            return value;
        }
    }
}

double getValidatedDouble(const std::string& prompt, double min) {
    double value;
    while (true) {
        if (!prompt.empty()) {
            std::cout << prompt;
        }
        std::cin >> value;
        
        if (std::cin.fail() || value < min) {
            std::cout << "Invalid input. Please enter a number greater than or equal to " << min << ".\n";
            clearInputBuffer();
        } else {
            clearInputBuffer();
            return value;
        }
    }
}
