#include "Steam.h"

#include "../liquids/Water.h"

constexpr int COLOR_OFFSET = 2;

Steam::Steam(int x, int y): Gas(x, y,
{static_cast<Uint8>(100+random(-COLOR_OFFSET,COLOR_OFFSET)),
    static_cast<Uint8>(100+random(-COLOR_OFFSET,COLOR_OFFSET)),
    static_cast<Uint8>(100+random(-COLOR_OFFSET,COLOR_OFFSET)),}, 14) {
    setType("Steam");
    setTemp(200.f);
    setConductivity(0.2f);
}

void Steam::tempInteraction(Simulation &simulation) {
    float currentTemp = getTemp();
    if (currentTemp < 150.f) {
        simulation.setPixel(make_unique<Water>(x_, y_));
    }
}

