#include "Card.hpp"
#include "Game.hpp"

#include <exception>
#include <iostream>
#include <string>
#include <vector>

using namespace maumau;

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    try {
        int num_matches = 0;
        if (!(std::cin >> num_matches)) {
            std::cerr << "Expected number of matches on the first line.\n";
            return 1;
        }
        if (num_matches < 0) {
            std::cerr << "Number of matches must be non-negative.\n";
            return 1;
        }

        for (int match = 1; match <= num_matches; ++match) {
            int num_players = 0;
            if (!(std::cin >> num_players)) {
                std::cerr << "Expected J (number of players) for match " << match << ".\n";
                return 1;
            }

            std::vector<Card> deck;
            deck.reserve(Game::kCardsPerMatch);
            for (int i = 0; i < Game::kCardsPerMatch; ++i) {
                std::string token;
                if (!(std::cin >> token)) {
                    std::cerr << "Expected 104 cards for match " << match << ".\n";
                    return 1;
                }
                deck.push_back(Card::parse(token));
            }

            const int winner = Game::run_match(num_players, deck);
            std::cout << "Vencedor da partida " << match
                      << ": Jogador " << winner << ".\n";
        }
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << "\n";
        return 1;
    }
    return 0;
}
