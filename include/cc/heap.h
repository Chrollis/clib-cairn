#ifndef CC_HEAP_H
#define CC_HEAP_H

#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include "cc/cat.h"
#include "cc/compiler.h"
#include "cc/exception.h"
#include "cc/vector.h"

/* All heap objects passed to these functions must be valid;
 * otherwise, behavior is undefined. */

#define CC_HEAP_DETAIL_DECL(T, V, P, D, L)                 \
    typedef bool (*L)(const T *a, const T *b);             \
    typedef struct V {                                     \
        D container;                                       \
        L compare;                                         \
    } V;                                                   \
                                                           \
    V CC_CAT(P, ctor)(L compare);                          \
    void CC_CAT(P, dtor)(V * self);                        \
    V CC_CAT(P, move)(V * self);                           \
    CCException CC_CAT(P, copy)(const V *self, V *out);    \
    CCException CC_CAT(P, reserve)(                        \
        V * self, size_t new_cap);                         \
    void CC_CAT(P, clear)(V * self);                       \
    bool CC_CAT(P, empty)(const V *self);                  \
                                                           \
    CCException CC_CAT(P, push)(V * self, const T *value); \
    void CC_CAT(P, pop)(V * self);                         \
    T *CC_CAT(P, top)(V * self);                           \
    const T *CC_CAT(P, top_const)(const V *self);          \
    size_t CC_CAT(P, size)(const V *self);

#define CC_HEAP_DETAIL_IMPL(T, V, P, DP, L)               \
    CC_INLINE void CC_CAT(P, swap)(T * left, T * right) { \
        T tmp = *left;                                    \
        *left = *right;                                   \
        *right = tmp;                                     \
    }                                                     \
    CC_INLINE void CC_CAT(P, sift_up)(                    \
        V * self, size_t pos) {                           \
        while (pos != 0) {                                \
            size_t parent = (pos - 1) / 2;                \
            if (self->compare(                            \
                    &self->container.data[pos],           \
                    &self->container.data[parent])) {     \
                break;                                    \
            }                                             \
            CC_CAT(P, swap)(                              \
                &self->container.data[pos],               \
                &self->container.data[parent]);           \
            pos = parent;                                 \
        }                                                 \
    }                                                     \
    CC_INLINE void CC_CAT(P, sift_down)(                  \
        V * self, size_t pos) {                           \
        while (true) {                                    \
            size_t size = self->container.size;           \
            size_t child = 2 * pos + 1;                   \
            if (child >= size) return;                    \
            if (child + 1 < size &&                       \
                self->compare(                            \
                    &self->container.data[child],         \
                    &self->container.data[child + 1])) {  \
                child += 1;                               \
            }                                             \
            if (self->compare(                            \
                    &self->container.data[child],         \
                    &self->container.data[pos])) {        \
                break;                                    \
            }                                             \
            CC_CAT(P, swap)(                              \
                &self->container.data[child],             \
                &self->container.data[pos]);              \
            pos = child;                                  \
        }                                                 \
    }                                                     \
    V CC_CAT(P, ctor)(L compare) {                        \
        assert(compare != NULL);                          \
        return (V){                                       \
            .container = CC_CAT(DP, ctor)(),              \
            .compare = compare,                           \
        };                                                \
    }                                                     \
    void CC_CAT(P, dtor)(V * self) {                      \
        assert(self != NULL);                             \
        CC_CAT(DP, dtor)(&self->container);               \
        *self = (V){0};                                   \
    }                                                     \
    V CC_CAT(P, move)(V * self) {                         \
        assert(self != NULL);                             \
        V res = *self;                                    \
        *self = (V){0};                                   \
        return res;                                       \
    }                                                     \
    CCException CC_CAT(P, copy)(const V *self, V *out) {  \
        assert(self != NULL && out != NULL);              \
        CCException e = CC_CAT(DP, copy)(                 \
            &self->container, &out->container);           \
        if (e != CC_OK) return e;                         \
        out->compare = self->compare;                     \
        return CC_OK;                                     \
    }                                                     \
    CCException CC_CAT(P, reserve)(                       \
        V * self, size_t new_cap) {                       \
        assert(self != NULL);                             \
        return CC_CAT(DP, reserve)(                       \
            &self->container, new_cap);                   \
    }                                                     \
    void CC_CAT(P, clear)(V * self) {                     \
        assert(self != NULL);                             \
        CC_CAT(DP, clear)(&self->container);              \
    }                                                     \
    bool CC_CAT(P, empty)(const V *self) {                \
        assert(self != NULL);                             \
        return CC_CAT(DP, empty)(&self->container);       \
    }                                                     \
    CCException CC_CAT(P, push)(                          \
        V * self, const T *value) {                       \
        assert(self != NULL && value != NULL);            \
        CCException e = CC_CAT(DP, push_back)(            \
            &self->container, value);                     \
        if (e != CC_OK) return e;                         \
        CC_CAT(P, sift_up)(                               \
            self, self->container.size - 1);              \
        return CC_OK;                                     \
    }                                                     \
    void CC_CAT(P, pop)(V * self) {                       \
        assert(self != NULL && self->container.size > 0); \
        CC_CAT(P, swap)(                                  \
            &self->container.data[0],                     \
            &self->container                              \
                 .data[self->container.size - 1]);        \
        CC_CAT(DP, pop_back)(&self->container);           \
        if (self->container.size > 1) {                   \
            CC_CAT(P, sift_down)(self, 0);                \
        }                                                 \
    }                                                     \
    T *CC_CAT(P, top)(V * self) {                         \
        assert(self != NULL && self->container.size > 0); \
        return CC_CAT(DP, front)(&self->container);       \
    }                                                     \
    const T *CC_CAT(P, top_const)(const V *self) {        \
        assert(self != NULL && self->container.size > 0); \
        return CC_CAT(DP, front_const)(&self->container); \
    }                                                     \
    size_t CC_CAT(P, size)(const V *self) {               \
        assert(self != NULL);                             \
        return self->container.size;                      \
    }

