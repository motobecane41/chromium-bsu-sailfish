#pragma once
namespace Haptics {
enum Event { Pickup, Hit, LifeLost };
void pulse(Event event);
}
