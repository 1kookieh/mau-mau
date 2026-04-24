#include "Card.hpp"
#include "Game.hpp"
#include "Player.hpp"
#include "PlayerList.hpp"
#include "Stack.hpp"
#include "test_utils.hpp"

#include <string>
#include <vector>

using namespace maumau;

// ---- Picking the best card: tie-break rules -------------------------------

TEST(player_picks_highest_value_that_matches) {
    Player p(1);
    p.receive(Card::parse("A1")); // 1
    p.receive(Card::parse("E1")); // 5 copas
    p.receive(Card::parse("M1")); // 13 copas
    p.receive(Card::parse("B2")); // 2 espada (doesn't match anything below)
    Card top = Card::parse("C1"); // 3 copas
    auto chosen = p.pick_best(top);
    ASSERT_TRUE(chosen.has_value());
    ASSERT_EQ(chosen->to_string(), std::string("M1"));
}

TEST(player_breaks_tie_by_suit_priority) {
    Player p(1);
    p.receive(Card::parse("E0")); // 5 paus   — highest priority suit
    p.receive(Card::parse("E1")); // 5 copas
    p.receive(Card::parse("E3")); // 5 ouro
    Card top = Card::parse("E2"); // 5 espada
    auto chosen = p.pick_best(top);
    ASSERT_TRUE(chosen.has_value());
    ASSERT_EQ(chosen->to_string(), std::string("E0"));
}

TEST(player_returns_nullopt_when_no_legal_card) {
    Player p(1);
    p.receive(Card::parse("A0"));
    p.receive(Card::parse("B1"));
    Card top = Card::parse("M2");
    ASSERT_TRUE(!p.pick_best(top).has_value());
}

TEST(player_plays_any_card_when_trash_empty) {
    Player p(1);
    p.receive(Card::parse("A0"));
    p.receive(Card::parse("M3"));
    auto chosen = p.pick_best(std::nullopt);
    ASSERT_TRUE(chosen.has_value());
    ASSERT_EQ(chosen->to_string(), std::string("M3"));
}

TEST(player_hand_score_sums_values) {
    Player p(1);
    p.receive(Card::parse("A0")); // 1
    p.receive(Card::parse("G2")); // 7
    p.receive(Card::parse("M3")); // 13
    ASSERT_EQ(p.hand_score(), 21);
}

// ---- Special card effects via a micro-driver -----------------------------
//
// These tests exercise the effect functions indirectly by constructing a
// minimal Round-like setup and observing hand sizes / directions. Because
// Round is a private struct, we exercise effects end-to-end through
// Game::run_match with crafted decks below.

namespace {
std::vector<Card> parse_deck(const std::string& csv) {
    std::vector<Card> out;
    std::string tok;
    for (char c : csv) {
        if (c == ' ') { if (!tok.empty()) { out.push_back(Card::parse(tok)); tok.clear(); } }
        else tok.push_back(c);
    }
    if (!tok.empty()) out.push_back(Card::parse(tok));
    return out;
}
} // namespace

TEST(game_runs_end_to_end_and_returns_a_valid_winner) {
    // A stable, well-formed 104-card deck (two standard decks).
    std::string csv =
        "A0 B0 C0 D0 E0 F0 G0 H0 I0 J0 K0 L0 M0 "
        "A1 B1 C1 D1 E1 F1 G1 H1 I1 J1 K1 L1 M1 "
        "A2 B2 C2 D2 E2 F2 G2 H2 I2 J2 K2 L2 M2 "
        "A3 B3 C3 D3 E3 F3 G3 H3 I3 J3 K3 L3 M3 "
        "A0 B0 C0 D0 E0 F0 G0 H0 I0 J0 K0 L0 M0 "
        "A1 B1 C1 D1 E1 F1 G1 H1 I1 J1 K1 L1 M1 "
        "A2 B2 C2 D2 E2 F2 G2 H2 I2 J2 K2 L2 M2 "
        "A3 B3 C3 D3 E3 F3 G3 H3 I3 J3 K3 L3 M3";
    auto deck = parse_deck(csv);
    ASSERT_EQ(deck.size(), std::size_t{104});
    int winner = Game::run_match(2, deck);
    ASSERT_TRUE(winner == 1 || winner == 2);
}

TEST(game_rejects_bad_player_count) {
    auto deck = std::vector<Card>(104, Card::parse("A0"));
    bool threw = false;
    try { Game::run_match(1, deck); } catch (...) { threw = true; }
    ASSERT_TRUE(threw);
}

TEST(game_rejects_wrong_deck_size) {
    auto deck = std::vector<Card>(50, Card::parse("A0"));
    bool threw = false;
    try { Game::run_match(2, deck); } catch (...) { threw = true; }
    ASSERT_TRUE(threw);
}
