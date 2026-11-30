add_executable(tests_mod_arith
    tests_mod_arith.c
)

target_link_libraries(tests_mod_arith PRIVATE pbal_math)

target_include_directories(tests_mod_arith PRIVATE ${CMAKE_SOURCE_DIR})

add_test(NAME mod_arith COMMAND tests_mod_arith)

