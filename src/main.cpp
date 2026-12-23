#include <Geode/Geode.hpp>
#include <Geode/modify/CCScheduler.hpp>
#include <Geode/modify/GameObject.hpp>
#include <Geode/binding/PlayLayer.hpp>
#include <render/metrics.hpp>
#include <render/policy.hpp>
#include <render/renderer.hpp>
#include <algorithm>
#include <chrono>
#include <cstdint>

using namespace geode::prelude;

namespace {
using Clock = std::chrono::steady_clock;
struct Monitor {
    render::FrameWindow window;
    render::Policy policy;
    Clock::time_point last{};
    PlayLayer* layer = nullptr;
    unsigned intervals = 0;
    bool reduceShine = false;
    void reset() {
        window.reset();
        policy.reset();
        last = {};
        layer = nullptr;
        intervals = 0;
        reduceShine = false;
    }
};
Monitor monitor;

void sample() {
    auto* layer = PlayLayer::get();
    if (!layer) {
        if (monitor.layer) {
            monitor.reset();
            render::releaseRenderer();
        }
        return;
    }
    if (layer != monitor.layer) {
        monitor.reset();
        monitor.layer = layer;
    }
    auto now = Clock::now();
    if (monitor.last != Clock::time_point{}) {
        auto ms = std::chrono::duration<double, std::milli>(now - monitor.last).count();
        if (ms > 250 || ms <= 0) {
            monitor.reset();
            monitor.layer = layer;
        } else {
            monitor.window.add(ms);
            ++monitor.intervals;
        }
    }
    monitor.last = now;
    if (monitor.intervals == 0 || monitor.intervals % 30 != 0) return;

    auto* mod = Mod::get();
    render::configureCulling(mod->getSettingValue<bool>("render-culling"),
        static_cast<float>(mod->getSettingValue<std::int64_t>("culling-margin")));
    monitor.reduceShine = mod->getSettingValue<bool>("reduce-shine");
    auto fps = std::clamp<std::int64_t>(mod->getSettingValue<std::int64_t>("target-fps"), 30, 240);
    auto metrics = monitor.window.snapshot();
    if (monitor.reduceShine) {
        monitor.policy.evaluate(metrics, 1000.0 / fps);
    } else {
        monitor.policy.reset();
    }
    if (monitor.intervals % 600 == 0 && mod->getSettingValue<bool>("diagnostics")) {
        auto culling = render::takeCullingStats();
        log::info("Render scheduler interval: mean {:.2f} ms, max {:.2f} ms, samples {}",
                  metrics.meanMs, metrics.maxMs, metrics.count);
        log::info("Render compact batches: {}, submitted quads: {}, skipped quads: {}",
                  culling.batches, culling.submitted, culling.skipped);
    }
}
}

class $modify(RenderScheduler, CCScheduler) {
    void update(float dt) {
        sample();
        CCScheduler::update(dt);
    }
};

class $modify(RenderGameObject, GameObject) {
    void playShineEffect() {
        if (monitor.reduceShine && monitor.policy.current() == render::Quality::Reduced
            && monitor.layer && PlayLayer::get() == monitor.layer) return;
        GameObject::playShineEffect();
    }
};
