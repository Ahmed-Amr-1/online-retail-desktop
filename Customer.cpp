#include "Customer.h"

Customer::Customer(std::string username, std::string password)
    : User(username, password, "Customer") {}

const std::vector<Product>& Customer::getCart() const {
    return cart;
}

void Customer::addToCart(const Product& product) {
    cart.push_back(product);
}

void Customer::clearCart() {
    cart.clear();
}