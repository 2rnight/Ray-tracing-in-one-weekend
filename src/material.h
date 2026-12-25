#pragma once

#include "color.h"
#include "hittable.h"
#include "vec3.h"

class material{
    public:
        virtual ~material() = default;

        virtual bool scatter(
            const ray& ray_in,
            const hit_record& record,
            color& attenuation,
            ray& scattered)const
        {
            return false;
        }

};
class lambertian : public material{
    public:
        lambertian(const color& albedo):albedo(albedo){}

        bool scatter(
            const ray& ray_in,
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
        metal(const color& albedo):albedo(albedo){}

        bool scatter(
            const ray& ray_in,
            const hit_record& record,
            color& attenuation,
            ray& scattered)const override
        {
            auto d = reflect(ray_in.direction(), record.normal);
            scattered = ray(record.p,d);
            attenuation = albedo;
            return true;
        }

    private:
        color albedo;
};