#include "Copper.h"


constexpr int COLOR_OFFSET = 3;

Copper::Copper(int x, int y) : Solid(x, y,
{0,0,0,255}) {
    setType("Copper");
    setTemp(100.f);
    setConductivity(1.f);
    setMeltTemp(750.f);
    setMeltType("MoltenCopper");
    baseColor_ = {static_cast<Uint8>(146+random(-COLOR_OFFSET,COLOR_OFFSET)),
    static_cast<Uint8>(76+random(-COLOR_OFFSET,COLOR_OFFSET)),
    static_cast<Uint8>(20+random(-COLOR_OFFSET,COLOR_OFFSET))};
}