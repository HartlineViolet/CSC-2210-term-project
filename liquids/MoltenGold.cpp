#include "MoltenGold.h"

constexpr int COLOR_OFFSET = 10;

MoltenGold::MoltenGold(int x, int y): Liquid(x, y,
{0,0,0,0}, 120) {
    setType("MoltenGold");
    setConductivity(0.9f);
    setMeltTemp(550.f);
    setFreezeType("Gold");
    setFreezeTemp(500.f);
    SDL_Color c = {static_cast<Uint8>(245+random(-COLOR_OFFSET,COLOR_OFFSET)),
    static_cast<Uint8>(107+random(-COLOR_OFFSET,COLOR_OFFSET)),
    static_cast<Uint8>(35+random(-COLOR_OFFSET,COLOR_OFFSET)),};
    baseColor_ = c;
    color_ = c;
};