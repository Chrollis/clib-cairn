#include "test_stack_queue_types.h"

#include <stdio.h>

#define CHECK(condition)                               \
    do {                                               \
        if (!(condition)) {                            \
            fprintf(                                   \
                stderr, "check failed at %s:%d: %s\n", \
                __FILE__, __LINE__, #condition);       \
            return 1;                                  \
        }                                              \
    } while (0)

static int test_empty_queue(void) {
    CCQueue_int source = cc_queue_ctor(int);
    CCQueue_int target = cc_queue_ctor(int);
    CHECK(cc_queue_size(int, &source) == 0);
    CHECK(cc_queue_empty(int, &source));
    CHECK(cc_queue_copy(int, &source, &target) == CC_OK);
    CHECK(cc_queue_size(int, &target) == 0);
    cc_queue_dtor(int, &source);
    cc_queue_dtor(int, &target);
    return 0;
}

static int test_queue_operations(void) {
    CCQueue_int queue = cc_queue_ctor(int);
    CHECK(cc_queue_empty(int, &queue));
    CHECK(cc_queue_reserve(int, &queue, 5) == CC_OK);

    const int ten = 10;
    const int twenty = 20;
    const int thirty = 30;
    CHECK(cc_queue_push(int, &queue, &ten) == CC_OK);
    CHECK(cc_queue_push(int, &queue, &twenty) == CC_OK);
    CHECK(cc_queue_push(int, &queue, &thirty) == CC_OK);
    CHECK(cc_queue_size(int, &queue) == 3);
    CHECK(!cc_queue_empty(int, &queue));
    CHECK(*cc_queue_front(int, &queue) == ten);
    CHECK(*cc_queue_front_const(int, &queue) == ten);
    CHECK(*cc_queue_back(int, &queue) == thirty);
    CHECK(*cc_queue_back_const(int, &queue) == thirty);

    cc_queue_pop(int, &queue);
    CHECK(cc_queue_size(int, &queue) == 2);
    CHECK(*cc_queue_front(int, &queue) == twenty);

    CCQueue_int copy = cc_queue_ctor(int);
    CHECK(cc_queue_copy(int, &queue, &copy) == CC_OK);
    CHECK(cc_queue_size(int, &copy) == 2);
    CHECK(*cc_queue_front_const(int, &copy) == twenty);
    CHECK(*cc_queue_back_const(int, &copy) == thirty);
    CHECK(cc_queue_copy(int, &copy, &copy) == CC_OK);

    CCQueue_int moved = cc_queue_move(int, &copy);
    CHECK(cc_queue_size(int, &copy) == 0);
    CHECK(cc_queue_size(int, &moved) == 2);
    CHECK(*cc_queue_front_const(int, &moved) == twenty);

    cc_queue_clear(int, &moved);
    CHECK(cc_queue_empty(int, &moved));
    const int replacement = 42;
    CHECK(
        cc_queue_push(int, &moved, &replacement) == CC_OK);
    CHECK(*cc_queue_front(int, &moved) == replacement);
    CHECK(*cc_queue_back(int, &moved) == replacement);

    cc_queue_dtor(int, &queue);
    cc_queue_dtor(int, &copy);
    cc_queue_dtor(int, &moved);
    cc_queue_dtor(int, &moved);
    return 0;
}

int main(void) {
    if (test_empty_queue() != 0) return 1;
    if (test_queue_operations() != 0) return 1;
    return 0;
}
