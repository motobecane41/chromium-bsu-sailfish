#pragma once
#include "arcade.h"
#include <cstdint>
#include <set>

class Controls {
    bool steering = false;
    int64_t pilot = 0;
    float lastX = 0, lastY = 0;
    std::set<int64_t> triggers;
public:
    struct Point { float x, y; };
    static Point landscape(float x, float y, bool rotated) {
        return rotated ? Point{y, 1.f-x} : Point{x,y};
    }

    // A contact keeps its role until lifted, even across the centre line.
    bool press(int64_t id, Point p) {
        if (p.x >= arcade_option("ARCADE_SPLIT",50,35,65)/100.f) {
            return triggers.insert(id).second && triggers.size() == 2;
        }
        if (!steering) {
            steering = true;
            pilot = id;
            lastX = p.x;
            lastY = p.y;
        }
        return false;
    }
    Point move(int64_t id, Point p, float aspect) {
        if (!steering || id != pilot) return {0,0};
        // Mouse units per screen height, with equal sensitivity on both axes.
        const float scale = 1100.f;
        Point d{(p.x-lastX)*aspect*scale, (p.y-lastY)*scale};
        lastX = p.x;
        lastY = p.y;
        return d;
    }
    bool moving() const { return steering; }
    bool firing() const { return !triggers.empty(); }
    void release(int64_t id) {
        if (steering && id == pilot) steering = false;
        triggers.erase(id);
    }
    void clear() {
        steering = false;
        triggers.clear();
    }
};
