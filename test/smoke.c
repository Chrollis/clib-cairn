#include <cc/forward_list.h>
#include <stdio.h>

CC_FORWARD_LIST_DECL(int)

int main(void) {
    CCForwardList_int list = cc_forward_list_int_ctor();
    CCForwardListNode_int *cur = &list.head;
    for (int i = 0; i < 10; ++i) {
        cc_forward_list_int_insert_after(&cur, &i);
    }
    for (int i = 0; i < 5; ++i) {
        printf(
            "%d, ",
            *cc_forward_list_int_front_const(&list));
        cc_forward_list_int_pop_front(&list);
    }
    CCForwardList_int copy = cc_forward_list_int_ctor();
    cc_forward_list_int_copy(&list, &copy);
    for (int i = 0; i < 5; ++i) {
        printf(
            "%d, ",
            *cc_forward_list_int_front_const(&copy));
        cc_forward_list_int_pop_front(&copy);
    }
    return 0;
}

CC_FORWARD_LIST_IMPL(int)