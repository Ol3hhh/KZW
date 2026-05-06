#pragma once
#include <vector>

struct pwd {
    int P; // czas trwania (processing time)
    int W; // waga (weight)
    int D; // termin (due date)
};

using block_vec = std::vector<pwd>;
using file_vec = std::vector<block_vec>;