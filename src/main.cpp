#include <Geode/Geode.hpp>
#include <Geode/modify/GJBaseGameLayer.hpp>
#include <chrono>
#include <render/metrics.hpp>

using namespace geode::prelude;

class $modify(RenderGameLayer, GJBaseGameLayer) {
    struct Fields {
        render::FrameWindow window;
        std::chrono::steady_clock::time_point last{};
        unsigned ticks = 0;
    };

    void update(float dt) {
        auto now = std::chrono::steady_clock::now();
        auto& f = *m_fields;
        if (f.ticks != 0) {
            f.window.add(std::chrono::duration<double, std::milli>(now - f.last).count());
        }
        f.last = now;
        GJBaseGameLayer::update(dt);
        if (++f.ticks >= 600) {
            auto m = f.window.snapshot();
            log::info("Render update interval: mean {:.2f} ms, max {:.2f} ms ({} samples)",
                      m.meanMs, m.maxMs, m.count);
            f.ticks = 0;
        }
    }
};
