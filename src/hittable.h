#pragma once


#include "interval.h"
#include "ray.h"
#include "vec3.h"

class material;

class hit_record{
    public:
        point3 p;
        vec3 normal;
        double t;
        bool front_face; //when bool value = 1 means two vec are facing each other
        shared_ptr<material> mat;

    void set_face_normal(const ray& r, const vec3& outward_normal){
        front_face = dot(r.direction(), outward_normal) < 0;
        normal = front_face ? outward_normal : -outward_normal;
    }
};

class hittable{
    public:
        virtual ~hittable() = default;

        virtual bool hit(const ray& r, interval ray_t ,hit_record& record )const = 0;
};