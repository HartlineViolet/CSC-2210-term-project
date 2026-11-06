#include "Rock.h"
#include "Simulation.h"

Rock::Rock(int x, int y)
    : Pixel(x, y, {100, 100, 100, 255}) {}

void Rock::update(Simulation& simulation) {
    //nothing for now
}