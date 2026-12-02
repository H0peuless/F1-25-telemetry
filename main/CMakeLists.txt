cmake_minimum_required(VERSION 3.10)

project(F1_25_Telemetry
    VERSION 0.1.0
    DESCRIPTION "Reception of F1 25 UDP telemetry"
    LANGUAGES CXX
)

# C++ standard
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Default build type
if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Release)
endif()

# Executable
add_executable(telemetry-reception
    telemetry-reception.cpp
)

# env.hpp and F1_25.hpp are in the same folder
target_include_directories(telemetry-reception PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}
)

# Warnings
if(MSVC)
    target_compile_options(telemetry-reception PRIVATE /W4)
else()
    target_compile_options(telemetry-reception PRIVATE -Wall -Wextra -Wpedantic)
endif()

# Winsock is required on Windows for UDP sockets
if(WIN32)
    target_link_libraries(telemetry-reception PRIVATE ws2_32)
endif()