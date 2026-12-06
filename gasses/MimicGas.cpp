#include "MimicGas.h"

constexpr int COLOR_OFFSET = 40;

SDL_Color MimicGas::generateColor(){
    if (random(0,10) == 1) {
        return {static_cast<Uint8>(210+random(-COLOR_OFFSET,COLOR_OFFSET)),
    static_cast<Uint8>(210+random(-COLOR_OFFSET,COLOR_OFFSET)),
    static_cast<Uint8>(210+random(-COLOR_OFFSET,COLOR_OFFSET))};
    }
    return color_;
}


MimicGas::MimicGas(int x, int y): Gas(x, y, {static_cast<Uint8>(128+random(-COLOR_OFFSET,COLOR_OFFSET)),
    static_cast<Uint8>(128+random(-COLOR_OFFSET,COLOR_OFFSET)),
    static_cast<Uint8>(128+random(-COLOR_OFFSET,COLOR_OFFSET))}, 14) {
    setType("MimicGas");
    setConductivity(0.6f);
    setMeltTemp(200.f);
    setFreezeTemp(130.f);
    setFreezeType("Mimic");
}

void MimicGas::materialInteraction(Simulation &simulation) {
    color_ = generateColor();
    if (random(0,3) == 1) {
        //order: below,left,right,above
        Pixel* below = simulation.getPixel(x_,y_+1);
        Pixel* left = simulation.getPixel(x_-1,y_);
        Pixel* right = simulation.getPixel(x_+1,y_);
        Pixel* above = simulation.getPixel(x_,y_-1);
        if (below && below->getState() == "Gas" && below->getType() != "MimicGas") {
            simulation.setPixel(below->getType(),x_,y_);
        } else if (left && left->getState() == "Gas" && left->getType() != "MimicGas") {
            simulation.setPixel(left->getType(),x_,y_);
        } else if (right && right->getState() == "Gas" && right->getType() != "MimicGas") {
            simulation.setPixel(right->getType(),x_,y_);
        } else if (above && above->getState() == "Gas" && above->getType() != "MimicGas") {
            simulation.setPixel(above->getType(),x_,y_);
        }
    }
}
