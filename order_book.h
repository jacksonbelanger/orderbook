#ifndef ORDERBOOK_LIBRARY_H
#define ORDERBOOK_LIBRARY_H
#include <cstdint>

enum class Side { Buy, Sell };

struct Order {
    uint64_t id;
    Side side;
    int price_ticks;
    int quantity;
};

struct MatchEvent {
    uint64_t maker_id;
    uint64_t taker_id;
    int price_ticks;
    int quantity;
};

class OrderBook {
public:
    void add(Side side, uint64_t id, int price_ticks, int qty);
    bool cancel(uint64_t id);
};

#endif