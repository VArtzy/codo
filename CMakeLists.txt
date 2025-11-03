cmake_minimum_required(VERSION 3.10)
project(todo_app C)

find_package(PkgConfig REQUIRED)
pkg_check_modules(GTK REQUIRED gtk+-3.0)

include_directories(${GTK_INCLUDE_DIRS})
link_directories(${GTK_LIBRARY_DIRS})
add_definitions(${GTK_CFLAGS_OTHER})

add_executable(todo_app main.c)

target_link_libraries(todo_app ${GTK_LIBRARIES})
