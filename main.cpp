#include <cassert>
#include <iostream>
#include "order_book.cpp"  // For quick testing; in a real project, split into .h/.cpp

static const char* side_str(Side s) {
    return s == Side::Buy ? "Buy" : "Sell";
}

int main() {
    std::cout << "OrderBook smoke test\n";
    OrderBook ob(/*tickAmount=*/0.01);

    // 1) Add some orders
    std::cout << "Adding orders...\n";
    bool ok = true;

    ok = ob.add(Side::Buy,  1001, /*priceTicks=*/100, /*qty=*/10);
    std::cout << " add(Buy, id=1001, px=100, q=10) -> " << ok << "\n";
    assert(ok);

    ok = ob.add(Side::Sell, 2001, 102, 5);
    std::cout << " add(Sell, id=2001, px=102, q=5) -> " << ok << "\n";
    assert(ok);

    ok = ob.add(Side::Buy,  1002, 101, 7);
    std::cout << " add(Buy, id=1002, px=101, q=7) -> " << ok << "\n";
    assert(ok);

    // 2) Duplicate ID should fail
    ok = ob.add(Side::Buy, 1001, 99, 3);
    std::cout << " add(Buy, id=1001 DUP, px=99, q=3) -> " << ok << " (expected 0)\n";
    assert(!ok);

    // 3) Zero quantity should fail
    ok = ob.add(Side::Sell, 2002, 103, 0);
    std::cout << " add(Sell, id=2002, px=103, q=0) -> " << ok << " (expected 0)\n";
    assert(!ok);

    // 4) Cancel an existing order (should succeed)
    ok = ob.cancel(1001);
    std::cout << " cancel(id=1001) -> " << ok << "\n";
    assert(ok);

    // 5) Cancel the same order again (should fail)
    ok = ob.cancel(1001);
    std::cout << " cancel(id=1001 again) -> " << ok << " (expected 0)\n";
    assert(!ok);

    // 6) Cancel a non-existent id (should fail)
    ok = ob.cancel(9999);
    std::cout << " cancel(id=9999) -> " << ok << " (expected 0)\n";
    assert(!ok);

    // 7) Add a few more and cancel one from the other side
    ok = ob.add(Side::Sell, 2003, 105, 8);
    std::cout << " add(Sell, id=2003, px=105, q=8) -> " << ok << "\n";
    assert(ok);

    ok = ob.cancel(2001);
    std::cout << " cancel(id=2001) -> " << ok << "\n";
    assert(ok);

    std::cout << "All assertions passed. If you see this, basic add/cancel paths are working.\n";
    return 0;
}
