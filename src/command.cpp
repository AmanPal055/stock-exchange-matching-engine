#include "ordermatch/engine.hpp"
#include <charconv>
#include <sstream>
#include <stdexcept>
#include <string>

namespace ordermatch {
namespace {
std::int64_t number(const std::string& token) {
    std::int64_t value{};
    auto end = token.data() + token.size();
    auto result = std::from_chars(token.data(), end, value);
    if (result.ec != std::errc{} || result.ptr != end)
        throw std::invalid_argument("invalid integer");
    return value;
}
}

Order parse_limit(std::string_view line) {
    std::istringstream input{std::string(line)};
    std::string command, side, id, price, quantity, extra;
    if (!(input >> command >> side >> id >> price >> quantity) || input >> extra ||
        command != "LIMIT" || (side != "BUY" && side != "SELL"))
        throw std::invalid_argument("expected LIMIT BUY|SELL id ticks quantity");
    return {side == "BUY" ? Side::Buy : Side::Sell, number(id), number(price), number(quantity)};
}
}
