#include "User.h"

User::User(std::string username, std::string password, std::string userType)
    : username(username), password(password), userType(userType) {}

User::~User() {}

std::string User::getUsername() const { return username; }
std::string User::getPassword() const { return password; }
std::string User::getType() const { return userType; }