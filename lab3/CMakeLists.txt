cmake_minimum_required(VERSION 3.10)
project(TSP_SA)

# Ustawienie standardu C++
set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Pliki źródłowe
set(SOURCES
    main.cpp
    read.cpp
    SA.cpp
)

# Tworzenie pliku wykonywalnego
add_executable(tsp ${SOURCES})

# Dołączenie katalogu z plikami nagłówkami
target_include_directories(tsp PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})

# Opcjonalnie: ustawienie flagi optymalizacji
if(MSVC)
    target_compile_options(tsp PRIVATE /W4)
else()
    target_compile_options(tsp PRIVATE -Wall -Wextra -Wpedantic)
endif()
