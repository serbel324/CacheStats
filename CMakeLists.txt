cmake_minimum_required(VERSION 3.18)
set(CMAKE_CXX_STANDARD 23)

set(INCPATH
    ${PROJECT_SOURCE_DIR})

project(CacheStats)

set(SOURCES
    false_sharing_test.cpp
    main.cpp)

add_compile_options(-Wall -Wextra -Wpedantic -O0)

add_executable(${PROJECT_NAME} ${SOURCES})

target_include_directories(${PROJECT_NAME} PUBLIC
    ${INCPATH}
)
