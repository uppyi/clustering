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

#define FLOAT_MATRIX "std::vector<std::vector<float>>"

#include <iostream>
#include <vector>
void print_matrix(const FLOAT_MATRIX &matrix) {
    for (const auto& line : matrix) {
	for (auto el : line) {
	    std::cout << el << ' ';
	}
	std::cout << '\n';
    }
}

#include <fstream>
void save_matrix(const FLOAT_MATRIX &matrix, const std::string& filename) {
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

#include <algorithm>
void find_4_centers(const FLOAT_MATRIX &dist_m) {
  size_t len = dist_m.size();
  float max_min = -1.0;
  int centers_ids[4];
  for (int a = 0; a < len; a++) {
    for (int b = 0; b < len; b++) {
      for (int c = 0; c < len; c++) {
	for (int d = 0; d < len; d++) {
	  float min_dist = std::min({
				    dist_m[a][b], dist_m[a][c], dist_m[a][d],
				    dist_m[b][c], dist_m[b][d], dist_m[c][d]
	    });
	  if (min_dist > max_min) {
	    max_min = min_dist;
	    centers_ids[0] = a+1;
	    centers_ids[1] = b+1;
	    centers_ids[2] = c+1;
	    centers_ids[3] = d+1;
	  }
	}
      }
    }
  }
  std::cout << "Найденные центры - это объекты < "
	    << centers_ids[0] << ' '
	    << centers_ids[1] << ' '
	    << centers_ids[2] << ' '
	    << centers_ids[3] << " >.\n"; // 3 24 43 49
}

void find_4_centers_randomize(const FLOAT_MATRIX &dist_m) {
    
}
