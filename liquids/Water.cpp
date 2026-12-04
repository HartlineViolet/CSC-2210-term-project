#include "Water.h"
#include "../Simulation.h"

constexpr int COLOR_OFFSET = 2;


Water::Water(int x, int y): Liquid(x, y,
{static_cast<Uint8>(5+random(-COLOR_OFFSET,COLOR_OFFSET)),
    static_cast<Uint8>(150+random(-COLOR_OFFSET,COLOR_OFFSET)),
    static_cast<Uint8>(165+random(-COLOR_OFFSET,COLOR_OFFSET)),}, 14) {
    setType("Water");
    setConductivity(0.9f);
    setMeltTemp(200.f);
    setMeltType("Steam");
    setFreezeTemp(0.f);
    setFreezeType("Ice");
}

