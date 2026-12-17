#ifndef COLOR_H
#define COLOR_H


#include "ray.h"
#include "vec3.h"
#include <iostream>
#include <ostream>


using color = vec3;

inline void write_color(std::ostream& out,const color& pixel_color){
    auto r = pixel_color.x();
    auto g = pixel_color.y();
    auto b = pixel_color.z();

    int rint = int(255.999*r);
    int gint = int(255.999*g);
    int bint = int(255.999*b);

    out<< rint << " " << gint << " " << bint << "\n";


}

inline color ray_color(const ray& r){
    vec3 unit = unit_vector(r.direction());
    auto a = 0.5 * (unit.y()+1);
    return (1.0-a)*color(1.0,1.0,1.0)+ a*color(0,0,1.0);
}
#endif
