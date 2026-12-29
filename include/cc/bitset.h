#ifndef CC_BITSET_H
#define CC_BITSET_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include "cc/exception.h"

typedef struct CCBitset {
    uint8_t *data;
    size_t size, capacity;
} CCBitset;

/* All bitset objects passed to these functions must be
 * valid; otherwise, behavior is undefined. */

CCBitset cc_bitset_ctor(void);
void cc_bitset_dtor(CCBitset *self);
CCBitset cc_bitset_move(CCBitset *self);
CCException cc_bitset_copy(
    const CCBitset *self, CCBitset *out);
size_t cc_bitset_max_size(void);

CCException cc_bitset_reserve(
    CCBitset *self, size_t new_cap);
CCException cc_bitset_resize(
    CCBitset *self, size_t new_size, bool value);
CCException cc_bitset_assign_bytes(
    CCBitset *self, const uint8_t *bytes, size_t bit_count);

CCException cc_bitset_push_back(CCBitset *self, bool value);
void cc_bitset_pop_back(CCBitset *self);
void cc_bitset_clear(CCBitset *self);
bool cc_bitset_empty(const CCBitset *self);

bool cc_bitset_get(const CCBitset *self, size_t pos);
void cc_bitset_set(CCBitset *self, size_t pos, bool value);
CCException cc_bitset_at(
    const CCBitset *self, size_t pos, bool *out);
CCException cc_bitset_set_at(
    CCBitset *self, size_t pos, bool value);

#endif /* CC_BITSET_H */
