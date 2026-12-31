#include "test_heap_types.h"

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

static bool min_compare(const int *a, const int *b) {
    return *a > *b;
}

static bool max_compare(const int *a, const int *b) {
    return *a < *b;
}

static int test_push_pop_and_clear(void) {
    CCHeap_int heap = cc_heap_ctor(int, min_compare);
    CHECK(cc_heap_empty(int, &heap));
    CHECK(cc_heap_size(int, &heap) == 0);
    CHECK(cc_heap_reserve(int, &heap, 16) == CC_OK);

    const int values[] = {9, 4, 2, 3, 1, 0, 5, 7, 6, 8, 4};
    const int count =
        (int)(sizeof(values) / sizeof(values[0]));
    for (int i = 0; i < count; ++i) {
        CHECK(
            cc_heap_push(int, &heap, &values[i]) == CC_OK);
        CHECK(cc_heap_size(int, &heap) == (size_t)i + 1);
    }

    CHECK(!cc_heap_empty(int, &heap));
    CHECK(*cc_heap_top(int, &heap) == 0);
    CHECK(*cc_heap_top_const(int, &heap) == 0);

    const int expected[] = {0, 1, 2, 3, 4, 4,
                            5, 6, 7, 8, 9};
    for (int i = 0; i < count; ++i) {
        CHECK(
            *cc_heap_top_const(int, &heap) == expected[i]);
        cc_heap_pop(int, &heap);
        CHECK(
            cc_heap_size(int, &heap) ==
            (size_t)(count - i - 1));
    }
    CHECK(cc_heap_empty(int, &heap));

    const int replacement = 42;
    CHECK(cc_heap_push(int, &heap, &replacement) == CC_OK);
    CHECK(*cc_heap_top(int, &heap) == replacement);
    cc_heap_clear(int, &heap);
    CHECK(cc_heap_empty(int, &heap));

    const int seven = 7;
    const int three = 3;
    CHECK(cc_heap_push(int, &heap, &seven) == CC_OK);
    CHECK(cc_heap_push(int, &heap, &three) == CC_OK);
    CHECK(*cc_heap_top_const(int, &heap) == three);

    cc_heap_dtor(int, &heap);
    cc_heap_dtor(int, &heap);
    return 0;
}

static int test_copy_move_and_self_copy(void) {
    CCHeap_int source = cc_heap_ctor(int, min_compare);
    CCHeap_int copy = cc_heap_ctor(int, max_compare);

    const int values[] = {5, 1, 8, 3, 2};
    for (size_t i = 0;
         i < sizeof(values) / sizeof(values[0]); ++i) {
        CHECK(
            cc_heap_push(int, &source, &values[i]) ==
            CC_OK);
    }

    CHECK(cc_heap_copy(int, &source, &copy) == CC_OK);
    CHECK(cc_heap_size(int, &copy) == 5);
    const int expected[] = {1, 2, 3, 5, 8};
    for (size_t i = 0; i < 5; ++i) {
        CHECK(
            *cc_heap_top_const(int, &copy) == expected[i]);
        cc_heap_pop(int, &copy);
    }

    CHECK(cc_heap_copy(int, &source, &source) == CC_OK);
    CHECK(cc_heap_size(int, &source) == 5);
    CHECK(*cc_heap_top_const(int, &source) == 1);

    CCHeap_int moved = cc_heap_move(int, &source);
    CHECK(cc_heap_size(int, &source) == 0);
    CHECK(cc_heap_empty(int, &source));
    CHECK(cc_heap_size(int, &moved) == 5);
    CHECK(*cc_heap_top_const(int, &moved) == 1);

    cc_heap_dtor(int, &source);
    cc_heap_dtor(int, &copy);
    cc_heap_dtor(int, &moved);
    return 0;
}

static int test_empty_copy_and_length_error(void) {
    CCHeap_int source = cc_heap_ctor(int, min_compare);
    CCHeap_int target = cc_heap_ctor(int, max_compare);
    CHECK(cc_heap_copy(int, &source, &target) == CC_OK);
    CHECK(cc_heap_empty(int, &target));

    const int value = 1;
    CHECK(cc_heap_push(int, &source, &value) == CC_OK);
    const size_t source_capacity =
        source.container.capacity;
    CHECK(
        cc_heap_reserve(
            int, &source, cc_vector_max_size(int) + 1) ==
        CC_LENGTH_ERROR);
    CHECK(source.container.capacity == source_capacity);
    CHECK(*cc_heap_top_const(int, &source) == value);

    cc_heap_dtor(int, &source);
    cc_heap_dtor(int, &target);
    return 0;
}

int main(void) {
    if (test_push_pop_and_clear() != 0) return 1;
    if (test_copy_move_and_self_copy() != 0) return 1;
    if (test_empty_copy_and_length_error() != 0) return 1;
    return 0;
}
