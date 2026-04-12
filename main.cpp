#include <iostream>
#include <vector>
#include <algorithm>
#include <climits>
#include <string>
#include <chrono>

#include "read.hpp"
#include "types.hpp"

// --- ŁADOWANIE DANYCH ---
template <typename T>
void load(std::vector<std::vector<T>>& data) {
    for (int i = 1; i < 5; i++) {
        data.push_back(read("../data/data" + std::to_string(i) + ".txt"));
    }
}

// --- ALGORYTMY HEURYSTYCZNE ---

int rpq_123(const std::vector<rpq>& data_vec) {
    int t = 0;
    int C = 0;
    for (const auto& j : data_vec) {
        t = std::max(j.R, t);
        t += j.P;
        C = std::max(C, t + j.Q);
    }
    return C;
}

int rpq_sortR(const std::vector<rpq>& data_vec) {
    int t = 0;
    int C = 0;
    auto data_vec_sorted = data_vec;

    std::sort(data_vec_sorted.begin(), data_vec_sorted.end(), [](const rpq& a, const rpq& b) {
        return a.R < b.R;
    });

    for (const auto& j : data_vec_sorted) {
        t = std::max(j.R, t);
        t += j.P;
        C = std::max(C, t + j.Q);
    }
    return C;
}

int rpq_sortRQ(const std::vector<rpq>& data_vec) {
    auto data_vec_sorted = data_vec;
    std::sort(data_vec_sorted.begin(), data_vec_sorted.end(), [](const rpq& a, const rpq& b) {
        return a.R < b.R;
    });
    
    int n = data_vec_sorted.size();
    std::vector<int> ready;
    ready.reserve(n);
    
    auto cmp = [&](int a, int b) {
        if (data_vec_sorted[a].Q != data_vec_sorted[b].Q) 
            return data_vec_sorted[a].Q > data_vec_sorted[b].Q;
        return data_vec_sorted[a].R < data_vec_sorted[b].R;
    };
    
    int t = 0;
    int Cmax = 0;
    int i = 0;
    
    while (i < n || !ready.empty()) {
        if (ready.empty() && i < n && t < data_vec_sorted[i].R) t = data_vec_sorted[i].R;
        while (i < n && data_vec_sorted[i].R <= t) {
            ready.push_back(i);
            std::push_heap(ready.begin(), ready.end(), cmp);
            i++;
        }
        if (!ready.empty()) {
            int idx = ready.front();
            std::pop_heap(ready.begin(), ready.end(), cmp);
            ready.pop_back();
            t += data_vec_sorted[idx].P;
            Cmax = std::max(Cmax, t + data_vec_sorted[idx].Q);
        }
    }
    return Cmax;
}

int rpq_schrage(const std::vector<rpq>& data_vec) {
    auto data_vec_sorted = data_vec;
    std::sort(data_vec_sorted.begin(), data_vec_sorted.end(), [](const rpq& a, const rpq& b) {
        return a.R < b.R;
    });
    
    int n = data_vec_sorted.size();
    std::vector<int> ready;
    ready.reserve(n);
    
    auto cmp = [&](int a, int b) {
        if (data_vec_sorted[a].Q != data_vec_sorted[b].Q) 
            return data_vec_sorted[a].Q < data_vec_sorted[b].Q;
        return data_vec_sorted[a].R < data_vec_sorted[b].R;
    };
    
    int t = 0;
    int Cmax = 0;
    int i = 0;
    
    while (i < n || !ready.empty()) {
        if (ready.empty() && i < n && t < data_vec_sorted[i].R) t = data_vec_sorted[i].R;
        while (i < n && data_vec_sorted[i].R <= t) {
            ready.push_back(i);
            std::push_heap(ready.begin(), ready.end(), cmp);
            i++;
        }
        if (!ready.empty()) {
            int idx = ready.front();
            std::pop_heap(ready.begin(), ready.end(), cmp);
            ready.pop_back();
            t += data_vec_sorted[idx].P;
            Cmax = std::max(Cmax, t + data_vec_sorted[idx].Q);
        }
    }
    return Cmax;
}

// --- WEWNĘTRZNE STRUKTURY DLA STAREGO CARLIERA (NIEUŻYWANE) ---

struct rpq_c {
    int R, P, Q, id;
};

struct SchrageResult {
    int Cmax;
    std::vector<int> schedule;
    std::vector<int> C;
};

