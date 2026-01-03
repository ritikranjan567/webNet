cmake_minimum_required(VERSION 3.6)

project(webNet VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)

# Ensure the compiler actually supports it (fails early if not)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Disable compiler-specific extensions (keeps your code portable)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(webNet
    ${CMAKE_CURRENT_SOURCE_DIR}/src/Winsock.cpp)

if (WIN32)
    target_link_libraries(webNet wsock32 ws2_32)
endif()

target_compile_options(webNet PRIVATE -Wall -Werror -Wextra)

target_include_directories(webNet PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)

add_executable(example example/main.cpp)

target_link_libraries(example PRIVATE webNet)

target_compile_options(example PRIVATE -Wall -Werror -Wextra)