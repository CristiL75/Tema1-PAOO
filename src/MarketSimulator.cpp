#include "../include/MarketSimulator.h"
#include <iostream>
#include <cstdlib>
#include <ctime>

MarketSimulator::MarketSimulator()
{
    std::cout << "[MarketSimulator] Constructor" << "\n";
    std::srand(static_cast<unsigned>(std::time(nullptr)));
}

MarketSimulator::~MarketSimulator()
{
    std::cout << "[MarketSimulator] Destructor" << "\n";
}

void MarketSimulator::simulate(Portfolio& p) const
{
    std::cout << "[MarketSimulator] Simulating portfolio with " << p.getSize() << " stocks\n";
    for (std::size_t i = 0; i < p.getSize(); ++i) {
        Stock* s = p.getStock(i);
        if (!s) continue;
        // simple price variation: +/- up to 10%
        double changeFactor = 0.9 + (std::rand() / (double)RAND_MAX) * 0.2; // [0.9,1.1]
        double newPrice = s->getPrice() * changeFactor;
        s->setPrice(newPrice);
        std::cout << "  [MarketSimulator] " << s->getSymbol() << " -> " << newPrice << "\n";
    }
}
