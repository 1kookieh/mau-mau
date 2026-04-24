#include "Player.hpp"

#include <algorithm>

namespace maumau {

void Player::remove(const Card& card) {
    auto it = std::find(hand_.begin(), hand_.end(), card);
    if (it != hand_.end()) hand_.erase(it);
}

std::optional<Card> Player::pick_best(const std::optional<Card>& top) const {
    const Card* best = nullptr;
    for (const auto& c : hand_) {
        const bool legal = !top.has_value() || c.matches(*top);
        if (!legal) continue;
        if (best == nullptr || c.is_better_than(*best)) best = &c;
    }
    if (best == nullptr) return std::nullopt;
    return *best;
}

int Player::hand_score() const noexcept {
    int total = 0;
    for (const auto& c : hand_) total += c.value();
    return total;
}

} // namespace maumau
