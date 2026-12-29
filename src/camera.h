#pragma once 

#include "hittable.h"
#include "interval.h"
#include "ray.h"
#include "rtweekend.h"
#include "vec3.h"
#include "color.h"
#include "material.h"
#include <cmath>

class camera{
    public:
        int image_width = 400;
        double aspect_radio = 16.0/9.0;
        int sample_per_pixel = 10;
        int max_depth = 10;

        point3 lookfrom = point3(0,0,0);
        point3 lookat = point3(0,0,-1);
        vec3 vup = vec3(0,1,0);

        double vfov = 90;

        double defocus_angle = 0;
        double focus_dist = 10;

        void rander(const hittable& world){
            initialize();

            std::cout << "P3" << "\n";
            std::cout << image_width << " " << image_height << "\n";
            std::cout << 255 << "\n";

            for (int j =0 ; j< image_height;j++){
                std::clog << "\rScanlines remaining: " << (image_height - j) << ' ' << std::flush;

                for (int i =0 ; i< image_width;i++){

                    color c = color(0,0,0);
                    for (int samplecount = 0;samplecount < sample_per_pixel ; samplecount++) {
                        ray r = get_ray(i, j);
                        c += ray_color(r,max_depth ,world)*pixel_sample_scale;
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
        vec3 w,u,v;

        vec3 defocus_disk_u;
        vec3 defocus_disk_v;
        


        void initialize(){
            image_height = int(image_width/aspect_radio);
            image_height = (image_height < 1) ? 1 : image_height;
            pixel_sample_scale = 1.0/sample_per_pixel;


            eye = lookfrom;
            
            auto theta = degrees_to_radians(vfov);
            auto view_height =2*std::tan(theta/2)*focus_dist;
            auto view_width = view_height * (double(image_width) / image_height);
            
            w = unit_vector(lookfrom - lookat);
            u = unit_vector(cross(vup, w));
            v = cross(w, u);

            auto viewport_u = u * view_width;
            auto viewport_v = -v * view_height;
            auto viewport_upper_left = eye - focus_dist*w - 0.5*viewport_u - 0.5*viewport_v;

            pixel_width = viewport_u / image_width;
            pixel_height = viewport_v / image_height;
            pixel00loc = viewport_upper_left+ pixel_height/2 + pixel_width/2;

            auto defocus_radius = focus_dist * std::tan(degrees_to_radians(defocus_angle/2));
            defocus_disk_u = u * defocus_radius;
            defocus_disk_v = v * defocus_radius;

        }
        ray get_ray(int i,int j){
            vec3 offset = sample_square();
            vec3 sample = pixel00loc + (i+offset.x())*pixel_width + (j+offset.y())*pixel_height;
            vec3 o = (defocus_angle <=0) ? eye : defocus_disk_sample();
            vec3 d = sample - eye;

            return ray(o,d);
        }

        vec3 sample_square() const{
            return vec3(random_double()-0.5,random_double()-0.5,0);
        }

        point3 defocus_disk_sample()const{
            auto tmp = random_in_unit_disk();
            return eye + tmp[0] * defocus_disk_u +tmp[1] * defocus_disk_v;
        }

        color ray_color(const ray& r ,const int depth ,const hittable& world)const{
            if(depth <= 0){
                return color(0,0,0);
            }
            hit_record tmp_record;
            if(world.hit(r, interval(0.001, infinity), tmp_record)){
                ray scattered;
                color attenuation;
                if (tmp_record.mat->scatter(r, tmp_record, attenuation, scattered)) {
                    return attenuation*ray_color(scattered, depth-1, world);
                }
                return color(0,0,0);
            }
            vec3 unit = unit_vector(r.direction());
            auto a = 0.5 * (unit.y()+1);
            return (1.0-a)*color(1.0,1.0,1.0)+ a*color(0.5,0.7,1.0);
        }
        
};
