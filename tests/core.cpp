#include "ordermatch/engine.hpp"
#include <stdexcept>

int main() {
    using namespace ordermatch;
    using enum Side;
    MatchingEngine book;
    if (!book.submit({Buy, 9, 9900, 10}).empty()) return 1;
    book.submit({Sell, 4, 10200, 5});
    book.submit({Sell, 1, 10100, 100});
    if (!book.submit({Sell, 2, 10100, 50}).empty()) return 2;
    auto trades = book.submit({Buy, 3, 10200, 120});
    if (trades != std::vector<Trade>{{1, 3, 10100, 100}, {2, 3, 10100, 20}}) return 3;
    if (book.asks().at(10100).front() != Order{Sell, 2, 10100, 30, 4}) return 4;

    auto bids = book.bids();
    auto asks = book.asks();
    for (auto line : {
        "LIMIT BUY 1 10200 1", "LIMIT SELL 3 9800 5", "LIMIT SELL 2 9900 2",
        "LIMIT BUY 5 0 1", "LIMIT BUY 5 -1 1", "LIMIT BUY 5 10 0",
        "LIMIT BUY 5 10 -1", "LIMIT BUY 0 10 1", "LIMIT BID 5 10 1",
        "LIMIT BUY 5 10.5 1", "LIMIT BUY 5 10 1 extra", "CANCEL 1",
        "LIMIT BUY 5 9223372036854775808 2", "LIMIT BUY 5 10 9223372036854775808"
    }) {
        try {
            book.submit(parse_limit(line));
            throw std::runtime_error(line);
        } catch (const std::invalid_argument&) {
            if (book.bids() != bids || book.asks() != asks) return 5;
        }
    }

    trades = book.submit({Buy, 5, 10200, 40});
    if (trades != std::vector<Trade>{{2, 5, 10100, 30}, {4, 5, 10200, 5}}) return 6;
    if (!book.asks().empty() || book.bids().at(10200).front() != Order{Buy, 5, 10200, 5, 6})
        return 7;
    trades = book.submit({Sell, 6, 9800, 17});
    if (trades != std::vector<Trade>{{5, 6, 10200, 5}, {9, 6, 9900, 10}}) return 8;
    if (!book.bids().empty() || book.asks().at(9800).front().quantity != 2) return 9;
}
