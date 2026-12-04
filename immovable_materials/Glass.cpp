#include "Glass.h"

constexpr int COLOR_OFFSET = 3;

Glass::Glass(int x, int y) : ImmovableMaterial(x, y,
{0,0,0,0}) {
    setType("Glass");
    setTemp(100.f);
    setConductivity(0.8f);
    setMeltTemp(1500.f);
    SDL_Color c = {static_cast<Uint8>(230+random(-COLOR_OFFSET,COLOR_OFFSET)),
    static_cast<Uint8>(252+random(-COLOR_OFFSET,COLOR_OFFSET)),
    static_cast<Uint8>(252+random(-COLOR_OFFSET,COLOR_OFFSET))};
    color_ = c;
    baseColor_ = c;
}