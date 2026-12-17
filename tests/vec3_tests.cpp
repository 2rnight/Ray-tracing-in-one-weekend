// Full vec3 checkpoint. Run the basic suite as well.
#include "vec3.h"
#include "test_support.h"
#include <sstream>
#include <string>

int main() {
    stage2::Tests t;
    t.run("const subscript reads x, y, z", [&] {
        const vec3 v(1.5, -2, 3.25);
        t.number(v[0], 1.5, "v[0]");
        t.number(v[1], -2, "v[1]");
        t.number(v[2], 3.25, "v[2]");
    });
    t.run("mutable subscript updates the corresponding component", [&] {
        vec3 v(1, 2, 3);
        v[0] = -4.5;
        v[1] = 6.25;
        v[2] = 0;
        t.vector(v, -4.5, 6.25, 0);
    });
    t.run("copies do not share mutable components", [&] {
        const vec3 original(1, 2, 3);
        vec3 copy(original);
        copy[0] = 99;
        t.vector(original, 1, 2, 3);
        t.vector(copy, 99, 2, 3);
    });
    t.run("unary minus returns a new vector", [&] {
        const vec3 v(1, -2, 0.5);
        t.vector(-v, -1, 2, -0.5);
        t.vector(v, 1, -2, 0.5);
    });
    t.run("addition and subtraction do not modify operands", [&] {
        const vec3 u(1, 2, 3), v(4, 5, 6);
        t.vector(u + v, 5, 7, 9);
        t.vector(u - v, -3, -3, -3);
        t.vector(v - u, 3, 3, 3);
        t.vector(u, 1, 2, 3);
        t.vector(v, 4, 5, 6);
    });
    t.run("vector multiplication is component-wise, not a dot product", [&] {
        const vec3 u(1, -2, 0.5), v(4, 5, -6);
        t.vector(u * v, 4, -10, -3);
    });
    t.run("scalar multiplication works on both sides", [&] {
        const vec3 v(1, -2, 3);
        t.vector(v * 2.5, 2.5, -5, 7.5);
        t.vector(2.5 * v, 2.5, -5, 7.5);
        t.vector(v * 0.0, 0, 0, 0);
        t.vector(-2.0 * v, -2, 4, -6);
        t.vector(v, 1, -2, 3);
    });
    t.run("scalar division preserves fractional results", [&] {
        const vec3 v(1, -2, 3);
        t.vector(v / 2.0, 0.5, -1, 1.5);
        t.vector(v / -0.5, -2, 4, -6);
        t.vector(v, 1, -2, 3);
    });
    t.run("plus-equals mutates the vector", [&] {
        vec3 v(1, 2, 3);
        const vec3 other(4, -5, 0.5);
        v += other;
        t.vector(v, 5, -3, 3.5);
        t.vector(other, 4, -5, 0.5);
        v += v;
        t.vector(v, 10, -6, 7);
    });
    t.run("times-equals mutates the vector", [&] {
        vec3 v(1, -2, 3);
        v *= -0.5;
        t.vector(v, -0.5, 1, -1.5);
    });
    t.run("divide-equals mutates the vector", [&] {
        vec3 v(1, -2, 3);
        v /= 2.0;
        t.vector(v, 0.5, -1, 1.5);
    });
    t.run("length and squared length", [&] {
        const vec3 v(3, 4, 0), negative(-2, -3, -6), zero;
        t.number(v.length_squared(), 25, "squared length");
        t.number(v.length(), 5, "length");
        t.number(negative.length_squared(), 49, "negative squared length");
        t.number(negative.length(), 7, "negative length");
        t.number(zero.length(), 0, "zero length");
        t.number(zero.length_squared(), 0, "zero squared length");
    });
    t.run("dot product", [&] {
        const vec3 u(1, 2, 3), v(4, 5, 6);
        t.number(dot(u, v), 32, "dot(u, v)");
        t.number(dot(v, u), 32, "dot(v, u)");
        t.number(dot(u, u), 14, "dot(u, u)");
        t.number(dot(vec3(1, 0, 0), vec3(0, 1, 0)), 0, "orthogonal");
        t.number(dot(u, -u), -14, "opposite");
    });
    t.run("cross product follows the right-hand rule", [&] {
        const vec3 u(1, 2, 3), v(4, 5, 6);
        t.vector(cross(u, v), -3, 6, -3);
        t.vector(cross(v, u), 3, -6, 3);
        t.vector(cross(vec3(1, 0, 0), vec3(0, 1, 0)), 0, 0, 1);
        t.vector(cross(u, u), 0, 0, 0);
    });
    t.run("normalization preserves direction and does not mutate input", [&] {
        const vec3 v(3, 4, 0);
        const vec3 result = unit_vector(v);
        t.vector(result, 0.6, 0.8, 0);
        t.number(result.length(), 1, "unit length");
        t.vector(v, 3, 4, 0);
        t.vector(unit_vector(vec3(0, -2, 0)), 0, -1, 0);
    });
    t.run("stream insertion writes three separated numbers and supports chaining", [&] {
        const vec3 v(1.5, -2, 3.25);
        std::ostringstream output;
        output << v << " END";
        std::istringstream input(output.str());
        double x = 0, y = 0, z = 0;
        std::string marker, extra;
        const bool parsed = static_cast<bool>(input >> x >> y >> z >> marker);
        t.expect(parsed, "expected three numeric components followed by END");
        if (parsed) {
            t.number(x, 1.5, "printed x");
            t.number(y, -2, "printed y");
            t.number(z, 3.25, "printed z");
            t.expect(marker == "END", "stream chaining marker must be preserved");
            t.expect(!(input >> extra), "unexpected extra output");
        }
    });
    return t.finish();
}
