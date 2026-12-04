#include "MoltenCopper.h"


constexpr int COLOR_OFFSET = 3;

MoltenCopper::MoltenCopper(int x, int y) : Liquid(x, y,
{0,0,0,255}, 25) {
    setType("MoltenCopper");
    setTemp(800.f);
    setConductivity(0.7f);
    setMeltTemp(750.f);
    setFreezeTemp(700.f);
    setFreezeType("Copper");
    SDL_Color c = {static_cast<Uint8>(203+random(-COLOR_OFFSET,COLOR_OFFSET)),
    static_cast<Uint8>(59+random(-COLOR_OFFSET,COLOR_OFFSET)),
    static_cast<Uint8>(44+random(-COLOR_OFFSET,COLOR_OFFSET))};
    baseColor_ = c;
    color_ = c;
}