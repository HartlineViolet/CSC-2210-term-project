#include "Smoke.h"

constexpr int COLOR_OFFSET = 4;

Smoke::Smoke(int x, int y) : Gas(x, y,
{static_cast<Uint8>(120+random(-COLOR_OFFSET,COLOR_OFFSET)),
    static_cast<Uint8>(120+random(-COLOR_OFFSET,COLOR_OFFSET)),
    static_cast<Uint8>(120+random(-COLOR_OFFSET,COLOR_OFFSET))}, 14) {
    setType("Coal");
    setTemp(300.f);
    setConductivity(0.2f);
}