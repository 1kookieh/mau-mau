#include "Card.hpp"

#include <stdexcept>

namespace maumau {

Card::Card(char value, char suit) : value_(value), suit_(suit) {
    if (value < 'A' || value > 'M')
        throw std::invalid_argument("Invalid card value");
    if (suit < '0' || suit > '3')
        throw std::invalid_argument("Invalid card suit");
}

Card Card::parse(std::string_view token) {
    if (token.size() != 2)
        throw std::invalid_argument("Card token must have exactly 2 characters");
    return Card(token[0], token[1]);
}

int Card::value() const noexcept { return value_ - 'A' + 1; }

int Card::suit_priority() const noexcept { return suit_ - '0'; }

bool Card::matches(const Card& top) const noexcept {
    return value_ == top.value_ || suit_ == top.suit_;
}

bool Card::is_better_than(const Card& other) const noexcept {
    if (value() != other.value()) return value() > other.value();
    return suit_priority() < other.suit_priority();
}

std::string Card::to_string() const {
    return {value_, suit_};
}

} // namespace maumau
