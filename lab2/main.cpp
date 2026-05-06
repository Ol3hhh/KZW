#include <iostream>
#include <vector>
#include <algorithm>
#include <limits>
#include "read.hpp"
#include "types.hpp"

void solve(int block_id, block_vec& tasks) {
    int n = tasks.size();
    int num_subsets = 1 << n;

    // DP[mask] - minimalny koszt zadań SPOZA maski, 
    // które zostaną wykonane PO zadaniach z maski.
    std::vector<long long> dp(num_subsets, std::numeric_limits<long long>::max());
    
    // Warunek brzegowy: wszystkie zadania wykonane, koszt dodatkowy = 0
    dp[num_subsets - 1] = 0;

    // Obliczamy sumaryczny czas wszystkich zadań
    int total_p = 0;
    for(const auto& t : tasks) total_p += t.P;

    // Wypełniamy DP od tyłu (od pełnej maski do pustej)
    for (int mask = num_subsets - 2; mask >= 0; --mask) {
        // Obliczamy czas zakończenia zadań już będących w masce
        int current_time = 0;
        for (int i = 0; i < n; ++i) {
            if ((mask >> i) & 1) current_time += tasks[i].P;
        }

        // Próbujemy dołożyć każde możliwe zadanie k jako NASTĘPNE
        for (int k = 0; k < n; ++k) {
            if (!((mask >> k) & 1)) {
                int next_mask = mask | (1 << k);
                int finish_time = current_time + tasks[k].P;
                long long cost = std::max(0, finish_time - tasks[k].D) * (long long)tasks[k].W;
                
                long long total = cost + dp[next_mask];
                if (total < dp[mask]) {
                    dp[mask] = total;
                }
            }
        }
    }

    // Odtwarzanie optymalnej kolejności (LEKSYKOGRAFICZNIE)
    // Bez dodatkowej tablicy - przeszukujemy DP na bieżąco
    std::vector<int> schedule;
    int curr_mask = 0;
    int curr_time = 0;

    for (int pos = 0; pos < n; ++pos) {
        // Sprawdzamy zadania od 1 do n (kolejność leksykograficzna)
        for (int k = 0; k < n; ++k) {
            if (!((curr_mask >> k) & 1)) {
                int next_mask = curr_mask | (1 << k);
                int finish_time = curr_time + tasks[k].P;
                long long cost = std::max(0, finish_time - tasks[k].D) * (long long)tasks[k].W;

                // Jeśli to zadanie prowadzi do optymalnego wyniku zapisanego w DP
                if (dp[curr_mask] == cost + dp[next_mask]) {
                    schedule.push_back(k + 1);
                    curr_time += tasks[k].P;
                    curr_mask = next_mask;
                    break; // Przejdź do kolejnej pozycji w harmonogramie
                }
            }
        }
    }

    std::cout << "data." << block_id << ": " << dp[0] << std::endl;
    for (int id : schedule) std::cout << id << " ";
    std::cout << std::endl;
}

int main() {
    file_vec data_vec = read("../data/data.txt");
    int id = 10; // Start od data.10 zgodnie z plikiem
    for (auto& vec : data_vec) {
        solve(id++, vec);
    }
    return 0;
}