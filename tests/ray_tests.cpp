// ray.h must include its own vec3 dependency.
#include "ray.h"
#include "test_support.h"

int main() {
    stage2::Tests t;
    t.run("default construction has zero origin and direction", [&] {
        const ray r;
        t.vector(r.origin(), 0, 0, 0);
        t.vector(r.direction(), 0, 0, 0);
    });
    t.run("constructor stores origin and direction without normalizing", [&] {
        const ray r(point3(1, 2, 3), vec3(0, 0, -2));
        t.vector(r.origin(), 1, 2, 3);
        t.vector(r.direction(), 0, 0, -2);
    });
    t.run("at zero returns origin", [&] {
        const ray r(point3(1, 2, 3), vec3(0, 0, -2));
        t.vector(r.at(0), 1, 2, 3);
    });
    t.run("at accepts positive and fractional parameters", [&] {
        const ray r(point3(1, 2, 3), vec3(0, 0, -2));
        t.vector(r.at(1), 1, 2, 1);
        t.vector(r.at(2.5), 1, 2, -2);
    });
    t.run("at supports all axes and negative parameters", [&] {
        const ray r(point3(-1, 0.5, 2), vec3(2, -4, 0.5));
        t.vector(r.at(0.5), 0, -1.5, 2.25);
        t.vector(r.at(-1), -3, 4.5, 1.5);
        t.vector(r.origin(), -1, 0.5, 2);
        t.vector(r.direction(), 2, -4, 0.5);
    });
    t.run("ray owns values, not references to constructor arguments", [&] {
        point3 origin(1, 2, 3);
        vec3 direction(0, 0, -2);
        const ray r(origin, direction);
        origin = point3(9, 9, 9);
        direction = vec3(7, 8, 9);
        t.vector(r.origin(), 1, 2, 3);
        t.vector(r.direction(), 0, 0, -2);
        t.vector(r.at(1), 1, 2, 1);
    });
    t.run("ray copy preserves origin and direction", [&] {
        const ray original(point3(1, 2, 3), vec3(4, -5, 6));
        const ray copy(original);
        t.vector(copy.origin(), 1, 2, 3);
        t.vector(copy.direction(), 4, -5, 6);
        t.vector(copy.at(2), 9, -8, 15);
    });
    return t.finish();
}
