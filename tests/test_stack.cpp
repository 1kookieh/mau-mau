#include "Card.hpp"
#include "Stack.hpp"
#include "test_utils.hpp"

using namespace maumau;

TEST(stack_push_pop_lifo) {
    Stack<int> s;
    s.push(1); s.push(2); s.push(3);
    ASSERT_EQ(s.size(), std::size_t{3});
    ASSERT_EQ(s.pop(), 3);
    ASSERT_EQ(s.pop(), 2);
    ASSERT_EQ(s.pop(), 1);
    ASSERT_TRUE(s.empty());
}

TEST(stack_top_does_not_remove) {
    Stack<int> s;
    s.push(42);
    ASSERT_EQ(s.top(), 42);
    ASSERT_EQ(s.size(), std::size_t{1});
}

TEST(stack_pop_empty_throws) {
    Stack<int> s;
    bool threw = false;
    try { s.pop(); } catch (...) { threw = true; }
    ASSERT_TRUE(threw);
}

TEST(stack_holds_cards) {
    Stack<Card> s;
    s.push(Card::parse("A0"));
    s.push(Card::parse("M3"));
    ASSERT_EQ(s.top().to_string(), std::string("M3"));
    s.pop();
    ASSERT_EQ(s.top().to_string(), std::string("A0"));
}

TEST(stack_grows_beyond_initial_capacity) {
    Stack<int> s;
    for (int i = 0; i < 200; ++i) s.push(i);
    ASSERT_EQ(s.size(), std::size_t{200});
    for (int i = 199; i >= 0; --i) ASSERT_EQ(s.pop(), i);
}
