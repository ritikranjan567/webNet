cmake_minimum_required(VERSION 3.20)

project(webNet VERSION 1.0 LANGUAGES C CXX)

include(FetchContent)

set(CMAKE_CXX_STANDARD 20)

# Ensure the compiler actually supports it (fails early if not)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Disable compiler-specific extensions (keeps your code portable)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(webNet)

add_subdirectory(src/dispatch)
add_subdirectory(src/safeSocket)

FetchContent_Declare(llhttp
  URL "https://github.com/nodejs/llhttp/archive/refs/tags/release/v8.1.0.tar.gz")

set(BUILD_SHARED_LIBS OFF CACHE INTERNAL "")
set(BUILD_STATIC_LIBS ON CACHE INTERNAL "")

FetchContent_MakeAvailable(llhttp)


if (WIN32)
    target_link_libraries(webNet PRIVATE llhttp_static ws2_32)
else()
    target_link_libraries(webNet PRIVATE llhttp_static)
endif()

target_compile_options(webNet PRIVATE
    $<$<CXX_COMPILER_ID:MSVC>: /W4 /WX>
    $<$<NOT:$<CXX_COMPILER_ID:MSVC>>:-Wall -Wextra -Werror>
)

target_include_directories(webNet PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)

add_executable(example example/main.cpp "src/dispatch/RequestParser.cpp")

target_link_libraries(example PRIVATE webNet)

target_compile_options(example PRIVATE
    $<$<CXX_COMPILER_ID:MSVC>: /W4 /WX>
    $<$<NOT:$<CXX_COMPILER_ID:MSVC>>:-Wall -Wextra -Werror>
)