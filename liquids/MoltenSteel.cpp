#include "MoltenSteel.h"

#include "../immovable_materials/Steel.h"

constexpr int COLOR_OFFSET = 10;

MoltenSteel::MoltenSteel(int x, int y): Liquid(x, y,
{static_cast<Uint8>(245+random(-COLOR_OFFSET,COLOR_OFFSET)),
    static_cast<Uint8>(107+random(-COLOR_OFFSET,COLOR_OFFSET)),
    static_cast<Uint8>(35+random(-COLOR_OFFSET,COLOR_OFFSET)),}, 120) {
    setType("MoltenSteel");
    setConductivity(0.9f);
    setMeltTemp(1250.f);
    setFreezeType("Steel");
    setFreezeTemp(1150.0f);
};
