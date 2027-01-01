#ifndef CC_FORWARD_LIST_H
#define CC_FORWARD_LIST_H

#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdlib.h>
#include <string.h>
#include "cc/cat.h"
#include "cc/compiler.h"
#include "cc/exception.h"

/* All forward list objects passed to these functions must
 * be valid; otherwise, behavior is undefined. */

#define CC_FORWARD_LIST_DETAIL_DECL(T, V, P, N)         \
    typedef struct N {                                  \
        struct N *next;                                 \
        T value;                                        \
    } N;                                                \
    typedef struct V {                                  \
        N head;                                         \
    } V;                                                \
                                                        \
    V CC_CAT(P, ctor)(void);                            \
    void CC_CAT(P, dtor)(V * self);                     \
    V CC_CAT(P, move)(V * self);                        \
    CCException CC_CAT(P, copy)(const V *self, V *out); \
                                                        \
    void CC_CAT(P, clear)(V * self);                    \
    bool CC_CAT(P, empty)(const V *self);               \
    T *CC_CAT(P, front)(V * self);                      \
    const T *CC_CAT(P, front_const)(const V *self);     \
                                                        \
    CCException CC_CAT(P, push_front)(                  \
        V * self, const T *value);                      \
    void CC_CAT(P, pop_front)(V * self);                \
    CCException CC_CAT(P, insert_after)(                \
        N * *pos, const T *value);                      \
    void CC_CAT(P, erase_after)(N * *pos);

#define CC_FORWARD_LIST_DETAIL_IMPL(T, V, P, N)            \
    CC_INLINE void CC_CAT(P, destroy_nodes)(N * node) {    \
        while (node != NULL) {                             \
            N *next = node->next;                          \
            free(node);                                    \
            node = next;                                   \
        }                                                  \
    }                                                      \
    V CC_CAT(P, ctor)(void) {                              \
        return (V){0};                                     \
    }                                                      \
    void CC_CAT(P, dtor)(V * self) {                       \
        assert(self != NULL);                              \
        CC_CAT(P, destroy_nodes)(self->head.next);         \
        *self = (V){0};                                    \
    }                                                      \
    V CC_CAT(P, move)(V * self) {                          \
        assert(self != NULL);                              \
        V res = *self;                                     \
        *self = (V){0};                                    \
        return res;                                        \
    }                                                      \
    CCException CC_CAT(P, copy)(const V *self, V *out) {   \
        assert(self != NULL && out != NULL);               \
        if (self == out) return CC_OK;                     \
        N *src = self->head.next;                          \
        N **dst = &out->head.next;                         \
        while (src != NULL && *dst != NULL) {              \
            src = src->next;                               \
            dst = &(*dst)->next;                           \
        }                                                  \
        N **ext = dst;                                     \
        if (*ext != NULL) {                                \
            CC_CAT(P, destroy_nodes)(*ext);                \
            *ext = NULL;                                   \
        } else {                                           \
            while (src != NULL) {                          \
                N *node = calloc(1, sizeof(N));            \
                if (node == NULL) {                        \
                    CC_CAT(P, destroy_nodes)(*ext);        \
                    *ext = NULL;                           \
                    return CC_BAD_ALLOC;                   \
                }                                          \
                node->value = src->value;                  \
                *dst = node;                               \
                dst = &node->next;                         \
                src = src->next;                           \
            }                                              \
        }                                                  \
        src = self->head.next;                             \
        dst = &out->head.next;                             \
        while (*dst != *ext) {                             \
            (*dst)->value = src->value;                    \
            src = src->next;                               \
            dst = &(*dst)->next;                           \
        }                                                  \
        return CC_OK;                                      \
    }                                                      \
                                                           \
    void CC_CAT(P, clear)(V * self) {                      \
        assert(self != NULL);                              \
        CC_CAT(P, destroy_nodes)(self->head.next);         \
        self->head.next = NULL;                            \
    }                                                      \
    bool CC_CAT(P, empty)(const V *self) {                 \
        assert(self != NULL);                              \
        return self->head.next == NULL;                    \
    }                                                      \
    T *CC_CAT(P, front)(V * self) {                        \
        assert(self != NULL && self->head.next != NULL);   \
        return &self->head.next->value;                    \
    }                                                      \
    const T *CC_CAT(P, front_const)(const V *self) {       \
        assert(self != NULL && self->head.next != NULL);   \
        return &self->head.next->value;                    \
    }                                                      \
                                                           \
    CCException CC_CAT(P, push_front)(                     \
        V * self, const T *value) {                        \
        assert(self != NULL && value != NULL);             \
        N *tmp = malloc(sizeof(N));                        \
        if (tmp == NULL) return CC_BAD_ALLOC;              \
        memcpy(&tmp->value, value, sizeof(T));             \
        tmp->next = self->head.next;                       \
        self->head.next = tmp;                             \
        return CC_OK;                                      \
    }                                                      \
    void CC_CAT(P, pop_front)(V * self) {                  \
        assert(self != NULL && self->head.next != NULL);   \
        N *tmp = self->head.next;                          \
        self->head.next = tmp->next;                       \
        free(tmp);                                         \
    }                                                      \
    CCException CC_CAT(P, insert_after)(                   \
        N * *pos, const T *value) {                        \
        assert(                                            \
            pos != NULL && *pos != NULL && value != NULL); \
        N *tmp = malloc(sizeof(N));                        \
        if (tmp == NULL) return CC_BAD_ALLOC;              \
        memcpy(&tmp->value, value, sizeof(T));             \
        tmp->next = (*pos)->next;                          \
        *pos = (*pos)->next = tmp;                         \
        return CC_OK;                                      \
    }                                                      \
    void CC_CAT(P, erase_after)(N * *pos) {                \
        assert(                                            \
            pos != NULL && *pos != NULL &&                 \
            (*pos)->next != NULL);                         \
        N *tmp = (*pos)->next;                             \
        *pos = (*pos)->next = tmp->next;                   \
        free(tmp);                                         \
    }

