#include "Card.hpp"
#include "test_utils.hpp"

using namespace maumau;

TEST(card_parse_basic) {
    Card c = Card::parse("K0"); // valete de paus (K -> 11)
    ASSERT_EQ(c.value(), 11);
    ASSERT_EQ(c.suit_priority(), 0);
    ASSERT_EQ(c.to_string(), std::string("K0"));
}

TEST(card_parse_all_values) {
    for (char v = 'A'; v <= 'M'; ++v) {
        for (char s = '0'; s <= '3'; ++s) {
            std::string t = {v, s};
            Card c = Card::parse(t);
            ASSERT_EQ(c.value(), v - 'A' + 1);
            ASSERT_EQ(c.suit_priority(), s - '0');
        }
    }
}

TEST(card_matches_by_value_or_suit) {
    Card top = Card::parse("E1"); // 5 copas
    ASSERT_TRUE(Card::parse("E3").matches(top)); // same value
    ASSERT_TRUE(Card::parse("M1").matches(top)); // same suit
    ASSERT_TRUE(!Card::parse("B2").matches(top));
}

TEST(card_is_better_than_by_value) {
    ASSERT_TRUE(Card::parse("M0").is_better_than(Card::parse("L0")));
    ASSERT_TRUE(!Card::parse("A3").is_better_than(Card::parse("B0")));
}

TEST(card_is_better_than_tie_breaks_by_suit) {
    // Same value (C=3); paus (0) beats copas (1) beats espada (2) beats ouro (3).
    ASSERT_TRUE(Card::parse("C0").is_better_than(Card::parse("C1")));
    ASSERT_TRUE(Card::parse("C1").is_better_than(Card::parse("C2")));
    ASSERT_TRUE(Card::parse("C2").is_better_than(Card::parse("C3")));
    ASSERT_TRUE(!Card::parse("C3").is_better_than(Card::parse("C0")));
}

TEST(card_parse_rejects_bad_input) {
    bool threw = false;
    try { Card::parse("Z0"); } catch (...) { threw = true; }
    ASSERT_TRUE(threw);
    threw = false;
    try { Card::parse("A9"); } catch (...) { threw = true; }
    ASSERT_TRUE(threw);
}
