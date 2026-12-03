#include "CopperPowder.h"

constexpr int COLOR_OFFSET = 30;

CopperPowder::CopperPowder(int x, int y) : Powder(x, y,
{0,0,0,255}, 5) {
    setType("CopperPowder");
    setTemp(100.f);
    setConductivity(1.f);
    setMeltTemp(600.f);
    setMeltType("MoltenCopper");
    baseColor_ = {static_cast<Uint8>(146+random(-COLOR_OFFSET,COLOR_OFFSET)),
    static_cast<Uint8>(76+random(-COLOR_OFFSET,COLOR_OFFSET)),
    static_cast<Uint8>(20+random(-COLOR_OFFSET/2,COLOR_OFFSET/2))};
}