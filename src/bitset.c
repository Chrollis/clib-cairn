#include "cc/bitset.h"
#include <assert.h>
#include <stdlib.h>
#include <string.h>

CCBitset cc_bitset_ctor(void) {
    return (CCBitset){0};
}

void cc_bitset_dtor(CCBitset *self) {
    assert(self != NULL);
    free(self->data);
    *self = (CCBitset){0};
}

CCBitset cc_bitset_move(CCBitset *self) {
    assert(self != NULL);
    CCBitset res = *self;
    *self = (CCBitset){0};
    return res;
}

CCException cc_bitset_copy(
    const CCBitset *self, CCBitset *out) {
    assert(self != NULL && out != NULL);
    if (self == out) return CC_OK;
    if (out->capacity < self->size) {
        CCException e = cc_bitset_reserve(out, self->size);
        if (e != CC_OK) return e;
    }

    if (self->size != 0) {
        memcpy(out->data, self->data, (self->size + 7) / 8);
    }
    out->size = self->size;
    return CC_OK;
}

size_t cc_bitset_max_size(void) {
    return (size_t)PTRDIFF_MAX;
}

CCException cc_bitset_reserve(
    CCBitset *self, size_t new_cap) {
    assert(self != NULL);
    if (self->capacity >= new_cap) return CC_OK;
    if (new_cap > (size_t)PTRDIFF_MAX)
        return CC_LENGTH_ERROR;
    void *new_data = realloc(self->data, (new_cap + 7) / 8);
    if (new_data == NULL) return CC_BAD_ALLOC;
    self->data = new_data;
    self->capacity = new_cap;
    return CC_OK;
}

CCException cc_bitset_resize(
    CCBitset *self, size_t new_size, bool value) {
    assert(self != NULL);
    if (new_size <= self->size) {
        self->size = new_size;
        return CC_OK;
    }
    if (new_size > PTRDIFF_MAX) return CC_LENGTH_ERROR;

    size_t k = self->capacity + self->capacity / 2;
    CCException e = cc_bitset_reserve(
        self, new_size > k ? new_size : k);
    if (e != CC_OK) {
        e = cc_bitset_reserve(self, new_size);
        if (e != CC_OK) return e;
    }
    size_t byte = self->size / 8;
    size_t offset = self->size % 8;
    size_t last_byte = (new_size - 1) / 8;
    if (offset != 0) {
        if (value) {
            self->data[byte] |=
                ~(uint8_t)((1u << offset) - 1);
        } else {
            self->data[byte] &=
                (uint8_t)((1u << offset) - 1);
        }
        byte += 1;
    }
    for (; byte <= last_byte; ++byte) {
        self->data[byte] = value ? 0xFFu : 0x00;
    }
    self->size = new_size;
    return CC_OK;
}

CCException cc_bitset_assign_bytes(
    CCBitset *self,
    const uint8_t *bytes,
    size_t bit_count) {
    assert(self != NULL);

    if (bit_count > PTRDIFF_MAX) return CC_LENGTH_ERROR;
    if (bit_count == 0) {
        self->size = 0;
        return CC_OK;
    }

    assert(bytes != NULL);
    size_t n = (bit_count + 7) / 8;
    if (bit_count > self->capacity) {
        uint8_t *staged = NULL;
        if (self->data != NULL &&
            ((uintptr_t)bytes >= (uintptr_t)self->data &&
             (uintptr_t)bytes < (uintptr_t)self->data +
                                    (self->size + 7) / 8)) {
            staged = malloc(n);
            if (staged == NULL) return CC_BAD_ALLOC;
            memcpy(staged, bytes, n);
        }
        size_t k = self->capacity + self->capacity / 2;
        CCException e = cc_bitset_reserve(
            self, bit_count > k ? bit_count : k);
        if (e != CC_OK) {
            e = cc_bitset_reserve(self, bit_count);
            if (e != CC_OK) {
                free(staged);
                return e;
            }
        }
        memcpy(self->data, staged ? staged : bytes, n);
        self->size = bit_count;
        free(staged);
        return CC_OK;
    }
    memmove(self->data, bytes, n);
    self->size = bit_count;
    return CC_OK;
}

CCException cc_bitset_push_back(
    CCBitset *self, bool value) {
    assert(self != NULL);
    if (self->size >= self->capacity) {
        size_t new_cap = self->size + 1;
        size_t k = self->capacity + self->capacity / 2;
        CCException e = cc_bitset_reserve(
            self, new_cap > k ? new_cap : k);
        if (e != CC_OK) {
            e = cc_bitset_reserve(self, new_cap);
            if (e != CC_OK) return e;
        }
    }

    size_t byte = self->size / 8;
    size_t offset = self->size % 8;
    if (offset != 0) {
        if (value) {
            self->data[byte] |= (uint8_t)(1u << offset);
        } else {
            self->data[byte] &= ~(uint8_t)(1u << offset);
        }
    } else {
        self->data[byte] = value ? 0xFFu : 0x00;
    }
    self->size += 1;
    return CC_OK;
}

void cc_bitset_pop_back(CCBitset *self) {
    assert(self != NULL && self->size > 0);
    self->size -= 1;
}

void cc_bitset_clear(CCBitset *self) {
    assert(self != NULL);
    self->size = 0;
}

bool cc_bitset_empty(const CCBitset *self) {
    assert(self != NULL);
    return self->size == 0;
}

bool cc_bitset_get(const CCBitset *self, size_t pos) {
    assert(self != NULL && pos < self->size);
    size_t byte = pos / 8;
    size_t offset = pos % 8;

    return (self->data[byte] & (uint8_t)(1u << offset)) !=
           0;
}

void cc_bitset_set(CCBitset *self, size_t pos, bool value) {
    assert(self != NULL && pos < self->size);
    size_t byte = pos / 8;
    size_t offset = pos % 8;

    if (value) {
        self->data[byte] |= (uint8_t)(1u << offset);
    } else {
        self->data[byte] &= ~(uint8_t)(1u << offset);
    }
}

CCException cc_bitset_at(
    const CCBitset *self, size_t pos, bool *out) {
    assert(self != NULL && out != NULL);
    if (pos >= self->size) return CC_OUT_OF_RANGE;
    size_t byte = pos / 8;
    size_t offset = pos % 8;

    *out =
        (self->data[byte] & (uint8_t)(1u << offset)) != 0;
    return CC_OK;
}

CCException cc_bitset_set_at(
    CCBitset *self, size_t pos, bool value) {
    assert(self != NULL);
    if (pos >= self->size) return CC_OUT_OF_RANGE;
    size_t byte = pos / 8;
    size_t offset = pos % 8;

    if (value) {
        self->data[byte] |= (uint8_t)(1u << offset);
    } else {
        self->data[byte] &= ~(uint8_t)(1u << offset);
    }
    return CC_OK;
}