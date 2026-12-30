#ifndef TEST_DEQUE_TYPES_H
#define TEST_DEQUE_TYPES_H

#include <cc/deque.h>

typedef struct record {
    int x;
    int y;
} record;

CC_DEQUE_DECL(int)
CC_DEQUE_DECL(record)

#endif /* TEST_DEQUE_TYPES_H */
