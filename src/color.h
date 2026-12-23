#ifndef COLOR_H
#define COLOR_H


#include "ray.h"
#include "vec3.h"
#include <cmath>
#include <ctime>
#include <iostream>
#include <ostream>
#include "interval.h"

using color = vec3;

inline void write_color(std::ostream& out,const color& pixel_color){
    auto r = pixel_color.x();
    auto g = pixel_color.y();
    auto b = pixel_color.z();

    interval validrange = interval(0,0.999);
    int rint = int(256*validrange.clamp(r));
    int gint = int(256*validrange.clamp(g));
    int bint = int(256*validrange.clamp(b));

    out<< rint << " " << gint << " " << bint << "\n";


}

#endif
