add_library(shared STATIC
    src/dummy.cpp
)

target_include_directories(shared
    PUBLIC
        include
)
