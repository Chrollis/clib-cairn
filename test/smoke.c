#include <cc/deque.h>
#include <cc/iterator.h>
#include <stdio.h>

void print_int(int *val, size_t index, size_t no) {
    (void)no;
    (void)index;
    printf("%d, ", *val);
}

CC_DEQUE_DECL(int)

int main(void) {
    CCDeque_int deque = cc_deque_int_ctor();
    for (int i = 0; i < 10; ++i) {
        cc_deque_int_push_back(&deque, &i);
    }
    for (int i = 0; i < 10; ++i) {
        cc_deque_int_push_front(&deque, &i);
    }
    cc_for_each(
        deque, deque.size, cc_deque_int_get, print_int, 0);
    for (int i = 0; i < 10; ++i) {
        cc_deque_int_pop_back(&deque);
    }
    cc_for_each(
        deque, deque.size, cc_deque_int_get, print_int, 0);
    for (int i = 0; i < 10; ++i) {
        cc_deque_int_pop_front(&deque);
    }
    cc_for_each(
        deque, deque.size, cc_deque_int_get, print_int, 0);
    return 0;
}

CC_DEQUE_IMPL(int)