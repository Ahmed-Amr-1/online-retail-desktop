#ifndef FILEMANAGER_H
#define FILEMANAGER_H

#include "Product.h"
#include "User.h"
#include "Admin.h"
#include "Customer.h"
#include <vector>
#include <string>

class FileManager {
private:
    std::string productsFileName;
    std::string usersFileName;

public:
    FileManager(std::string pFile = "products.txt", std::string uFile = "users.txt");

    void saveProducts(const std::vector<Product>& products);
    std::vector<Product> loadProducts();

    void saveUsers(const std::vector<User*>& users);
    std::vector<User*> loadUsers();
};

#endif 