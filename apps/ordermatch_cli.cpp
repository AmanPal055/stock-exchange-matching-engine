#include "ordermatch/engine.hpp"
#include <iostream>
#include <stdexcept>
#include <string>

void print_side(const char* side, const auto& levels) {
    for (const auto& [price, queue] : levels)
        for (const auto& order : queue)
            std::cout << side << ' ' << order.id << ' ' << price << ' ' << order.quantity << '\n';
}

int main() {
    ordermatch::MatchingEngine engine;
    std::string line;
    while (std::getline(std::cin, line) && line != "EXIT") {
        if (line == "BOOK") {
            print_side("BUY", engine.bids());
            print_side("SELL", engine.asks());
            continue;
        }
        try {
            for (auto trade : engine.submit(ordermatch::parse_limit(line)))
                std::cout << "TRADE " << trade.maker << ' ' << trade.taker << ' '
                          << trade.price << ' ' << trade.quantity << '\n';
        } catch (const std::invalid_argument& error) {
            std::cout << "ERROR " << error.what() << '\n';
        }
    }
}
