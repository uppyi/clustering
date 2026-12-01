#pragma once

float median(const std::vector<float>& values) {
    size_t len = values.size();
    if (len % 2 == 1) return values[len / 2];
    return (values[len / 2 - 1] + values[len / 2]) / 2.0;
}

float mean(const std::vector<float>& values) {
    size_t len = values.size();
    int sum = 0;
    for (size_t i = 0; i < len; i++) {
	sum += values[i];
    }
    return sum / len;
}

#ifdef EUCL_DISTANCE

#include <cmath>
float distance(const Point& p1, const Point& p2) {
    float dx1 = p1.first - p2.first; 
    float dx2 = p1.second - p2.second;
    return std::sqrt(dx1 * dx1 + dx2 * dx2);
}

#endif

#ifdef MANH_DISTANCE

#include <cmath>
float distance(const Point& p1, const Point& p2) {
    float dx1 = std::abs(p1.first - p2.first);
    float dx2 = std::abs(p1.second - p2.second);
    return dx1 + dx2;
}

#endif

#include <iostream>
#include <vector>
void print_matrix(const std::vector<std::vector<float>>& matrix) {
    for (const auto& line : matrix) {
	for (auto el : line) {
	    std::cout << el << ' ';
	}
	std::cout << '\n';
    }
}

#include <fstream>
void save_matrix(const std::vector<std::vector<float>>& matrix, const std::string& filename) {
    std::ofstream writer(filename);
    if (!writer.is_open()) {
	std::cerr << "Ошибка открытия файла " << filename << ".\n";
	return;
    }
    for (const auto& line : matrix) {
	for (float el : line) {
	    writer << std::setw(4) << el;
	}
	writer << std::setw(1) << '\n';
    }
    writer.close();
    std::cout << "Матрица записана в файл " << filename << ".\n";
    
}
