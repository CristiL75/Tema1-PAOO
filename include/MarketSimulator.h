#ifndef MARKETSIMULATOR_H
#define MARKETSIMULATOR_H

#include "Portfolio.h"

class MarketSimulator {
public:
    MarketSimulator();
    ~MarketSimulator();

    // Simulate modifies prices in the given portfolio
    void simulate(Portfolio& p) const;
};

#endif // MARKETSIMULATOR_H
