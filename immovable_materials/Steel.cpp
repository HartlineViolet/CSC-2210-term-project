#include "Steel.h"

#include <memory>

#include "../liquids/MoltenSteel.h"

constexpr int COLOR_OFFSET = 3;

Steel::Steel(int x, int y) : ImmovableMaterial(x, y,
{static_cast<Uint8>(130+random(-COLOR_OFFSET,COLOR_OFFSET)),
    static_cast<Uint8>(130+random(-COLOR_OFFSET,COLOR_OFFSET)),
    static_cast<Uint8>(150+random(-COLOR_OFFSET,COLOR_OFFSET))}) {
    setType("Steel");
    setTemp(100.0f);
    setConductivity(0.9f);
}

void Steel::tempInteraction(Simulation &simulation) {
    float currentTemp = getTemp();
    if (currentTemp > 350.f) {
        simulation.setPixel(make_unique<MoltenSteel>(x_, y_));
    }
}