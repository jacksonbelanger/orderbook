#include <cstdint>
#include <cstddef>
#include <iostream>
#include <map>
#include <unordered_map>
#include <list>

using OrderId = std::uint64_t;
using PriceTick = std::uint32_t;
using Quantity = std::uint32_t;

enum class Side { Buy, Sell };

struct Order {
    OrderId id;
    Side side;
    PriceTick priceTicks;
    Quantity quantity;
};

using OrderIter = std::list<Order>::iterator;

struct Level {
    Quantity quantity{};
    std::list<Order> orderQueue;
};

using LevelsIter = std::map<PriceTick, Level>::iterator;

struct OrderHandle {
    Side side;
    OrderIter orderIter;
    LevelsIter levelsIter;
};

class OrderBook {
private:
    std::map<PriceTick, Level> buyLevels;
    std::map<PriceTick, Level> sellLevels;
    std::unordered_map<OrderId, OrderHandle> orderMap;
    double tickAmount;

public:
    explicit OrderBook(double tickAmount) : tickAmount(tickAmount) {}

    bool add(Side side, OrderId id, PriceTick priceTicks, Quantity qty) {
        if (orderMap.contains(id) || qty == 0) {
            return false;
        }

        std::map<PriceTick, Level>& levels = (side == Side::Buy) ? buyLevels : sellLevels;
        auto [levelIter, inserted] = levels.try_emplace(priceTicks);
        auto& level = levelIter->second;

        // insert order to levels
        auto orderIter = level.orderQueue.emplace(level.orderQueue.end(), id, side, priceTicks, qty);

        // insert order handle to orderMap
        orderMap.emplace(id, OrderHandle{side, orderIter, levelIter});

        level.quantity += qty;

        return true;
    }

    bool cancel(OrderId id) {
        auto orderHandle = orderMap.find(id);

        if (orderHandle == orderMap.end()) {
            return false;
        }

        const Side side = orderHandle->second.side;
        OrderIter orderIter = orderHandle->second.orderIter;
        LevelsIter levelsIter = orderHandle->second.levelsIter;
        Quantity quantity = orderIter->quantity;

        std::map<PriceTick, Level>& levels = (side == Side::Buy) ? buyLevels : sellLevels;

        Level& level = levelsIter->second;

        // erase order from queue
        level.orderQueue.erase(orderIter);

        // erase order handle from map
        orderMap.erase(id);

        if (level.orderQueue.empty()) {
            levels.erase(levelsIter);
        } else {
            level.quantity -= quantity;
        }

        return true;
    }
};

