#pragma once
#include "metrics.hpp"

namespace render {
enum class Quality { Full, Reduced };

// Advisory only. Apply changes only to verified cosmetic effects.
inline Quality recommend(Metrics m, double budgetMs, Quality current) {
    if (m.count < 60 || budgetMs <= 0) return current;
    if (m.meanMs > budgetMs * 1.20) return Quality::Reduced;
    if (m.meanMs < budgetMs * 0.90) return Quality::Full;
    return current;
}
}
