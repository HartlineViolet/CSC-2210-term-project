#include "Gold.h"

constexpr int COLOR_OFFSET = 3;

Gold::Gold(int x, int y) : Solid(x, y,
{0,0,0,255}) {
    setType("Gold");
    setTemp(100.f);
    setConductivity(1.f);
    setMeltTemp(550.f);
    setMeltType("MoltenGold");
    baseColor_ = {static_cast<Uint8>(255+random(-COLOR_OFFSET,0)),
    static_cast<Uint8>(230+random(-COLOR_OFFSET,0)),
    static_cast<Uint8>(40)};
    //color_ = c;
}