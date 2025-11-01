#include "../include/PortfolioShallow.h"
#include <iostream>

PortfolioShallow::PortfolioShallow()
    : stocks(nullptr), size(0)
{
    std::cout << "[PortfolioShallow] Default constructor" << "\n";
}

PortfolioShallow::~PortfolioShallow()
{
    std::cout << "[PortfolioShallow] Destructor (freeing stocks)" << "\n";
    if (stocks) {
        for (std::size_t i = 0; i < size; ++i) {
            delete stocks[i];
        }
        delete[] stocks;
        stocks = nullptr;
        size = 0;
    }
}

// INTENTIONALLY BAD: shallow copy
PortfolioShallow::PortfolioShallow(const PortfolioShallow& other)
    : stocks(other.stocks), size(other.size)
{
    std::cout << "[PortfolioShallow] Shallow copy constructor (BAD)" << "\n";
}

// move constructor (similar to Portfolio)
PortfolioShallow::PortfolioShallow(PortfolioShallow&& other) noexcept
    : stocks(other.stocks), size(other.size)
{
    std::cout << "[PortfolioShallow] Move constructor" << "\n";
    other.stocks = nullptr;
    other.size = 0;
}

void PortfolioShallow::addStock(const Stock& s)
{
    Stock* p = new Stock(s);
    Stock** newArr = new Stock*[size + 1];
    for (std::size_t i = 0; i < size; ++i) newArr[i] = stocks[i];
    newArr[size] = p;
    delete[] stocks;
    stocks = newArr;
    ++size;
}

std::size_t PortfolioShallow::getSize() const { return size; }

Stock* PortfolioShallow::getStock(std::size_t index) const
{
    if (!stocks || index >= size) return nullptr;
    return stocks[index];
}

void PortfolioShallow::display() const
{
    std::cout << "[PortfolioShallow] Contents (" << size << ")\n";
    for (std::size_t i = 0; i < size; ++i) {
        const Stock* s = stocks[i];
        if (s) {
            std::cout << " - " << s->getSymbol() << " : " << s->getPrice() << "\n";
        }
    }
}
