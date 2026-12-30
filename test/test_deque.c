#include "test_deque_types.h"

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

static int check_ints(
    CCDeque_int *deque, const int *expected, size_t count) {
    if (deque->size != count) return 0;
    for (size_t i = 0; i < count; ++i) {
        if (*cc_deque_int_get_const(deque, i) !=
            expected[i]) {
            return 0;
        }
    }
    return 1;
}

static int test_ctor_dtor_and_reserve(void) {
    CCDeque_int deque = cc_deque_int_ctor();
    CHECK(deque.data == NULL);
    CHECK(deque.size == 0);
    CHECK(deque.capacity == 0);
    CHECK(deque.head == 0);
    CHECK(cc_deque_int_empty(&deque));
    CHECK(
        cc_deque_int_max_size() ==
        (size_t)PTRDIFF_MAX / sizeof(int));

    CHECK(cc_deque_int_reserve(&deque, 5) == CC_OK);
    CHECK(deque.data != NULL);
    CHECK(deque.capacity >= 5);
    CHECK(deque.size == 0);
    CHECK(deque.head == 0);

    int *data = deque.data;
    const size_t capacity = deque.capacity;
    CHECK(cc_deque_int_reserve(&deque, 3) == CC_OK);
    CHECK(deque.data == data);
    CHECK(deque.capacity == capacity);

    CHECK(
        cc_deque_int_reserve(
            &deque, cc_deque_int_max_size() + 1) ==
        CC_LENGTH_ERROR);
    CHECK(deque.data == data);
    CHECK(deque.size == 0);
    CHECK(deque.capacity == capacity);
    CHECK(deque.head == 0);

    cc_deque_int_dtor(&deque);
    CHECK(deque.data == NULL);
    CHECK(deque.size == 0);
    CHECK(deque.capacity == 0);
    CHECK(deque.head == 0);
    cc_deque_int_dtor(&deque);
    return 0;
}

static int test_wrap_and_ends(void) {
    CCDeque_int deque = cc_deque_int_ctor();
    CHECK(cc_deque_int_reserve(&deque, 5) == CC_OK);

    for (int value = 1; value <= 3; ++value) {
        CHECK(
            cc_deque_int_push_back(&deque, &value) ==
            CC_OK);
    }
    cc_deque_int_pop_front(&deque);
    cc_deque_int_pop_front(&deque);
    CHECK(deque.size == 1);
    CHECK(*cc_deque_int_front(&deque) == 3);
    CHECK(*cc_deque_int_back(&deque) == 3);

    for (int value = 4; value <= 6; ++value) {
        CHECK(
            cc_deque_int_push_back(&deque, &value) ==
            CC_OK);
    }
    const int wrapped[] = {3, 4, 5, 6};
    CHECK(check_ints(&deque, wrapped, 4));

    const int value = 2;
    CHECK(cc_deque_int_push_front(&deque, &value) == CC_OK);
    const int full[] = {2, 3, 4, 5, 6};
    CHECK(check_ints(&deque, full, 5));

    cc_deque_int_pop_front(&deque);
    cc_deque_int_pop_back(&deque);
    const int middle[] = {3, 4, 5};
    CHECK(check_ints(&deque, middle, 3));

    cc_deque_int_dtor(&deque);
    return 0;
}

