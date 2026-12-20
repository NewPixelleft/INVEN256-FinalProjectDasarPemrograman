cmake_minimum_required(VERSION 3.20)

project(PROTOTYPE
    VERSION 0.01
    LANGUAGES C
)

set(CMAKE_C_STANDARD 23)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)

# Compiler warnings
add_compile_options(
    -Wall
    -Wextra
    -Wpedantic
)

# Executable
add_executable(${PROJECT_NAME}
    src/inven_io.c
    src/inven_data.c
    src/menu.c
    src/main.c
)

# Include directories
target_include_directories(${PROJECT_NAME} PRIVATE
    ${PROJECT_SOURCE_DIR}/include
)
