#include "Player.hpp"
#include "PlayerList.hpp"
#include "test_utils.hpp"

using namespace maumau;

TEST(player_list_circular_advance) {
    Player a(1), b(2), c(3);
    PlayerList list;
    list.append(&a); list.append(&b); list.append(&c);
    ASSERT_EQ(list.current()->id(), 1);
    list.advance(); ASSERT_EQ(list.current()->id(), 2);
    list.advance(); ASSERT_EQ(list.current()->id(), 3);
    list.advance(); ASSERT_EQ(list.current()->id(), 1); // circular
}

TEST(player_list_reverse_changes_direction) {
    Player a(1), b(2), c(3);
    PlayerList list;
    list.append(&a); list.append(&b); list.append(&c);
    list.reverse();
    list.advance();
    ASSERT_EQ(list.current()->id(), 3);
    list.advance();
    ASSERT_EQ(list.current()->id(), 2);
}

TEST(player_list_peek_respects_direction) {
    Player a(1), b(2), c(3);
    PlayerList list;
    list.append(&a); list.append(&b); list.append(&c);
    ASSERT_EQ(list.peek_next()->id(), 2);
    ASSERT_EQ(list.peek_previous()->id(), 3);
    list.reverse();
    ASSERT_EQ(list.peek_next()->id(), 3);
    ASSERT_EQ(list.peek_previous()->id(), 2);
}

TEST(player_list_remove_current_shrinks) {
    Player a(1), b(2), c(3);
    PlayerList list;
    list.append(&a); list.append(&b); list.append(&c);
    list.advance(); // on player 2
    Player* removed = list.remove_current();
    ASSERT_EQ(removed->id(), 2);
    ASSERT_EQ(list.size(), std::size_t{2});
    ASSERT_EQ(list.current()->id(), 3);
}
