#include <cc/bitset.h>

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

static int test_ctor_dtor_and_reserve(void) {
    CCBitset bits = cc_bitset_ctor();
    CHECK(bits.data == NULL);
    CHECK(bits.size == 0);
    CHECK(bits.capacity == 0);
    CHECK(cc_bitset_empty(&bits));
    CHECK(cc_bitset_max_size() == (size_t)PTRDIFF_MAX);

    CHECK(cc_bitset_reserve(&bits, 17) == CC_OK);
    CHECK(bits.data != NULL);
    CHECK(bits.size == 0);
    CHECK(bits.capacity >= 17);

    uint8_t *data = bits.data;
    const size_t capacity = bits.capacity;
    CHECK(cc_bitset_reserve(&bits, 8) == CC_OK);
    CHECK(bits.data == data);
    CHECK(bits.capacity == capacity);

    CHECK(
        cc_bitset_reserve(
            &bits, cc_bitset_max_size() + 1) ==
        CC_LENGTH_ERROR);
    CHECK(bits.data == data);
    CHECK(bits.size == 0);
    CHECK(bits.capacity == capacity);

    cc_bitset_dtor(&bits);
    CHECK(bits.data == NULL);
    CHECK(bits.size == 0);
    CHECK(bits.capacity == 0);
    cc_bitset_dtor(&bits);
    return 0;
}

static int test_resize(void) {
    CCBitset bits = cc_bitset_ctor();

    CHECK(cc_bitset_resize(&bits, 1, true) == CC_OK);
    CHECK(bits.size == 1);
    CHECK(cc_bitset_get(&bits, 0));

    CHECK(cc_bitset_resize(&bits, 9, false) == CC_OK);
    CHECK(bits.size == 9);
    CHECK(cc_bitset_get(&bits, 0));
    for (size_t i = 1; i < 9; ++i) {
        CHECK(!cc_bitset_get(&bits, i));
    }

    cc_bitset_clear(&bits);
    CHECK(cc_bitset_resize(&bits, 8, true) == CC_OK);
    for (size_t i = 0; i < 8; ++i) {
        CHECK(cc_bitset_get(&bits, i));
    }

    cc_bitset_clear(&bits);
    CHECK(cc_bitset_resize(&bits, 5, true) == CC_OK);
    CHECK(cc_bitset_resize(&bits, 17, false) == CC_OK);
    for (size_t i = 0; i < 5; ++i) {
        CHECK(cc_bitset_get(&bits, i));
    }
    for (size_t i = 5; i < 17; ++i) {
        CHECK(!cc_bitset_get(&bits, i));
    }

    CHECK(cc_bitset_resize(&bits, 3, false) == CC_OK);
    CHECK(bits.size == 3);
    for (size_t i = 0; i < 3; ++i) {
        CHECK(cc_bitset_get(&bits, i));
    }

    const size_t capacity = bits.capacity;
    CHECK(
        cc_bitset_resize(
            &bits, cc_bitset_max_size() + 1, false) ==
        CC_LENGTH_ERROR);
    CHECK(bits.size == 3);
    CHECK(bits.capacity == capacity);

    cc_bitset_dtor(&bits);
    return 0;
}

static int test_push_pop_and_clear(void) {
    CCBitset bits = cc_bitset_ctor();

    for (size_t i = 0; i < 20; ++i) {
        CHECK(
            cc_bitset_push_back(&bits, (i % 3) == 1) ==
            CC_OK);
    }
    CHECK(bits.size == 20);
    for (size_t i = 0; i < bits.size; ++i) {
        CHECK(cc_bitset_get(&bits, i) == ((i % 3) == 1));
    }

    CHECK(cc_bitset_push_back(&bits, true) == CC_OK);
    CHECK(cc_bitset_push_back(&bits, true) == CC_OK);
    cc_bitset_pop_back(&bits);
    CHECK(cc_bitset_push_back(&bits, false) == CC_OK);
    CHECK(!cc_bitset_get(&bits, bits.size - 1));

    uint8_t *data = bits.data;
    const size_t capacity = bits.capacity;
    cc_bitset_clear(&bits);
    CHECK(bits.size == 0);
    CHECK(bits.data == data);
    CHECK(bits.capacity == capacity);
    CHECK(cc_bitset_empty(&bits));

    for (size_t i = 0; i < 16; ++i) {
        CHECK(cc_bitset_push_back(&bits, false) == CC_OK);
        CHECK(!cc_bitset_get(&bits, i));
    }

    cc_bitset_dtor(&bits);
    return 0;
}

