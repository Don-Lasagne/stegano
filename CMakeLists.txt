cmake_minimum_required(VERSION 4.4)
project(stegano C)

set(CMAKE_C_STANDARD 11)

add_library(stb INTERFACE)

target_include_directories(stb
        INTERFACE
        ${CMAKE_CURRENT_SOURCE_DIR}/lib/stb
)

add_compile_options(-Wall -Wextra -Wpedantic)

add_executable(stegano src/main.c
        src/cli.c
        src/decode.c
        src/encode.c
        src/stb_impl.c)

target_link_libraries(${PROJECT_NAME}
        PRIVATE stb
        m
)