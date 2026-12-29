#ifndef CC_VECTOR_H
#define CC_VECTOR_H

#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include "cc/cat.h"
#include "cc/exception.h"

/* All vector objects passed to these functions must be
 * valid; otherwise, behavior is undefined. */

#define CC_VECTOR_DETAIL_DECL(T, V, P)                  \
    typedef struct V {                                  \
        T *data;                                        \
        size_t size, capacity;                          \
    } V;                                                \
                                                        \
    V CC_CAT(P, ctor)(void);                            \
    void CC_CAT(P, dtor)(V * self);                     \
    V CC_CAT(P, move)(V * self);                        \
    CCException CC_CAT(P, copy)(const V *self, V *out); \
    size_t CC_CAT(P, max_size)(void);                   \
    CCException CC_CAT(P, resize)(                      \
        V * self, size_t new_size, const T *val);       \
                                                        \
    CCException CC_CAT(P, reserve)(                     \
        V * self, size_t new_cap);                      \
    CCException CC_CAT(P, push_back)(                   \
        V * self, const T *value);                      \
    void CC_CAT(P, pop_back)(V * self);                 \
    void CC_CAT(P, clear)(V * self);                    \
    bool CC_CAT(P, empty)(const V *self);               \
                                                        \
    T *CC_CAT(P, get)(V * self, size_t pos);            \
    const T *CC_CAT(P, get_const)(                      \
        const V *self, size_t pos);                     \
    T *CC_CAT(P, front)(V * self);                      \
    const T *CC_CAT(P, front_const)(const V *self);     \
    T *CC_CAT(P, back)(V * self);                       \
    const T *CC_CAT(P, back_const)(const V *self);      \
                                                        \
    CCException CC_CAT(P, at)(                          \
        V * self, size_t pos, T **out);                 \
    CCException CC_CAT(P, at_const)(                    \
        const V *self, size_t pos, const T **out);

#define CC_VECTOR_DETAIL_IMPL(T, V, P)                   \
    V CC_CAT(P, ctor)(void) {                            \
        return (V){0};                                   \
    }                                                    \
    void CC_CAT(P, dtor)(V * self) {                     \
        assert(self != NULL);                            \
        free(self->data);                                \
        *self = (V){0};                                  \
    }                                                    \
    V CC_CAT(P, move)(V * self) {                        \
        assert(self != NULL);                            \
        V res = *self;                                   \
        *self = (V){0};                                  \
        return res;                                      \
    }                                                    \
    CCException CC_CAT(P, copy)(const V *self, V *out) { \
        assert(self != NULL && out != NULL);             \
        if (self == out) return CC_OK;                   \
        if (out->capacity < self->size) {                \
            CCException e =                              \
                CC_CAT(P, reserve)(out, self->size);     \
            if (e != CC_OK) return e;                    \
        }                                                \
        for (size_t i = 0; i < self->size; ++i) {        \
            out->data[i] = self->data[i];                \
        }                                                \
        out->size = self->size;                          \
        return CC_OK;                                    \
    }                                                    \
    size_t CC_CAT(P, max_size)(void) {                   \
        return (size_t)PTRDIFF_MAX / sizeof(T);          \
    }                                                    \
    CCException CC_CAT(P, resize)(                       \
        V * self, size_t new_size, const T *val) {       \
        assert(self != NULL);                            \
        if (new_size <= self->size) {                    \
            self->size = new_size;                       \
            return CC_OK;                                \
        }                                                \
        size_t k = self->capacity + self->capacity / 2;  \
        CCException e = CC_CAT(P, reserve)(              \
            self, k > new_size ? k : new_size);          \
        if (e != CC_OK) {                                \
            e = CC_CAT(P, reserve)(self, new_size);      \
            if (e != CC_OK) return e;                    \
        }                                                \
        assert(val != NULL);                             \
        while (self->size != new_size) {                 \
            (void)CC_CAT(P, push_back)(self, val);       \
        }                                                \
        return CC_OK;                                    \
    }                                                    \
                                                         \
    CCException CC_CAT(P, reserve)(                      \
        V * self, size_t new_cap) {                      \
        assert(self != NULL);                            \
        if (new_cap <= self->capacity) return CC_OK;     \
        if (new_cap > CC_CAT(P, max_size)()) {           \
            return CC_LENGTH_ERROR;                      \
        }                                                \
        T *new_data =                                    \
            realloc(self->data, new_cap * sizeof(T));    \
        if (new_data == NULL) return CC_BAD_ALLOC;       \
        self->data = new_data;                           \
        self->capacity = new_cap;                        \
        return CC_OK;                                    \
    }                                                    \
    CCException CC_CAT(P, push_back)(                    \
        V * self, const T *value) {                      \
        assert(self != NULL && value != NULL);           \
        T copy = *value;                                 \
        if (self->size == self->capacity) {              \
            size_t new_cap = self->size + 1;             \
            size_t k =                                   \
                self->capacity + self->capacity / 2;     \
            CCException e = CC_CAT(P, reserve)(          \
                self, new_cap > k ? new_cap : k);        \
            if (e != CC_OK) {                            \
                e = CC_CAT(P, reserve)(self, new_cap);   \
                if (e != CC_OK) return e;                \
            }                                            \
        }                                                \
        self->data[self->size] = copy;                   \
        self->size += 1;                                 \
        return CC_OK;                                    \
    }                                                    \
    void CC_CAT(P, pop_back)(V * self) {                 \
        assert(self != NULL && self->size > 0);          \
        self->size -= 1;                                 \
    }                                                    \
    void CC_CAT(P, clear)(V * self) {                    \
        assert(self != NULL);                            \
        self->size = 0;                                  \
    }                                                    \
    bool CC_CAT(P, empty)(const V *self) {               \
        assert(self != NULL);                            \
        return self->size == 0;                          \
    }                                                    \
                                                         \
    T *CC_CAT(P, get)(V * self, size_t pos) {            \
        assert(self != NULL && pos < self->size);        \
        return self->data + pos;                         \
    }                                                    \
    const T *CC_CAT(P, get_const)(                       \
        const V *self, size_t pos) {                     \
        assert(self != NULL && pos < self->size);        \
        return self->data + pos;                         \
    }                                                    \
    T *CC_CAT(P, front)(V * self) {                      \
        assert(self != NULL && self->size > 0);          \
        return self->data;                               \
    }                                                    \
    const T *CC_CAT(P, front_const)(const V *self) {     \
        assert(self != NULL && self->size > 0);          \
        return self->data;                               \
    }                                                    \
    T *CC_CAT(P, back)(V * self) {                       \
        assert(self != NULL && self->size > 0);          \
        return self->data + (self->size - 1);            \
    }                                                    \
    const T *CC_CAT(P, back_const)(const V *self) {      \
        assert(self != NULL && self->size > 0);          \
        return self->data + (self->size - 1);            \
    }                                                    \
                                                         \
    CCException CC_CAT(P, at)(                           \
        V * self, size_t pos, T **out) {                 \
        assert(self != NULL && out != NULL);             \
        if (pos >= self->size) {                         \
            return CC_OUT_OF_RANGE;                      \
        }                                                \
        *out = self->data + pos;                         \
        return CC_OK;                                    \
    }                                                    \
    CCException CC_CAT(P, at_const)(                     \
        const V *self, size_t pos, const T **out) {      \
        assert(self != NULL && out != NULL);             \
        if (pos >= self->size) {                         \
            return CC_OUT_OF_RANGE;                      \
        }                                                \
        *out = self->data + pos;                         \
        return CC_OK;                                    \
    }

