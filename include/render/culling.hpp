#pragma once
#include <algorithm>
#include <array>
#include <cmath>
#include <limits>

namespace render {
struct Point { float x, y; };
struct Vertex { float x, y, z; };
struct Rect { float left, bottom, right, top; };
struct Affine { float a, b, c, d, tx, ty; };

// Transform the padded screen rectangle into batch-local space.
// Its enclosing AABB is conservative even for rotated batches.
inline bool localView(Rect screen, Affine t, Rect& result) {
    float det = t.a * t.d - t.b * t.c;
    if (!std::isfinite(det) || std::abs(det) < 0.000001f ||
        !std::isfinite(screen.left) || !std::isfinite(screen.right) ||
        !std::isfinite(screen.bottom) || !std::isfinite(screen.top) ||
        screen.left >= screen.right || screen.bottom >= screen.top) return false;
    result = {std::numeric_limits<float>::max(), std::numeric_limits<float>::max(),
              std::numeric_limits<float>::lowest(), std::numeric_limits<float>::lowest()};
    for (auto p : std::array<Point, 4>{{{screen.left, screen.bottom},
            {screen.left, screen.top}, {screen.right, screen.bottom},
            {screen.right, screen.top}}}) {
        float x = p.x - t.tx, y = p.y - t.ty;
        Point v{(t.d * x - t.c * y) / det, (-t.b * x + t.a * y) / det};
        if (!std::isfinite(v.x) || !std::isfinite(v.y)) return false;
        result.left = std::min(result.left, v.x);
        result.right = std::max(result.right, v.x);
        result.bottom = std::min(result.bottom, v.y);
        result.top = std::max(result.top, v.y);
    }
    return true;
}

inline bool outside(Rect view, std::array<Vertex, 4> const& vertices) {
    float l = std::numeric_limits<float>::max(), b = l;
    float r = std::numeric_limits<float>::lowest(), t = r;
    for (auto v : vertices) {
        // Preserve perspective or malformed geometry.
        if (!std::isfinite(v.x) || !std::isfinite(v.y) ||
            !std::isfinite(v.z) || std::abs(v.z) > 0.0001f) return false;
        l = std::min(l, v.x); r = std::max(r, v.x);
        b = std::min(b, v.y); t = std::max(t, v.y);
    }
    return r < view.left || l > view.right || t < view.bottom || b > view.top;
}
}
