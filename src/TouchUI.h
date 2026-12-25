#pragma once
#include "Controls.h"

namespace TouchUI {
void recordPickup(int type);
struct Box {
    float x,y,w,h;
    bool contains(float px, float py) const {
        return px >= x-w/2 && px <= x+w/2 && py >= y-h/2 && py <= y+h/2;
    }
};
enum { None=-1, Play=12, Resume=13, Menu=14 };
inline Box button(int id) {
    // All coordinates relative to the horizontal centre, in screen heights.
    if (id==Play) return {0,.426f,.45f,.104f};
    if (id==Resume) return {0,.518f,.45f,.117f};
    if (id==Menu) return {0,.686f,.45f,.105f};
    const int row = id/2;
    return {(row<3 ? -.34f : .34f) + (id%2 ? .265f : -.265f),
            .584f + .137f*(row%3),.105f,.113f};
}
inline int target(float x,float y,bool paused) {
    for(int id=paused ? Resume : 0; id<=(paused ? Menu : Play); ++id)
        if(button(id).contains(x,y)) return id;
    return None;
}
struct Tap {
    int selected = None;
    int64_t finger = 0;
    void cancel() { selected=None; }
    void down(int64_t id,int hit) {
        if(selected==None) { finger=id; selected=hit; }
    }
    int update(int64_t id,int hit,bool up) {
        if(id!=finger) return None;
        if(hit!=selected) cancel();
        if(!up) return None;
        int result=selected;
        cancel();
        return result;
    }
};
struct Countdown {
    bool active=false;
    uint32_t start=0;
    void begin(uint32_t now) { start=now; active=true; }
    void cancel() { active=false; }
    int digit(uint32_t now) const {
        const uint32_t elapsed=now-start;
        return active && elapsed<3000 ? 3-int(elapsed/1000) : 0;
    }
};
}
