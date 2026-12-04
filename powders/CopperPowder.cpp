#include "CopperPowder.h"

constexpr int COLOR_OFFSET = 30;

CopperPowder::CopperPowder(int x, int y) : Powder(x, y,
{0,0,0,255}, 5) {
    setType("CopperPowder");
    setTemp(100.f);
    setConductivity(1.f);
    setMeltTemp(750.f);
    setMeltType("MoltenCopper");
    int colorOffset = random(-COLOR_OFFSET,COLOR_OFFSET);
    baseColor_ = {static_cast<Uint8>(146+colorOffset),
    static_cast<Uint8>(76+colorOffset),
    static_cast<Uint8>(20+colorOffset/2)};
}