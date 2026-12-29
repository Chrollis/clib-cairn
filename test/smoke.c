#include <cc/assert.h>
#include <cc/exception.h>
#include <cc/vector.h>
#include <stdio.h>

CC_VECTOR_DECL(int)

int main(void) {
    cc_assert(1);
    CCVector_int a = cc_vector_int_ctor();
    int v = 0;
    cc_vector_push_back(int, &a, &v);
    v++;
    cc_vector_push_back(int, &a, &v);
    printf(
        "%d, %d, %zu, %zu", *cc_vector_int_front(&a),
        *cc_vector_int_back(&a), a.size, a.capacity);
    return CC_OK;
}

CC_VECTOR_IMPL(int)
