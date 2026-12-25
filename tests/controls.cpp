#include "../src/ExitButton.h"
#include "../src/Controls.h"
#include <cassert>
#include <cmath>

int main() {
    using B = ExitButton;
    B button;
    Controls::Point corner{.039f,.078f}, outside{.3f,.6f};
    assert(button.touch(B::Down,1,outside,2)==B::Ignore);
    assert(button.touch(B::Move,1,corner,2)==B::Ignore);
    assert(button.touch(B::Up,1,corner,2)==B::Ignore);
    assert(button.touch(B::Down,2,corner,2)==B::Consume && button.pressed());
    assert(button.touch(B::Up,3,corner,2)==B::Ignore);
    assert(button.touch(B::Move,2,outside,2)==B::Consume && !button.pressed());
    assert(button.touch(B::Up,2,corner,2)==B::Consume);
    button.touch(B::Down,4,corner,2);
    button.cancel();
    assert(button.touch(B::Up,4,corner,2)==B::Ignore);
    auto rotated = Controls::landscape(.922f,.039f,true);
    assert(button.touch(B::Down,5,rotated,2)==B::Consume);
    assert(button.touch(B::Up,5,rotated,2)==B::Quit);
    Controls c;
    auto p = Controls::landscape(.75f,.125f,true);
    assert(p.x == .125f && p.y == .25f);
    assert(!c.press(0,p) && !c.firing());
    auto d = c.move(0,p,2);
    assert(!d.x && !d.y);
    d = c.move(0,{.25f,.5f},2);
    assert(d.x > 0 && d.x == d.y);
    assert(!c.press(7,{.8f,.3f}) && c.firing());
    d = c.move(7,{.1f,.2f},2);
    assert(!d.x && !d.y && c.firing());
    d = c.move(0,{.6f,.2f},2);
    assert(d.x > 0 && d.y < 0 && c.firing());
    c.release(7);
    assert(!c.firing());
    d = c.move(0,{.2f,.1f},2);
    assert(d.x < 0 && d.y < 0);
    c.release(0);
    c.press(3,{.75f,.2f});
    c.press(4,{.2f,.8f});
    assert(c.firing() && c.move(4,{.2f,.8f},2).y == 0);
    assert(c.press(5,{.7f,.5f}));
    c.release(5);
    c.release(4);
    assert(c.firing());
    c.clear();
    assert(!c.firing() && !c.move(4,{.4f,.1f},2).x);
}
