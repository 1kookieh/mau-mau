#include "PlayerList.hpp"

namespace maumau {

PlayerList::~PlayerList() {
    if (!current_) return;
    Node* start = current_;
    Node* n = start->next;
    while (n != start) {
        Node* nx = n->next;
        delete n;
        n = nx;
    }
    delete start;
}

void PlayerList::append(Player* player) {
    Node* node = new Node{player, nullptr, nullptr};
    if (!current_) {
        node->next = node;
        node->prev = node;
        current_ = node;
    } else {
        Node* tail = current_->prev;
        tail->next = node;
        node->prev = tail;
        node->next = current_;
        current_->prev = node;
    }
    ++size_;
}

Player* PlayerList::peek_next() const {
    return current_ ? step(current_, forward_)->player : nullptr;
}

Player* PlayerList::peek_previous() const {
    return current_ ? step(current_, !forward_)->player : nullptr;
}

void PlayerList::advance() {
    if (current_) current_ = step(current_, forward_);
}

Player* PlayerList::remove_current() {
    if (!current_) return nullptr;
    Player* out = current_->player;
    if (size_ == 1) {
        delete current_;
        current_ = nullptr;
        size_ = 0;
        return out;
    }
    Node* removed = current_;
    Node* next    = step(removed, forward_);
    removed->prev->next = removed->next;
    removed->next->prev = removed->prev;
    delete removed;
    current_ = next;
    --size_;
    return out;
}

} // namespace maumau
