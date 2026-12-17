// First checkpoint: constructors and const x()/y()/z() access only.
#include "vec3.h"
#include "test_support.h"

int main() {
    stage2::Tests t;
    t.run("default constructor initializes all components to zero", [&] {
        const vec3 v;
        t.vector(v, 0, 0, 0);
    });
    t.run("three-argument constructor preserves component order", [&] {
        const vec3 v(1, 2, 3);
        t.vector(v, 1, 2, 3);
    });
    t.run("negative and fractional components are preserved", [&] {
        const vec3 v(-1.5, 0.25, -3.75);
        t.vector(v, -1.5, 0.25, -3.75);
    });
    t.run("zero components are valid", [&] {
        const vec3 v(0, -2, 0);
        t.vector(v, 0, -2, 0);
    });
    t.run("copy construction preserves values", [&] {
        const vec3 original(1.5, -2, 3);
        const vec3 copy(original);
        t.vector(copy, 1.5, -2, 3);
        t.vector(original, 1.5, -2, 3);
    });
    t.run("copy assignment replaces all components", [&] {
        vec3 target(9, 8, 7);
        const vec3 source(-1, 2.5, 0);
        target = source;
        t.vector(target, -1, 2.5, 0);
        t.vector(source, -1, 2.5, 0);
    });
    return t.finish();
}
