#pragma once
#include <cstdint>

namespace render {
struct CullingStats {
    std::uint64_t batches = 0;
    std::uint64_t submitted = 0;
    std::uint64_t skipped = 0;
};
void configureCulling(bool enabled, float margin);
void releaseRenderer();
CullingStats takeCullingStats();
}
