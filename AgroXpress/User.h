#ifndef USER_H
#define USER_H

#include <string>
#include <iostream>

class User {
protected:
    int userID;
    std::string name;
    std::string email;
    std::string password;
    bool isLoggedIn;

public:
    User(int id, std::string n, std::string e, std::string p);
    virtual ~User() = default;

    // Pure virtual functions (abstraction)
    virtual void login() = 0;
    virtual void displayDetails() const = 0;

    // Common functionality
    void logout();
    bool authenticate(const std::string& inputPassword) const;

    // Getters and setters (encapsulation)
    int getUserID() const;
    std::string getName() const;
    std::string getEmail() const;
    void setName(const std::string& newName);
    void setEmail(const std::string& newEmail);
    void setPassword(const std::string& newPassword);
    bool getLoginStatus() const;

    // Utility functions
    virtual void displayMenu() = 0;
};

#endif