static int test_wrapped_reserve(void) {
    CCDeque_int deque = cc_deque_int_ctor();
    CHECK(cc_deque_int_reserve(&deque, 4) == CC_OK);

    const int a = 1;
    const int b = 2;
    const int c = 3;
    const int d = 4;
    const int e = 5;
    CHECK(cc_deque_int_push_back(&deque, &a) == CC_OK);
    CHECK(cc_deque_int_push_back(&deque, &b) == CC_OK);
    cc_deque_int_pop_front(&deque);
    CHECK(cc_deque_int_push_back(&deque, &c) == CC_OK);
    CHECK(cc_deque_int_push_back(&deque, &d) == CC_OK);
    CHECK(cc_deque_int_push_back(&deque, &e) == CC_OK);

    const int expected[] = {2, 3, 4, 5};
    CHECK(check_ints(&deque, expected, 4));
    CHECK(cc_deque_int_reserve(&deque, 8) == CC_OK);
    CHECK(deque.capacity >= 8);
    CHECK(deque.head == 0);
    CHECK(check_ints(&deque, expected, 4));

    cc_deque_int_clear(&deque);
    const int seed = 7;
    CHECK(cc_deque_int_push_back(&deque, &seed) == CC_OK);
    cc_deque_int_pop_front(&deque);
    CHECK(deque.size == 0);

    CHECK(cc_deque_int_reserve(&deque, 12) == CC_OK);
    CHECK(deque.size == 0);
    CHECK(deque.capacity >= 12);
    CHECK(deque.head == 0);
    CHECK(cc_deque_int_empty(&deque));

    cc_deque_int_dtor(&deque);
    return 0;
}

static int test_alias_push(void) {
    CCDeque_int deque = cc_deque_int_ctor();
    CHECK(cc_deque_int_reserve(&deque, 4) == CC_OK);

    const int seven = 7;
    const int eight = 8;
    CHECK(cc_deque_int_push_back(&deque, &seven) == CC_OK);
    CHECK(cc_deque_int_push_back(&deque, &eight) == CC_OK);
    CHECK(
        cc_deque_int_push_back(
            &deque, cc_deque_int_front(&deque)) == CC_OK);
    const int no_growth_back[] = {7, 8, 7};
    CHECK(check_ints(&deque, no_growth_back, 3));

    CHECK(
        cc_deque_int_push_front(
            &deque, cc_deque_int_back(&deque)) == CC_OK);
    const int after_front_alias[] = {7, 7, 8, 7};
    CHECK(check_ints(&deque, after_front_alias, 4));
    cc_deque_int_dtor(&deque);

    CCDeque_int growing = cc_deque_int_ctor();
    CHECK(cc_deque_int_reserve(&growing, 3) == CC_OK);
    const int one = 1;
    const int two = 2;
    const int three = 3;
    CHECK(cc_deque_int_push_back(&growing, &one) == CC_OK);
    CHECK(cc_deque_int_push_back(&growing, &two) == CC_OK);
    cc_deque_int_pop_front(&growing);
    CHECK(
        cc_deque_int_push_back(&growing, &three) == CC_OK);
    CHECK(cc_deque_int_push_back(&growing, &one) == CC_OK);
    const int full_wrapped[] = {2, 3, 1};
    CHECK(check_ints(&growing, full_wrapped, 3));

    CHECK(
        cc_deque_int_push_front(
            &growing, cc_deque_int_front(&growing)) ==
        CC_OK);
    const int expanded_front[] = {2, 2, 3, 1};
    CHECK(check_ints(&growing, expanded_front, 4));
    CHECK(growing.capacity > 3);
    cc_deque_int_dtor(&growing);

    CCDeque_int back_growth = cc_deque_int_ctor();
    CHECK(cc_deque_int_reserve(&back_growth, 2) == CC_OK);
    const int ten = 10;
    const int twenty = 20;
    CHECK(
        cc_deque_int_push_back(&back_growth, &ten) ==
        CC_OK);
    CHECK(
        cc_deque_int_push_back(&back_growth, &twenty) ==
        CC_OK);
    CHECK(
        cc_deque_int_push_back(
            &back_growth,
            cc_deque_int_front(&back_growth)) == CC_OK);
    const int expanded_back[] = {10, 20, 10};
    CHECK(check_ints(&back_growth, expanded_back, 3));
    cc_deque_int_dtor(&back_growth);
    return 0;
}

