#pragma once
#include "hittable.h"
#include "interval.h"
#include "rtweekend.h"
#include "vec3.h"
#include <cmath>
#include <memory>

class sphere: public hittable{
    
    public:
        sphere(point3 c,
               double r,
               shared_ptr<material> m):center(c),radius(std::fmax(0,r)),mat(m){};

        bool hit(const ray& r ,interval ray_t ,hit_record& record)const override{
            auto oc = center - r.origin();
            auto a = dot(r.direction(), r.direction());
            auto h = dot(r.direction(), oc);
            auto c = dot(oc, oc) - radius*radius;
            auto tmp = (h*h - a*c);
            if (tmp < 0) return false;


            auto sqrttmp = std::sqrt(tmp);
            auto root = (h - sqrttmp) / a;


            if (!ray_t.surrounds(root)) {
                root = (h + sqrttmp) / a;
                if (!ray_t.surrounds(root)){
                    return false;
                }
            }

            record.t = root;
            record.p = r.at(root);
            auto outward_normal = (record.p - center) / radius;
            record.set_face_normal(r, outward_normal);
            record.mat = mat;
            return true;
        };
    private:
        point3 center;
        double radius;
        shared_ptr<material> mat;
};
