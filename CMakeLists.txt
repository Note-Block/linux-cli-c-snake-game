cmake_minimum_required(VERSION 3.10)

project(SnakeGame C)

set(CMAKE_C_STANDARD 99)

find_package(Curses REQUIRED)

aux_source_directory(src PROJECT_SOURCES)

add_executable(snake_Linux ${PROJECT_SOURCES}) 

target_link_libraries(snake_Linux PRIVATE ${CURSES_LIBRARIES})

target_include_directories(snake_Linux PRIVATE ${CURSES_INCLUDE_DIRS})