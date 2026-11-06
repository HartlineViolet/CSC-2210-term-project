#include "Rock.h"
#include "Simulation.h"

Rock::Rock(int x, int y)
    : Pixel(x, y, {100, 100, 100, 255}) {}

/*
 * Rock can only move straight down
 */
void Rock::update(Simulation& simulation) {
    simulation.movePixel(*this, getX(), getY() + 1);
}