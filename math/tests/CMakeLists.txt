add_executable(tests_mod_arith
    tests_mod_arith.cpp
)

target_link_libraries(tests_mod_arith PRIVATE pbal_math)

add_test(NAME mod_arith COMMAND tests_mod_arith)

