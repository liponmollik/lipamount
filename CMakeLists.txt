cmake_minimum_required(VERSION 3.15)
project(lipamount LANGUAGES CXX)

# Set C++ standard
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# REMOVED: add_subdirectory(tests) 
# REMOVED: add_subdirectory(src)

# -----------------
# --- Library target ---
# -----------------
set(LIPAMOUNT_SOURCES
    src/amount.cpp
    src/currency.cpp
)

# Target 'lipamount' defined here
add_library(lipamount STATIC ${LIPAMOUNT_SOURCES}) 

# Expose the 'include' directory publicly
target_include_directories(lipamount PUBLIC
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
)

# -----------------
# --- Unit Tests ---
# -----------------
set(UNIT_TEST_SOURCES
    tests/integration/main.cpp 
    tests/unit/test_amount.cpp
    tests/unit/test_currency.cpp
)

# Target 'test_amount_unit' defined here
add_executable(test_amount_unit ${UNIT_TEST_SOURCES}) 

# 1. Link to your library
target_link_libraries(test_amount_unit PRIVATE lipamount)

# 2. Add the path for the external Catch2 header
target_include_directories(test_amount_unit PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/tests/include # location of catch.hpp
)

# Enable CTest for running tests
enable_testing()

# ----------------------------------------------------
# --- Compiler warnings ---
# ----------------------------------------------------
if(MSVC)
    target_compile_options(lipamount PRIVATE /W4 /WX)
    target_compile_options(test_amount_unit PRIVATE /W4 /WX)
else()
    target_compile_options(lipamount PRIVATE -Wall -Wextra -Wpedantic -Werror)
    target_compile_options(test_amount_unit PRIVATE -Wall -Wextra -Wpedantic -Werror)
endif()