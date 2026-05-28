project(src)

add_library(src STATIC
    List.c
    utils.c
    solution_algorithms.c
    ui.c
)

target_include_directories(src PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})

target_link_libraries(src PUBLIC raylib)