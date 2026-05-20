#include "User.h"
#include <iostream>

User::User(int id, std::string n, std::string e, std::string p) 
    : userID(id), name(n), email(e), password(p), isLoggedIn(false) {}

void User::logout() {
    isLoggedIn = false;
    std::cout << "You have been logged out successfully.\n";
}

bool User::authenticate(const std::string& inputPassword) const {
    return inputPassword == password;
}

// Getters
int User::getUserID() const {
    return userID;
}

std::string User::getName() const {
    return name;
}

std::string User::getEmail() const {
    return email;
}

bool User::getLoginStatus() const {
    return isLoggedIn;
}

// Setters
void User::setName(const std::string& newName) {
    name = newName;
}

void User::setEmail(const std::string& newEmail) {
    email = newEmail;
}

void User::setPassword(const std::string& newPassword) {
    password = newPassword;
}
