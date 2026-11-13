#include "Honey.h"
#include "../Simulation.h"

constexpr int COLOR_OFFSET = 3;


Honey::Honey(int x, int y): Liquid(x, y,
{static_cast<Uint8>(250+random(-COLOR_OFFSET,COLOR_OFFSET)),
    static_cast<Uint8>(200+random(-COLOR_OFFSET,COLOR_OFFSET)),
    static_cast<Uint8>(110+random(-COLOR_OFFSET,COLOR_OFFSET)),},0.5) {setType("Honey");};

