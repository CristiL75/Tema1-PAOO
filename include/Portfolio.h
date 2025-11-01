#ifndef PORTFOLIO_H
#define PORTFOLIO_H

#include "Stock.h"
#include <cstddef>

class Portfolio {
private:
    Stock** stocks; // dynamic array of pointers to Stock
    std::size_t size;

public:
    Portfolio();
    ~Portfolio();

    // copy & move
    Portfolio(const Portfolio& other);
    Portfolio(Portfolio&& other) noexcept;

    void addStock(const Stock& s);
    std::size_t getSize() const;
    Stock* getStock(std::size_t index) const;
    void display() const;
};

#endif // PORTFOLIO_H
