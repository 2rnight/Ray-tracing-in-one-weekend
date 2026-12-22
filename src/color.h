#ifndef COLOR_H
#define COLOR_H


#include "ray.h"
#include "vec3.h"
#include <cmath>
#include <ctime>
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
inline double hit_sphere(const point3 center, double radius, ray r){
    auto oc = center - r.origin();
    auto a = dot(r.direction(), r.direction());
    auto h = dot(r.direction(), oc);
    auto c = dot(oc, oc) - radius*radius;
    auto tmp = (h*h - a*c);
    if (tmp < 0){
        return -1.0;
    }
    else {
    return (h - std::sqrt(tmp)) /a;
    }

}

inline color ray_color(const ray& r){
    double t = hit_sphere(point3(0,0,-1), 0.5,  r);
    if (t > 0) {
        vec3 n = unit_vector(r.at(t) - vec3(0,0,-1));
        return 0.5*color(n.x()+1,n.y()+1,n.z()+1);
    }
    vec3 unit = unit_vector(r.direction());
    auto a = 0.5 * (unit.y()+1);
    return (1.0-a)*color(1.0,1.0,1.0)+ a*color(0,0,1.0);
}
#endif
