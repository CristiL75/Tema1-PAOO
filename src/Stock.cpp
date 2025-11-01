#include "../include/Stock.h"
#include <iostream>

Stock::Stock(const std::string& symbol, double price)
    : symbol(symbol), price(price)
{
    std::cout << "[Stock] Constructor: " << this->symbol << " @ " << this->price << "\n";
}

Stock::~Stock()
{
    std::cout << "[Stock] Destructor: " << this->symbol << "\n";
}

Stock::Stock(const Stock& other)
    : symbol(other.symbol), price(other.price)
{
    std::cout << "[Stock] Copy constructor: " << this->symbol << "\n";
}

Stock::Stock(Stock&& other) noexcept
    : symbol(std::move(other.symbol)), price(other.price)
{
    std::cout << "[Stock] Move constructor: " << this->symbol << "\n";
    other.price = 0.0;
}

std::string Stock::getSymbol() const { return symbol; }
double Stock::getPrice() const { return price; }
void Stock::setPrice(double newPrice) { price = newPrice; }
