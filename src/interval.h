#pragma once

#include "rtweekend.h"

class interval{
    public:
        double min,max;

        interval():min(+infinity), max(-infinity){}
        interval(double min_,double max_):min(min_),max(max_){}

        double size()const{
            return max-min;
        }
        
        bool contains(double x)const{
            return min<x&&x<max;
        }

        bool surrounds(double x)const{
            return min<=x&&x<=max;
        }

        double clamp(double x){
            if(x<min) x = min;
            if(x>max) x = max;
            return x;
        }

        static const interval empty,universe;
};

    inline const interval interval::empty = interval(+infinity,-infinity);
    inline const interval interval::universe = interval(-infinity,+infinity);