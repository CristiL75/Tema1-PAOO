#include "../include/Portfolio.h"
#include <iostream>

Portfolio::Portfolio()
    : stocks(nullptr), size(0)
{
    std::cout << "[Portfolio] Default constructor" << "\n";
}

Portfolio::~Portfolio()
{
    std::cout << "[Portfolio] Destructor (freeing stocks)" << "\n";
    if (stocks) {
        for (std::size_t i = 0; i < size; ++i) {
            delete stocks[i];
        }
        delete[] stocks;
        stocks = nullptr;
        size = 0;
    }
}

// deep copy
Portfolio::Portfolio(const Portfolio& other)
    : stocks(nullptr), size(0)
{
    // Proper deep copy (always used for Portfolio)
    std::cout << "[Portfolio] Copy constructor" << "\n";
    if (other.size == 0) return;
    stocks = new Stock*[other.size];
    for (std::size_t i = 0; i < other.size; ++i) {
        stocks[i] = new Stock(*other.stocks[i]); // deep copy each Stock
    }
    size = other.size;
}

// move constructor
Portfolio::Portfolio(Portfolio&& other) noexcept
    : stocks(other.stocks), size(other.size)
{
    std::cout << "[Portfolio] Move constructor" << "\n";
    other.stocks = nullptr;
    other.size = 0;
}

void Portfolio::addStock(const Stock& s)
{
    Stock* p = new Stock(s); // use Stock's copy constructor
    // allocate new array with size+1
    Stock** newArr = new Stock*[size + 1];
    for (std::size_t i = 0; i < size; ++i) newArr[i] = stocks[i];
    newArr[size] = p;
    delete[] stocks;
    stocks = newArr;
    ++size;
}

std::size_t Portfolio::getSize() const { return size; }

Stock* Portfolio::getStock(std::size_t index) const
{
    if (!stocks || index >= size) return nullptr;
    return stocks[index];
}

void Portfolio::display() const
{
    std::cout << "[Portfolio] Contents (" << size << ")\n";
    for (std::size_t i = 0; i < size; ++i) {
        const Stock* s = stocks[i];
        if (s) {
            std::cout << " - " << s->getSymbol() << " : " << s->getPrice() << "\n";
        }
    }
}
