cmake_minimum_required(VERSION 3.20)

project(X C Fortran)

find_package(Curses REQUIRED)
add_executable(main main.c)
target_link_libraries(main PRIVATE ${CURSES_LIBRARIES})
target_compile_options(main PRIVATE ${CURSES_CFLAGS})
target_include_directories(main PRIVATE ${CURSES_INCLUDE_DIRS})
