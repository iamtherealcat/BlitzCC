#pragma once
#include <cmath>
#include <algorithm>
namespace studio::pose {
struct Point {
    float x, y, z;
};
inline float projectedX(Point a, float angle) { return a.x * std::cos(angle) + a.z * std::sin(angle); }
struct Rig {
    Point rest[18]{}, joints[18]{};
    static void rotate(float &x, float &y, float u, float v, float a) {
        const float dx = x - u, dy = y - v;
        x = u + std::cos(a) * dx - std::sin(a) * dy;
        y = v + std::sin(a) * dx + std::cos(a) * dy;
    }
    // Indices of the connected sleeve and glove components in the bundled bind pose.
    static bool sleeve(unsigned i) {
        return (i >= 5111 && i < 5362) || (i >= 5568 && i < 5621) || (i >= 5886 && i < 5889) ||
               (i >= 7038 && i < 7228) || (i >= 7374 && i < 7411) || (i >= 8428 && i < 8502) ||
               (i >= 8682 && i < 8706) || (i >= 8819 && i < 8843) || (i >= 9542 && i < 9676) ||
               (i >= 9830 && i < 9898) || (i >= 11543 && i < 11567) || (i >= 12286 && i < 14338);
    }
    Point posed(Point p, bool arm, Point *normal = nullptr) const {
        if (arm) {
            float sign = p.x >= 0 ? 1.f : -1.f;
            auto sh = rest[p.x >= 0 ? 6 : 9], el = rest[p.x >= 0 ? 7 : 10];
            float k = std::clamp((.844f - p.y) / .099f, 0.f, 1.f);
            k = k * k * (3 - 2 * k);
            const float angle = -.515f * sign * k;
            const float bend = -.13f * std::clamp((.711f - p.y) / .10f, 0.f, 1.f);
            rotate(p.y, p.z, el.y, el.z, bend);
            rotate(p.x, p.y, sh.x, sh.y, angle);
            if (normal) {
                rotate(normal->y, normal->z, 0, 0, bend);
                rotate(normal->x, normal->y, 0, 0, angle);
            }
        }
        return {188 * p.x, 90 - 188 * p.y, 188 * p.z + 6};
    }
    void project() {
        for (int i = 0; i < 18; i++)
            joints[i] = posed(rest[i], i >= 6 && i < 12);
        // The first anchor is below the eyes. Center the marker on the head.
        joints[0].y -= 5.f;
    }
};
} // namespace studio::pose
