cmake_minimum_required(VERSION 3.20)
project(SuperOdysseyPCRecomp VERSION 0.4.0 LANGUAGES CXX)

option(ODYSSEY_BUILD_TESTS "Build unit tests" ON)
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(odyssey_core
    src/core/binary_image.cpp
    src/recompiler/aarch64_decoder.cpp
    src/recompiler/analyzer.cpp
    src/recompiler/control_flow_graph.cpp
    src/ir/lowering.cpp
    src/ir/interpreter.cpp
)
target_include_directories(odyssey_core PUBLIC include)
target_compile_features(odyssey_core PUBLIC cxx_std_20)

if(MSVC)
    target_compile_options(odyssey_core PRIVATE /W4 /permissive-)
else()
    target_compile_options(odyssey_core PRIVATE -Wall -Wextra -Wpedantic)
endif()

add_executable(odyssey-recomp src/main.cpp)
target_link_libraries(odyssey-recomp PRIVATE odyssey_core)

if(ODYSSEY_BUILD_TESTS)
    enable_testing()
    add_executable(odyssey-tests tests/test_main.cpp)
    target_link_libraries(odyssey-tests PRIVATE odyssey_core)
    add_test(NAME odyssey-tests COMMAND odyssey-tests)
endif()
