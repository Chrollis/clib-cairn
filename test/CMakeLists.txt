set(CLIB_CAIRN_TEST_SOURCES
    smoke.c
)

add_executable(test_smoke ${CLIB_CAIRN_TEST_SOURCES})
target_link_libraries(test_smoke PRIVATE clib_cairn)
clib_cairn_enable_warnings(test_smoke)

add_test(NAME test_smoke COMMAND test_smoke)
