#pragma once

#include <string>
#include <string_view>

namespace maumau {

/**
 * A playing card encoded as two characters:
 *   - value char: 'A'..'M'  -> 1..13  (Ace, 2..10, Jack, Queen, King)
 *   - suit  char: '0'..'3'  -> paus, copas, espada, ouro
 *
 * Suit priority (for tie-breaking when choosing the best card to discard):
 *   paus (0) > copas (1) > espada (2) > ouro (3)
 */
class Card {
public:
    Card() = default;
    Card(char value, char suit);

    static Card parse(std::string_view token);

    char value_char() const noexcept { return value_; }
    char suit_char()  const noexcept { return suit_; }

    /** Numeric value 1..13. */
    int value() const noexcept;

    /** 0..3 — lower means higher priority. */
    int suit_priority() const noexcept;

    /** True when this card can legally be discarded on top of `top`. */
    bool matches(const Card& top) const noexcept;

    /**
     * Ordering for the "best card" choice:
     *   higher value wins; on ties, lower suit number wins (paus first).
     */
    bool is_better_than(const Card& other) const noexcept;

    std::string to_string() const;

    bool operator==(const Card& o) const noexcept {
        return value_ == o.value_ && suit_ == o.suit_;
    }
    bool operator!=(const Card& o) const noexcept { return !(*this == o); }

private:
    char value_ = 'A';
    char suit_  = '0';
};

} // namespace maumau
