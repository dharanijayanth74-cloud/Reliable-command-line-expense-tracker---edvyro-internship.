cmake_minimum_required(VERSION 3.16)
project(expense_tracker LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(MSVC)
  add_compile_options(/W4 /permissive-)
else()
  add_compile_options(-Wall -Wextra -Wpedantic)
endif()

add_library(expense_core src/expense.cpp)
target_include_directories(expense_core PUBLIC src)

add_executable(expenses src/main.cpp)
target_link_libraries(expenses PRIVATE expense_core)

add_executable(selfcheck tests/selfcheck.cpp)
target_link_libraries(selfcheck PRIVATE expense_core)

enable_testing()
add_test(NAME selfcheck COMMAND selfcheck)
