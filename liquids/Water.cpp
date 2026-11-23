#include "Water.h"
#include "../Simulation.h"
#include "../gasses/Steam.h"

constexpr int COLOR_OFFSET = 2;


Water::Water(int x, int y): Liquid(x, y,
{static_cast<Uint8>(5+random(-COLOR_OFFSET,COLOR_OFFSET)),
    static_cast<Uint8>(150+random(-COLOR_OFFSET,COLOR_OFFSET)),
    static_cast<Uint8>(165+random(-COLOR_OFFSET,COLOR_OFFSET)),}, 14) {
    setType("Water");
    setTemp(0.f);
    setConductivity(1.3f);
}

void Water::tempInteraction(Simulation &simulation) {
    float currentTemp = getTemp();
    if (currentTemp > 200.f) {
        simulation.setPixel(make_unique<Steam>(x_, y_));
    }
}

