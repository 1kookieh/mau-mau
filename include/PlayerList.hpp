#pragma once

#include "Player.hpp"
#include <cstddef>

namespace maumau {

/**
 * Circular doubly-linked list of players — hand-written (no std::list).
 *
 * Supports O(1) traversal in either direction (for the Queen reverse effect),
 * O(1) removal of the current node (when a player is eliminated) and O(1)
 * "peek next" / "peek previous" used by special card effects.
 */
class PlayerList {
public:
    PlayerList() = default;
    PlayerList(const PlayerList&)            = delete;
    PlayerList& operator=(const PlayerList&) = delete;
    ~PlayerList();

    void append(Player* player);

    Player* current() const { return current_ ? current_->player : nullptr; }
    Player* peek_next() const;
    Player* peek_previous() const;

    /** Advance the cursor one step in the current direction. */
    void advance();

    /** Flip direction (Queen effect). */
    void reverse() noexcept { forward_ = !forward_; }

    /**
     * Remove the player at the cursor. Cursor moves to the player that
     * would be next in the current direction. Caller owns freeing the
     * returned Player*.
     */
    Player* remove_current();

    std::size_t size() const noexcept { return size_; }
    bool forward() const noexcept { return forward_; }

private:
    struct Node {
        Player* player;
        Node*   prev;
        Node*   next;
    };

    Node* current_ = nullptr;
    std::size_t size_ = 0;
    bool forward_ = true;

    Node* step(Node* n, bool forward) const { return forward ? n->next : n->prev; }
};

} // namespace maumau
