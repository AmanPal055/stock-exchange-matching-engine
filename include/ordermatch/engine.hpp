#pragma once
#include <cstdint>
#include <deque>
#include <functional>
#include <map>
#include <string_view>
#include <unordered_set>
#include <vector>

namespace ordermatch {
using OrderId = std::int64_t;
using Price = std::int64_t;
using Quantity = std::int64_t;
enum class Side { Buy, Sell };

struct Order {
    Side side;
    OrderId id;
    Price price;
    Quantity quantity;
    std::uint64_t sequence = 0;
    bool operator==(const Order&) const = default;
};

struct Trade {
    OrderId maker;
    OrderId taker;
    Price price;
    Quantity quantity;
    bool operator==(const Trade&) const = default;
};

Order parse_limit(std::string_view line);

class MatchingEngine {
public:
    std::vector<Trade> submit(Order incoming);
    const auto& bids() const { return bids_; }
    const auto& asks() const { return asks_; }
private:
    using Level = std::deque<Order>;
    std::map<Price, Level, std::greater<Price>> bids_;
    std::map<Price, Level> asks_;
    std::unordered_set<OrderId> accepted_;
    std::uint64_t sequence_ = 0;
};
}
