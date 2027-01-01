#include "test_forward_list_types.h"

#include <stdio.h>

#define CHECK(condition)                               \
    do {                                               \
        if (!(condition)) {                            \
            fprintf(                                   \
                stderr, "check failed at %s:%d: %s\n", \
                __FILE__, __LINE__, #condition);       \
            return 1;                                  \
        }                                              \
    } while (0)

static bool int_list_matches(
    const CCForwardList_int *list,
    const int *expected,
    size_t count) {
    const CCForwardListNode_int *node = list->head.next;
    for (size_t i = 0; i < count; ++i) {
        if (node == NULL || node->value != expected[i])
            return false;
        node = node->next;
    }
    return node == NULL;
}

static int test_push_pop_clear(void) {
    CCForwardList_int list = cc_forward_list_ctor(int);
    CHECK(cc_forward_list_empty(int, &list));
    CHECK(list.head.next == NULL);

    const int one = 1;
    const int two = 2;
    const int three = 3;
    CHECK(
        cc_forward_list_push_front(int, &list, &one) ==
        CC_OK);
    CHECK(
        cc_forward_list_push_front(int, &list, &two) ==
        CC_OK);
    CHECK(
        cc_forward_list_push_front(int, &list, &three) ==
        CC_OK);

    const int pushed[] = {3, 2, 1};
    CHECK(int_list_matches(&list, pushed, 3));
    CHECK(*cc_forward_list_front(int, &list) == three);
    CHECK(
        *cc_forward_list_front_const(int, &list) == three);

    cc_forward_list_pop_front(int, &list);
    const int popped[] = {2, 1};
    CHECK(int_list_matches(&list, popped, 2));

    cc_forward_list_clear(int, &list);
    CHECK(cc_forward_list_empty(int, &list));
    const int replacement = 42;
    CHECK(
        cc_forward_list_push_front(
            int, &list, &replacement) == CC_OK);
    CHECK(
        *cc_forward_list_front_const(int, &list) ==
        replacement);

    cc_forward_list_dtor(int, &list);
    CHECK(list.head.next == NULL);
    cc_forward_list_dtor(int, &list);
    return 0;
}

static int test_insert_and_erase_after(void) {
    CCForwardList_int list = cc_forward_list_ctor(int);
    CCForwardListNode_int *cursor = &list.head;

    for (int i = 0; i < 4; ++i) {
        CHECK(
            cc_forward_list_insert_after(
                int, &cursor, &i) == CC_OK);
    }
    const int initial[] = {0, 1, 2, 3};
    CHECK(int_list_matches(&list, initial, 4));

    const int front_value = 99;
    cursor = &list.head;
    CHECK(
        cc_forward_list_insert_after(
            int, &cursor, &front_value) == CC_OK);
    const int with_front[] = {99, 0, 1, 2, 3};
    CHECK(int_list_matches(&list, with_front, 5));

    cursor = &list.head;
    cc_forward_list_erase_after(int, &cursor);
    const int erased_front[] = {0, 1, 2, 3};
    CHECK(int_list_matches(&list, erased_front, 4));
    cc_forward_list_erase_after(int, &cursor);
    const int erased_second[] = {0, 2, 3};
    CHECK(int_list_matches(&list, erased_second, 3));

    cc_forward_list_dtor(int, &list);
    return 0;
}

static int test_copy_paths(void) {
    CCForwardList_int empty_a = cc_forward_list_ctor(int);
    CCForwardList_int empty_b = cc_forward_list_ctor(int);
    CHECK(
        cc_forward_list_copy(int, &empty_a, &empty_b) ==
        CC_OK);
    CHECK(cc_forward_list_empty(int, &empty_b));
    CHECK(
        cc_forward_list_copy(int, &empty_a, &empty_a) ==
        CC_OK);

    CCForwardList_int source = cc_forward_list_ctor(int);
    for (int value = 4; value >= 1; --value) {
        CHECK(
            cc_forward_list_push_front(
                int, &source, &value) == CC_OK);
    }
    const int source_values[] = {1, 2, 3, 4};
    CHECK(int_list_matches(&source, source_values, 4));

    CCForwardList_int empty_target =
        cc_forward_list_ctor(int);
    CHECK(
        cc_forward_list_copy(int, &source, &empty_target) ==
        CC_OK);
    CHECK(empty_target.head.next != NULL);
    CHECK(
        int_list_matches(&empty_target, source_values, 4));

    CCForwardListNode_int *reused_head =
        empty_target.head.next;
    CHECK(
        cc_forward_list_copy(int, &source, &empty_target) ==
        CC_OK);
    CHECK(empty_target.head.next == reused_head);
    CHECK(
        int_list_matches(&empty_target, source_values, 4));
    CHECK(
        cc_forward_list_copy(int, &source, &source) ==
        CC_OK);
    CHECK(int_list_matches(&source, source_values, 4));

    CCForwardList_int longer = cc_forward_list_ctor(int);
    for (int value = 5; value <= 9; ++value) {
        CHECK(
            cc_forward_list_push_front(
                int, &longer, &value) == CC_OK);
    }
    CHECK(
        cc_forward_list_copy(int, &source, &longer) ==
        CC_OK);
    CHECK(int_list_matches(&longer, source_values, 4));

    CCForwardList_int shorter = cc_forward_list_ctor(int);
    const int nine = 9;
    const int eight = 8;
    CHECK(
        cc_forward_list_push_front(int, &shorter, &eight) ==
        CC_OK);
    CHECK(
        cc_forward_list_push_front(int, &shorter, &nine) ==
        CC_OK);
    CCForwardListNode_int *shorter_head = shorter.head.next;
    CHECK(
        cc_forward_list_copy(int, &source, &shorter) ==
        CC_OK);
    CHECK(shorter.head.next == shorter_head);
    CHECK(int_list_matches(&shorter, source_values, 4));

    CHECK(
        cc_forward_list_copy(int, &empty_a, &shorter) ==
        CC_OK);
    CHECK(cc_forward_list_empty(int, &shorter));
    CHECK(shorter.head.next == NULL);

    cc_forward_list_dtor(int, &empty_a);
    cc_forward_list_dtor(int, &empty_b);
    cc_forward_list_dtor(int, &source);
    cc_forward_list_dtor(int, &empty_target);
    cc_forward_list_dtor(int, &longer);
    cc_forward_list_dtor(int, &shorter);
    return 0;
}

static int test_record_and_move(void) {
    CCForwardList_record list =
        cc_forward_list_ctor(record);
    const record first = {1, 2};
    const record second = {3, 4};
    CHECK(
        cc_forward_list_push_front(
            record, &list, &second) == CC_OK);
    CHECK(
        cc_forward_list_push_front(record, &list, &first) ==
        CC_OK);
    CHECK(
        cc_forward_list_front_const(record, &list)->x == 1);
    CHECK(
        cc_forward_list_front_const(record, &list)->y == 2);

    CCForwardList_record copy =
        cc_forward_list_ctor(record);
    CHECK(
        cc_forward_list_copy(record, &list, &copy) ==
        CC_OK);
    CCForwardListNode_record *node = copy.head.next;
    CHECK(
        node != NULL && node->value.x == 1 &&
        node->value.y == 2);
    CHECK(
        node->next != NULL && node->next->value.x == 3 &&
        node->next->value.y == 4);
    CHECK(node->next->next == NULL);

    CCForwardList_record moved =
        cc_forward_list_move(record, &copy);
    CHECK(cc_forward_list_empty(record, &copy));
    CHECK(
        moved.head.next != NULL &&
        cc_forward_list_front_const(record, &moved)->x ==
            1);

    cc_forward_list_dtor(record, &copy);
    cc_forward_list_dtor(record, &moved);
    cc_forward_list_dtor(record, &list);
    return 0;
}

int main(void) {
    if (test_push_pop_clear() != 0) return 1;
    if (test_insert_and_erase_after() != 0) return 1;
    if (test_copy_paths() != 0) return 1;
    if (test_record_and_move() != 0) return 1;
    return 0;
}
