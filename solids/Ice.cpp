#include "Ice.h"

constexpr int COLOR_OFFSET = 2;


Ice::Ice(int x, int y): Solid(x, y,
{static_cast<Uint8>(125+random(-COLOR_OFFSET,COLOR_OFFSET)),
    static_cast<Uint8>(200+random(-COLOR_OFFSET,COLOR_OFFSET)),
    static_cast<Uint8>(210+random(-COLOR_OFFSET,COLOR_OFFSET)),}
) {
    setType("Ice");
    setConductivity(0.9f);
    setMeltTemp(50.f);
    setMeltType("Water");
}

