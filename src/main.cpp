#include <iostream>
#include "../include/Portfolio.h"
#include "../include/Stock.h"
#include "../include/MarketSimulator.h"
#include "../include/PortfolioShallow.h"

int main()
{
    std::cout << "--- Program start ---\n";

    Portfolio p1;
    p1.addStock(Stock("AAPL", 150.0));
    p1.addStock(Stock("GOOG", 2800.0));
    p1.display();

    std::cout << "\n-- Copying portfolio p1 to p2 --\n";
    Portfolio p2 = p1; // copy constructor
    p2.display();

    std::cout << "\n-- Moving portfolio p1 to p3 --\n";
    Portfolio p3 = std::move(p1); // move constructor
    std::cout << "After move, p1 size: " << p1.getSize() << "\n";
    p3.display();

    std::cout << "\n-- Simulating markets --\n";
    MarketSimulator sim;
    sim.simulate(p2);
    sim.simulate(p3);

#ifdef DEMO_BAD_COPY
    std::cout << "\n-- DEMO: shallow-copy (bad) using PortfolioShallow (only when DEMO_BAD_COPY=ON) --\n";
    PortfolioShallow ps1;
    ps1.addStock(Stock("TSLA", 700.0));
    ps1.addStock(Stock("MSFT", 300.0));
    ps1.display();

    std::cout << "-> Copying ps1 to ps2 (shallow copy)\n";
    PortfolioShallow ps2 = ps1; // shallow copy: both own same Stock* pointers
    ps2.display();

    std::cout << "Note: when ps1 and ps2 are destroyed both will attempt to delete the same Stock* pointers, leading to double-delete (undefined behavior). This demo is only enabled when building with -DDEMO_BAD_COPY=ON.\n";
#endif

    std::cout << "\n-- Final state --\n";
    p2.display();
    p3.display();

    std::cout << "--- Program end (destructors will run) ---\n";
    return 0;
}
