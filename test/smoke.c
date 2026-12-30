#include <cc/iterator.h>
#include <cc/queue.h>
#include <cc/stack.h>
#include <stdio.h>

CC_STACK_DECL_WITH_DEQUE(int)
CC_QUEUE_DECL(int)

int main(void) {
    CCStack_int st = cc_stack_int_ctor();
    for (int i = 0; i < 5; ++i) {
        cc_stack_int_push(&st, &i);
    }
    for (int i = 0; i < 5; ++i) {
        printf("%d, ", *cc_stack_int_top_const(&st));
        cc_stack_int_pop(&st);
    }
    printf("\n");
    CCQueue_int q = cc_queue_int_ctor();
    for (int i = 0; i < 5; ++i) {
        cc_queue_int_push(&q, &i);
    }
    for (int i = 0; i < 5; ++i) {
        printf("%d, ", *cc_queue_int_front_const(&q));
        cc_queue_int_pop(&q);
    }
    printf("\n");

    return 0;
}

CC_STACK_IMPL_WITH_DEQUE(int)
CC_QUEUE_IMPL(int)