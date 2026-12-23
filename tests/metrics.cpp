#include <cassert>
#include <render/policy.hpp>
int main() {
    render::FrameWindow w;
    assert(w.snapshot().count == 0);
    w.add(-1);
    w.add(10);
    w.add(20);
    assert(w.snapshot().meanMs == 15);
    assert(w.snapshot().maxMs == 20);
    for (int i = 0; i < 120; ++i) w.add(25);
    assert(w.snapshot().count == 120);
    assert(w.snapshot().meanMs == 25);
    assert(render::recommend(w.snapshot(), 16, render::Quality::Full) == render::Quality::Reduced);
    w.reset();
    assert(w.snapshot().count == 0);
}
