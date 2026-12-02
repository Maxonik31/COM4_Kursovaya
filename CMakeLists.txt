cmake_minimum_required(VERSION 3.24)
project(com4_image_transfer LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# exe и dll собираются в одну папку, чтобы Windows нашла библиотеку
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR})

# в MinGW без этого не объявляется inet_ntop
add_compile_definitions(_WIN32_WINNT=0x0601)

include(FetchContent)
FetchContent_Declare(
    sockpp
    URL https://github.com/fpagliughi/sockpp/archive/refs/tags/v1.0.0.zip
)
FetchContent_MakeAvailable(sockpp)

add_executable(server code/server.cpp)
add_executable(client code/client.cpp)

target_link_libraries(server PRIVATE sockpp)
target_link_libraries(client PRIVATE sockpp)
