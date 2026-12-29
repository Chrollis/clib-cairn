#ifndef CC_ASSERT_H
#define CC_ASSERT_H

#include "compiler.h"

CC_NORETURN void cc_impl_assert(
    const char *expression,
    const char *file,
    int line,
    const char *function);

#define cc_assert(condition)                               \
    do {                                                   \
        if (!(condition)) {                                \
            cc_impl_assert(                                \
                #condition, __FILE__, __LINE__, __func__); \
        }                                                  \
    } while (0)

#endif /* CC_ASSERT_H */