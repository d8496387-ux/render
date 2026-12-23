#include <render/policy.hpp>
#include <cmath>
#include <cstdlib>
#include <iostream>

static void require(bool condition) {
    if (!condition) {
        std::cerr << "Render core test failed\n";
        std::exit(1);
    }
}
int main() {
    render::FrameWindow window;
    window.add(-1);
    window.add(0);
    window.add(251);
    require(window.snapshot().count == 0);
    window.add(10);
    window.add(20);
    require(window.snapshot().meanMs == 15);
    require(window.snapshot().maxMs == 20);
    for (int i = 0; i < 120; ++i) window.add(25);
    require(window.snapshot().count == 120);
    require(window.snapshot().meanMs == 25);
    render::Policy policy;
    require(policy.evaluate({25, 25, 10}, 16) == render::Quality::Full);
    require(policy.evaluate(window.snapshot(), 16) == render::Quality::Reduced);
    for (int i = 0; i < 7; ++i)
        require(policy.evaluate({16, 20, 120}, 16) == render::Quality::Reduced);
    require(policy.evaluate({16, 20, 120}, 16) == render::Quality::Full);
    window.reset();
    require(window.snapshot().count == 0);
}
