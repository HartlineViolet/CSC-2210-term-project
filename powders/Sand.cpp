#include "Sand.h"
#include "../Simulation.h"

constexpr int COLOR_OFFSET = 15;

Sand::Sand(int x, int y) : Powder(x, y,
{static_cast<Uint8>(237+random(-COLOR_OFFSET,COLOR_OFFSET)),
    static_cast<Uint8>(197+random(-COLOR_OFFSET,COLOR_OFFSET)),
    static_cast<Uint8>(109+random(-COLOR_OFFSET,COLOR_OFFSET))}, 5) {setType("Sand");}


