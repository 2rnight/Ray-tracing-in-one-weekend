#include <iostream>
#include "color.h"
#include "vec3.h"
#include "ray.h"
int main(){

    int image_width = 400;
    auto aspect_radio = 16.0/9.0;
    int image_height = int(image_width/aspect_radio);
    image_height = (image_height < 1) ? 1 : image_height;


    point3 eye = point3(0,0,0);
    auto view_height =2.0 ;
    auto view_width = view_height * (double(image_width) / image_height);
    auto focal_length = 1.0;

    auto viewport_u = vec3(view_width,0,0);
    auto viewport_v = vec3(0,-view_height,0);
    auto viewport_upper_left = vec3(0,0,-focal_length)-0.5*viewport_u -0.5*viewport_v;

    auto pixel_width = viewport_u / image_width;
    auto pixel_height = viewport_v / image_height;
    auto pixel00loc = viewport_upper_left+ pixel_height/2 + pixel_width/2;


    std::cout << "P3" << "\n";
    std::cout << image_width << " " << image_height << "\n";
    std::cout << 255 << "\n";

    for (int i =0 ; i< image_height;i++){
        std::clog << "\rScanlines remaining: " << (image_height - i) << ' ' << std::flush;

        for (int j =0 ; j< image_width;j++){
            auto pixelloc = pixel00loc + pixel_height*i +pixel_width*j;

            auto raydirection = pixelloc -eye;

            ray r =ray(eye, raydirection);

            color c= ray_color(r);

            write_color(std::cout,c);
        }
    }
    std::clog << "\rDone.                 \n";
    return 0;
}
