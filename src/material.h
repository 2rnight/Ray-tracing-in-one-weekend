#pragma once

#include "color.h"
#include "hittable.h"
#include "vec3.h"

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