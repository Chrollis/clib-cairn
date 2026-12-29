cmake_minimum_required(VERSION 3.21)

project(clib_cairn VERSION 0.1.0 LANGUAGES C)

include(GNUInstallDirs)

set(CMAKE_C_STANDARD 17)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

function(clib_cairn_enable_warnings target)
    if(MSVC)
        target_compile_options(${target} PRIVATE /W4 /utf-8)
    elseif(CMAKE_C_COMPILER_ID MATCHES "GNU|Clang")
        target_compile_options(${target} PRIVATE -Wall -Wextra -Wpedantic)
    endif()
endfunction()

set(CLIB_CAIRN_SOURCES
    src/assert.c
    src/bitset.c
)

add_library(clib_cairn STATIC ${CLIB_CAIRN_SOURCES})
add_library(clib_cairn::clib_cairn ALIAS clib_cairn)

target_include_directories(clib_cairn
    PUBLIC
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
        $<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}>
)

set_target_properties(clib_cairn PROPERTIES
    POSITION_INDEPENDENT_CODE ON
)

clib_cairn_enable_warnings(clib_cairn)

install(TARGETS clib_cairn
    ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR}
)

install(DIRECTORY include/
    DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}
    FILES_MATCHING PATTERN "*.h"
)

include(CTest)
if(BUILD_TESTING)
    add_subdirectory(test)
endif()
