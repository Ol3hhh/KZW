#include "heuristics.hpp"
#include <algorithm>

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