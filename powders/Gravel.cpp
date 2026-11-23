#include "Gravel.h"
#include "../liquids/MoltenRock.h"

#include <memory>

constexpr int COLOR_OFFSET = 15;

Gravel::Gravel(int x, int y) : Powder(x, y,
{static_cast<Uint8>(100+random(-COLOR_OFFSET,COLOR_OFFSET)),
    static_cast<Uint8>(100+random(-COLOR_OFFSET,COLOR_OFFSET)),
    static_cast<Uint8>(100+random(-COLOR_OFFSET,COLOR_OFFSET))}, 5) {
    setType("Gravel");
    setTemp(100.f);
    setConductivity(0.25f);
}

void Gravel::tempInteraction(Simulation &simulation) {
    float currentTemp = getTemp();
    if (currentTemp >350.f) {
        simulation.setPixel(make_unique<MoltenRock>(x_, y_));
    }
}