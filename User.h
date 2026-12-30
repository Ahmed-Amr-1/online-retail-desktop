#ifndef USER_H
#define USER_H

#include <string>

class User {
protected:
    std::string username;
    std::string password;
    std::string userType;

public:
    User(std::string username, std::string password, std::string userType);
    virtual ~User();

    std::string getUsername() const;
    std::string getPassword() const;
    std::string getType() const;
};

#endif 