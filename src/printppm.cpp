#include "interval.h"
#include "rtweekend.h"
#include "hittable.h"
#include "hittable_list.h"
#include "sphere.h"
#include "vec3.h"
#include <memory>
#include "camera.h"

color ray_color(const ray& r,const hittable_list& world){
    hit_record tmp_record;
    if(world.hit(r, interval(0, infinity), tmp_record)){
        return 0.5 * (color(1,1,1)+tmp_record.normal);
    }

    
    vec3 unit = unit_vector(r.direction());
    auto a = 0.5 * (unit.y()+1);
    return (1.0-a)*color(1.0,1.0,1.0)+ a*color(0,0,1.0);
}

int main(){

    hittable_list world;
    world.add(std::make_shared<sphere>(point3(0,0,-1),0.5));
    world.add(std::make_shared<sphere>(point3(0,-100.5,-1),100));
    
    camera cam;
    cam.image_width = 400;
    cam.aspect_radio = 16.0/9.0;
    cam.sample_per_pixel = 100;
    cam.max_depth = 10;
    cam.rander(world);

    return 0;
}
