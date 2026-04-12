#pragma once
#include <sstream> 
#include <iostream>
#include <vector>
#include <fstream>
#include "types.hpp"


std::vector<rpq> read(const std::string &file) {
    std::ifstream data(file);
    std::vector<rpq> rpq_vec;

    if (!data.is_open()) {
        std::cerr << "Error in file reading" << std::endl;
        return rpq_vec;
    }

    std::string line;
    if (!std::getline(data, line)) return rpq_vec; 
    
    int n = std::stoi(line); 
    rpq_vec.reserve(n);      
    int i = 0;
    while (std::getline(data, line)) {
        if (line.empty()) continue; 

        std::stringstream ss(line);
        rpq item;
        
        if (ss >> item.R >> item.P >> item.Q) {
            item.id = i++;
            rpq_vec.push_back(item);
        }
    }

    
    return rpq_vec;
}