static int test_assign_bytes(void) {
    const uint8_t bytes[] = {0xA5, 0x3C};
    CCBitset bits = cc_bitset_ctor();
    CHECK(
        cc_bitset_assign_bytes(&bits, bytes, 16) == CC_OK);
    CHECK(bits.size == 16);
    for (size_t i = 0; i < 16; ++i) {
        const bool expected =
            (bytes[i / 8] & (uint8_t)(1u << (i % 8))) != 0;
        CHECK(cc_bitset_get(&bits, i) == expected);
    }

    uint8_t *data = bits.data;
    const size_t capacity = bits.capacity;
    const uint8_t replacement = 0x81;
    CHECK(
        cc_bitset_assign_bytes(&bits, &replacement, 8) ==
        CC_OK);
    CHECK(bits.data == data);
    CHECK(bits.capacity == capacity);
    CHECK(bits.size == 8);
    CHECK(cc_bitset_get(&bits, 0));
    CHECK(!cc_bitset_get(&bits, 1));
    CHECK(cc_bitset_get(&bits, 7));

    CHECK(
        cc_bitset_assign_bytes(&bits, bits.data, 8) ==
        CC_OK);
    CHECK(bits.size == 8);
    CHECK(cc_bitset_get(&bits, 0));
    CHECK(cc_bitset_get(&bits, 7));

    CHECK(cc_bitset_assign_bytes(&bits, NULL, 0) == CC_OK);
    CHECK(bits.size == 0);
    CHECK(bits.data == data);
    CHECK(bits.capacity == capacity);

    CHECK(
        cc_bitset_assign_bytes(
            &bits, bytes, cc_bitset_max_size() + 1) ==
        CC_LENGTH_ERROR);
    CHECK(bits.size == 0);
    CHECK(bits.capacity == capacity);

    cc_bitset_dtor(&bits);
    return 0;
}

static int test_copy_move_and_access(void) {
    CCBitset source = cc_bitset_ctor();
    for (size_t i = 0; i < 13; ++i) {
        CHECK(
            cc_bitset_push_back(&source, (i % 2) == 1) ==
            CC_OK);
    }

    CCBitset copy = cc_bitset_ctor();
    CHECK(cc_bitset_copy(&source, &copy) == CC_OK);
    CHECK(copy.size == source.size);
    CHECK(copy.data != source.data);
    for (size_t i = 0; i < source.size; ++i) {
        CHECK(
            cc_bitset_get(&copy, i) ==
            cc_bitset_get(&source, i));
    }
    CHECK(cc_bitset_copy(&copy, &copy) == CC_OK);

    CCBitset moved = cc_bitset_move(&copy);
    CHECK(copy.data == NULL);
    CHECK(copy.size == 0);
    CHECK(copy.capacity == 0);
    CHECK(moved.size == source.size);

    bool value = false;
    CHECK(cc_bitset_at(&moved, 5, &value) == CC_OK);
    CHECK(value == cc_bitset_get(&source, 5));

    const bool sentinel = value;
    CHECK(
        cc_bitset_at(&moved, moved.size, &value) ==
        CC_OUT_OF_RANGE);
    CHECK(value == sentinel);

    cc_bitset_set(&moved, 5, !value);
    CHECK(cc_bitset_get(&moved, 5) == !value);
    CHECK(cc_bitset_set_at(&moved, 5, value) == CC_OK);
    CHECK(cc_bitset_get(&moved, 5) == value);
    CHECK(
        cc_bitset_set_at(&moved, moved.size, true) ==
        CC_OUT_OF_RANGE);
    CHECK(cc_bitset_get(&moved, 5) == value);

    cc_bitset_dtor(&source);
    cc_bitset_dtor(&copy);
    cc_bitset_dtor(&moved);
    return 0;
}

int main(void) {
    if (test_ctor_dtor_and_reserve() != 0) return 1;
    if (test_resize() != 0) return 1;
    if (test_push_pop_and_clear() != 0) return 1;
    if (test_assign_bytes() != 0) return 1;
    if (test_copy_move_and_access() != 0) return 1;
    return 0;
}
