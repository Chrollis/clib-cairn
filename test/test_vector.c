#include "test_vector_types.h"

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

static int test_ctor_dtor_and_empty(void) {
    CCVector_int vector = cc_vector_ctor(int);
    CHECK(vector.data == NULL);
    CHECK(vector.size == 0);
    CHECK(vector.capacity == 0);
    CHECK(cc_vector_empty(int, &vector));
    CHECK(
        cc_vector_max_size(int) ==
        (size_t)PTRDIFF_MAX / sizeof(int));

    cc_vector_dtor(int, &vector);
    CHECK(vector.data == NULL);
    CHECK(vector.size == 0);
    CHECK(vector.capacity == 0);

    cc_vector_dtor(int, &vector);
    return 0;
}

static int test_reserve(void) {
    CCVector_int vector = cc_vector_ctor(int);
    CHECK(cc_vector_reserve(int, &vector, 4) == CC_OK);
    CHECK(vector.data != NULL);
    CHECK(vector.size == 0);
    CHECK(vector.capacity >= 4);

    int *data = vector.data;
    const size_t capacity = vector.capacity;
    CHECK(cc_vector_reserve(int, &vector, 2) == CC_OK);
    CHECK(vector.data == data);
    CHECK(vector.capacity == capacity);

    const size_t max_size = cc_vector_max_size(int);
    CHECK(
        cc_vector_reserve(int, &vector, max_size + 1) ==
        CC_LENGTH_ERROR);
    CHECK(vector.data == data);
    CHECK(vector.size == 0);
    CHECK(vector.capacity == capacity);

    cc_vector_dtor(int, &vector);
    return 0;
}

static int test_push_pop_and_clear(void) {
    CCVector_int vector = cc_vector_ctor(int);
    const int count = 4096;

    for (int i = 0; i < count; ++i) {
        CHECK(
            cc_vector_push_back(int, &vector, &i) == CC_OK);
        CHECK(vector.size == (size_t)i + 1);
        CHECK(vector.capacity >= vector.size);
        CHECK(*cc_vector_get(int, &vector, (size_t)i) == i);
    }

    int *data = vector.data;
    const size_t capacity = vector.capacity;
    cc_vector_clear(int, &vector);
    CHECK(vector.size == 0);
    CHECK(vector.data == data);
    CHECK(vector.capacity == capacity);

    const int replacement = 42;
    CHECK(
        cc_vector_push_back(int, &vector, &replacement) ==
        CC_OK);
    CHECK(vector.data == data);
    CHECK(vector.capacity == capacity);
    CHECK(*cc_vector_front(int, &vector) == 42);

    while (!cc_vector_empty(int, &vector)) {
        cc_vector_pop_back(int, &vector);
    }
    CHECK(vector.size == 0);
    CHECK(vector.capacity == capacity);

    cc_vector_dtor(int, &vector);
    return 0;
}

static int test_push_back_alias(void) {
    {
        CCVector_int vector = cc_vector_ctor(int);
        const int seed = 42;
        CHECK(
            cc_vector_push_back(int, &vector, &seed) ==
            CC_OK);

        int *alias = cc_vector_get(int, &vector, 0);
        CHECK(alias != NULL);
        CHECK(
            cc_vector_push_back(int, &vector, alias) ==
            CC_OK);
        CHECK(vector.size == 2);
        CHECK(*cc_vector_get(int, &vector, 0) == seed);
        CHECK(*cc_vector_get(int, &vector, 1) == seed);
        cc_vector_dtor(int, &vector);
    }

    {
        CCVector_int vector = cc_vector_ctor(int);
        const int seed = 7;
        CHECK(cc_vector_reserve(int, &vector, 4) == CC_OK);
        CHECK(
            cc_vector_push_back(int, &vector, &seed) ==
            CC_OK);

        int *alias = cc_vector_get(int, &vector, 0);
        CHECK(
            cc_vector_push_back(int, &vector, alias) ==
            CC_OK);
        CHECK(vector.size == 2);
        CHECK(*cc_vector_get(int, &vector, 0) == seed);
        CHECK(*cc_vector_get(int, &vector, 1) == seed);
        cc_vector_dtor(int, &vector);
    }

    return 0;
}

