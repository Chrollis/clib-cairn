#include <cc/heap.h>
#include <stdio.h>

CC_HEAP_DECL_WITH_VECTOR(int)

bool comp_int(const int *a, const int *b) {
    return *a > *b;
}

int main(void) {
    int arr[] = {9, 4, 2, 3, 1, 0, 5, 7, 6, 8};
    CCHeap_int pq = cc_heap_int_ctor(comp_int);
    for (int i = 0; i < 10; ++i) {
        cc_heap_int_push(&pq, arr + i);
    }
    int o;
    for (int i = 0; i < 10; ++i) {
        o = *cc_heap_int_top(&pq);
        cc_heap_int_pop(&pq);
        printf("%d, ", o);
    }
    return 0;
}

CC_HEAP_IMPL_WITH_VECTOR(int)