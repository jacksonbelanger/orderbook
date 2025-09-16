#include "order_book.h"
#include <iostream>

int main() {
    OrderBook book;
    book.add(Side::Buy, 1, 10000, 50);
    std::cout << "OrderBook demo stub running!" << std::endl;
}