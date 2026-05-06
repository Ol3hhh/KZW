cmake_minimum_required(VERSION 3.10)

# Nazwa projektu
project(pwd_Scheduling)

# Ustawienie standardu C++
set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Dodanie plików nagłówkowych do ścieżki poszukiwań (żeby nie pisać pełnych ścieżek w #include)
include_directories(.)

# Określenie plików źródłowych
set(SOURCES
    main.cpp
    read.cpp
    read.hpp
    types.hpp
)

# Tworzenie pliku wykonywalnego
add_executable(pwd_solver ${SOURCES})

# Opcjonalnie: Skopiowanie pliku z danymi do folderu z plikiem wykonywalnym, 
# aby program mógł go łatwo znaleźć (jeśli chcesz używać ścieżki "data/data")
# file(COPY data/data DESTINATION ${CMAKE_BINARY_DIR}/data)