static int test_copy_move_and_clear(void) {
    CCDeque_int empty_a = cc_deque_int_ctor();
    CCDeque_int empty_b = cc_deque_int_ctor();
    CHECK(cc_deque_int_copy(&empty_a, &empty_b) == CC_OK);
    CHECK(cc_deque_int_copy(&empty_a, &empty_a) == CC_OK);
    CHECK(empty_b.size == 0);
    CHECK(empty_b.capacity == 0);
    CHECK(empty_b.head == 0);

    CCDeque_int source = cc_deque_int_ctor();
    CHECK(cc_deque_int_reserve(&source, 5) == CC_OK);
    for (int value = 1; value <= 4; ++value) {
        CHECK(
            cc_deque_int_push_back(&source, &value) ==
            CC_OK);
    }
    cc_deque_int_pop_front(&source);
    const int five = 5;
    CHECK(cc_deque_int_push_back(&source, &five) == CC_OK);
    const int source_values[] = {2, 3, 4, 5};
    CHECK(check_ints(&source, source_values, 4));

    CCDeque_int copy = cc_deque_int_ctor();
    CHECK(cc_deque_int_copy(&source, &copy) == CC_OK);
    CHECK(copy.data != source.data);
    CHECK(check_ints(&copy, source_values, 4));
    CHECK(cc_deque_int_copy(&copy, &copy) == CC_OK);
    CHECK(check_ints(&copy, source_values, 4));

    CCDeque_int padded = cc_deque_int_ctor();
    CHECK(cc_deque_int_reserve(&padded, 8) == CC_OK);
    int *padded_data = padded.data;
    const size_t padded_capacity = padded.capacity;
    CHECK(cc_deque_int_copy(&source, &padded) == CC_OK);
    CHECK(padded.data == padded_data);
    CHECK(padded.capacity == padded_capacity);
    CHECK(check_ints(&padded, source_values, 4));

    CCDeque_int small = cc_deque_int_ctor();
    CHECK(cc_deque_int_reserve(&small, 2) == CC_OK);
    const int nine = 9;
    const int eight = 8;
    CHECK(cc_deque_int_push_back(&small, &nine) == CC_OK);
    CHECK(cc_deque_int_push_back(&small, &eight) == CC_OK);
    cc_deque_int_pop_front(&small);
    CHECK(cc_deque_int_copy(&source, &small) == CC_OK);
    CHECK(small.capacity >= source.size);
    CHECK(check_ints(&small, source_values, 4));

    CHECK(cc_deque_int_copy(&empty_a, &padded) == CC_OK);
    CHECK(padded.size == 0);
    CHECK(cc_deque_int_empty(&padded));

    CCDeque_int moved = cc_deque_int_move(&copy);
    CHECK(copy.data == NULL);
    CHECK(copy.size == 0);
    CHECK(copy.capacity == 0);
    CHECK(copy.head == 0);
    CHECK(check_ints(&moved, source_values, 4));

    int *moved_data = moved.data;
    const size_t moved_capacity = moved.capacity;
    cc_deque_int_clear(&moved);
    CHECK(moved.size == 0);
    CHECK(moved.head == 0);
    CHECK(moved.data == moved_data);
    CHECK(moved.capacity == moved_capacity);
    const int replacement = 42;
    CHECK(
        cc_deque_int_push_back(&moved, &replacement) ==
        CC_OK);
    CHECK(*cc_deque_int_front(&moved) == replacement);

    cc_deque_int_dtor(&empty_a);
    cc_deque_int_dtor(&empty_b);
    cc_deque_int_dtor(&source);
    cc_deque_int_dtor(&copy);
    cc_deque_int_dtor(&padded);
    cc_deque_int_dtor(&small);
    cc_deque_int_dtor(&moved);
    return 0;
}

