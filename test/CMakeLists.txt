function(clib_cairn_add_test name)
    add_executable(${name} ${ARGN})
    target_link_libraries(${name} PRIVATE clib_cairn)
    clib_cairn_enable_warnings(${name})
    add_test(NAME ${name} COMMAND ${name})
endfunction()

clib_cairn_add_test(test_smoke
    smoke.c
)

clib_cairn_add_test(test_vector
    test_vector.c
    test_vector_impl.c
)

clib_cairn_add_test(test_bitset
    test_bitset.c
)

clib_cairn_add_test(test_deque
    test_deque.c
    test_deque_impl.c
)

clib_cairn_add_test(test_stack
    test_stack.c
    test_stack_queue_impl.c
)

clib_cairn_add_test(test_queue
    test_queue.c
    test_stack_queue_impl.c
)

clib_cairn_add_test(test_heap
    test_heap.c
    test_heap_impl.c
)

clib_cairn_add_test(test_forward_list
    test_forward_list.c
    test_forward_list_impl.c
)
