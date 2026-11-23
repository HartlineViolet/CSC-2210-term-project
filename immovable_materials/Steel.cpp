#include "Steel.h"

#include <iostream>
#include <memory>
#include <ostream>

#include "../liquids/MoltenSteel.h"

constexpr int COLOR_OFFSET = 3;

Steel::Steel(int x, int y) : ImmovableMaterial(x, y,
{static_cast<Uint8>(130+random(-COLOR_OFFSET,COLOR_OFFSET)),
    static_cast<Uint8>(130+random(-COLOR_OFFSET,COLOR_OFFSET)),
    static_cast<Uint8>(150+random(-COLOR_OFFSET,COLOR_OFFSET))}) {
    setType("Steel");
    setTemp(baseTemp_);
    setConductivity(3.f);
}

void Steel::tempInteraction(Simulation &simulation) {
    float currentTemp = getTemp();
    auto tempOffset = static_cast<Uint8>((currentTemp-baseTemp_)/8.5);
    if (currentTemp > baseTemp_) {
        setColor({static_cast<Uint8>(130 + tempOffset),
            static_cast<Uint8>(130 - tempOffset/1.5),
            static_cast<Uint8>(150 - tempOffset/1.5),
            getColor().a});
    }
    if (currentTemp > 850.f) {
        simulation.setPixel(make_unique<MoltenSteel>(x_, y_));
    }
}