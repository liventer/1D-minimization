cmake_minimum_required(VERSION 3.20)
project(one_dimensional_minimization VERSION 1.0 LANGUAGES CXX)
include(CTest)
option(PARF_SANITIZE "Enable address and undefined behaviour sanitizers" OFF)
add_library(opt OBJECT
    Armijo_line_search/armijo.cpp
    non_monotone_line_search/non_monotone.cpp
    Wolfe_and_Powell_line_search/wolfe.cpp
    golden_section_and_Fibonacci_search/interval.cpp
    framework/src/core.cpp
    framework/src/catalogue.cpp
    framework/src/experiment.cpp
)
target_include_directories(opt PUBLIC framework/include)
target_compile_features(opt PUBLIC cxx_std_20)
set_target_properties(opt PROPERTIES CXX_EXTENSIONS OFF)
if(MSVC)
    target_compile_options(opt PUBLIC /W4 /permissive- /fp:strict /utf-8)
else()
    target_compile_options(opt PUBLIC -Wall -Wextra -Wpedantic -ffp-contract=off)
    if(PARF_SANITIZE)
        target_compile_options(opt PUBLIC -fsanitize=address,undefined -fno-omit-frame-pointer)
        target_link_options(opt PUBLIC -fsanitize=address,undefined)
    endif()
endif()
add_executable(study framework/src/main.cpp)
target_link_libraries(study PRIVATE opt)
if(BUILD_TESTING)
    add_executable(unit framework/tests/unit.cpp)
    target_link_libraries(unit PRIVATE opt)
    add_test(NAME numerical_invariants COMMAND unit)
    add_test(NAME smoke COMMAND study --out smoke --eps 1e-4 --starts 0.21)
    add_test(NAME invalid_epsilon COMMAND study --out invalid --eps 0)
    set_tests_properties(invalid_epsilon PROPERTIES WILL_FAIL TRUE)
    add_test(NAME invalid_start COMMAND study --out invalid --starts 1.5)
    set_tests_properties(invalid_start PROPERTIES WILL_FAIL TRUE)
    add_test(NAME duplicate_eps COMMAND study --out invalid --eps 1e-5,0.00001)
    add_test(NAME duplicate_start COMMAND study --out invalid --starts 0.19,0.19)
    add_test(NAME overflow_budget COMMAND study --out invalid --budget 18446744073709551615)
    set_tests_properties(duplicate_eps duplicate_start overflow_budget PROPERTIES WILL_FAIL TRUE)
    find_package(Python3 3.10 QUIET COMPONENTS Interpreter)
    if(Python3_Interpreter_FOUND)
        add_test(NAME analysis_single COMMAND Python3::Interpreter
            "${CMAKE_CURRENT_SOURCE_DIR}/framework/tests/analysis.py" "${CMAKE_CURRENT_BINARY_DIR}/smoke")
        set_tests_properties(smoke PROPERTIES FIXTURES_SETUP sample)
        set_tests_properties(analysis_single PROPERTIES FIXTURES_REQUIRED sample)
    endif()
endif()
