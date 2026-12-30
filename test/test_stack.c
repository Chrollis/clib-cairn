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

static int test_empty_stack(void) {
    CCStack_int source = cc_stack_ctor(int);
    CCStack_int target = cc_stack_ctor(int);
    CHECK(cc_stack_size(int, &source) == 0);
    CHECK(cc_stack_empty(int, &source));
    CHECK(cc_stack_copy(int, &source, &target) == CC_OK);
    CHECK(cc_stack_size(int, &target) == 0);
    cc_stack_dtor(int, &source);
    cc_stack_dtor(int, &target);
    return 0;
}

static int test_stack_operations(void) {
    CCStack_int stack = cc_stack_ctor(int);
    CHECK(cc_stack_empty(int, &stack));
    CHECK(cc_stack_reserve(int, &stack, 5) == CC_OK);

    const int ten = 10;
    const int twenty = 20;
    const int thirty = 30;
    CHECK(cc_stack_push(int, &stack, &ten) == CC_OK);
    CHECK(cc_stack_push(int, &stack, &twenty) == CC_OK);
    CHECK(cc_stack_push(int, &stack, &thirty) == CC_OK);
    CHECK(cc_stack_size(int, &stack) == 3);
    CHECK(!cc_stack_empty(int, &stack));
    CHECK(*cc_stack_top(int, &stack) == thirty);
    CHECK(*cc_stack_top_const(int, &stack) == thirty);

    cc_stack_pop(int, &stack);
    CHECK(cc_stack_size(int, &stack) == 2);
    CHECK(*cc_stack_top(int, &stack) == twenty);

    CCStack_int copy = cc_stack_ctor(int);
    CHECK(cc_stack_copy(int, &stack, &copy) == CC_OK);
    CHECK(cc_stack_size(int, &copy) == 2);
    CHECK(*cc_stack_top_const(int, &copy) == twenty);
    CHECK(cc_stack_copy(int, &copy, &copy) == CC_OK);

    CCStack_int moved = cc_stack_move(int, &copy);
    CHECK(cc_stack_size(int, &copy) == 0);
    CHECK(cc_stack_size(int, &moved) == 2);
    CHECK(*cc_stack_top_const(int, &moved) == twenty);

    cc_stack_clear(int, &moved);
    CHECK(cc_stack_empty(int, &moved));
    const int replacement = 42;
    CHECK(
        cc_stack_push(int, &moved, &replacement) == CC_OK);
    CHECK(*cc_stack_top(int, &moved) == replacement);

    cc_stack_dtor(int, &stack);
    cc_stack_dtor(int, &copy);
    cc_stack_dtor(int, &moved);
    cc_stack_dtor(int, &moved);
    return 0;
}

int main(void) {
    if (test_empty_stack() != 0) return 1;
    if (test_stack_operations() != 0) return 1;
    return 0;
}
