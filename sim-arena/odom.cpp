#include <cmath>
#include <iostream>

struct Pose { double x, y, theta; };  // metres, metres, radians

// left, right: how far each wheel rolled, in metres
// base: distance between the two wheels, in metres
Pose move(Pose p, double left, double right, double base) {
    double distance = (left + right) / 2;
    double turn = (right - left) / base;

    double heading = p.theta + turn / 2;

    double x_turn = distance * cos(heading);
    double y_turn = distance * sin(heading);

    p.x += x_turn;
    p.y += y_turn;
    p.theta += turn;
    // YOUR CODE: about 5 lines
    return p;
}

void check(const char* name, Pose got, Pose want) {
    bool ok = std::abs(got.x - want.x) < 1e-6 &&
              std::abs(got.y - want.y) < 1e-6 &&
              std::abs(got.theta - want.theta) < 1e-6;
    std::cout << (ok ? "PASS  " : "FAIL  ") << name << "\n";
}

int main() {
    const double pi = std::acos(-1.0);
    check("straight ahead", move({0, 0, 0}, 1, 1, 0.5), {1, 0, 0});
    check("facing up", move({0, 0, pi / 2}, 1, 1, 0.5), {0, 1, pi / 2});
    check("turn on the spot", move({0, 0, 0}, -pi / 8, pi / 8, 0.5), {0, 0, pi / 2});

    Pose p{0, 0, 0};
    for (int side = 0; side < 4; side++) {
        p = move(p, 1, 1, 0.5);
        p = move(p, -pi / 8, pi / 8, 0.5);
    }
    check("full square", p, {0, 0, 2 * pi});
}