static int test_struct_and_checked_access(void) {
    CCDeque_record deque = cc_deque_record_ctor();
    record first = {1, 2};
    record middle = {3, 4};
    record last = {5, 6};
    CHECK(
        cc_deque_record_push_back(&deque, &first) == CC_OK);
    CHECK(
        cc_deque_record_push_back(&deque, &middle) ==
        CC_OK);
    CHECK(
        cc_deque_record_push_back(&deque, &last) == CC_OK);

    CHECK(cc_deque_record_front(&deque)->x == 1);
    CHECK(cc_deque_record_back(&deque)->y == 6);
    CHECK(cc_deque_record_get_const(&deque, 1)->x == 3);

    record *value = NULL;
    CHECK(cc_deque_record_at(&deque, 2, &value) == CC_OK);
    CHECK(value != NULL);
    CHECK(value->x == 5);
    value->x = 50;

    const record *const_value = NULL;
    CHECK(
        cc_deque_record_at_const(&deque, 2, &const_value) ==
        CC_OK);
    CHECK(const_value->x == 50);

    record sentinel = {-1, -1};
    record *untouched = &sentinel;
    CHECK(
        cc_deque_record_at(
            &deque, deque.size, &untouched) ==
        CC_OUT_OF_RANGE);
    CHECK(untouched == &sentinel);

    const record *const_untouched = &sentinel;
    CHECK(
        cc_deque_record_at_const(
            &deque, deque.size, &const_untouched) ==
        CC_OUT_OF_RANGE);
    CHECK(const_untouched == &sentinel);

    cc_deque_record_dtor(&deque);
    return 0;
}

static int test_dispatch_macros(void) {
    CCDeque_int deque = cc_deque_ctor(int);
    CHECK(
        cc_deque_max_size(int) ==
        (size_t)PTRDIFF_MAX / sizeof(int));
    CHECK(cc_deque_empty(int, &deque));
    CHECK(cc_deque_reserve(int, &deque, 4) == CC_OK);

    const int one = 1;
    const int two = 2;
    const int three = 3;
    CHECK(cc_deque_push_back(int, &deque, &two) == CC_OK);
    CHECK(cc_deque_push_back(int, &deque, &three) == CC_OK);
    CHECK(cc_deque_push_front(int, &deque, &one) == CC_OK);
    CHECK(*cc_deque_front(int, &deque) == one);
    CHECK(*cc_deque_front_const(int, &deque) == one);
    CHECK(*cc_deque_back(int, &deque) == three);
    CHECK(*cc_deque_back_const(int, &deque) == three);

    int *middle = cc_deque_get(int, &deque, 1);
    CHECK(middle != NULL);
    CHECK(*middle == two);
    *middle = 20;
    CHECK(*cc_deque_get_const(int, &deque, 1) == 20);

    int *checked = NULL;
    CHECK(cc_deque_at(int, &deque, 1, &checked) == CC_OK);
    CHECK(checked != NULL);
    CHECK(*checked == 20);

    const int *const_checked = NULL;
    CHECK(
        cc_deque_at_const(int, &deque, 1, &const_checked) ==
        CC_OK);
    CHECK(*const_checked == 20);

    CCDeque_int copy = cc_deque_ctor(int);
    CHECK(cc_deque_copy(int, &deque, &copy) == CC_OK);
    CHECK(copy.size == 3);
    CCDeque_int moved = cc_deque_move(int, &copy);
    CHECK(copy.data == NULL);
    CHECK(moved.size == 3);

    cc_deque_pop_front(int, &moved);
    cc_deque_pop_back(int, &moved);
    CHECK(moved.size == 1);
    CHECK(*cc_deque_front(int, &moved) == 20);
    cc_deque_clear(int, &moved);
    CHECK(cc_deque_empty(int, &moved));

    cc_deque_dtor(int, &deque);
    cc_deque_dtor(int, &copy);
    cc_deque_dtor(int, &moved);
    return 0;
}

int main(void) {
    if (test_ctor_dtor_and_reserve() != 0) return 1;
    if (test_wrap_and_ends() != 0) return 1;
    if (test_wrapped_reserve() != 0) return 1;
    if (test_alias_push() != 0) return 1;
    if (test_copy_move_and_clear() != 0) return 1;
    if (test_struct_and_checked_access() != 0) return 1;
    if (test_dispatch_macros() != 0) return 1;
    return 0;
}
