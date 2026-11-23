#include "Coal.h"
#include "../Simulation.h"

#include <memory>

#include "../gasses/Smoke.h"

Coal::Coal(int x, int y) : Powder(x, y, baseColor_, 5) {
    setType("Coal");
    setTemp(100.f);
    setConductivity(0.2f);
}

void Coal::tempInteraction(Simulation &simulation) {
    float currentTemp = getTemp();
    if (currentTemp > 200.f) {
        setColor(altColor_);
        setConductivity(0.6f);
        float tempChange = (600.f-currentTemp)/40.f;
        setTemp(currentTemp+tempChange+0.02f);

        if (currentTemp > 600.f) {
            simulation.setPixel(make_unique<Smoke>(x_, y_));
        }
    } else {
        setConductivity(0.2f);
        setColor(baseColor_);
    }
}