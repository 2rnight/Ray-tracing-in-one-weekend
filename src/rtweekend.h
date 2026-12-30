#pragma once

#include <iostream>
#include <cmath>
#include <memory>
#include <limits>
#include <cstdlib>
#include <random>


// C++ 标准库的 using 声明

using std::make_shared;
using std::shared_ptr;

// 常量

const double infinity = std::numeric_limits<double>::infinity();
const double pi = 3.1415926535897932385;

// 工具函数

inline double degrees_to_radians(double degrees) {
    return degrees * pi / 180.0;
}

inline double random_double(){
    thread_local std::mt19937 generator(std::random_device{}());
    thread_local std::uniform_real_distribution<double> distribution(0.0,1.0);
    return distribution(generator);
}

inline double random_double(double min, double max){
    return min+(max-min)*random_double();
}


// 常用头文件


