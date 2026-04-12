#include <iostream>
#include <fstream>
#include <algorithm>
#include <vector>
#include <climits>
#include <chrono>

using namespace std;

int calls = 0;
const int MAX_DEPTH = 500;
const int TIME_LIMIT_SEC = 5;
chrono::steady_clock::time_point startTime;

struct Task {
    int id;
    int r, p, q;
};

struct SchrageResult {
    int Cmax;
    vector<Task> order;
    vector<int> completionTimes;
};


void readFile(string fileName, int size, Task* tasks){
    ifstream f(fileName);
    string line;
    getline(f, line);

    for (int i = 0; i < size; i++) {
        f >> tasks[i].r >> tasks[i].p >> tasks[i].q;
        tasks[i].id = i + 1;
    }
    f.close();
}


bool compareR(Task a, Task b){ return a.r < b.r; }
bool compareQ(Task a, Task b){ return a.q < b.q; }

int schragePmtn(Task* tasks, int n) {
    int t = 0, Cmax = 0;
    vector<Task> ready;
    vector<Task> N(tasks, tasks + n);

    sort(N.begin(), N.end(), compareR);

    Task currentTask = {-1, 0, 0, INT_MAX};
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
            t = N[i].r;
        } else {
            auto it = max_element(ready.begin(), ready.end(),
                                  [](Task a, Task b){ return a.q < b.q; });

            currentTask = *it;
            ready.erase(it);

            t += currentTask.p;
            Cmax = max(Cmax, t + currentTask.q);
        }
    }

    return Cmax;
}


SchrageResult schrage(Task* tasks, int n){
    int t = 0, Cmax = 0, i = 0;
    vector<Task> ready, order;
    vector<int> completion;

    while(i < n || !ready.empty()) {

        while(i < n && tasks[i].r <= t) {
            ready.push_back(tasks[i]);
            i++;
        }

        if(ready.empty()) {
            t = tasks[i].r;
        } else {
            auto it = max_element(ready.begin(), ready.end(),
                                  [](Task a, Task b){ return a.q < b.q; });

            Task e = *it;
            ready.erase(it);

            t = max(t, e.r) + e.p;
            Cmax = max(Cmax, t + e.q);

            order.push_back(e);
            completion.push_back(t);
        }
    }

    return {Cmax, order, completion};
}


int findTaskIndex(Task* tasks, int n, int id){
    for(int i = 0; i < n; i++){
        if(tasks[i].id == id) return i;
    }
    return -1;
}


bool timeExceeded() {
    auto now = chrono::steady_clock::now();
    return chrono::duration_cast<chrono::seconds>(now - startTime).count() > TIME_LIMIT_SEC;
}


void carlier(Task* tasks, int n, int& UB, int depth = 0){

    calls++;

    if(calls % 10000 == 0)
        cout << "Calls: " << calls << endl;

    if(depth > MAX_DEPTH) return;
    if(timeExceeded()) return;

    // kopiujemy i sortujemy
    vector<Task> tasksCopy(tasks, tasks + n);
    sort(tasksCopy.begin(), tasksCopy.end(), compareR);

    SchrageResult result = schrage(tasksCopy.data(), n);

    if(result.Cmax < UB) UB = result.Cmax;

    // -------- B --------
    int B = -1;
    for(int i = 0; i < result.order.size(); i++){
        if(result.completionTimes[i] + result.order[i].q == result.Cmax){
            B = i;
            break;
        }
    }

    int A = B;
    while(A > 0 &&
          result.completionTimes[A] - result.order[A].p ==
          result.completionTimes[A-1]){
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

    // -------- K --------
    int rK = INT_MAX, pK = 0, qK = INT_MAX;

    for(int i = C+1; i <= B; i++){
        rK = min(rK, result.order[i].r);
        pK += result.order[i].p;
        qK = min(qK, result.order[i].q);
    }

    int taskC_id = result.order[C].id;
    int idx = findTaskIndex(tasks, n, taskC_id);

    int r_old = tasks[idx].r;
    int q_old = tasks[idx].q;

    // -------- BRANCH 1 --------
    tasks[idx].r = max(tasks[idx].r, rK + pK);
    int LB = schragePmtn(tasks, n);
    if(LB < UB) carlier(tasks, n, UB, depth + 1);
    tasks[idx].r = r_old;

    // -------- BRANCH 2 --------
    tasks[idx].q = max(tasks[idx].q, qK + pK);
    LB = schragePmtn(tasks, n);
    if(LB < UB) carlier(tasks, n, UB, depth + 1);
    tasks[idx].q = q_old;
}


int main() {
    for(int dataset = 1; dataset <= 4; dataset++) {
        string filename = "../data/data" + to_string(dataset) + ".txt";
        ifstream infile(filename);
        int n;
        infile >> n;
        infile.close();

        Task* tasks = new Task[n];
        readFile(filename, n, tasks);

        vector<Task> tmp(tasks, tasks + n);
        sort(tmp.begin(), tmp.end(), compareR);
        int UB = schrage(tmp.data(), n).Cmax;

        calls = 0;
        startTime = chrono::steady_clock::now();

        carlier(tasks, n, UB);

        cout << "data" << dataset << ": " << UB << endl;

        delete[] tasks;
    }
    return 0;
}