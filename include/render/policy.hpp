#pragma once
#include "metrics.hpp"

namespace render {
enum class Quality { Full, Reduced };

// Call once per evaluation, after collecting a new batch of intervals.
class Policy {
    Quality quality = Quality::Full;
    unsigned stableBatches = 0;
public:
    void reset() { quality = Quality::Full; stableBatches = 0; }
    Quality current() const { return quality; }
    Quality evaluate(Metrics m, double budgetMs) {
        if (m.count < 60 || !(budgetMs > 0)) return quality;
        if (quality == Quality::Full) {
            if (m.meanMs > budgetMs * 1.20) {
                quality = Quality::Reduced;
                stableBatches = 0;
            }
        } else if (m.meanMs <= budgetMs * 1.05) {
            if (++stableBatches >= 8) reset();
        } else {
            stableBatches = 0;
        }
        return quality;
    }
};
}
