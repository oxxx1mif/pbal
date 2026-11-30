cmake_minimum_required(VERSION 3.25)
project(pbal LANGUAGES C VERSION 2026.29.11)

set(CMAKE_C_STANDARD 23)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)

if(NOT CMAKE_C_COMPILER_ID MATCHES "Clang")
    message(FATAL_ERROR "Use Clang, no: ${CMAKE_C_COMPILER_ID}")
endif()

if(CMAKE_C_COMPILER_VERSION VERSION_LESS "18.0")
    set(PRE_C23_COMPAT_FLAG "-Wno-pre-c2x-compat")
else()
    set(PRE_C23_COMPAT_FLAG "-Wno-pre-c23-compat")
endif()

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
execute_process(
    COMMAND ${CMAKE_COMMAND} -E create_symlink
            "${CMAKE_BINARY_DIR}/compile_commands.json"
            "${CMAKE_SOURCE_DIR}/compile_commands.json"
)

option(PBAL_WERROR "werror" ON)

add_compile_options(
    -Weverything
    ${PRE_C23_COMPAT_FLAG}
    -Wno-pre-c11-compat
    -Wno-c++98-compat
    -Wno-gnu-folding-constant
    -fcolor-diagnostics
    -Wno-padded
    -Wno-unsafe-buffer-usage
    -Wno-declaration-after-statement
    -Wno-covered-switch-default
    -Wno-used-but-marked-unused
    -Wno-disabled-macro-expansion
    -Wno-documentation-unknown-command
    -Wno-poison-system-directories
)

if(PBAL_WERROR)
    add_compile_options(-Werror)
endif()

if(CMAKE_INTERPROCEDURAL_OPTIMIZATION)
    include(CheckIPOSupported)
    check_ipo_supported(RESULT PBAL_IPO_OK OUTPUT PBAL_IPO_ERR)
    if(NOT PBAL_IPO_OK)
        message(FATAL_ERROR "LTO no: ${PBAL_IPO_ERR}")
    endif()
endif()

add_subdirectory(math)

option(PBAL_BUILD_TESTS "Tests" ON)
if(PBAL_BUILD_TESTS)
    enable_testing()
    add_subdirectory(math/tests)
endif()

