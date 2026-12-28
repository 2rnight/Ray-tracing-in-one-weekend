#pragma once

#include "color.h"
#include "hittable.h"
#include "rtweekend.h"
#include "vec3.h"
#include <cmath>

class material{
    public:
        virtual ~material() = default;

        virtual bool scatter(
            const ray& /* ray_in */,
            const hit_record& /* record */,
            color& /* attenuation */,
            ray& /* scattered */)const
        {
            return false;
        }

};
class lambertian : public material{
    public:
        lambertian(const color& albedo_):albedo(albedo_){}

        bool scatter(
            const ray& /* ray_in */,
            const hit_record& record,
            color& attenuation,
            ray& scattered)const override
        {
            auto d = random_unit_vector() +record.normal;
            if (d.near_zero()) {
                d = record.normal;
            }
            scattered = ray(record.p,d);
            attenuation = albedo;
            return true;
        }

    private:
        color albedo;
};

class metal : public material{
    public:
        metal(const color& albedo_,
              const double& fuzz_):albedo(albedo_),fuzz(fuzz_){}

        bool scatter(
            const ray& ray_in,
            const hit_record& record,
            color& attenuation,
            ray& scattered)const override
        {
            auto tmpd = reflect(ray_in.direction(), record.normal);
            auto d = unit_vector(tmpd)+random_unit_vector()*fuzz;
            scattered = ray(record.p,d);
            attenuation = albedo;
            return (dot(scattered.direction(), record.normal) > 0);
        }

    private:
        color albedo;
        double fuzz;
};
class dielectric : public material{
    public:
        dielectric(double reflectionindex):refraction_index(reflectionindex){}

        bool scatter(const ray & ray_in,
                     const hit_record &record,
                     color & attenuation,
                     ray & scattered) const override{
                        attenuation = color(1,1,1);
                        double tmp_refraction_index = record.front_face? (1/refraction_index):refraction_index;

                        vec3 ray_in_direction = unit_vector(ray_in.direction());
                        double cos_theta = std::fmin(dot(-ray_in_direction, record.normal), 1);
                        double sin_theta = std::sqrt(1-cos_theta*cos_theta);

                        bool cannot_refract = (tmp_refraction_index*sin_theta)>1;
                        vec3 tmp_vec3;

                        if (cannot_refract || reflectance(cos_theta, tmp_refraction_index)>random_double()) {
                            tmp_vec3 = reflect(ray_in_direction, record.normal);
                        }else {
                            tmp_vec3 = refract(ray_in_direction, record.normal,tmp_refraction_index);
                        }
                        auto refracted = tmp_vec3;
                        scattered = ray(record.p,refracted);
                        return true;
                     }

    private:
        double refraction_index;

        static double reflectance(double cosine, double refraction_index) {
        // 使用 Schlick 近似来计算折射率
        auto r0 = (1 - refraction_index) / (1 + refraction_index);
        r0 = r0*r0;
        return r0 + (1-r0)*std::pow((1 - cosine),5);
    }
};
