#include <iostream>
#include <vector>
#include <string>

#include "types.hpp"
#include "read.hpp"
#include "heuristics.hpp"
#include "schrage.hpp"
#include "carlier.hpp"

template <typename T>
void load(std::vector<std::vector<T>>& data) {
    for (int i = 1; i < 5; i++) {
        data.push_back(read("../data/data" + std::to_string(i) + ".txt"));
    }
}

int main() {
    std::vector<std::vector<rpq>> data;
    load(data);
    
    int sum_C_123 = 0;
    int sum_sortR = 0;
    int sum_sortRQ = 0;
    int sum_schrage = 0;
    int sum_carlier = 0;
    
    int data_nr = 1;

    for(const auto &data_vec : data) {
        int cur_123 = rpq_123(data_vec);
        int cur_sortR = rpq_sortR(data_vec);
        int cur_sortRQ = rpq_sortRQ(data_vec);
        int cur_schrage = rpq_schrage(data_vec);
        int cur_carlier = rpq_carlier(data_vec);

        std::cout << "--- File " << data_nr++ << " ---\n";
        std::cout << "Kolejnosc 123 : " << cur_123 << "\n";
        std::cout << "Sort R        : " << cur_sortR << "\n";
        std::cout << "Sort R+Q      : " << cur_sortRQ << "\n";
        std::cout << "Schrage       : " << cur_schrage << "\n";
        std::cout << "Carlier       : " << cur_carlier << "\n\n";

        sum_C_123 += cur_123;
        sum_sortR += cur_sortR;
        sum_sortRQ += cur_sortRQ;
        sum_schrage += cur_schrage;
        sum_carlier += cur_carlier;
    }
    
    std::cout << "=== SUMA ZE WSZYSTKICH PLIKOW ===\n";
    std::cout << "Kolejnosc 123 : " << sum_C_123 << "\n";
    std::cout << "Sort R        : " << sum_sortR << "\n";
    std::cout << "Sort R+Q      : " << sum_sortRQ << "\n";
    std::cout << "Schrage       : " << sum_schrage << "\n";
    std::cout << "Carlier       : " << sum_carlier << "\n";

    return 0;
}