#include <cc/bitset.h>
#include <cc/iterator.h>
#include <stdio.h>

void print_bool(bool bit, size_t index, size_t no) {
    (void)no;
    printf("%zu: %d\n", index, bit ? 1 : 0);
}

int main(void) {
    CCBitset bitset = cc_bitset_ctor();
    for (int i = 0; i < 10; ++i) {
        cc_bitset_push_back(&bitset, i % 2 == 1);
    }
    cc_bitset_resize(&bitset, 16, 0);
    printf("%zu\n", bitset.capacity);
    cc_for_each(
        bitset, bitset.size, cc_bitset_get, print_bool, 0);
    const uint8_t text[] = {1, 2, 3, 4, 5};
    cc_bitset_assign_bytes(&bitset, text, 5 * 8);
    printf("%zu\n", bitset.capacity);
    cc_for_each(
        bitset, bitset.size, cc_bitset_get, print_bool, 0);
    return 0;
}