#define CC_FORWARD_LIST_DECL(T)                       \
    CC_FORWARD_LIST_DETAIL_DECL(                      \
        T, CCForwardList_##T, cc_forward_list_##T##_, \
        CCForwardListNode_##T)

#define CC_FORWARD_LIST_IMPL(T)                       \
    CC_FORWARD_LIST_DETAIL_IMPL(                      \
        T, CCForwardList_##T, cc_forward_list_##T##_, \
        CCForwardListNode_##T)

#define cc_forward_list_ctor(T) \
    CC_CAT(cc_forward_list_##T##_, ctor)()
#define cc_forward_list_dtor(T, ...) \
    CC_CAT(cc_forward_list_##T##_, dtor)(__VA_ARGS__)
#define cc_forward_list_move(T, ...) \
    CC_CAT(cc_forward_list_##T##_, move)(__VA_ARGS__)
#define cc_forward_list_copy(T, ...) \
    CC_CAT(cc_forward_list_##T##_, copy)(__VA_ARGS__)

#define cc_forward_list_clear(T, ...) \
    CC_CAT(cc_forward_list_##T##_, clear)(__VA_ARGS__)
#define cc_forward_list_empty(T, ...) \
    CC_CAT(cc_forward_list_##T##_, empty)(__VA_ARGS__)
#define cc_forward_list_front(T, ...) \
    CC_CAT(cc_forward_list_##T##_, front)(__VA_ARGS__)
#define cc_forward_list_front_const(T, ...) \
    CC_CAT(cc_forward_list_##T##_, front_const)(__VA_ARGS__)

#define cc_forward_list_push_front(T, ...) \
    CC_CAT(cc_forward_list_##T##_, push_front)(__VA_ARGS__)
#define cc_forward_list_pop_front(T, ...) \
    CC_CAT(cc_forward_list_##T##_, pop_front)(__VA_ARGS__)
#define cc_forward_list_insert_after(T, ...) \
    CC_CAT(                                  \
        cc_forward_list_##T##_, insert_after)(__VA_ARGS__)
#define cc_forward_list_erase_after(T, ...) \
    CC_CAT(cc_forward_list_##T##_, erase_after)(__VA_ARGS__)

#endif /* CC_FORWARD_LIST_H */
