#ifndef PORTFOLIOSHALLOW_H
#define PORTFOLIOSHALLOW_H

#include "Stock.h"
#include <cstddef>

// PortfolioShallow: a class that intentionally implements a BAD (shallow)
// copy constructor to demonstrate why deep copy is necessary.
class PortfolioShallow {
private:
    Stock** stocks; // dynamic array of pointers to Stock
    std::size_t size;

public:
    PortfolioShallow();
    ~PortfolioShallow();

    // shallow copy (intentionally bad)
    PortfolioShallow(const PortfolioShallow& other);
    PortfolioShallow(PortfolioShallow&& other) noexcept;

    void addStock(const Stock& s);
    std::size_t getSize() const;
    Stock* getStock(std::size_t index) const;
    void display() const;
};

#endif // PORTFOLIOSHALLOW_H
