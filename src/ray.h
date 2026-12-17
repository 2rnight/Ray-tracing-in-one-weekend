#pragma once
#include "vec3.h"

class ray{
    private:
        vec3 origin_;
        vec3 dirction_;
    public:
        ray(const vec3& origin, const vec3& direction):origin_(origin),dirction_(direction){}

        ray():origin_(vec3()),dirction_(vec3()){}

        vec3 origin() const { return origin_; }
        vec3 direction() const { return dirction_; }
        vec3 at(double t) const {
            return origin_ + t * dirction_;
        }
};