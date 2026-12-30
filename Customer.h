#ifndef CUSTOMER_H
#define CUSTOMER_H

#include "User.h"
#include "Product.h"
#include <vector>

class Customer : public User {
private:
    std::vector<Product> cart;

public:
    Customer(std::string username, std::string password);

    const std::vector<Product>& getCart() const;
    void addToCart(const Product& product);
    void clearCart();
};

#endif 