inline void update_id_index(std::vector<rpq_c>& tasks, std::vector<int>& id_to_index, int idx1, int idx2) {
    std::swap(tasks[idx1], tasks[idx2]);
    id_to_index[tasks[idx1].id] = idx1;
    id_to_index[tasks[idx2].id] = idx2;
}

inline int rebalance_task_by_R(std::vector<rpq_c>& tasks, std::vector<int>& id_to_index, int idx) {
    int n = tasks.size();
    while (idx + 1 < n && tasks[idx].R > tasks[idx + 1].R) {
        update_id_index(tasks, id_to_index, idx, idx + 1);
        idx++;
    }
    while (idx > 0 && tasks[idx - 1].R > tasks[idx].R) {
        update_id_index(tasks, id_to_index, idx - 1, idx);
        idx--;
    }
    return idx;
}

int rpq_carlier_calls = 0;
const int CARLIER_MAX_DEPTH = 500;
const double CARLIER_TIME_LIMIT_MS = 500;
std::chrono::steady_clock::time_point carlier_start_time;

bool carlier_time_exceeded() {
    auto now = std::chrono::steady_clock::now();
    return std::chrono::duration_cast<std::chrono::milliseconds>(now - carlier_start_time).count() > CARLIER_TIME_LIMIT_MS;
}

struct carlier_task {
    int id, r, p, q;
};

int carlier_schrage_pmtn(const std::vector<carlier_task>& tasks) {
    int n = tasks.size();
    int t = 0, Cmax = 0;
    std::vector<carlier_task> ready;
    std::vector<carlier_task> N = tasks;

    std::sort(N.begin(), N.end(), [](const carlier_task& a, const carlier_task& b){ return a.r < b.r; });

    carlier_task currentTask = {-1, 0, 0, INT_MAX};
    int i = 0;

    while(i < n || !ready.empty()) {
        while(i < n && N[i].r <= t) {
            ready.push_back(N[i]);

            if(currentTask.id != -1 && N[i].q > currentTask.q) {
                int executed = t - N[i].r;
                currentTask.p -= executed;
                t = N[i].r;

                if(currentTask.p > 0)
                    ready.push_back(currentTask);
            }
            i++;
        }

        if(ready.empty()) {
            if(i < n)
                t = N[i].r;
        } else {
            auto it = std::max_element(ready.begin(), ready.end(),
                                  [](const carlier_task& a, const carlier_task& b){ return a.q < b.q; });

            currentTask = *it;
            ready.erase(it);

            t += currentTask.p;
            Cmax = std::max(Cmax, t + currentTask.q);
        }
    }

    return Cmax;
}

struct CarlierSchedule {
    int Cmax;
    std::vector<carlier_task> order;
    std::vector<int> completion;
};

CarlierSchedule carlier_schrage(const std::vector<carlier_task>& tasks) {
    int t = 0, Cmax = 0, i = 0;
    std::vector<carlier_task> ready;
    std::vector<carlier_task> order;
    std::vector<int> completion;
    std::vector<carlier_task> N = tasks;

    std::sort(N.begin(), N.end(), [](const carlier_task& a, const carlier_task& b){ return a.r < b.r; });

    while(i < (int)N.size() || !ready.empty()) {
        while(i < (int)N.size() && N[i].r <= t) {
            ready.push_back(N[i]);
            i++;
        }

        if(ready.empty()) {
            if(i < (int)N.size())
                t = N[i].r;
        } else {
            auto it = std::max_element(ready.begin(), ready.end(),
                                  [](const carlier_task& a, const carlier_task& b){ return a.q < b.q; });

            carlier_task e = *it;
            ready.erase(it);

            t = std::max(t, e.r) + e.p;
            Cmax = std::max(Cmax, t + e.q);

            order.push_back(e);
            completion.push_back(t);
        }
    }

    return {Cmax, order, completion};
}

int find_carlier_task_index(std::vector<carlier_task>& tasks, int id) {
    for(int i = 0; i < (int)tasks.size(); i++){
        if(tasks[i].id == id) return i;
    }
    return -1;
}

