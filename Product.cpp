#include "Product.h"

Product::Product(int id, std::string name, double price, int stock) 
    : id(id), name(name), price(price), stock(stock) {}

int Product::getId() const { return id; }
std::string Product::getName() const { return name; }
double Product::getPrice() const { return price; }
int Product::getStock() const { return stock; }

void Product::setStock(int newStock) { 
    stock = newStock; 
}

bool Product::reduceStock(int amount) {
    if (stock >= amount) {
        stock -= amount;
        return true;
    }
    return false; 
}