#include <iostream>
#include <string>
#include "read.hpp"
#include "SA.hpp"

int main() {
    // 1. Wczytanie danych z pliku
    std::string filepath = "../data/kroA100.txt"; // Upewnij się, że ścieżka i rozszerzenie są poprawne
    city_vec data_vec = read(filepath);

    // Zabezpieczenie na wypadek błędnej ścieżki do pliku
    if (data_vec.empty()) {
        std::cerr << "Blad: Nie udalo sie wczytac pliku lub plik jest pusty!" << std::endl;
        return 1;
    }

    std::cout << "Wczytano pomyslnie " << data_vec.size() << " miast." << std::endl;

    // 2. Inicjalizacja i uruchomienie algorytmu
    std::cout << "Uruchamianie algorytmu Symulowanego Wyzarzania (SA)..." << std::endl;
    
    // Tworzymy obiekt solvera i przekazujemy wczytane miasta do konstruktora
    SA solver(data_vec); 
    
    // Wywołujemy główną metodę obliczeniową
    float final_distance = solver.tsp();

    // 3. Wypisanie wyniku
    std::cout << "----------------------------------------" << std::endl;
    std::cout << "Najlepsza znaleziona dlugosc trasy: " << final_distance << std::endl;
    std::cout << "----------------------------------------" << std::endl;
    
    // Zapisz trasę dla Pythona
    solver.save_path("best_path.txt");

    return 0;
}