void carlier_recursive(std::vector<carlier_task>& tasks, int& UB, int depth = 0) {
    rpq_carlier_calls++;

    if(depth > CARLIER_MAX_DEPTH) return;
    if(carlier_time_exceeded()) return;

    std::vector<carlier_task> tasksCopy = tasks;
    CarlierSchedule result = carlier_schrage(tasksCopy);

    if(result.Cmax < UB) UB = result.Cmax;

    // Find B
    int B = -1;
    for(int i = 0; i < (int)result.order.size(); i++){
        if(result.completion[i] + result.order[i].q == result.Cmax){
            B = i;
            break;
        }
    }

    int A = B;
    while(A > 0 &&
          result.completion[A] - result.order[A].p ==
          result.completion[A-1]){
        A--;
    }

    int C = -1;
    for(int i = B-1; i >= A; i--){
        if(result.order[i].q < result.order[B].q){
            C = i;
            break;
        }
    }

    if(C == -1) return;

    // Calculate K
    int rK = INT_MAX, pK = 0, qK = INT_MAX;
    for(int i = C+1; i <= B; i++){
        rK = std::min(rK, result.order[i].r);
        pK += result.order[i].p;
        qK = std::min(qK, result.order[i].q);
    }

    int taskC_id = result.order[C].id;
    int idx = find_carlier_task_index(tasks, taskC_id);

    int r_old = tasks[idx].r;
    int q_old = tasks[idx].q;

    // Branch 1
    tasks[idx].r = std::max(tasks[idx].r, rK + pK);
    int LB = carlier_schrage_pmtn(tasks);
    if(LB < UB) carlier_recursive(tasks, UB, depth + 1);
    tasks[idx].r = r_old;

    // Branch 2
    tasks[idx].q = std::max(tasks[idx].q, qK + pK);
    LB = carlier_schrage_pmtn(tasks);
    if(LB < UB) carlier_recursive(tasks, UB, depth + 1);
    tasks[idx].q = q_old;
}

int rpq_carlier(const std::vector<rpq>& data_vec) {
    std::vector<carlier_task> tasks;
    tasks.reserve(data_vec.size());
    for(int i = 0; i < (int)data_vec.size(); i++) {
        tasks.push_back({i, data_vec[i].R, data_vec[i].P, data_vec[i].Q});
    }

    std::vector<carlier_task> tmp = tasks;
    std::sort(tmp.begin(), tmp.end(), [](const carlier_task& a, const carlier_task& b){ return a.r < b.r; });
    CarlierSchedule initial = carlier_schrage(tmp);
    int UB = initial.Cmax;

    rpq_carlier_calls = 0;
    carlier_start_time = std::chrono::steady_clock::now();
    carlier_recursive(tasks, UB);
    return UB;
}

// --- CARLIER IMPLEMENTATION ---

// --- FUNKCJA GŁÓWNA ---

int main() {
    std::vector<std::vector<rpq>> data;
    load(data);
    
    // Zmienne do przechowywania łącznej sumy dla poszczególnych algorytmów
    int sum_C_123 = 0;
    int sum_sortR = 0;
    int sum_sortRQ = 0;
    int sum_schrage = 0;
    int sum_carlier = 0;
    
    int data_nr = 1;

    for(const auto &data_vec : data) {
        // Obliczanie wyników dla konkretnego pliku (instancji)
        int cur_123 = rpq_123(data_vec);
        int cur_sortR = rpq_sortR(data_vec);
        int cur_sortRQ = rpq_sortRQ(data_vec);
        int cur_schrage = rpq_schrage(data_vec);
        int cur_carlier = rpq_carlier(data_vec);

        // Wypisywanie wyników dla danego pliku
        std::cout << "--- File " << data_nr++ << " ---\n";
        std::cout << "Kolejnosc 123 : " << cur_123 << "\n";
        std::cout << "Sort R        : " << cur_sortR << "\n";
        std::cout << "Sort R+Q      : " << cur_sortRQ << "\n";
        std::cout << "Schrage       : " << cur_schrage << "\n";
        std::cout << "Carlier       : " << cur_carlier << "\n\n";

        // Dodawanie wyników do głównej sumy
        sum_C_123 += cur_123;
        sum_sortR += cur_sortR;
        sum_sortRQ += cur_sortRQ;
        sum_schrage += cur_schrage;
        sum_carlier += cur_carlier;
    }
    
    // Wypisanie łącznego podsumowania ze wszystkich plików
    std::cout << "=== SUMA ZE WSZYSTKICH PLIKOW ===\n";
    std::cout << "Kolejnosc 123 : " << sum_C_123 << "\n";
    std::cout << "Sort R        : " << sum_sortR << "\n";
    std::cout << "Sort R+Q      : " << sum_sortRQ << "\n";
    std::cout << "Schrage       : " << sum_schrage << "\n";
    std::cout << "Carlier       : " << sum_carlier << "\n";

    return 0;
}