#include "Sand.h"
#include "../Simulation.h"
#include "../immovable_materials/Glass.h"

constexpr int COLOR_OFFSET = 15;

Sand::Sand(int x, int y) : Powder(x, y,
{static_cast<Uint8>(237+random(-COLOR_OFFSET,COLOR_OFFSET)),
    static_cast<Uint8>(197+random(-COLOR_OFFSET,COLOR_OFFSET)),
    static_cast<Uint8>(109+random(-COLOR_OFFSET,COLOR_OFFSET))}, 5) {
    setType("Sand");
    setTemp(100.f);
    setConductivity(0.1f);
    setMeltTemp(400.f);
    setMeltType("Glass");
}

// void Sand::tempInteraction(Simulation &simulation) {
//     float currentTemp = getTemp();
//     if (currentTemp > 400.f) {
//         simulation.setPixel(make_unique<Glass>(x_, y_));
//     }
// }


