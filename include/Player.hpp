#pragma once

#include "Card.hpp"
#include <optional>
#include <vector>

namespace maumau {

/**
 * A player holds an ordered list of cards in hand and keeps the
 * original 1-based id it received on input (used in the output line).
 */
class Player {
public:
    explicit Player(int id) : id_(id) {}

    int id() const noexcept { return id_; }
    std::size_t hand_size() const noexcept { return hand_.size(); }
    bool empty_hand() const noexcept { return hand_.empty(); }
    const std::vector<Card>& hand() const noexcept { return hand_; }

    void receive(const Card& card) { hand_.push_back(card); }

    /** Remove a specific card from the hand (first occurrence). */
    void remove(const Card& card);

    /** Drops every card currently in hand — used between rounds. */
    void clear_hand() noexcept { hand_.clear(); }

    /**
     * Choose the best legal card to play given the current discard top.
     * If `top` is std::nullopt the trash is empty — any card is legal.
     * Returns std::nullopt when no card is legal (player must draw).
     */
    std::optional<Card> pick_best(const std::optional<Card>& top) const;

    /** Sum of hand card values (1..13). Used to pick who is eliminated. */
    int hand_score() const noexcept;

private:
    int id_;
    std::vector<Card> hand_;
};

} // namespace maumau
