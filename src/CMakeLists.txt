project(src)

add_library(src STATIC
    List.c
    utils.c
    solution_algorithms.c
)

target_include_directories(src PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})