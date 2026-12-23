#pragma once

#include <iostream>
#include <cmath>
#include <memory>
#include <limits>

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

// 常用头文件
#include "vec3.h"
#include "color.h"
#include "ray.h"
#include "interval.h"


