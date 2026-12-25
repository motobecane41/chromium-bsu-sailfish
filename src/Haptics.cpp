#include "Haptics.h"
#include <gio/gio.h>
#include <SDL_timer.h>

void Haptics::pulse(Event event)
{
    // NGF honours the system touch feedback preference.
    static GDBusConnection *bus = g_bus_get_sync(G_BUS_TYPE_SYSTEM,nullptr,nullptr);
    static Uint32 last = 0;
    static Event previous = Pickup;
    const Uint32 now = SDL_GetTicks();
    if (!bus || (last && now-last < 160 && event <= previous)) return;
    last = now;
    previous = event;
    const char *names[] = {"feedback_press_weak","feedback_press","feedback_press_strong"};
    g_dbus_connection_call(bus, "com.nokia.NonGraphicFeedback1.Backend",
        "/com/nokia/NonGraphicFeedback1", "com.nokia.NonGraphicFeedback1", "Play",
        g_variant_new("(sa(sv))", names[event], nullptr), nullptr,
        G_DBUS_CALL_FLAGS_NONE, 500, nullptr, nullptr, nullptr);
}
