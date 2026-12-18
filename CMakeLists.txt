cmake_minimum_required(VERSION 3.20)
project(OrderMatch LANGUAGES CXX)

set(CMAKE_CXX_EXTENSIONS OFF)
if(MSVC)
    add_compile_options(/W4 /permissive-)
else()
    add_compile_options(-Wall -Wextra -Wpedantic)
endif()

add_library(ordermatch src/engine.cpp src/command.cpp)
target_include_directories(ordermatch PUBLIC include)
target_compile_features(ordermatch PUBLIC cxx_std_20)

add_executable(ordermatch_cli apps/ordermatch_cli.cpp)
target_link_libraries(ordermatch_cli PRIVATE ordermatch)

include(CTest)
if(BUILD_TESTING)
    add_executable(ordermatch_tests tests/core.cpp)
    target_link_libraries(ordermatch_tests PRIVATE ordermatch)
    add_test(NAME core COMMAND ordermatch_tests)
    add_test(NAME demo COMMAND ${CMAKE_COMMAND}
        "-DCLI=$<TARGET_FILE:ordermatch_cli>"
        "-DINPUT=${CMAKE_CURRENT_SOURCE_DIR}/examples/orders.txt"
        "-DEXPECTED=${CMAKE_CURRENT_SOURCE_DIR}/tests/demo.out"
        -P "${CMAKE_CURRENT_SOURCE_DIR}/tests/demo.cmake")
endif()
