project(src)

add_library(src STATIC
    List.c
)

target_include_directories(src PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})