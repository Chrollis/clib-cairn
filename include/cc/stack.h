#ifndef CC_STACK_H
#define CC_STACK_H

#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include "cc/cat.h"
#include "cc/deque.h"
#include "cc/exception.h"

/* All stack objects passed to these functions must be
 * valid; otherwise, behavior is undefined. */

#define CC_STACK_DETAIL_DECL(T, V, P, D)                   \
    typedef struct V {                                     \
        D container;                                       \
    } V;                                                   \
                                                           \
    V CC_CAT(P, ctor)(void);                               \
    void CC_CAT(P, dtor)(V * self);                        \
    V CC_CAT(P, move)(V * self);                           \
    CCException CC_CAT(P, copy)(const V *self, V *out);    \
    CCException CC_CAT(P, reserve)(                        \
        V * self, size_t new_cap);                         \
    size_t CC_CAT(P, size)(const V *self);                 \
                                                           \
    CCException CC_CAT(P, push)(V * self, const T *value); \
    void CC_CAT(P, pop)(V * self);                         \
    T *CC_CAT(P, top)(V * self);                           \
    const T *CC_CAT(P, top_const)(const V *self);          \
    void CC_CAT(P, clear)(V * self);                       \
    bool CC_CAT(P, empty)(const V *self);

#define CC_STACK_DETAIL_IMPL(T, V, P, DP)                 \
    V CC_CAT(P, ctor)(void) {                             \
        return (V){                                       \
            .container = CC_CAT(DP, ctor)(),              \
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
        return CC_CAT(DP, copy)(                          \
            &self->container, &out->container);           \
    }                                                     \
    CCException CC_CAT(P, reserve)(                       \
        V * self, size_t new_cap) {                       \
        assert(self != NULL);                             \
        return CC_CAT(DP, reserve)(                       \
            &self->container, new_cap);                   \
    }                                                     \
    size_t CC_CAT(P, size)(const V *self) {               \
        assert(self != NULL);                             \
        return self->container.size;                      \
    }                                                     \
                                                          \
    CCException CC_CAT(P, push)(                          \
        V * self, const T *value) {                       \
        assert(self != NULL && value != NULL);            \
        return CC_CAT(DP, push_back)(                     \
            &self->container, value);                     \
    }                                                     \
    void CC_CAT(P, pop)(V * self) {                       \
        assert(self != NULL && self->container.size > 0); \
        CC_CAT(DP, pop_back)(&self->container);           \
    }                                                     \
    T *CC_CAT(P, top)(V * self) {                         \
        assert(self != NULL && self->container.size > 0); \
        return CC_CAT(DP, back)(&self->container);        \
    }                                                     \
    const T *CC_CAT(P, top_const)(const V *self) {        \
        assert(self != NULL && self->container.size > 0); \
        return CC_CAT(DP, back_const)(&self->container);  \
    }                                                     \
    void CC_CAT(P, clear)(V * self) {                     \
        assert(self != NULL);                             \
        CC_CAT(DP, clear)(&self->container);              \
    }                                                     \
    bool CC_CAT(P, empty)(const V *self) {                \
        assert(self != NULL);                             \
        return CC_CAT(DP, empty)(&self->container);       \
    }

#define CC_STACK_DECL(T)  \
    CC_STACK_DETAIL_DECL( \
        T, CCStack_##T, cc_stack_##T##_, CCDeque_##T)
#define CC_STACK_DECL_WITH_DEQUE(T) \
    CC_DEQUE_DECL(T)                \
    CC_STACK_DECL(T)

#define CC_STACK_IMPL(T)  \
    CC_STACK_DETAIL_IMPL( \
        T, CCStack_##T, cc_stack_##T##_, cc_deque_##T##_)
#define CC_STACK_IMPL_WITH_DEQUE(T) \
    CC_DEQUE_IMPL(T)                \
    CC_STACK_IMPL(T)

#define cc_stack_ctor(T) CC_CAT(cc_stack_##T##_, ctor)()
#define cc_stack_dtor(T, ...) \
    CC_CAT(cc_stack_##T##_, dtor)(__VA_ARGS__)
#define cc_stack_move(T, ...) \
    CC_CAT(cc_stack_##T##_, move)(__VA_ARGS__)
#define cc_stack_copy(T, ...) \
    CC_CAT(cc_stack_##T##_, copy)(__VA_ARGS__)
#define cc_stack_reserve(T, ...) \
    CC_CAT(cc_stack_##T##_, reserve)(__VA_ARGS__)
#define cc_stack_size(T, ...) \
    CC_CAT(cc_stack_##T##_, size)(__VA_ARGS__)

#define cc_stack_push(T, ...) \
    CC_CAT(cc_stack_##T##_, push)(__VA_ARGS__)
#define cc_stack_pop(T, ...) \
    CC_CAT(cc_stack_##T##_, pop)(__VA_ARGS__)
#define cc_stack_top(T, ...) \
    CC_CAT(cc_stack_##T##_, top)(__VA_ARGS__)
#define cc_stack_top_const(T, ...) \
    CC_CAT(cc_stack_##T##_, top_const)(__VA_ARGS__)
#define cc_stack_clear(T, ...) \
    CC_CAT(cc_stack_##T##_, clear)(__VA_ARGS__)
#define cc_stack_empty(T, ...) \
    CC_CAT(cc_stack_##T##_, empty)(__VA_ARGS__)

#endif /* CC_STACK_H */
