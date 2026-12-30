#ifndef CC_QUEUE_H
#define CC_QUEUE_H

#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include "cc/cat.h"
#include "cc/deque.h"
#include "cc/exception.h"

/* All queue objects passed to these functions must be
 * valid; otherwise, behavior is undefined. */

#define CC_QUEUE_DETAIL_DECL(T, V, P, D)                   \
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
    T *CC_CAT(P, front)(V * self);                         \
    const T *CC_CAT(P, front_const)(const V *self);        \
    T *CC_CAT(P, back)(V * self);                          \
    const T *CC_CAT(P, back_const)(const V *self);         \
    void CC_CAT(P, clear)(V * self);                       \
    bool CC_CAT(P, empty)(const V *self);

#define CC_QUEUE_DETAIL_IMPL(T, V, P, DP)                 \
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
        CC_CAT(DP, pop_front)(&self->container);          \
    }                                                     \
    T *CC_CAT(P, front)(V * self) {                       \
        assert(self != NULL && self->container.size > 0); \
        return CC_CAT(DP, front)(&self->container);       \
    }                                                     \
    const T *CC_CAT(P, front_const)(const V *self) {      \
        assert(self != NULL && self->container.size > 0); \
        return CC_CAT(DP, front_const)(&self->container); \
    }                                                     \
    T *CC_CAT(P, back)(V * self) {                        \
        assert(self != NULL && self->container.size > 0); \
        return CC_CAT(DP, back)(&self->container);        \
    }                                                     \
    const T *CC_CAT(P, back_const)(const V *self) {       \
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

#define CC_QUEUE_DECL(T)  \
    CC_QUEUE_DETAIL_DECL( \
        T, CCQueue_##T, cc_queue_##T##_, CCDeque_##T)
#define CC_QUEUE_DECL_WITH_DEQUE(T) \
    CC_DEQUE_DECL(T)                \
    CC_QUEUE_DECL(T)

#define CC_QUEUE_IMPL(T)  \
    CC_QUEUE_DETAIL_IMPL( \
        T, CCQueue_##T, cc_queue_##T##_, cc_deque_##T##_)
#define CC_QUEUE_IMPL_WITH_DEQUE(T) \
    CC_DEQUE_IMPL(T)                \
    CC_QUEUE_IMPL(T)

#define cc_queue_ctor(T) CC_CAT(cc_queue_##T##_, ctor)()
#define cc_queue_dtor(T, ...) \
    CC_CAT(cc_queue_##T##_, dtor)(__VA_ARGS__)
#define cc_queue_move(T, ...) \
    CC_CAT(cc_queue_##T##_, move)(__VA_ARGS__)
#define cc_queue_copy(T, ...) \
    CC_CAT(cc_queue_##T##_, copy)(__VA_ARGS__)
#define cc_queue_reserve(T, ...) \
    CC_CAT(cc_queue_##T##_, reserve)(__VA_ARGS__)
#define cc_queue_size(T, ...) \
    CC_CAT(cc_queue_##T##_, size)(__VA_ARGS__)

#define cc_queue_push(T, ...) \
    CC_CAT(cc_queue_##T##_, push)(__VA_ARGS__)
#define cc_queue_pop(T, ...) \
    CC_CAT(cc_queue_##T##_, pop)(__VA_ARGS__)
#define cc_queue_front(T, ...) \
    CC_CAT(cc_queue_##T##_, front)(__VA_ARGS__)
#define cc_queue_front_const(T, ...) \
    CC_CAT(cc_queue_##T##_, front_const)(__VA_ARGS__)
#define cc_queue_back(T, ...) \
    CC_CAT(cc_queue_##T##_, back)(__VA_ARGS__)
#define cc_queue_back_const(T, ...) \
    CC_CAT(cc_queue_##T##_, back_const)(__VA_ARGS__)
#define cc_queue_clear(T, ...) \
    CC_CAT(cc_queue_##T##_, clear)(__VA_ARGS__)
#define cc_queue_empty(T, ...) \
    CC_CAT(cc_queue_##T##_, empty)(__VA_ARGS__)

#endif /* CC_QUEUE_H */