static int test_struct_elements(void) {
    CCVector_item vector = cc_vector_ctor(item);
    item source = {7, 9};
    CHECK(
        cc_vector_push_back(item, &vector, &source) ==
        CC_OK);
    source.x = 100;
    source.y = 200;

    const item *stored =
        cc_vector_back_const(item, &vector);
    CHECK(stored != NULL);
    CHECK(stored->x == 7);
    CHECK(stored->y == 9);

    cc_vector_dtor(item, &vector);
    return 0;
}

static int test_copy_move_and_self_copy(void) {
    CCVector_int source = cc_vector_ctor(int);
    for (int i = 10; i <= 30; i += 10) {
        CHECK(
            cc_vector_push_back(int, &source, &i) == CC_OK);
    }

    CCVector_int copy = cc_vector_ctor(int);
    CHECK(cc_vector_copy(int, &source, &copy) == CC_OK);
    CHECK(copy.size == 3);
    CHECK(copy.data != source.data);
    for (size_t i = 0; i < copy.size; ++i) {
        CHECK(
            *cc_vector_get(int, &copy, i) ==
            (int)(i + 1) * 10);
    }

    CHECK(cc_vector_copy(int, &copy, &copy) == CC_OK);
    CHECK(copy.size == 3);
    for (size_t i = 0; i < copy.size; ++i) {
        CHECK(
            *cc_vector_get(int, &copy, i) ==
            (int)(i + 1) * 10);
    }

    CCVector_int reused = cc_vector_ctor(int);
    CHECK(cc_vector_reserve(int, &reused, 8) == CC_OK);
    int *reused_data = reused.data;
    const size_t reused_capacity = reused.capacity;
    CHECK(cc_vector_copy(int, &source, &reused) == CC_OK);
    CHECK(reused.data == reused_data);
    CHECK(reused.capacity == reused_capacity);
    CHECK(reused.size == source.size);

    CCVector_int moved = cc_vector_move(int, &source);
    CHECK(source.data == NULL);
    CHECK(source.size == 0);
    CHECK(source.capacity == 0);
    CHECK(moved.size == 3);

    cc_vector_dtor(int, &source);
    cc_vector_dtor(int, &moved);
    cc_vector_dtor(int, &copy);
    cc_vector_dtor(int, &reused);
    return 0;
}

static int test_checked_access(void) {
    CCVector_int vector = cc_vector_ctor(int);
    const int first = 11;
    const int middle = 22;
    const int last = 33;
    CHECK(
        cc_vector_push_back(int, &vector, &first) == CC_OK);
    CHECK(
        cc_vector_push_back(int, &vector, &middle) ==
        CC_OK);
    CHECK(
        cc_vector_push_back(int, &vector, &last) == CC_OK);

    CHECK(*cc_vector_front(int, &vector) == first);
    CHECK(*cc_vector_back(int, &vector) == last);
    CHECK(*cc_vector_get(int, &vector, 1) == middle);
    CHECK(*cc_vector_get_const(int, &vector, 1) == middle);

    int *value = NULL;
    CHECK(cc_vector_at(int, &vector, 2, &value) == CC_OK);
    CHECK(value != NULL);
    CHECK(*value == last);
    *value = 99;

    const int *const_value = NULL;
    CHECK(
        cc_vector_at_const(int, &vector, 2, &const_value) ==
        CC_OK);
    CHECK(*const_value == 99);

    int sentinel = -1;
    int *untouched = &sentinel;
    CHECK(
        cc_vector_at(
            int, &vector, vector.size, &untouched) ==
        CC_OUT_OF_RANGE);
    CHECK(untouched == &sentinel);

    const int *const_untouched = &sentinel;
    CHECK(
        cc_vector_at_const(
            int, &vector, vector.size, &const_untouched) ==
        CC_OUT_OF_RANGE);
    CHECK(const_untouched == &sentinel);

    cc_vector_dtor(int, &vector);
    return 0;
}

int main(void) {
    if (test_ctor_dtor_and_empty() != 0) return 1;
    if (test_reserve() != 0) return 1;
    if (test_push_pop_and_clear() != 0) return 1;
    if (test_push_back_alias() != 0) return 1;
    if (test_struct_elements() != 0) return 1;
    if (test_copy_move_and_self_copy() != 0) return 1;
    if (test_checked_access() != 0) return 1;
    return 0;
}
