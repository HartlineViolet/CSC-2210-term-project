#include "Solid.h"

#include "../Simulation.h"

Solid::Solid(int x, int y, SDL_Color c): Pixel(x, y, c) {};

string Solid::getState() const {
    return "Solid";
}

/*
 * Solids can only move straight down
 */
void Solid::update(Simulation& simulation) {
    simulation.movePixel(*this, getX(), getY() + 1);
}
