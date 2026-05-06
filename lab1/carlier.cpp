#include "carlier.hpp"
#include <algorithm>
#include <climits>
#include <chrono>

namespace {
    const int CARLIER_MAX_DEPTH = 500;
    const double CARLIER_TIME_LIMIT_MS = 500;
    int rpq_carlier_calls = 0;
    std::chrono::steady_clock::time_point carlier_start_time;

    bool carlier_time_exceeded() {
        auto now = std::chrono::steady_clock::now();
        return std::chrono::duration_cast<std::chrono::milliseconds>(now - carlier_start_time).count() > CARLIER_TIME_LIMIT_MS;
    }

    struct carlier_task {
        int id, r, p, q;
    };

    struct CarlierSchedule {
        int Cmax;
        std::vector<carlier_task> order;
        std::vector<int> completion;
    };

    int carlier_schrage_pmtn(const std::vector<carlier_task>& tasks) {
        int n = tasks.size();
        int t = 0;
        int Cmax = 0;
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
                if(i < n) t = N[i].r;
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
                if(i < (int)N.size()) t = N[i].r;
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

        int B = -1;
        for(int i = 0; i < (int)result.order.size(); i++){
            if(result.completion[i] + result.order[i].q == result.Cmax){
                B = i;
                break;
            }
        }

        int A = B;
        while(A > 0 && result.completion[A] - result.order[A].p == result.completion[A-1]){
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

        int rK = INT_MAX;
        int pK = 0;
        int qK = INT_MAX;
        for(int i = C+1; i <= B; i++){
            rK = std::min(rK, result.order[i].r);
            pK += result.order[i].p;
            qK = std::min(qK, result.order[i].q);
        }

        int taskC_id = result.order[C].id;
        int idx = find_carlier_task_index(tasks, taskC_id);

        int r_old = tasks[idx].r;
        int q_old = tasks[idx].q;

        tasks[idx].r = std::max(tasks[idx].r, rK + pK);
        int LB = carlier_schrage_pmtn(tasks);
        if(LB < UB) carlier_recursive(tasks, UB, depth + 1);
        tasks[idx].r = r_old;

        tasks[idx].q = std::max(tasks[idx].q, qK + pK);
        LB = carlier_schrage_pmtn(tasks);
        if(LB < UB) carlier_recursive(tasks, UB, depth + 1);
        tasks[idx].q = q_old;
    }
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