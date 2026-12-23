#pragma once
#include "hittable.h"
#include "vec3.h"
#include <cmath>

class sphere: public hittable{
    
    public:
        sphere(point3 c , double r):center(c),radius(std::fmax(0,r)){};

        bool hit(const ray& r ,double tmin ,double tmax ,hit_record& record)const override{
            auto oc = center - r.origin();
            auto a = dot(r.direction(), r.direction());
            auto h = dot(r.direction(), oc);
            auto c = dot(oc, oc) - radius*radius;
            auto tmp = (h*h - a*c);
            if (tmp < 0) return false;
            auto sqrttmp = std::sqrt(tmp);
            auto root = (h - sqrttmp) / a;
            if (root < tmin || root > tmax) {
                root = (h + sqrttmp) / a;
                if (root < tmin || root > tmax){
                    return false;
                }
            }
            record.t = root;
            record.p = r.at(root);
            auto outward_normal = (record.p - center) / radius;
            record.set_face_normal(r, outward_normal);
            return true;
        };
    private:
        point3 center;
        double radius;
};
