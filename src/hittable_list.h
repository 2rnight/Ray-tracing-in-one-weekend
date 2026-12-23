#pragma once

#include "hittable.h"
#include "ray.h"

#include <vector>
#include <memory>

using std::shared_ptr;
using std::make_shared;

class hittable_list : hittable{
    public:
        std::vector<shared_ptr<hittable>> objects;
    hittable_list(){}
    hittable_list(shared_ptr<hittable> object){add(object);}

    void add(shared_ptr<hittable> object){
        objects.push_back(object);
    }
    void clear(){
        objects.clear();
    }
    bool hit(const ray& r,double ray_tmin,double ray_tmax, hit_record& record)const override{
        hit_record tmprecord;
        double tmpraytmax = ray_tmax;
        bool isHitted = false;
        for(const auto& object : objects){
            if(object->hit(r, ray_tmin, tmpraytmax,tmprecord)){
                record = tmprecord;
                isHitted = true;
                tmpraytmax = tmprecord.t;
            }
        }
        return isHitted;
    }

};