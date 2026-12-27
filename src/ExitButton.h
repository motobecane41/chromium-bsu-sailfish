#pragma once
#include "Controls.h"
#include "arcade_ui.h"

class ExitButton {
    int64_t finger = 0;
    bool tracking = false, inside = false;
public:
    // Distances in fractions of the landscape screen height.
    static float radius() { return arcade_scaled(48)/1000.f; }
    static float center() { return radius()+.03f; }
    enum Action { Down, Move, Up };
    enum Result { Ignore, Consume, Quit };

    bool pressed() const { return tracking && inside; }
    void cancel() { tracking = false; }
    Result touch(Action action, int64_t id, Controls::Point p, float aspect) {
        float dx = p.x * aspect - center(), dy = p.y - center();
        const float radius=ExitButton::radius()*1.15f;
        bool hit = dx*dx + dy*dy <= radius*radius;
        if (action == Down && hit && !tracking) {
            finger = id;
            tracking = inside = true;
        }
        if (!tracking || id != finger) return Ignore;
        inside = inside && hit;
        if (action != Up) return Consume;
        tracking = false;
        return inside ? Quit : Consume;
    }
};
