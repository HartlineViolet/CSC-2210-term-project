#include "Glass.h"

constexpr int COLOR_OFFSET = 3;

Glass::Glass(int x, int y) : ImmovableMaterial(x, y,
{static_cast<Uint8>(230+random(-COLOR_OFFSET,COLOR_OFFSET)),
    static_cast<Uint8>(252+random(-COLOR_OFFSET,COLOR_OFFSET)),
    static_cast<Uint8>(252+random(-COLOR_OFFSET,COLOR_OFFSET))}) {
    setType("Glass");
    setTemp(100.f);
    setConductivity(0.8f);
    setMeltTemp(1500.f);
}