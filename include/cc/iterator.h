#ifndef CC_ITERATOR_H
#define CC_ITERATOR_H

#include <assert.h>
#include <stddef.h>

#define cc_for_each(                                      \
    container, size, elem_getter, body, ...)              \
    do {                                                  \
        for (size_t cc_for_each_i = 0;                    \
             cc_for_each_i < (size); ++cc_for_each_i) {   \
            body(                                         \
                elem_getter(&(container), cc_for_each_i), \
                cc_for_each_i, ##__VA_ARGS__);            \
        }                                                 \
    } while (0)

#endif /* CC_ITERATOR_H */