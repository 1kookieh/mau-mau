#pragma once

#include "Card.hpp"
#include "PlayerList.hpp"
#include "Stack.hpp"
#include <vector>

namespace maumau {

/** One full Mau-mau match: plays rounds until a single player remains. */
class Game {
public:
    static constexpr int    kCardsPerMatch = 104;
    static constexpr int    kInitialHand   = 5;

    /**
     * Runs one match and returns the id (1-based, as received on input) of
     * the winning player.
     */
    static int run_match(int num_players, const std::vector<Card>& shuffled_deck);

private:
    struct Round {
        PlayerList  players;
        Stack<Card> draw_pile;
        Stack<Card> discard_pile;
    };

    static Player* play_round(Round& r);
    static void    apply_effect(Round& r, const Card& played);
    static void    force_draw(Round& r, Player* who, int count);
    static void    rebuild_draw_pile_if_needed(Round& r);
};

} // namespace maumau
