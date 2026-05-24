#pragma once
#include <vector>

// Nowa struktura przechowująca dane pojedynczego wierzchołka/miasta
struct City {
    int id;
    int x;
    int y;
};

// Zamiast wektora wektorów (file_vec), w formacie TSP zazwyczaj 
// w jednym pliku znajduje się jeden problem, więc wystarczy zwykły wektor.
using city_vec = std::vector<City>;

