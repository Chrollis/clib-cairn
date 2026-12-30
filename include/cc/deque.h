#ifndef CC_DEQUE_H
#define CC_DEQUE_H

#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include "cc/cat.h"
#include "cc/compiler.h"
#include "cc/exception.h"

/* All deque objects passed to these functions must be
 * valid; otherwise, behavior is undefined. */

#define CC_DEQUE_DETAIL_DECL(T, V, P)                   \
    typedef struct V {                                  \
        T *data;                                        \
        size_t size, capacity;                          \
        size_t head;                                    \
    } V;                                                \
                                                        \
    V CC_CAT(P, ctor)(void);                            \
    void CC_CAT(P, dtor)(V * self);                     \
    V CC_CAT(P, move)(V * self);                        \
    CCException CC_CAT(P, copy)(const V *self, V *out); \
    size_t CC_CAT(P, max_size)(void);                   \
                                                        \
    CCException CC_CAT(P, reserve)(                     \
        V * self, size_t new_cap);                      \
    void CC_CAT(P, clear)(V * self);                    \
    bool CC_CAT(P, empty)(const V *self);               \
                                                        \
    CCException CC_CAT(P, push_front)(                  \
        V * self, const T *value);                      \
    void CC_CAT(P, pop_front)(V * self);                \
    CCException CC_CAT(P, push_back)(                   \
        V * self, const T *value);                      \
    void CC_CAT(P, pop_back)(V * self);                 \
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

#define CC_DEQUE_DETAIL_IMPL(T, V, P)                    \
    CC_INLINE void CC_CAT(P, copy_linear)(               \
        const V *self, T *dst) {                         \
        if (self->size == 0) return;                     \
        size_t first = self->capacity - self->head;      \
        if (first > self->size) first = self->size;      \
        for (size_t i = 0; i < first; ++i) {             \
            dst[i] = self->data[self->head + i];         \
        }                                                \
        for (size_t i = first; i < self->size; ++i) {    \
            dst[i] = self->data[i - first];              \
        }                                                \
    }                                                    \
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
        CC_CAT(P, copy_linear)(self, out->data);         \
        out->size = self->size;                          \
        out->head = 0;                                   \
        return CC_OK;                                    \
    }                                                    \
    size_t CC_CAT(P, max_size)(void) {                   \
        return (size_t)PTRDIFF_MAX / sizeof(T);          \
    }                                                    \
                                                         \
    CCException CC_CAT(P, reserve)(                      \
        V * self, size_t new_cap) {                      \
        assert(self != NULL);                            \
        if (new_cap <= self->capacity) return CC_OK;     \
        if (new_cap > CC_CAT(P, max_size)()) {           \
            return CC_LENGTH_ERROR;                      \
        }                                                \
        T *new_data = malloc(new_cap * sizeof(T));       \
        if (new_data == NULL) return CC_BAD_ALLOC;       \
        CC_CAT(P, copy_linear)(self, new_data);          \
        free(self->data);                                \
        self->data = new_data;                           \
        self->capacity = new_cap;                        \
        self->head = 0;                                  \
        return CC_OK;                                    \
    }                                                    \
    void CC_CAT(P, clear)(V * self) {                    \
        assert(self != NULL);                            \
        self->size = 0;                                  \
        self->head = 0;                                  \
    }                                                    \
    bool CC_CAT(P, empty)(const V *self) {               \
        assert(self != NULL);                            \
        return self->size == 0;                          \
    }                                                    \
    CCException CC_CAT(P, push_front)(                   \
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
        size_t new_head =                                \
            (self->head + self->capacity - 1) %          \
            self->capacity;                              \
        self->data[new_head] = copy;                     \
        self->head = new_head;                           \
        self->size += 1;                                 \
        return CC_OK;                                    \
    }                                                    \
    void CC_CAT(P, pop_front)(V * self) {                \
        assert(self != NULL && self->size > 0);          \
        self->size -= 1;                                 \
        self->head = (self->head + 1) % self->capacity;  \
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
        size_t end =                                     \
            (self->head + self->size) % self->capacity;  \
        self->data[end] = copy;                          \
        self->size += 1;                                 \
        return CC_OK;                                    \
    }                                                    \
    void CC_CAT(P, pop_back)(V * self) {                 \
        assert(self != NULL && self->size > 0);          \
        self->size -= 1;                                 \
    }                                                    \
                                                         \
    T *CC_CAT(P, get)(V * self, size_t pos) {            \
        assert(self != NULL && pos < self->size);        \
        return self->data +                              \
               (self->head + pos) % self->capacity;      \
    }                                                    \
    const T *CC_CAT(P, get_const)(                       \
        const V *self, size_t pos) {                     \
        assert(self != NULL && pos < self->size);        \
        return self->data +                              \
               (self->head + pos) % self->capacity;      \
    }                                                    \
    T *CC_CAT(P, front)(V * self) {                      \
        assert(self != NULL && self->size > 0);          \
        return self->data + self->head;                  \
    }                                                    \
    const T *CC_CAT(P, front_const)(const V *self) {     \
        assert(self != NULL && self->size > 0);          \
        return self->data + self->head;                  \
    }                                                    \
    T *CC_CAT(P, back)(V * self) {                       \
        assert(self != NULL && self->size > 0);          \
        return self->data +                              \
               (self->head + self->size - 1) %           \
                   self->capacity;                       \
    }                                                    \
    const T *CC_CAT(P, back_const)(const V *self) {      \
        assert(self != NULL && self->size > 0);          \
        return self->data +                              \
               (self->head + self->size - 1) %           \
                   self->capacity;                       \
    }                                                    \
                                                         \
    CCException CC_CAT(P, at)(                           \
        V * self, size_t pos, T **out) {                 \
        assert(self != NULL && out != NULL);             \
        if (pos >= self->size) {                         \
            return CC_OUT_OF_RANGE;                      \
        }                                                \
        *out = self->data +                              \
               (self->head + pos) % self->capacity;      \
        return CC_OK;                                    \
    }                                                    \
    CCException CC_CAT(P, at_const)(                     \
        const V *self, size_t pos, const T **out) {      \
        assert(self != NULL && out != NULL);             \
        if (pos >= self->size) {                         \
            return CC_OUT_OF_RANGE;                      \
        }                                                \
        *out = self->data +                              \
               (self->head + pos) % self->capacity;      \
        return CC_OK;                                    \
    }

