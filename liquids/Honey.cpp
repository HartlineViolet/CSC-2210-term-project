#include "Honey.h"
#include "../Simulation.h"

constexpr int COLOR_OFFSET = 3;


Honey::Honey(int x, int y): Liquid(x, y,
{static_cast<Uint8>(248+random(-COLOR_OFFSET,COLOR_OFFSET)),
    static_cast<Uint8>(174+random(-COLOR_OFFSET,COLOR_OFFSET)),
    static_cast<Uint8>(27+random(-COLOR_OFFSET,COLOR_OFFSET)),}, 40) {
    setType("Honey");
    setTemp(100.f);
    setConductivity(0.3f);
};

