cmake_minimum_required(VERSION 3.30)

if(CMAKE_VERSION VERSION_GREATER_EQUAL "4.4.0")
  set(_import_std_uuid "f35a9ac6-8463-4d38-8eec-5d6008153e7d")
elseif(CMAKE_VERSION VERSION_GREATER_EQUAL "4.3.0")
  set(_import_std_uuid "451f2fe2-a8a2-47c3-bc32-94786d8fc91b")
else()
  set(_import_std_uuid "d0edc3af-4c50-42ea-a356-e2862fe7a444")
endif()

set(CMAKE_EXPERIMENTAL_CXX_IMPORT_STD "${_import_std_uuid}" CACHE STRING "" FORCE)


set(CMAKE_CXX_STANDARD 26)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

project(pbal LANGUAGES CXX VERSION 2026.29.11)

set(CMAKE_CXX_SCAN_FOR_MODULES ON)
set(CMAKE_CXX_MODULE_STD ON)

if(NOT CMAKE_CXX_COMPILER_ID MATCHES "Clang")
    message(FATAL_ERROR "Use Clang, no: ${CMAKE_CXX_COMPILER_ID}")
endif()

if(CMAKE_CXX_COMPILER_VERSION VERSION_LESS "18.0")
    set(PRE_CXX26_COMPAT_FLAG "-Wno-pre-c++2b-compat")
else()
    set(PRE_CXX26_COMPAT_FLAG "-Wno-pre-c++26-compat")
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
    ${PRE_CXX26_COMPAT_FLAG}
    -Wno-c++98-compat
    -Wno-c++98-compat-pedantic
    -Wno-c++20-compat
    -Wno-gnu-folding-constant
    -fcolor-diagnostics
    -Wno-padded
    -Wno-unsafe-buffer-usage
    -Wno-covered-switch-default
    -Wno-used-but-marked-unused
    -Wno-disabled-macro-expansion
    -Wno-documentation-unknown-command
    -Wno-poison-system-directories
    -Wno-reserved-identifier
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

#option(PBAL_BUILD_TESTS "Tests" ON)
#if(PBAL_BUILD_TESTS)
#    enable_testing()
#    add_subdirectory(math/tests)
#endif()

