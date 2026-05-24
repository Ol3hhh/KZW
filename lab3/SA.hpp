#pragma once

#include <cmath>
#include <random>
#include <vector>
#include <utility>
#include <string>
#include "types.hpp"

class SA {
private:
    std::mt19937 gen;

    float T = 10000.0f;
    float T_min = 0.001f;
    float a = 0.9995f; 

    city_vec cities;
    std::vector<City*> path;

    void update_T();
    float distance(const City& a, const City& b);
    bool P(float delta);
    float L();
    std::pair<int, int> pi();
    void untangle();

public:
    SA(const city_vec& input_cities);
    float tsp();
    void save_path(const std::string& filename);
};
