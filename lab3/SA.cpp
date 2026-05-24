#include "SA.hpp"
#include <algorithm>
#include <fstream>

SA::SA(const city_vec& input_cities) : cities(input_cities) {
    std::random_device rd;
    gen.seed(rd()); 
}

void SA::update_T() {
    T *= a;
}

float SA::distance(const City& a, const City& b) {
    return std::sqrt(std::pow(a.x - b.x, 2) + std::pow(a.y - b.y, 2));
}

bool SA::P(float delta) {
    if (delta < 0.0f) {
        return true;
    }
    std::uniform_real_distribution<float> dstr(0.0f, 1.0f);
    return dstr(gen) < std::exp(-delta / T);
}

float SA::L() {
    if (path.empty()) return 0.0f;

    float val = 0.0f;
    int n = path.size();
    
    for (int i = 0; i < n; i++) {
        val += distance(*path[i], *path[(i + 1) % n]);
    }
    return val;
}

std::pair<int, int> SA::pi() {
    std::uniform_int_distribution<int> distr(0, path.size() - 1);

    int idx1 = distr(gen);
    int idx2 = distr(gen);
    
    while (idx1 == idx2) {
        idx2 = distr(gen);
    }

    if (idx1 > idx2) {
        std::swap(idx1, idx2);
    }

    return {idx1, idx2};
}

void SA::untangle() {
    int n = path.size();
    bool improvement = true;

    while (improvement) {
        improvement = false;
        for (int i = 0; i < n - 1; ++i) {
            for (int j = i + 2; j < n; ++j) {
                if (i == 0 && j == n - 1) continue;
                
                float d1 = distance(*path[i], *path[i + 1]);
                float d2 = distance(*path[j], *path[(j + 1) % n]);
                float d3 = distance(*path[i], *path[j]);
                float d4 = distance(*path[i + 1], *path[(j + 1) % n]);
                
                if (d3 + d4 < d1 + d2) {
                    std::reverse(path.begin() + i + 1, path.begin() + j + 1);
                    improvement = true;
                }
            }
        }
    }
}


float SA::tsp() {
    if (cities.empty()) return 0.0f;

    path.reserve(cities.size());
    for (auto &city : cities) {
        path.push_back(&city); 
    }

    int n = path.size();

    std::ofstream hist("history.txt");
    std::ofstream metrics("sa_metrics.txt");
    int step = 0;

    metrics << step << " " << T << " " << L() << "\n";

    while (T > T_min) {
        auto [idx1, idx2] = pi();

        if (idx1 == 0 && idx2 == n - 1) {
            update_T();
            step++;
            metrics << step << " " << T << " " << L() << "\n";
            if (step % 500 == 0) {
                for (const auto* city : path) hist << city->x << " " << city->y << "\n";
                hist << path.front()->x << " " << path.front()->y << "\n";
                hist << "---\n";
            }
            continue;
        }

        float d1 = distance(*path[idx1], *path[idx1 + 1]);
        float d2 = distance(*path[idx2], *path[(idx2 + 1) % n]);
        float d3 = distance(*path[idx1], *path[idx2]);
        float d4 = distance(*path[idx1 + 1], *path[(idx2 + 1) % n]);

        float delta = (d3 + d4) - (d1 + d2);

        if (P(delta)) {
            std::reverse(path.begin() + idx1 + 1, path.begin() + idx2 + 1);
        }

        update_T();
        step++;
        metrics << step << " " << T << " " << L() << "\n";

        if (step % 500 == 0) {
            for (const auto* city : path) hist << city->x << " " << city->y << "\n";
            hist << path.front()->x << " " << path.front()->y << "\n";
            hist << "---\n";
        }
    }

    untangle();
    metrics.close();

    // Zapisz ostateczną klatkę animacji
    for (const auto* city : path) hist << city->x << " " << city->y << "\n";
    hist << path.front()->x << " " << path.front()->y << "\n";
    hist << "---\n";
    hist.close();

    return L();
}

void SA::save_path(const std::string& filename) {
    std::ofstream out(filename);
    if (!out.is_open()) return;

    for (const auto* city : path) {
        out << city->x << " " << city->y << "\n";
    }
    if (!path.empty()) {
        out << path.front()->x << " " << path.front()->y << "\n";
    }
}