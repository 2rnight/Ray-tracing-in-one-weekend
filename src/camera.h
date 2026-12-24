#pragma once 

#include "hittable.h"
#include "interval.h"
#include "ray.h"
#include "rtweekend.h"
#include "vec3.h"
#include "color.h"

class camera{
    public:
        int image_width = 400;
        double aspect_radio = 16.0/9.0;
        int sample_per_pixel = 10;

        void rander(const hittable& world){
            initialize();

            std::cout << "P3" << "\n";
            std::cout << image_width << " " << image_height << "\n";
            std::cout << 255 << "\n";

            for (int i =0 ; i< image_height;i++){
                std::clog << "\rScanlines remaining: " << (image_height - i) << ' ' << std::flush;

                for (int j =0 ; j< image_width;j++){

                    color c = color(0,0,0);
                    for (int samplecount = 0;samplecount < sample_per_pixel ; samplecount++) {
                        ray r = get_ray(i, j);
                        c += ray_color(r, world)*pixel_sample_scale;
                    }

                    write_color(std::cout,c);
                }
            }
            std::clog << "\rDone.                 \n";
}
    private:
        int image_height;
        vec3 pixel00loc;
        vec3 pixel_height;
        vec3 pixel_width;
        point3 eye;
        double pixel_sample_scale;

        void initialize(){
            image_height = int(image_width/aspect_radio);
            image_height = (image_height < 1) ? 1 : image_height;
            pixel_sample_scale = 1.0/sample_per_pixel;

            eye = point3(0,0,0);
            auto view_height =2.0 ;
            auto view_width = view_height * (double(image_width) / image_height);
            auto focal_length = 1.0;

            auto viewport_u = vec3(view_width,0,0);
            auto viewport_v = vec3(0,-view_height,0);
            auto viewport_upper_left = vec3(0,0,-focal_length)-0.5*viewport_u -0.5*viewport_v;

            pixel_width = viewport_u / image_width;
            pixel_height = viewport_v / image_height;
            pixel00loc = viewport_upper_left+ pixel_height/2 + pixel_width/2;
        }
        ray get_ray(int i,int j){
            vec3 offset = sample_square();
            vec3 sample = pixel00loc + (i+offset.x())*pixel_width + (j+offset.y())*pixel_height;
            vec3 d = sample - eye;
            return ray(eye,d);
        }

        vec3 sample_square() const{
            return vec3(random_double()-0.5,random_double()-0.5,0);
        }

        color ray_color(const ray& r ,const hittable& world)const{
            hit_record tmp_record;
            if(world.hit(r, interval(0, infinity), tmp_record)){
                return 0.5 * (color(1,1,1)+tmp_record.normal);
            }
            vec3 unit = unit_vector(r.direction());
            auto a = 0.5 * (unit.y()+1);
            return (1.0-a)*color(1.0,1.0,1.0)+ a*color(0,0,1.0);
        }
        
};
