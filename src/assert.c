#include "cc/assert.h"
#include <stdio.h>
#include <stdlib.h>

CC_NORETURN void cc_impl_assert(
    const char *expression,
    const char *file,
    int line,
    const char *function) {
    fprintf(
        stderr, "cc_assert failed: %s\n  at %s:%d (%s)\n",
        expression, file, line, function);
    fflush(stderr);
    exit(EXIT_FAILURE);
}