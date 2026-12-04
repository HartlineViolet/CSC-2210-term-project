#include "GoldPowder.h"

constexpr int COLOR_OFFSET = 50;

GoldPowder::GoldPowder(int x, int y) : Powder(x, y,
{0,0,0,255}, 5) {
    setType("GoldPowder");
    setTemp(100.f);
    setConductivity(1.f);
    setMeltTemp(550.f);
    setMeltType("MoltenGold");
    int colorOffset = random(-COLOR_OFFSET,0);
    baseColor_ = {static_cast<Uint8>(255+colorOffset),
    static_cast<Uint8>(190+colorOffset),
    static_cast<Uint8>(0)};
}