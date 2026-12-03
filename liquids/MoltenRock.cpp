#include "MoltenRock.h"

#include "../solids/Rock.h"

constexpr int COLOR_OFFSET = 10;


MoltenRock::MoltenRock(int x, int y): Liquid(x, y,
{static_cast<Uint8>(245+random(-COLOR_OFFSET,COLOR_OFFSET)),
    static_cast<Uint8>(107+random(-COLOR_OFFSET,COLOR_OFFSET)),
    static_cast<Uint8>(35+random(-COLOR_OFFSET,COLOR_OFFSET)),}, 120) {
    setType("MoltenRock");
    //setTemp(650.0f);
    setConductivity(0.5f);
    setFreezeType("Rock");
    setFreezeTemp(300.f);
};

/*void MoltenRock::tempInteraction(Simulation &simulation) {
    float currentTemp = getTemp();
    if (currentTemp < 300.f) {
        simulation.setPixel(make_unique<Rock>(x_, y_));
    }
}
*/