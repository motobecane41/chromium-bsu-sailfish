#include "../src/TouchUI.h"
#include <cassert>
using namespace TouchUI;
int main() {
    for (int id=0;id<=Menu;id++) {
        const auto box=button(id);
        bool paused=id>Play;
        assert(target(box.x,box.y,paused)==id);
        for (float ratio : {1.7778f,2.1f}) {
            auto p=Controls::landscape(1-box.y,.5f+box.x/ratio,true);
            assert(target((p.x-.5f)*ratio,p.y,paused)==id);
        }
    }
    Tap t;
    t.down(8,Play);
    assert(t.update(7,Play,true)==None);
    assert(t.update(8,Play,true)==Play);
    t.down(3,Resume);
    t.update(3,None,false);
    assert(t.update(3,Resume,true)==None);
    Countdown c;
    c.begin(100);
    assert(c.digit(100)==3 && c.digit(1099)==3);
    assert(c.digit(1100)==2 && c.digit(2100)==1 && c.digit(3100)==0);
    c.begin(0xfffffff0);
    assert(c.digit(984)==2);
    c.cancel();
    assert(!c.active && !c.digit(2000));
}
