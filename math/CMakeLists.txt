add_library(pbal_math STATIC)

target_sources(pbal_math
    PUBLIC
        FILE_SET CXX_MODULES FILES
            math/ntt_transform.cppm
            math/mod_arith.cppm
)

