#include "Ice.h"

constexpr int COLOR_OFFSET = 2;


Ice::Ice(int x, int y): Solid(x, y,
{static_cast<Uint8>(5+random(-COLOR_OFFSET,COLOR_OFFSET)),
    static_cast<Uint8>(150+random(-COLOR_OFFSET,COLOR_OFFSET)),
    static_cast<Uint8>(165+random(-COLOR_OFFSET,COLOR_OFFSET)),}) {
    setType("Ice");
    setConductivity(1.3f);
    setMeltTemp(50.f);
    setMeltType("Water");
}