#define CC_VECTOR_DECL(T) \
    CC_VECTOR_DETAIL_DECL(T, CCVector_##T, cc_vector_##T##_)

#define CC_VECTOR_IMPL(T) \
    CC_VECTOR_DETAIL_IMPL(T, CCVector_##T, cc_vector_##T##_)

#define cc_vector_ctor(T) CC_CAT(cc_vector_##T##_, ctor)()
#define cc_vector_dtor(T, ...) \
    CC_CAT(cc_vector_##T##_, dtor)(__VA_ARGS__)
#define cc_vector_move(T, ...) \
    CC_CAT(cc_vector_##T##_, move)(__VA_ARGS__)
#define cc_vector_copy(T, ...) \
    CC_CAT(cc_vector_##T##_, copy)(__VA_ARGS__)
#define cc_vector_max_size(T) \
    CC_CAT(cc_vector_##T##_, max_size)()

#define cc_vector_reserve(T, ...) \
    CC_CAT(cc_vector_##T##_, reserve)(__VA_ARGS__)
#define cc_vector_push_back(T, ...) \
    CC_CAT(cc_vector_##T##_, push_back)(__VA_ARGS__)
#define cc_vector_pop_back(T, ...) \
    CC_CAT(cc_vector_##T##_, pop_back)(__VA_ARGS__)
#define cc_vector_clear(T, ...) \
    CC_CAT(cc_vector_##T##_, clear)(__VA_ARGS__)
#define cc_vector_empty(T, ...) \
    CC_CAT(cc_vector_##T##_, empty)(__VA_ARGS__)

#define cc_vector_get(T, ...) \
    CC_CAT(cc_vector_##T##_, get)(__VA_ARGS__)
#define cc_vector_get_const(T, ...) \
    CC_CAT(cc_vector_##T##_, get_const)(__VA_ARGS__)
#define cc_vector_front(T, ...) \
    CC_CAT(cc_vector_##T##_, front)(__VA_ARGS__)
#define cc_vector_front_const(T, ...) \
    CC_CAT(cc_vector_##T##_, front_const)(__VA_ARGS__)
#define cc_vector_back(T, ...) \
    CC_CAT(cc_vector_##T##_, back)(__VA_ARGS__)
#define cc_vector_back_const(T, ...) \
    CC_CAT(cc_vector_##T##_, back_const)(__VA_ARGS__)

#define cc_vector_at(T, ...) \
    CC_CAT(cc_vector_##T##_, at)(__VA_ARGS__)
#define cc_vector_at_const(T, ...) \
    CC_CAT(cc_vector_##T##_, at_const)(__VA_ARGS__)

#endif /* CC_VECTOR_H */
