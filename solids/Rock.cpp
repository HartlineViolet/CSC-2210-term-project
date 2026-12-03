#include "Rock.h"
#include "../Simulation.h"
#include "../liquids/MoltenRock.h"

constexpr int COLOR_OFFSET = 5;

Rock::Rock(int x, int y)
: Solid(x, y, {static_cast<Uint8>(100+random(-COLOR_OFFSET,COLOR_OFFSET)),
static_cast<Uint8>(100+random(-COLOR_OFFSET,COLOR_OFFSET)),
static_cast<Uint8>(100+random(-COLOR_OFFSET,COLOR_OFFSET))}) {
    setType("Rock");
    setConductivity(0.5f);
    setMeltType("MoltenRock");
    setMeltTemp(350.f);
}

/*void Rock::tempInteraction(Simulation &simulation) {
    float currentTemp = getTemp();
    if (currentTemp > 350.f) {
        simulation.setPixel(make_unique<MoltenRock>(x_, y_));
    }
}*/