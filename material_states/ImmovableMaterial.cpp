#include "ImmovableMaterial.h"

ImmovableMaterial::ImmovableMaterial(int x, int y, SDL_Color c) : Pixel(x,y,c){}

void ImmovableMaterial::update(Simulation &simulation) {
    //overrides and does not move
}
