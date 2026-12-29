#ifndef TEST_VECTOR_TYPES_H
#define TEST_VECTOR_TYPES_H

#include <cc/vector.h>

typedef struct item {
    int x;
    int y;
} item;

CC_VECTOR_DECL(int)
CC_VECTOR_DECL(item)

#endif /* TEST_VECTOR_TYPES_H */
