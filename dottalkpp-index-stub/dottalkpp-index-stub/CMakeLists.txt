
cmake_minimum_required(VERSION 3.20)
project(dottalkpp_index_stub LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(index_stub STATIC
    src/index/index_catalog.cpp
    src/index/index_api_stub.cpp
    src/index/sidecar_storage.cpp
)
target_include_directories(index_stub PUBLIC include)

add_executable(index_demo
    src/demo/main.cpp
    src/adapters/cli_index_adapters.cpp
    src/adapters/data_mutation_hooks.cpp
)
target_include_directories(index_demo PRIVATE include)
target_link_libraries(index_demo PRIVATE index_stub)
