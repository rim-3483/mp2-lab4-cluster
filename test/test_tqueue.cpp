#include "tqueue.h"
#include <gtest.h>

TEST(TQueue, can_create_queue) {
	ASSERT_NO_THROW(TQueue<int> p(10));
}
TEST(TQueue, FIFO) {
	TQueue<int> p(10);
	p.Push(10);
	p.Push(20);
	ASSERT_TRUE(p.Pop() == 10 && p.Pop() == 20);
}
TEST(TQueue, overflow) {
	TQueue<int> p(2);
	p.Push(10);
	p.Push(20);
	ASSERT_ANY_THROW(p.Push(15));
}
TEST(TQueue, devastation) {
	TQueue<int> p(2);
	ASSERT_ANY_THROW(p.Pop());
}
TEST(TQueue, wrong_size) {
    ASSERT_ANY_THROW(TQueue<int> p(0));
    ASSERT_ANY_THROW(TQueue<int> p(51));
    ASSERT_ANY_THROW(TQueue<int> p(-1));
}
TEST(TQueue, can_create_min_queue) {
    ASSERT_NO_THROW(TQueue<int> p(1));
}
TEST(TQueue, can_create_max_queue) {
    ASSERT_NO_THROW(TQueue<int> p(50));
}
TEST(TQueue, can_peek) {
    TQueue<int> p(3);
    p.Push(10);
    p.Push(20);
    ASSERT_EQ(p.Peek(), 10);
    ASSERT_EQ(p.Peek(), 10);
    ASSERT_EQ(p.Pop(), 10);
}
TEST(TQueue, peek_empty_queue) {
    TQueue<int> p(3);
    ASSERT_ANY_THROW(p.Peek());
}
TEST(TQueue, check_empty) {
    TQueue<int> p(3);
    ASSERT_TRUE(p.is_empty());
    p.Push(10);
    ASSERT_FALSE(p.is_empty());
    p.Pop();
    ASSERT_TRUE(p.is_empty());
}
TEST(TQueue, check_full) {
    TQueue<int> p(2);
    ASSERT_FALSE(p.is_full());
    p.Push(10);
    p.Push(20);
    ASSERT_TRUE(p.is_full());
    p.Pop();
    ASSERT_FALSE(p.is_full());
}
TEST(TQueue, circular_queue) {
    TQueue<int> p(3);
    p.Push(10);
    p.Push(20);
    p.Push(30);
    p.Pop();
    p.Push(40);
    ASSERT_EQ(p.Pop(), 20);
    ASSERT_EQ(p.Pop(), 30);
    ASSERT_EQ(p.Pop(), 40);
}
TEST(TQueue, copy_constructor) {
    TQueue<int> p(3);
    p.Push(10);
    p.Push(20);
    TQueue<int> q(p);
    ASSERT_EQ(q.Pop(), 10);
    ASSERT_EQ(q.Pop(), 20);
}
TEST(TQueue, copy_independence) {
    TQueue<int> p(3);
    p.Push(10);
    p.Push(20);
    TQueue<int> q(p);
    p.Pop();
    p.Push(30);
    ASSERT_EQ(q.Pop(), 10);
    ASSERT_EQ(q.Pop(), 20);
}
TEST(TQueue, copy_circular_queue) {
    TQueue<int> p(3);
    p.Push(10);
    p.Push(20);
    p.Push(30);
    p.Pop();
    p.Push(40);
    TQueue<int> q(p);
    ASSERT_EQ(q.Pop(), 20);
    ASSERT_EQ(q.Pop(), 30);
    ASSERT_EQ(q.Pop(), 40);
}
TEST(TQueue, can_swap_queues) {
    TQueue<int> p(2);
    TQueue<int> q(3);
    p.Push(10);
    q.Push(20);
    q.Push(30);
    swap(p, q);
    ASSERT_EQ(p.Pop(), 20);
    ASSERT_EQ(p.Pop(), 30);
    ASSERT_EQ(q.Pop(), 10);
}
TEST(TQueue, assignment_operator) {
    TQueue<int> p(3);
    TQueue<int> q(5);
    p.Push(10);
    p.Push(20);
    q = p;
    ASSERT_EQ(q.Pop(), 10);
    ASSERT_EQ(q.Pop(), 20);
}
TEST(TQueue, self_assignment) {
    TQueue<int> p(3);

    p.Push(10);
    p = p;

    ASSERT_EQ(p.Pop(), 10);
}