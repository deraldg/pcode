cmake_minimum_required(VERSION 3.20)
project(dottalkpp_index_stub LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Absolute include dir so MSVC reliably finds headers
set(PROJ_INCLUDE_DIR ${CMAKE_CURRENT_SOURCE_DIR}/include)

add_library(index_stub STATIC
    src/index/index_catalog.cpp
    src/index/index_api_stub.cpp
    src/index/sidecar_storage.cpp
)
# Add BOTH include roots (include and include/index)
target_include_directories(index_stub PUBLIC
    ${PROJ_INCLUDE_DIR}
    ${PROJ_INCLUDE_DIR}/index
)

add_executable(index_demo
    src/demo/main.cpp
    src/adapters/cli_index_adapters.cpp
    src/adapters/data_mutation_hooks.cpp
)
target_include_directories(index_demo PRIVATE
    ${PROJ_INCLUDE_DIR}
    ${PROJ_INCLUDE_DIR}/index
    ${CMAKE_CURRENT_SOURCE_DIR}/src          # <-- add this
    ${CMAKE_CURRENT_SOURCE_DIR}/src/adapters # <-- (optional, explicit)
)
target_link_libraries(index_demo PRIVATE index_stub)