#define CC_DEQUE_DECL(T) \
    CC_DEQUE_DETAIL_DECL(T, CCDeque_##T, cc_deque_##T##_)

#define CC_DEQUE_IMPL(T) \
    CC_DEQUE_DETAIL_IMPL(T, CCDeque_##T, cc_deque_##T##_)

#define cc_deque_ctor(T) CC_CAT(cc_deque_##T##_, ctor)()
#define cc_deque_dtor(T, ...) \
    CC_CAT(cc_deque_##T##_, dtor)(__VA_ARGS__)
#define cc_deque_move(T, ...) \
    CC_CAT(cc_deque_##T##_, move)(__VA_ARGS__)
#define cc_deque_copy(T, ...) \
    CC_CAT(cc_deque_##T##_, copy)(__VA_ARGS__)
#define cc_deque_max_size(T) \
    CC_CAT(cc_deque_##T##_, max_size)()

#define cc_deque_reserve(T, ...) \
    CC_CAT(cc_deque_##T##_, reserve)(__VA_ARGS__)
#define cc_deque_clear(T, ...) \
    CC_CAT(cc_deque_##T##_, clear)(__VA_ARGS__)
#define cc_deque_empty(T, ...) \
    CC_CAT(cc_deque_##T##_, empty)(__VA_ARGS__)

#define cc_deque_push_front(T, ...) \
    CC_CAT(cc_deque_##T##_, push_front)(__VA_ARGS__)
#define cc_deque_pop_front(T, ...) \
    CC_CAT(cc_deque_##T##_, pop_front)(__VA_ARGS__)
#define cc_deque_push_back(T, ...) \
    CC_CAT(cc_deque_##T##_, push_back)(__VA_ARGS__)
#define cc_deque_pop_back(T, ...) \
    CC_CAT(cc_deque_##T##_, pop_back)(__VA_ARGS__)

#define cc_deque_get(T, ...) \
    CC_CAT(cc_deque_##T##_, get)(__VA_ARGS__)
#define cc_deque_get_const(T, ...) \
    CC_CAT(cc_deque_##T##_, get_const)(__VA_ARGS__)
#define cc_deque_front(T, ...) \
    CC_CAT(cc_deque_##T##_, front)(__VA_ARGS__)
#define cc_deque_front_const(T, ...) \
    CC_CAT(cc_deque_##T##_, front_const)(__VA_ARGS__)
#define cc_deque_back(T, ...) \
    CC_CAT(cc_deque_##T##_, back)(__VA_ARGS__)
#define cc_deque_back_const(T, ...) \
    CC_CAT(cc_deque_##T##_, back_const)(__VA_ARGS__)

#define cc_deque_at(T, ...) \
    CC_CAT(cc_deque_##T##_, at)(__VA_ARGS__)
#define cc_deque_at_const(T, ...) \
    CC_CAT(cc_deque_##T##_, at_const)(__VA_ARGS__)

#endif /* CC_DEQUE_H */
