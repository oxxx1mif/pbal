add_library(pbal_math STATIC
    math/ntt_transform.c
)

target_include_directories(pbal_math PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/math)

