#ifndef STOCK_H
#define STOCK_H

#include <string>

class Stock {
private:
    std::string symbol;
    double price;

public:
    Stock(const std::string& symbol, double price);
    ~Stock();

    // copy & move
    Stock(const Stock& other);
    Stock(Stock&& other) noexcept;

    // accessors
    std::string getSymbol() const;
    double getPrice() const;
    void setPrice(double newPrice);
};

#endif // STOCK_H
