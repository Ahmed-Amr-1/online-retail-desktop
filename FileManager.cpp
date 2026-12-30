#include "FileManager.h"
#include <fstream>
#include <sstream>

FileManager::FileManager(std::string pFile, std::string uFile)
    : productsFileName(pFile), usersFileName(uFile) {}

void FileManager::saveProducts(const std::vector<Product>& products) {
    std::ofstream outFile(productsFileName);
    if (!outFile.is_open()) return;

    for (const auto& p : products) {
        outFile << p.getId() << "," 
                << p.getName() << "," 
                << p.getPrice() << "," 
                << p.getStock() << "\n";
    }
    outFile.close();
}

std::vector<Product> FileManager::loadProducts() {
    std::vector<Product> products;
    std::ifstream inFile(productsFileName);
    if (!inFile.is_open()) return products;

    std::string line;
    while (std::getline(inFile, line)) {
        if (line.empty()) continue;
        std::stringstream ss(line);
        std::string idStr, name, priceStr, stockStr;

        if (std::getline(ss, idStr, ',') &&
            std::getline(ss, name, ',') &&
            std::getline(ss, priceStr, ',') &&
            std::getline(ss, stockStr, ',')) {
            
            int id = std::stoi(idStr);
            double price = std::stod(priceStr);
            int stock = std::stoi(stockStr);
            products.push_back(Product(id, name, price, stock));
        }
    }
    inFile.close();
    return products;
}

void FileManager::saveUsers(const std::vector<User*>& users) {
    std::ofstream outFile(usersFileName);
    if (!outFile.is_open()) return;

    for (const auto* u : users) {
        outFile << u->getUsername() << "," 
                << u->getPassword() << "," 
                << u->getType() << "\n";
    }
    outFile.close();
}

std::vector<User*> FileManager::loadUsers() {
    std::vector<User*> users;
    std::ifstream inFile(usersFileName);
    if (!inFile.is_open()) return users;

    std::string line;
    while (std::getline(inFile, line)) {
        if (line.empty()) continue;
        std::stringstream ss(line);
        std::string username, password, type;

        if (std::getline(ss, username, ',') &&
            std::getline(ss, password, ',') &&
            std::getline(ss, type, ',')) {
            
            if (type == "Admin") {
                users.push_back(new Admin(username, password));
            } else if (type == "Customer") {
                users.push_back(new Customer(username, password));
            }
        }
    }
    inFile.close();
    return users;
}