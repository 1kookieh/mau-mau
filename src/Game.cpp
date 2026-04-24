#include "Game.hpp"

#include <algorithm>
#include <memory>
#include <stdexcept>

namespace maumau {

namespace {

constexpr char kQueen = 'L'; // reverse direction
constexpr char kAce   = 'A'; // next player loses the turn
constexpr char kSeven = 'G'; // next player draws 2 and loses the turn
constexpr char kNine  = 'I'; // previous player draws 3

} // namespace

void Game::rebuild_draw_pile_if_needed(Round& r) {
    if (!r.draw_pile.empty()) return;
    if (r.discard_pile.size() <= 1) return; // nothing to recycle

    Card top = r.discard_pile.pop();

    // Problem statement: "o novo monte deve ser formado invertendo a ordem
    // do lixo antigo". Popping from the discard pile already reverses it,
    // so pushing sequentially onto the draw pile gives the desired order.
    while (!r.discard_pile.empty()) r.draw_pile.push(r.discard_pile.pop());

    r.discard_pile.push(top);
}

void Game::force_draw(Round& r, Player* who, int count) {
    for (int i = 0; i < count; ++i) {
        rebuild_draw_pile_if_needed(r);
        if (r.draw_pile.empty()) return; // nothing left anywhere
        who->receive(r.draw_pile.pop());
    }
}

void Game::apply_effect(Round& r, const Card& played) {
    const char v = played.value_char();

    if (v == kQueen) {
        r.players.reverse();
        r.players.advance(); // pass the turn in the new direction
        return;
    }
    if (v == kAce) {
        r.players.advance(); // move to the victim
        r.players.advance(); // skip them
        return;
    }
    if (v == kSeven) {
        r.players.advance();
        force_draw(r, r.players.current(), 2);
        r.players.advance();
        return;
    }
    if (v == kNine) {
        // Previous player draws 3 but does NOT lose a turn.
        Player* prev = r.players.peek_previous();
        force_draw(r, prev, 3);
        r.players.advance();
        return;
    }
    r.players.advance();
}

Player* Game::play_round(Round& r) {
    // Deadlock guard: if no card has been played for a full lap of the table
    // (draw pile empty, cannot rebuild, nobody has a legal move) we break out
    // instead of spinning forever.
    std::size_t idle_turns = 0;
    const std::size_t lap   = r.players.size();

    while (true) {
        Player* p = r.players.current();
        if (p->empty_hand()) return p;

        if (idle_turns >= lap) return p; // stuck round — end it cleanly

        std::optional<Card> top = r.discard_pile.empty()
            ? std::optional<Card>{}
            : std::optional<Card>{r.discard_pile.top()};

        auto chosen = p->pick_best(top);

        if (chosen.has_value()) {
            p->remove(*chosen);
            r.discard_pile.push(*chosen);
            idle_turns = 0;

            if (p->empty_hand()) return p;

            apply_effect(r, *chosen);
            continue;
        }

        // No legal card — draw one and try to play it.
        rebuild_draw_pile_if_needed(r);
        if (r.draw_pile.empty()) {
            ++idle_turns;
            r.players.advance();
            continue;
        }
        Card drawn = r.draw_pile.pop();

        const bool legal = !top.has_value() || drawn.matches(*top);
        if (legal) {
            r.discard_pile.push(drawn);
            idle_turns = 0;
            if (p->empty_hand()) return p;
            apply_effect(r, drawn);
        } else {
            p->receive(drawn);
            ++idle_turns;
            r.players.advance();
        }
    }
}

int Game::run_match(int num_players, const std::vector<Card>& shuffled_deck) {
    if (num_players < 2 || num_players > 10)
        throw std::invalid_argument("J must satisfy 2 <= J <= 10");
    if (static_cast<int>(shuffled_deck.size()) != kCardsPerMatch)
        throw std::invalid_argument("Expected exactly 104 cards per match");

    // Players survive across rounds; only the piles reset.
    // unique_ptr keeps ownership explicit and leak-free even if we throw mid-match.
    std::vector<std::unique_ptr<Player>> survivors;
    survivors.reserve(static_cast<std::size_t>(num_players));
    for (int i = 1; i <= num_players; ++i)
        survivors.push_back(std::make_unique<Player>(i));

    while (survivors.size() > 1) {
        Round r;
        for (auto it = shuffled_deck.rbegin(); it != shuffled_deck.rend(); ++it)
            r.draw_pile.push(*it);

        for (auto& p : survivors) p->clear_hand();
        for (auto& p : survivors) r.players.append(p.get());

        for (int k = 0; k < kInitialHand; ++k) {
            for (std::size_t i = 0; i < survivors.size(); ++i) {
                r.players.current()->receive(r.draw_pile.pop());
                r.players.advance();
            }
        }

        play_round(r);

        // Eliminate the player with the highest hand score.
        // Tie-break: smallest player id (deterministic, documented in D7).
        auto loser_it = survivors.begin();
        for (auto it = survivors.begin() + 1; it != survivors.end(); ++it) {
            const int sp = (*it)->hand_score();
            const int sl = (*loser_it)->hand_score();
            if (sp > sl || (sp == sl && (*it)->id() < (*loser_it)->id()))
                loser_it = it;
        }
        survivors.erase(loser_it);
    }

    return survivors.front()->id();
}

} // namespace maumau
