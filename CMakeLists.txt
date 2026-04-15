cmake_minimum_required(VERSION 3.16)
project(calculator VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

find_package(Curses REQUIRED)

add_library(calculator_lib
    src/evaluator.cpp
)

target_include_directories(calculator_lib
    PUBLIC
        ${PROJECT_SOURCE_DIR}/include
)

add_executable(calculator
    src/main.cpp
)

target_link_libraries(calculator
    PRIVATE
        calculator_lib
)

add_executable(calculator_ui
    src/ui_main.cpp
)

target_include_directories(calculator_ui
    PRIVATE
        ${CURSES_INCLUDE_DIR}
)

target_link_libraries(calculator_ui
    PRIVATE
        calculator_lib
        ${CURSES_LIBRARIES}
)

enable_testing()

add_executable(calculator_tests
    tests/test_evaluator.cpp
)

target_link_libraries(calculator_tests
    PRIVATE
        calculator_lib
)

add_test(NAME calculator_tests COMMAND calculator_tests)
