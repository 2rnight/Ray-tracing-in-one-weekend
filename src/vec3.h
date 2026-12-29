#pragma once
#include "rtweekend.h"
#include <cstdlib>
#include<stdexcept>
#include<cmath>
#include<iostream>


class vec3{
private:
    double x_;
    double y_;
    double z_;
public:
    vec3(double x, double y, double z):x_(x),y_(y),z_(z){}
    vec3():x_(0),y_(0),z_(0){}

    double x() const { return x_; }
    double y() const { return y_; }
    double z() const { return z_; }

    double& operator[](int i){
        if(i==0) return x_;
        else if(i==1) return y_;
        else if(i==2) return z_;
        else throw std::out_of_range("Index out of range");
    }
    double operator[](int i) const{
        if(i==0) return x_;
        else if(i==1) return y_;
        else if(i==2) return z_;
        else throw std::out_of_range("Index out of range");
    }
    vec3 operator-() const { return vec3(-x_, -y_, -z_); }

    double length() const { return std::sqrt(x_*x_ + y_*y_ + z_*z_); }
    double length_squared() const { return x_*x_ + y_*y_ + z_*z_; }

    bool near_zero() const{
        double s = 1e-8;
        return std::fabs(x_)< s && std::fabs(y_) < s && std::fabs(z_) < s;
    }

    static vec3 random(){
        return vec3(random_double(),random_double(),random_double());
    }

    static vec3 random(double min,double max){
        return vec3(random_double(min,max),random_double(min,max),random_double(min,max));
    }


};
    using point3 = vec3;   // 3D point
    using color = vec3;    // RGB color

    inline vec3 operator+(const vec3& u, const vec3& v){
        return vec3(u.x() + v.x(), u.y() + v.y(), u.z() + v.z());
    }
    inline vec3 operator-(const vec3& u, const vec3& v){
        return vec3(u.x() - v.x(), u.y() - v.y(), u.z() - v.z());
    }
    inline vec3 operator*(const vec3& u, const vec3& v){
        return vec3(u.x() * v.x(), u.y() * v.y(), u.z() * v.z());
    }
    inline vec3 operator*(double t, const vec3& v){
        return vec3(t*v.x(), t*v.y(), t*v.z());
    }
    inline vec3 operator*(const vec3& v, double t){
        return t * v;
    }
    inline vec3 operator/(const vec3& v, double t){
        if(t == 0) throw std::invalid_argument("Division by zero");
        return (1/t) * v;
    }
    inline vec3 operator+=(vec3& u, const vec3& v){
        u = u + v;
        return u;
    }
    inline vec3 operator-=(vec3& u, const vec3& v){
        u = u - v;
        return u;
    }
    inline vec3 operator*=(vec3& u, double t){
        u = u * t;
        return u;
    }
    inline vec3 operator/=(vec3& u, double t){
        u = u / t;
        return u;
    }
    inline double dot(const vec3& u, const vec3& v){
        return u.x() * v.x() + u.y() * v.y() + u.z() * v.z();
    }
    inline vec3 cross(const vec3& u, const vec3& v){
        return vec3(u.y() * v.z() - u.z() * v.y(),
                    u.z() * v.x() - u.x() * v.z(),
                    u.x() * v.y() - u.y() * v.x());
    }

    inline std::ostream& operator<<(std::ostream& out, const vec3& v){
        out << v.x() << " " << v.y() << " " << v.z();
        return out;
    }
    inline vec3 unit_vector(const vec3& v)  {
        double len = v.length();
        if(len == 0) throw std::invalid_argument("Zero length vector");
        return v / len;
    }
    inline vec3 random_unit_vector(){
        while(true){
            auto p = vec3::random(-1,1);
            auto plens = p.length_squared();
            if(1e-160<plens&&plens<=1) return p/std::sqrt(plens);
        }
    }
    inline vec3 random_on_hemisphere(const vec3& normal){
        vec3 tmp = random_unit_vector();
        if(dot(tmp,normal)<0){
            tmp = -tmp;
        }
        return tmp;
    }
    
    inline vec3 random_in_unit_disk(){
        while (true) {
            auto tmp_vec3 = vec3(random_double(-1,1),random_double(-1,1),0);
            if(tmp_vec3.length_squared() < 1){
                return tmp_vec3;
            }
        }
    }

    inline vec3 reflect(const vec3& v,const vec3& n){
        return v-2*dot(v,n)*n;
    }
    inline vec3 refract(const vec3& uv,const vec3& n,double etai_over_etat){
        double cos_theta =std::fmin(dot(-uv,n),1);
        auto r_out_perp = etai_over_etat*(uv+cos_theta*n);
        auto r_out_parallel = -std::sqrt(std::fabs(1 - dot(r_out_perp, r_out_perp)))*n;
        return r_out_perp + r_out_parallel;
    }
    