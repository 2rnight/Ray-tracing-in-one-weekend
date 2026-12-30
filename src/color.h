#ifndef COLOR_H
#define COLOR_H


#include "ray.h"
#include "vec3.h"
#include <ostream>
#include "interval.h"

using color = vec3;

inline double linear_to_gamma(double linear_component){
    if (linear_component>0) {
        return std::sqrt(linear_component);
    }
    return  0;
}

inline void write_color(std::ostream& out,const color& pixel_color){

    auto r = pixel_color.x();
    auto g = pixel_color.y();
    auto b = pixel_color.z();

    r = linear_to_gamma(r);
    g = linear_to_gamma(g);
    b = linear_to_gamma(b);

    interval validrange = interval(0,0.999);
    int rint = int(256*validrange.clamp(r));
    int gint = int(256*validrange.clamp(g));
    int bint = int(256*validrange.clamp(b));

    out<< rint << " " << gint << " " << bint << "\n";


}

#endif
