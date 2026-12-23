#pragma once
#include <array>
#include <cstddef>

namespace render {
struct Metrics {
    double meanMs;
    double maxMs;
    std::size_t count;
};

class FrameWindow {
    std::array<double, 120> samples{};
    std::size_t next = 0;
    std::size_t count = 0;
public:
    void reset() { next = 0; count = 0; }
    void add(double ms) {
        if (!(ms > 0 && ms <= 1000)) return;
        samples[next] = ms;
        next = (next + 1) % samples.size();
        if (count < samples.size()) ++count;
    }
    Metrics snapshot() const {
        double sum = 0, max = 0;
        for (std::size_t i = 0; i < count; ++i) {
            sum += samples[i];
            if (samples[i] > max) max = samples[i];
        }
        return {count ? sum / count : 0, max, count};
    }
};
}
