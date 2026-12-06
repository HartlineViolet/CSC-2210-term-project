#include "Mimic.h"

constexpr int COLOR_OFFSET = 80;

SDL_Color Mimic::generateColor(){
    if (random(0,10) == 1) {
        return {static_cast<Uint8>(170+random(-COLOR_OFFSET,COLOR_OFFSET)),
    static_cast<Uint8>(170+random(-COLOR_OFFSET,COLOR_OFFSET)),
    static_cast<Uint8>(170+random(-COLOR_OFFSET,COLOR_OFFSET))};
    }
    return color_;
}


Mimic::Mimic(int x, int y): Liquid(x, y, {static_cast<Uint8>(128+random(-COLOR_OFFSET,COLOR_OFFSET)),
    static_cast<Uint8>(128+random(-COLOR_OFFSET,COLOR_OFFSET)),
    static_cast<Uint8>(128+random(-COLOR_OFFSET,COLOR_OFFSET))}, 14) {
    setType("Mimic");
    setConductivity(0.9f);
    setMeltTemp(200.f);
    setMeltType("MimicGas");
}

void Mimic::materialInteraction(Simulation &simulation) {
    color_ = generateColor();
    //order: below,left,right,above
    if (random(0,3) == 1) {
        Pixel* below = simulation.getPixel(x_,y_+1);
        Pixel* left = simulation.getPixel(x_-1,y_);
        Pixel* right = simulation.getPixel(x_+1,y_);
        Pixel* above = simulation.getPixel(x_,y_-1);
        if (below && below->getState() == "Liquid" && below->getType() != "Mimic") {
            simulation.setPixel(below->getType(),x_,y_);
        } else if (left && left->getState() == "Liquid" && left->getType() != "Mimic") {
            simulation.setPixel(left->getType(),x_,y_);
        } else if (right && right->getState() == "Liquid" && right->getType() != "Mimic") {
            simulation.setPixel(right->getType(),x_,y_);
        } else if (above && above->getState() == "Liquid" && above->getType() != "Mimic") {
            simulation.setPixel(above->getType(),x_,y_);
        }
    }
}
