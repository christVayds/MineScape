# cmake -S . -B build -DCMAKE_BUILD_TYPE=Debug
# cmake --build build

cmake_minimum_required(VERSION 3.10)

project(minescape LANGUAGES C)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)

find_package(raylib REQUIRED)

# include directories
include_directories(
  ${PROJECT_SOURCE_DIR}/include
)

set(SOURCES
  src/main.c 
  src/game.c 
  src/entity.c
  src/scene.c 
  src/block.c 
  src/minemath.c 
  src/inventory.c 
  src/load.c 
  src/worldGenerator.c
)

# Add executable using main.c and the generated lexer.c
add_executable(minescape  ${SOURCES})

target_compile_options(minescape 
    PRIVATE
        -Wall
        -Wextra
        -Wpedantic
        -fsanitize=address
        -fno-omit-frame-pointer
)

target_link_options(minescape 
    PRIVATE
        -fsanitize=address
        -lm
)

target_link_libraries(minescape
  PRIVATE raylib
)
