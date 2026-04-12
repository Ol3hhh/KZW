cmake_minimum_required(VERSION 3.10)

project(KZW LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

include_directories(${PROJECT_SOURCE_DIR})

set(SOURCES
    main.cpp
)

add_executable(${PROJECT_NAME} ${SOURCES})
add_executable(carlier2 carlier2.cpp)

install(TARGETS ${PROJECT_NAME} carlier2 DESTINATION bin)
