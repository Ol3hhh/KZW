#include "schrage.hpp"
#include <algorithm>
#include <queue>

int rpq_schrage(const std::vector<rpq>& jobs) {
    int n = jobs.size();
    std::vector<int> N(n);
    for (int i = 0; i < n; ++i) N[i] = i;

    std::sort(N.begin(), N.end(), [&](int a, int b) {
        if (jobs[a].R != jobs[b].R) return jobs[a].R < jobs[b].R;
        return a < b;
    });

    auto cmp = [&](int a, int b) {
        if (jobs[a].Q != jobs[b].Q) return jobs[a].Q < jobs[b].Q;
        return a > b; 
    };
    std::priority_queue<int, std::vector<int>, decltype(cmp)> ready(cmp);

    int t = 0;
    int c_max = 0;
    int i = 0;

    while (i < n || !ready.empty()) {
        if (ready.empty() && i < n && t < jobs[N[i]].R) {
            t = jobs[N[i]].R;
        }
        
        while (i < n && jobs[N[i]].R <= t) {
            ready.push(N[i]);
            i++;
        }
        
        if (!ready.empty()) {
            int j = ready.top();
            ready.pop();
            
            t += jobs[j].P;
            c_max = std::max(c_max, t + jobs[j].Q);
        }
    }

    return c_max;
}