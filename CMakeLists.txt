cmake_minimum_required(VERSION 3.20)
project(practise_1 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(book book.cpp)
target_include_directories(book PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}")

add_executable(practice main.cpp)
target_link_libraries(practice PRIVATE book)

enable_testing()
add_executable(book_tests tests/test_book.cpp)
target_link_libraries(book_tests PRIVATE book)

foreach(target book practice book_tests)
    if(MSVC)
        target_compile_options(${target} PRIVATE /W4 /WX /utf-8)
        # std::localtime is standard C++; this single-threaded demo uses it intentionally.
        target_compile_definitions(${target} PRIVATE _CRT_SECURE_NO_WARNINGS)
    else()
        target_compile_options(${target} PRIVATE -Wall -Wextra -Wpedantic -Werror)
    endif()
endforeach()

add_test(NAME book_unit_tests COMMAND book_tests)
add_test(NAME practice_demo COMMAND practice)
