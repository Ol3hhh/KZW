#include "types.hpp"
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>

city_vec read(const std::string &file) {
    std::ifstream data(file);
    city_vec data_vec;

    if (!data.is_open()) {
        std::cerr << "Error in file reading: " << file << std::endl;
        return data_vec;
    }

    std::string line;
    bool reading_nodes = false;

    // Przeszukujemy plik linijka po linijce
    while (std::getline(data, line)) {
        
        // Szukamy początku bloku z danymi
        if (line.find("NODE_COORD_SECTION") != std::string::npos) {
            reading_nodes = true;
            continue; // Przechodzimy do następnej linii, gdzie są już liczby
        }

        // Jeśli jesteśmy w sekcji danych
        if (reading_nodes) {
            // Przerywamy wczytywanie, jeśli natrafimy na koniec pliku oznaczony jako EOF
            if (line.find("EOF") != std::string::npos) {
                break;
            }

            std::stringstream ss(line);
            City item;
            
            // Wczytujemy kolejno: ID, X, Y
            if (ss >> item.id >> item.x >> item.y) {
                data_vec.push_back(item);
            }
        }
    }
    
    return data_vec;
}