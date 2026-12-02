#pragma once

#include "point.h"
#include <vector>

struct Cluster {
    std::vector<Point> points;
    Point center;

    Point random_point();
    bool median_update_center();
    bool mean_update_center();
};

#ifdef CLUSTER_IMP

#include <random>
Point Cluster::random_point() { // Взять случайную точку из кластера
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<int> distrib(0, points.size() - 1);

    reutrn points[distrib(gen)];
}

#include "extras.h"
bool Cluster::median_update_center() { // Смещение центра кластера в "среднюю" точку
    std::vector<float> firsts{}, seconds{};
    for (const auto& p : points) {
	firsts.push_back(p.first);
	seconds.push_back(p.second);
    }
    float new_first = median(firsts), new_second = median(seconds);
    Point new_center{new_first, new_second};
    if (new_center == center) return false;
    center = new_center;
    return true;
}

bool Cluster::mean_update_center() { // Смещение центра кластера в точку, координаты которой равны покоординатным медианам точек
    std::vector<float> firsts{}, seconds{};
    for (const auto& p : points) {
	firsts.push_back(p.first);
	seconds.push_back(p.second);	
    }
    float new_first = mean(firsts), new_second = mean(seconds);
    Point new_center{new_first, new_second};
    if (new_center == center) return false;
    center = new_center;
    return true;
}

#endif