#define CC_HEAP_DECL(T)                              \
    CC_HEAP_DETAIL_DECL(                             \
        T, CCHeap_##T, cc_heap_##T##_, CCVector_##T, \
        CCHeapComp_##T)
#define CC_HEAP_DECL_WITH_VECTOR(T) \
    CC_VECTOR_DECL(T)               \
    CC_HEAP_DECL(T)

#define CC_HEAP_IMPL(T)                                  \
    CC_HEAP_DETAIL_IMPL(                                 \
        T, CCHeap_##T, cc_heap_##T##_, cc_vector_##T##_, \
        CCHeapComp_##T)
#define CC_HEAP_IMPL_WITH_VECTOR(T) \
    CC_VECTOR_IMPL(T)               \
    CC_HEAP_IMPL(T)

#define cc_heap_ctor(T, ...) \
    CC_CAT(cc_heap_##T##_, ctor)(__VA_ARGS__)
#define cc_heap_dtor(T, ...) \
    CC_CAT(cc_heap_##T##_, dtor)(__VA_ARGS__)
#define cc_heap_move(T, ...) \
    CC_CAT(cc_heap_##T##_, move)(__VA_ARGS__)
#define cc_heap_copy(T, ...) \
    CC_CAT(cc_heap_##T##_, copy)(__VA_ARGS__)
#define cc_heap_reserve(T, ...) \
    CC_CAT(cc_heap_##T##_, reserve)(__VA_ARGS__)
#define cc_heap_clear(T, ...) \
    CC_CAT(cc_heap_##T##_, clear)(__VA_ARGS__)
#define cc_heap_empty(T, ...) \
    CC_CAT(cc_heap_##T##_, empty)(__VA_ARGS__)

#define cc_heap_push(T, ...) \
    CC_CAT(cc_heap_##T##_, push)(__VA_ARGS__)
#define cc_heap_pop(T, ...) \
    CC_CAT(cc_heap_##T##_, pop)(__VA_ARGS__)
#define cc_heap_top(T, ...) \
    CC_CAT(cc_heap_##T##_, top)(__VA_ARGS__)
#define cc_heap_top_const(T, ...) \
    CC_CAT(cc_heap_##T##_, top_const)(__VA_ARGS__)
#define cc_heap_size(T, ...) \
    CC_CAT(cc_heap_##T##_, size)(__VA_ARGS__)

#endif /* CC_HEAP_H */
