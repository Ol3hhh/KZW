#include "read.hpp"
#include "types.hpp"
#include <fstream>
#include <sstream>
#include <iostream>
#include <string>
#include <vector>

file_vec read(const std::string &file) {
    std::ifstream data(file);
    file_vec data_vec;

    if (!data.is_open()) {
        std::cerr << "Error in file reading" << std::endl;
        return data_vec;
    }

    std::string line;

    // Przeszukujemy plik linijka po linijce
    while (std::getline(data, line)) {
        
        // Szukamy początku bloku z danymi (np. "data.10:")
        if (line.find("data.") != std::string::npos) {
            
            // Następna linijka zawiera liczbę zadań (n)
            if (std::getline(data, line)) {
                int n = 0;
                try {
                    n = std::stoi(line);
                } catch (...) {
                    continue; 
                }

                block_vec pwd_vec; // Tworzymy nowy, pusty wektor dla tego bloku
                pwd_vec.reserve(n);

                // Wczytujemy dokładnie 'n' zadań
                for (int i = 0; i < n; ++i) {
                    if (std::getline(data, line)) {
                        std::stringstream ss(line);
                        pwd item;
                        // i + 1 jeśli chcesz ID od 1 do n dla każdego bloku z osobna
                        if (ss >> item.P >> item.W >> item.D) {
                            pwd_vec.push_back(item);
                        }
                    }
                }

                // Dodajemy cały wczytany blok do głównego wektora
                if (!pwd_vec.empty()) {
                    data_vec.push_back(pwd_vec);
                }
            }
        }
    }
    
    return data_vec;
}