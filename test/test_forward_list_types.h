#ifndef TEST_FORWARD_LIST_TYPES_H
#define TEST_FORWARD_LIST_TYPES_H

#include <cc/forward_list.h>

typedef struct record {
    int x;
    int y;
} record;

CC_FORWARD_LIST_DECL(int)
CC_FORWARD_LIST_DECL(record)

#endif /* TEST_FORWARD_LIST_TYPES_H */
