#include "ImmovableMaterial.h"

ImmovableMaterial::ImmovableMaterial(int x, int y, SDL_Color c) : Pixel(x,y,c){}

string ImmovableMaterial::getState() const {
    return "ImmovableMaterial";
}

void ImmovableMaterial::update(Simulation &simulation) {
    //overrides and does not move
}
