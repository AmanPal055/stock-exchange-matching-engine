#include "ordermatch/engine.hpp"
#include <algorithm>
#include <limits>
#include <stdexcept>

namespace ordermatch {
namespace {
void match(Order& incoming, auto& opposite, auto crosses, std::vector<Trade>& trades) {
    while (incoming.quantity && !opposite.empty()) {
        auto best = opposite.begin();
        if (!crosses(incoming.price, best->first)) break;
        auto& queue = best->second;
        auto& maker = queue.front();
        auto fill = std::min(incoming.quantity, maker.quantity);
        trades.push_back({maker.id, incoming.id, maker.price, fill});
        incoming.quantity -= fill;
        maker.quantity -= fill;
        if (!maker.quantity) queue.pop_front();
        if (queue.empty()) opposite.erase(best);
    }
}
}

std::vector<Trade> MatchingEngine::submit(Order incoming) {
    if (incoming.side != Side::Buy && incoming.side != Side::Sell)
        throw std::invalid_argument("invalid side");
    if (incoming.id <= 0 || incoming.price <= 0 || incoming.quantity <= 0)
        throw std::invalid_argument("ID, ticks and quantity must be positive");
    if (sequence_ == std::numeric_limits<std::uint64_t>::max())
        throw std::invalid_argument("sequence exhausted");
    if (!accepted_.insert(incoming.id).second)
        throw std::invalid_argument("duplicate ID");

    incoming.sequence = ++sequence_;
    std::vector<Trade> trades;
    if (incoming.side == Side::Buy) {
        match(incoming, asks_, std::greater_equal<Price>{}, trades);
        if (incoming.quantity) bids_[incoming.price].push_back(incoming);
    } else {
        match(incoming, bids_, std::less_equal<Price>{}, trades);
        if (incoming.quantity) asks_[incoming.price].push_back(incoming);
    }
    return trades;
}
}
